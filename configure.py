#!/usr/bin/env python3

###
# PSO Episode I & II Plus decompilation build configuration.
#
# Generates build.ninja, objdiff.json, and compile_commands.json
# using the standard dtk-template project generator (tools/project.py).
#
# Usage:
#   python3 configure.py                    # Generate build files
#   python3 configure.py --help             # Show all options
#
# After generating:
#   ninja                                   # Build & verify (default)
#   ninja all_source                        # Compile all source objects
#   ninja progress                          # Show progress after build
###

import argparse
import bisect
import re
import sys
from pathlib import Path
from typing import Any, Dict, List, Tuple
from tools.pso_assets import add_build_steps as add_data_build_steps

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# ===================================================================
# Units
# ===================================================================
# A unit is LINKED into the DOL from its compiled object when every function
# and data section in it matches. linked_units.txt is the only authority for
# that. tools/link_units.py maintains the Plus list.
_LINKED_UNITS = set()


def Unit(name: str, **kwargs: Any) -> Object:
    """A translation unit (name == its splits.txt unit == its source path)."""
    return Object(name in _LINKED_UNITS, name, **kwargs)


def _units_from_splits(prefix: str) -> List[Tuple[str, int]]:
    """(unit, link address) of every `prefix` unit in splits.txt, in link order.
    A unit without .text takes the address of the last .text before it."""
    path = Path(__file__).resolve().parent / config.config_path.with_name("splits.txt")
    out: List[Tuple[str, int]] = []
    unit, addr = None, 0
    for line in path.read_text().splitlines() if path.exists() else []:
        if line and not line[0].isspace() and line.rstrip().endswith(":"):
            unit = line.rstrip()[:-1]
            if unit.startswith(prefix):
                out.append((unit, addr))
        m = re.match(r"\s+\.text\s+start:0x([0-9A-Fa-f]+)", line)
        if m:
            addr = int(m.group(1), 16)
            if out and out[-1][0] == unit:
                out[-1] = (unit, addr)
    return out


def _switch(flags: List[str], *switches: str, drop: Tuple[str, ...] = ()) -> List[str]:
    """`flags` with each of `switches` replacing the switch of the same name
    in place (`-O4,p` replaces `-O4,s`, `-inline auto` replaces `-inline off`)
    or appended, and the switches named in `drop` removed."""
    def name(f: str) -> str:
        return "-O" if re.match(r"-O\d", f) else f.split(" ", 1)[0]
    new = {name(s): s for s in switches}
    out = [new.pop(name(f), f) for f in flags if name(f) not in drop]
    return out + list(new.values())


# ===================================================================
# Version Configuration
# ===================================================================
DEFAULT_VERSION = "GPOE8P"
VERSIONS = [
    "GPOE8P",  # USA v1.02
    "GPOE8P-r00",  # USA v1.00
]

# ===================================================================
# Argument Parsing
# ===================================================================
parser = argparse.ArgumentParser(
    description="PSO Episode I & II Plus decompilation build configuration"
)
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    nargs="?",
    help="script mode (default: configure)",
)
parser.add_argument(
    "-v", "--version",
    choices=VERSIONS,
    type=str,
    default=DEFAULT_VERSION,
    help=f"game version (default: {DEFAULT_VERSION})",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="build non-matching objects",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate linker map file(s)",
)
parser.add_argument(
    "--dtk",
    metavar="BINARY",
    type=Path,
    help="path to decomp-toolkit binary",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY",
    type=Path,
    help="path to objdiff-cli binary",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers directory",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine",
    )
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
parser.add_argument(
    "--target",
    choices=["psov3", "main"],
    default="psov3",
    help="DOL target to build (default: psov3 — the game binary)",
)
parser.add_argument("--data-replacements", type=Path, metavar="DIR",
                    help="verify exact runtime data replacements under DIR/files/")
args = parser.parse_args()

builds_plus_game = args.version == "GPOE8P" and args.target == "psov3"
if args.version == "GPOE8P-r00":
    if args.target != "psov3":
        parser.error("GPOE8P-r00 only supports the psov3 target")
    if args.data_replacements is not None:
        parser.error("GPOE8P-r00 has no runtime data manifest")

# ===================================================================
# Project Configuration
# ===================================================================
config = ProjectConfig()
config.version = str(args.version)
config.build_dir = args.build_dir
config.non_matching = args.non_matching
config.generate_map = args.map
config.dtk_path = args.dtk
config.dtk_update_config = args.version != "GPOE8P-r00"
config.objdiff_path = args.objdiff
config.compilers_path = args.compilers
config.binutils_path = args.binutils
config.sjiswrap_path = getattr(args, "sjiswrap", None)
config.progress = args.progress and args.version != "GPOE8P-r00"
if not is_windows():
    config.wrapper = getattr(args, "wrapper", None)

# Don't build asm overrides unless --non-matching
if not config.non_matching:
    config.asm_dir = None

# PSO uses `.rel` as a generic data-file extension. `movie.rel` is the only
# verified standard CodeWarrior REL module; it needs its own non-empty module
# config, symbols, splits, and source plan before enabling REL linking.
config.build_rels = False

# ---------------------------------------------------------------------------
# Tool versions (from dtk-template)
# ---------------------------------------------------------------------------
config.binutils_tag = "2.42-1"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.4"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# ---------------------------------------------------------------------------
# Paths — select DOL target
# ---------------------------------------------------------------------------
if args.target == "psov3":
    config.config_path = Path("config") / config.version / "psov3" / "config.yml"
    config.check_sha_path = Path("config") / config.version / "psov3" / "build.sha1"
    linked_units_file = config.config_path.with_name("linked_units.txt")
    config.reconfig_deps = [config.config_path.with_name("splits.txt"), linked_units_file]
    linked_units_path = Path(__file__).resolve().parent / linked_units_file
    if linked_units_path.exists():
        for line in linked_units_path.read_text(encoding="utf-8").splitlines():
            unit = line.split("#", 1)[0].strip()
            if unit:
                _LINKED_UNITS.add(unit)
else:
    config.config_path = Path("config") / config.version / "config.yml"
    config.check_sha_path = Path("config") / config.version / "build.sha1"
    # Separate output namespace (build/GPOE8P-main/) so switching targets
    # doesn't clobber the psov3 target's split/obj artifacts.
    config.version = f"{config.version}-main"

# ---------------------------------------------------------------------------
# Assembler flags
# ---------------------------------------------------------------------------
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
]

# ---------------------------------------------------------------------------
# Linker flags
# ---------------------------------------------------------------------------
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.map:
    config.ldflags.append("-mapunused")

# Linker version
config.linker_version = "GC/2.6"

# Shift JIS: disabled by default, enable per-object if needed
config.shift_jis = False

# ===================================================================
# Compiler Flags
# ===================================================================

# Base flags: CodeWarrior for GameCube, matching the original build.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-RTTI off",
    "-O4,p",
    "-inline auto",
    "-str reuse",
    "-maxerrors 1",
    "-nosyspath",
    # Generated headers only — per-group include paths live in
    # cflags_pso / cflags_dolphin / cflags_runtime below so SDK code
    # never sees game headers and vice versa.
    f"-i build/{config.version}/include",
]

# PSO main game code flags. Do not pass the base speed/auto-inline flags and
# then override them later; some MWCC/wibo rebuild paths are fragile with
# duplicate optimization switches. SDK/runtime still use cflags_base unchanged.
# The game code's string literals are read-only data (.rodata, or .sdata2 when small): -str reuse,readonly.
cflags_pso_base = [
    "-str reuse,readonly" if f == "-str reuse" else f
    for f in cflags_base
    if f not in ("-O4,p", "-inline auto")
]

# The middleware's folders under middleware/, in link order: each holds one library's
# source (middleware/<folder>/src) and headers (middleware/<folder>/include/<folder>/).
# libs/ keeps the Dolphin SDK, the runtime and MetroTRK.
MIDDLEWARE_FOLDERS = ("musyx", "cri", "ginja", "ask", "keyboard", "mcfs", "ntinf", "avetcp", "eth", "modem", "ntutl")

cflags_pso = [
    *cflags_pso_base,
    "-i include",
    "-i include/clib",  # the C library's headers, as the game's code sees them
    "-i src",
    # The middleware's headers (middleware/<library>/include/<library>/): the game calls
    # into these libraries, and they call each other.
    *(f"-i middleware/{folder}/include" for folder in MIDDLEWARE_FOLDERS),
    "-i libs/dolphin/include",
    "-i libs/dolphin/include/dolphin",  # for "types.h" includes inside SDK headers
    "-char signed",
    "-use_lmw_stmw on",
    # Sega's game code was built optimize-for-SIZE, not speed: the original
    # uses stmw/lmw register save-restore and un-scheduled prologues. -O4,s
    # reproduces that (verified via locate_func masked scan, 2026-06-12).
    # SDK/runtime keep their own optimization via cflags_dolphin/runtime.
    "-O4,s",
    # ...and with auto-inlining OFF. The original keeps operator new/delete,
    # accessors, etc. as real out-of-line calls. Switching -inline auto ->
    # off took locate_func FOUND counts from 6->83 (TProtocol), 2->16
    # (TMainTask), 5->13 (TObject) with zero regressions (2026-06-12).
    # Code generation is deferred: a file's functions are generated at its end,
    # last to first, so each file lists them from the highest address down.
    # Files built without it are GAME_EXCEPTIONS (-inline off or on, no deferred);
    # a few switch it with `#pragma defer_codegen` for a stretch only.
    "-inline off,deferred",
    # Target game code loads f64 constant-pool literals (int->float magic
    # 0x4330000080000000 etc.) from .rodata via lis/@l, never @sda21 — the
    # target's lfd@sda21 sites are all SDK-side units. mwcc's default
    # -sdata2 8 parks compiler-generated doubles in .sdata2, which is the
    # documented "magic-const @sda21-vs-rodata" stuck cluster. 4 keeps f32
    # consts (lfs @sda21, everywhere in target game code) small-data while
    # pushing 8-byte pool literals to .rodata like the original.
    "-sdata2 4",
    # Likewise its 8-byte variables sit in .data/.bss, only those of 4 bytes or less in .sdata/.sbss.
    "-sdata 4",
    # Built with debug info: functions defined in headers (inline or not, and
    # the compiler-generated functions they use) are emitted into extra .text
    # sections after the file's own code and its __sinit.
    "-sym on",
]

# Dolphin SDK library flags
cflags_dolphin = [
    *cflags_base,
    "-i libs/dolphin/include",
    "-i libs/dolphin/include/dolphin",  # for "types.h" includes inside SDK headers
    "-i libs/dolphin/include/libc",
    "-i libs/dolphin/src",
    "-char unsigned",
    "-fp_contract off",
    "-D__GEKKO__",  # donor SDK sources guard asm functions with this
]

# odemuexi2/DebuggerDriver.o was built with deferred inlining: functions are
# emitted in reverse definition order and its small EXI helpers inline away.
cflags_dolphin_deferred = [
    "-inline auto,deferred" if f == "-inline auto" else f for f in cflags_dolphin
]

# Recovered SDK owners omit unused inline-math constants from their pools.
cflags_dolphin_recovered = [
    f for f in cflags_dolphin if f != "-char unsigned"
] + ["-char signed", "-DPSO_SDK_COMPACT_MATH"]

# PowerPC EABI runtime flags
cflags_runtime = [
    *cflags_base,
    # ac-donor MSL_C/ + libc/ headers first (the MSL sources are ac's
    # no-threads build, which is what PSO's MSL actually is). Do NOT mix in
    # libs/dolphin/include/libc here — its stdio.h shares the same include
    # guard but lacks the FILE typedef.
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/libc",
    "-i libs/dolphin/include/dolphin",
    "-i libs/PowerPC_EABI_Support/Runtime/Inc",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-common off",
    "-char signed",
    "-inline deferred,auto",
]

# MetroTRK debugger flags (mirrors ac-decomp's TRK_MINNOW_DOLPHIN lib)
cflags_trk = [
    *cflags_base,
    "-i libs",
    "-i libs/dolphin/include",
    "-i libs/dolphin/include/dolphin",
    "-i libs/dolphin/include/libc",
    "-i libs/PowerPC_EABI_Support/Runtime/Inc",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
    "-i libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include",
    "-sdata 0",
    "-sdata2 0",
    "-inline auto,deferred",
    "-rostr",
    "-char signed",
    "-use_lmw_stmw on",
]

# Native donor profiles verified against complete owning translation units.
cflags_native_recovered = [
    '-nodefaults',
    '-proc gekko',
    '-align powerpc',
    '-enum int',
    '-fp hardware',
    '-Cpp_exceptions off',
    '-RTTI off',
    '-O4,p',
    '-str reuse,pool,readonly',
    '-maxerrors 1',
    '-nosyspath',
    '-fp_contract off',
    '-char signed',
    '-use_lmw_stmw on',
    '-common off',
    '-D__GEKKO__',
    '-DDEBUG=0',
    '-DNDEBUG',
    '-DVERSION=0',
    '-inline deferred,auto',
    '-i libs',
    '-i libs/PowerPC_EABI_Support/include',
    '-i libs/PowerPC_EABI_Support/include/libc',
    '-i libs/dolphin/include',
    '-i libs/dolphin/include/dolphin',
    f'-i build/{config.version}/include',
]
cflags_native_recovered_auto = [
    "-inline auto" if f == "-inline deferred,auto" else f
    for f in cflags_native_recovered
]

# ===================================================================
# Compilers
# ===================================================================
# Sega built the game code with CodeWarrior GC/2.6 (GC/2.5 and GC/2.7 give the
# same code here; GC/2.0 does not) and cflags_pso. Everything else in
# PsoV3.dol is libraries linked prebuilt, each built with its own compiler:
# the Dolphin SDK, runtime and MetroTRK (helpers below), MusyX and the
# middleware after it (MIDDLEWARE).
GAME_COMPILER = "GC/2.6"

# Game files whose objects came from another compiler (an incremental build
# keeps an object until its source changes) or with other switches. Every
# entry is here because a function or data section matches only this way.
GAME_EXCEPTIONS: Dict[str, Dict[str, Any]] = {
    # pack_movie_frame keeps every named local in one register, recomputes its pad and
    # stride shifts and leaves invariant hoisting to the backend. The frame-buffer
    # functions after it (flush_cache..flush_framebuffer, same TU) match under these too.
    "pso/system/movie/MovieFramePack.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes,nocse,noprop,noloop")},
    # run_task and get_target_position reach each .rodata object with its own lis/addi: -pool off.
    "pso/camera/TCamSetEditor.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # setup_photon_blast_camera reaches its four .rodata camera offsets with a lis/addi each: -pool off.
    "pso/effect/photon/PhotonBlastSummon.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # render reaches each of its .rodata vectors and angles with its own lis/addi (no shared base): -pool off.
    "pso/effect/particle/TParticleEmit.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    # TPhotonMylla__ct reaches its packet template with its own lis/addi (no shared .rodata base): -pool off.
    "pso/effect/photon/TPhotonMylla.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # the TAdStorySelectGC ctor reaches each of its .rodata initialisers with its own lis/addi (no shared base): -pool off.
    "pso/ui/frontend/TAdStorySelectGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjLight::run_task reaches the forward vector's initialiser with its own lis/addi (no shared base): -pool off.
    "pso/object/ambient/TObjLight.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # draw_banner_lines reaches each .rodata rectangle group with its own lis/addi (no shared base): -pool off.
    "pso/ui/frontend/TAdLoadQuestLineGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # place_model_for_mode reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/ui/frontend/TAdChrSelPlayerGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/enemy/sorcerer/TObjEneRe4Sorcerer.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # Inline the generated row-position assignment to preserve its two word-pair copies.
    "pso/ui/window/TWindowMenuMainMenu.cpp": {"cflags": _switch(cflags_pso, "-inline noauto,level=1,deferred")},
    # ws_data_load reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/ui/window/TWindowDD_WordSelect.cpp": {"cflags": _switch(cflags_pso, "-inline on", "-pool off")},
    # get_viewport_offset reaches each of its three .rodata viewport tables with its own lis/addi
    # (no shared .rodata base, though the tables precede the unit's pooled double): -pool off.
    "pso/ui/window/WindowDrawContext.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation", "-pool off")},
    "pso/enemy/epsilon/TObjEneEpsilonGuard.cpp": {"mw_version": "GC/2.0"},
    "pso/object/door/TODoorLabo.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    # -opt nolifetimes: TObjCityMainWarp::open_confirm_window.
    "pso/object/warp/TObjLaboMapWarp.cpp": {"cflags": _switch(cflags_pso, "-pool off", "-opt nolifetimes")},
    # TLobby__sub_8034DAA0 addresses its four .rodata parameter records with a lis/addi each (no shared
    # .rodata base): built -pool off.
    "pso/npc/NpcPartnerControl.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The TLevelSelect ctor reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/ui/TLevelSelect.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # Its ctor reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/ui/frontend/TAdMultiChgGameModeGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/ui/window/ChallengeWindow.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # update_stat_messages reaches its strings "LEVEL " 0x8044F534, "HP +" 0x8044F53C and "TP +" 0x8044F544
    # with a lis/addi each (no shared .rodata base): -pool off.
    "pso/ui/window/TWindowSetLevelUp.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    "pso/object/trap/TOTrapSeabed01.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/system/movie/TMovie.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # run_task reaches now_loading_pos and both Vec templates with a lis/addi each: -pool off.
    # The 1-byte chr_select_state at 0x805D4A78 is followed by 7 pad bytes, so 0x805D4A80 starts a new TU: 0x8001C5F8 cuts the unit.
    "pso/system/TLoadCtrl.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # draw_char_info_sprites reaches each .rodata position template with its own lis/addi: -pool off.
    "pso/ui/charcreate/TChCrTagInformation.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # the ctor loads each .rodata table with its own lis/addi: -pool off.
    "pso/ui/frontend/TAdSelectGameModeGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # -pool off: vfunc_13 reaches each of its debug strings by symbol (lis/addi per string).
    "pso/object/city/TObjCity_Season_Base.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TEnding: start_ending_scene reaches each .rodata object with its own lis/addi.
    "pso/system/scene/TEnding.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TAdEnterBaseGC (+5 folded parts): draw_masked_password_field reaches each .rodata object with its own lis/addi.
    "pso/ui/frontend/TAdEnterBaseGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # debug_draw_label reaches the QUEST/RICO label names and its formats each with its own lis/addi
    # (no shared base): -pool off.
    "pso/object/TObjMesBase.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TAdTitleTexGC (+ former TLobby_802A5120): GC/1.3.2 for TLobby__sub_802A5154.
    "pso/ui/frontend/TAdTitleTexGC.cpp": {"mw_version": "GC/1.3.2"},
    # GC/2.0: sub_8031F1A8 schedules only under 2.0.
    "pso/enemy/recon/TObjEneRecobox.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    # psoLoadTexturePvmFile reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/render/psoLoadTexture.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # run_task reaches each of its four .rodata initialiser templates with its own lis/addi: -pool off.
    "pso/ui/frontend/TAdDialingSelectGC.cpp": {"cflags": _switch(cflags_pso, "-inline off", "-pool off")},
    # prepare_offline_quest_filenames reaches each language suffix string with its own lis/addi: -pool off.
    "pso/quest/QuestFlagSync.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TTecGiFoie.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/technique/TTecGiFoie.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The warp debug printers reach each .rodata object with their own lis/addi (no shared base): -pool off.
    "pso/object/warp/TObjAreaWarpEndingJung.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjWarpJungMain.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/object/warp/TObjWarpJungMain.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjBgmColCtrl.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/object/collision/TObjBgmColCtrl.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # GC/1.3.2: copy_header, copy_model_node and copy_dragon_attack_params copy member by member unscheduled.
    "pso/boss/dragon/TBoss1Dragon.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    # consume_telepipe_arrival reaches each .rodata object with its own lis/addi (no shared base): -pool off.
    "pso/technique/TTecLuker.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/enemy/darkgunner/TObjEneDarkGunner.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # -inline on: copy_effect_data inlines the compiler-made ChrMoveEffectParams operator=.
    "pso/ui/frontend/TAdChrMoveEffectGC.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    # -inline on: copy_set_entry inlines the compiler-made EnemyPlacement operator=.
    "pso/boss/darkfalz/TBoss4DarkFalz.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # -inline on: these units inline their own small helpers and the compiler-made copies (operator=) into
    # their copy functions; TObject's flag helpers stay calls, since they are defined out of line
    # (TOBJECT_OUT_OF_LINE_HELPERS). So do TBoss5Gryphon, TBoss6Zanzo, TObjChip, TParticleEmit, TODoorLabo,
    # LobbyGoGoBall, TAdPlayerLoadGC_MemCard, TCameraCtrl, TObjEneGyaranzo and TObjEneRecobox, listed with their other
    # switches. TSetManager, TQuestListChallenge, TUdpSocket, ChatShortcuts, TObjResultWin, TAdPlayerLoadGC_MemCard,
    # TObjPlayerActions, TObjPlayerAccessors and TWindowDD_WordSelect are not deferred (see the files built without
    # deferred code generation below).
    "pso/map/TSetManager.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/quest/TQuestListChallenge.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/player/TObjPlayerActions.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    # Not deferred, except for the stretch the file turns on with `#pragma defer_codegen on`.
    "pso/player/TObjPlayerAccessors.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/ui/window/TWindowDD.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/darkfalz/TObjDFJisin.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/darkfalz/TBoss4Zanzo.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/object/TObjHMS_EZRope_Player.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/frontend/TAdPlyStatusGC.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/frontend/TAdSinglePlyChrSelectGC_Accessors.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/window/TWindowSubItem.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # GC/1.3.2, like TBoss1Dragon: copy_collision_body copies member by member unscheduled.
    "pso/boss/dragon/TBoss1DragonColli.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/olgaflow/TBoss6Mag.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/effect/particle/TParticleSpairal.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/effect/particle/TParticleVacuum.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/effect/photon/TPhotonEstlla.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/effect/TIndirectEffectDrawTask.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/enemy/dubchik/TObjEneDubchik.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/item/FloorItemSync.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/item/RelocatedFileRoot.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/network/TUdpSocket.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/object/base/TObjColli.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/object/cave/TOSignCave01.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/object/cave/TOSignCave02.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/system/ControllerInput.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/technique/TTecAnti.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/chat/ChatShortcuts.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/ui/chat/SymbolChatCommand.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/font/TNECFontEORFunction.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/window/TObjResultWin.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    # -inline on, not deferred: copy_player_visual_record inlines the compiler-made disp_data_part2 operator=, while
    # ~TPlyDispConfig calls ~ActionPalette, which the file defines out of line after it.
    "pso/player/TPlyCharData.cpp": {"cflags": _switch(cflags_pso, "-inline on")},
    "pso/ui/window/TWindowDD_WS_ScrollBar.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/weapon/TItemWpnSunShade.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/weapon/TItemWpnUmbrella.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/derolle/TObjBoss2CeilJunk.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # Each string is reached by its own lis/addi: -pool off.
    "pso/player/TPlayerBattleCtrl.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # -inline on: its 17 per-level pad_12 updates read the global after the inner clamp only through the inlined
    # lowered_pad_12 (auto would also inline calc_technique_boost into it). -pool off: create_technique_charge_light
    # loads each case's colour and direction templates by their own lis/addi; pooled data would share one .rodata
    # base instead.
    "pso/technique/TTecCtrl.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    # TTecReverser.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/technique/TTecReverser.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # GC/2.0: compiler-expanded struct copies take 2.0's registers.
    "pso/boss/galgryphon/TBoss5Gryphon.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/object/trap/TOExplosiveMachine.cpp": {"mw_version": "GC/2.0"},
    # The debris-chip spawners below build const TObjChipParams aggregates whose position, model and
    # texture loads all come before the stores into the locals, which only 2.0 schedules that way
    # (as in TOExplosiveMachine::run_task). -pool off: each chip's initializer template is reached
    # with its own lis/addi, not off one shared base. TObjVoloptPillar::sub_80049FD8 is one such
    # spawner, and the rest of the pillar's TU builds identically with 2.0. -pool off: run_task reaches
    # the TU's own .rodata (the attack and push templates, the two doubles) each with its own lis/addi.
    "pso/boss/volopt/TObjVoloptPillar.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-pool off")},
    # -opt nolifetimes: TOTrapAncient01::render.
    "pso/object/trap/TOTrapAncient01.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-pool off", "-opt nolifetimes")},
    "pso/enemy/slime/TObjEneSlimeTailAttack.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/goldragon/TBoss8Dragon.cpp": {"mw_version": "GC/2.0"},
    # TBoss2DeRolLe__sub_8002FE60: its expanded instance-data struct copy hoists the next load above the
    # last store only under 2.0; every other function of the unit compiles the same.
    "pso/boss/derolle/TBoss2DeRolLe.cpp": {"mw_version": "GC/2.0"},
    "pso/effect/TEffIndirectCtrl.cpp": {"mw_version": "GC/2.0"},
    # GC/2.0: each of these loads a global (current_language, local_client_id, tl_07,
    # re2_flower_movement_params) above the last store of an expanded struct copy; 2.6 does that only
    # for a const object, 2.0 for the real non-const declaration. Every function of each unit
    # compiles the same under 2.0.
    "pso/ui/frontend/TAdSelectCurGC.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/frontend/TAdSelectTxtGC.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/frontend/TAdChrSelSlotGC.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/frontend/TAdTitleGC.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/frontend/TAdMultiPlayerNoGC.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/frontend/TTitle.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/city/TShopArmorListWindow.cpp": {"mw_version": "GC/2.0"},
    "pso/ui/city/TShopEquipmentListWindow.cpp": {"mw_version": "GC/2.0"},
    "pso/weapon/shoot/TItemShoot.cpp": {"mw_version": "GC/2.0"},
    "pso/enemy/flower/TObjEneRe2Flower_Render.cpp": {"mw_version": "GC/2.0", "cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/darkfalz/TObjDFDemo4.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # Inlining on: the ctor's three .rodata tables are local statics of inline helpers, addressed by symbol, not
    # pooled.
    "pso/boss/olgaflow/TBoss6Demo11_TYPE1_DEAD.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # GC/1.3.2: the container files 0x8018807C-0x8018D900, the CRC-32 pair
    # (`xoris/xori 0xFFFF`; 2.x always emits `li -1; xor`), and five others.
    # TObjCamera: 1.3.2 copies CameraSoundEvent member by member unscheduled.
    "pso/camera/TObjCamera.cpp": {"mw_version": "GC/1.3.2"},
    # GC/1.3.2: each of these copies a record member by member, every load stored before the next load, as
    # 1.3.2 schedules it (2.x moves the next load above the store). Every other function of each unit
    # compiles the same under both. TItemAttackCol: copy_actor_body_hit (its ctor's StarLightParameters
    # aggregate compiles the same under 1.3.2 and 2.0). TObjEneGyaranzo: EnemyTargetCandidate::copy_from
    # (its expanded struct copies compile the same under 1.3.2 and 2.0).
    "pso/weapon/TItemAttackCol.cpp": {"mw_version": "GC/1.3.2"},
    "pso/enemy/gyaranzo/TObjEneGyaranzo.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/boss/olgaflow/TBoss6Zanzo.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/enemy/dd/TObjEneDD.cpp": {"mw_version": "GC/1.3.2"},
    "pso/map/CsnQuery.cpp": {"mw_version": "GC/1.3.2"},
    "pso/object/TObjChip.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/object/TObjTombstone.cpp": {"mw_version": "GC/1.3.2"},
    # -opt noloop: receive_physical_attack.
    "pso/object/base/TObjAction.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-opt noloop")},
    "pso/object/ending/TObjOnlineEndingHexLine.cpp": {"mw_version": "GC/1.3.2"},
    # Not deferred, like the files built without deferred code generation below.
    "pso/quest/challenge/TChallenge4P.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/charcreate/TChCrLoadReq.cpp": {"mw_version": "GC/1.3.2"},
    "pso/ui/hud/TRaderMapCore.cpp": {"mw_version": "GC/1.3.2"},
    "pso/ui/window/TWindowMenu.cpp": {"mw_version": "GC/1.3.2"},
    "pso/ui/window/TWindowItemBarDouble.cpp": {"mw_version": "GC/1.3.2"},
    # TAdDialingGC (0x80328210-0x80328F7C, create/close/open last): the quad drawer 0x80328B24 takes
    # `const f32 *` (its callers pass .rodata arrays); 2.x CSEs every const read across the polygon
    # stores, 1.3.2 hoists only the first point's loads and reloads the rest, as the original does.
    # Every other function of the unit compiles the same under both.
    "pso/ui/frontend/TAdDialingGC.cpp": {"mw_version": "GC/1.3.2"},
    # TDLGraph (0x8007ECF0-0x8007F85C): the progress bar 0x8007F27C reads its `const NJS_POINT2 &`
    # arguments after the prologue's register saves and between the colour stores, as 1.3.2 schedules
    # them; 2.x hoists those loads above the saves. Every other function compiles the same under both.
    "pso/render/TDLGraph.cpp": {"mw_version": "GC/1.3.2"},
    "pso/object/TObjComputer.cpp": {"mw_version": "GC/1.3.2"},
    "pso/object/container/TObjContainerJung.cpp": {"mw_version": "GC/1.3.2"},
    # The two container units below also schedule the by-value DirectAttackPayload read of
    # their receive_direct_attack overrides only the way 1.3.2 does.
    "pso/object/container/TObjContainerItem.cpp": {"mw_version": "GC/1.3.2"},
    # One file for both container classes: both constructors read their vtables from the pooled .data base.
    "pso/object/container/TContainerAncient01.cpp": {"mw_version": "GC/1.3.2"},
    "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp": {"mw_version": "GC/1.3.2"},
    "pso/quest/TQuestVmDownLoadServer.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline deferred")},
    "pso/camera/TCameraCtrl.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/ui/window/TWindowKeyBoardHard.cpp": {"mw_version": "GC/1.3.2"},
    "pso/ui/frontend/TAdMultiOkGC.cpp": {"mw_version": "GC/1.3.2"},
    # TLobby_80228154: its sprite draw keeps the frame size and flag tests only under 1.3.2.
    "pso/map/FloorTransition.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/barbaray/TBoss7DeRolLeC.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # TBoss7Crawfish: one GC/1.3.2 TU (the five former parts compile identically under 1.3.2, not under 2.6).
    "pso/boss/barbaray/TBoss7Crawfish.cpp": {"mw_version": "GC/1.3.2"},
    # Not deferred by default (it turns deferral on with `#pragma defer_codegen on` for one stretch): with the
    # default on, the compiler-made gc_tag::operator= would be inlined into ActionPalette::operator= even
    # inside the file's `#pragma defer_codegen off` stretch.
    "pso/network/TLobby.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    # fill_date_from_seconds stores the month between the days[m - 1] load and the subtraction only
    # under 1.3-2.0 (2.6 schedules the store after it).
    "pso/ui/frontend/TAdPlayerLoadGC_MemCard.cpp": {"mw_version": "GC/1.3", "cflags": _switch(cflags_pso, "-inline on")},
    # TShopItemListWindow: handle_amount_confirm compiles identical only under 1.3-2.0 (2.5/2.6
    # schedule it differently); every other function of the unit compiles the same.
    "pso/ui/city/TShopItemListWindow.cpp": {"mw_version": "GC/1.3"},
    "pso/ui/window/TWindowShortListCtrl.cpp": {"mw_version": "GC/1.3"},
    "pso/ui/city/TMedicalCenterSequence.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    "pso/boss/barbaray/TBoss7LaserLight.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    "pso/enemy/TObjEnemyCustom.cpp": {"cflags": _switch(cflags_pso, "-inline deferred", "-pool off")},
    "pso/boss/volopt/TBoss3VoloptCore.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    "pso/boss/volopt/TBoss3VoloptP01.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    "pso/enemy/nanodrago/TObjEneNanoDrago.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # GC/2.0: apply_use_effect only schedules its effect-table copy as the original with 2.0, like TItem.cpp.
    "pso/item/ItemUseEffects.cpp": {"mw_version": "GC/2.0"},
    "pso/item/TItem.cpp": {"mw_version": "GC/2.0"},
    "pso/boss/volopt/TBoss3VoloptP02.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # -opt nolifetimes: shuffle_p01_order.
    "pso/boss/volopt/TBoss3Volopt.cpp": {"cflags": _switch(cflags_pso, "-inline deferred", "-opt nolifetimes")},
    "pso/boss/volopt/TBoss3VoloptMonitor.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # load_container_fragment_textures reaches each .rodata object with its own lis/addi: -pool off.
    # GC/1.3: the const vfunc_79 overrides load through const this in source
    # order; 1.3.2 and 2.x hoist those loads above the stores (whole unit exact on 1.3).
    "pso/object/container/TOContainerAncientEnemy.cpp": {"mw_version": "GC/1.3", "cflags": _switch(cflags_pso, "-pool off")},
    "pso/boss/darkfalz/TOBoss4.cpp": {"cflags": _switch(cflags_pso, "-inline deferred")},
    # Inlining stays on: copy_block's struct assignment and the two motion-track constant
    # references are inlined, and the constants come out at their first user inside the literal pool.
    # -pool off: the TBoss6Type2 ctor reaches each table by its own symbol, not off the unit's pooled .rodata
    # base; every other function of the unit compiles the same either way.
    "pso/boss/olgaflow/TBoss6Type2.cpp": {"cflags": _switch(cflags_pso, "-inline deferred", "-pool off")},
    # send_subordinate_actions loads its two flag bytes from .sdata2 ahead of its float literals: constant references
    # inlined at the use (the TBoss6Type2.cpp form), so this unit is built with inlining on.
    "pso/boss/olgaflow/Boss6SubordinateActions.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # break_rocks_in_wave loads the bitmap length from .sdata2 ahead of run_task's float literals: a constant reference
    # inlined at the use (the TBoss6Type2.cpp form), so this unit is built with inlining on.
    "pso/boss/olgaflow/TBoss6SwordShot.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # -inline deferred: the TU inlines its inline helpers one level deep (no auto-inlining).
    # sub_802B59CC and the other users reach each of TBoss6Type1's .rodata tables with their own lis/addi
    # (no shared .rodata base): -pool off.
    # GC/1.3.2: load_params copies the action message member by member unscheduled.
    "pso/boss/olgaflow/TBoss6Type1.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline deferred", "-pool off")},
    # Kurage addresses each debug label on its own (no shared .rodata base).
    "pso/object/ambient/TOKurage.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The TBinModel ctor (0x8002058C) inlines its list helpers and
    # every literal gets its own lis/addi (no pool base).
    "pso/system/BmlResource.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-pool off")},
    # TOKeyAncient01 addresses each of its texture names on its own
    # (no shared .rodata base): built -pool off.
    "pso/object/key/TOKeyAncient01.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjFish::run_task reaches its .rodata frame tables, the int->float magic and 10430.38 with a lis/addi each
    # (no shared .rodata base): built -pool off.
    "pso/object/ambient/TObjFish.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjRoomId.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/object/TObjRoomId.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/object/switch/TOSensorAncient01.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # Inlining stays on so copy_fog_entry's block copies fold in instead of becoming out-of-line operator= calls.
    "pso/render/TFogCtrl.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # -inline on: copy_ginja_texture_entry inlines the compiler-made NJS_TEXNAME operator=.
    "pso/render/GinjaTextureEntryCopy.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/quest/QuestOpcodeHandlers.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    "pso/quest/TQuestThread.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred")},
    # The quest list's titles and window sizes are addressed one by one (no shared .rodata base): -pool off.
    "pso/quest/TQuestListVM.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    "pso/enemy/BattleParamTables.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TItemData.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/item/TItemData.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TObjNpcEnemy.cpp reaches each .rodata object with its own lis/addi: -pool off. GC/1.3.2: the
    # NpcAnimationBinding operator= copies member by member unscheduled.
    "pso/npc/TObjNpcEnemy.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-pool off")},
    # TObjFogCollision.cpp: draw_volume reaches each colour template with its own lis/addi: -pool off.
    "pso/object/collision/TObjFogCollision.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TLobby_801F3A24.cpp reaches each .rodata object with its own lis/addi: -pool off.
    "pso/quest/QuestFloorDesignation.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # TWindowChatSymbolCtrl.cpp's ctor reaches each .rodata point with its own lis/addi: -pool off.
    "pso/ui/chat/TWindowChatSymbolCtrl.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The TAdSnAkPassConfirmGC constructor reaches each of its three .rodata window rects with its own lis/addi: -pool off.
    "pso/ui/frontend/TAdSnAkPassConfirmGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # -sdata 8: these units keep an 8-byte variable in small data, in the order below: lbl_805D5DD8 and
    # shared_state_flags in .sbss; biri_ball_motion_names, particle_texture_lists, ad_game_start_name_ptr and
    # game_start_sub_class_name in .sdata.
    "pso/player/ZeroedGlobalObject.cpp": {"cflags": _switch(cflags_pso, "-sdata 8")},
    # GC/1.3.2: copy_stats and calc_wall_slide_point store each member unscheduled, and
    # try_add_sale_meseta loads its 999999 cap first and compares the cap with the sum.
    "pso/player/TObjPlayer.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-sdata 8")},
    "pso/object/lobby/LobbyGoGoBall.cpp": {"cflags": _switch(cflags_pso, "-inline on,deferred", "-sdata 8")},
    "pso/effect/particle/ParticleDefinition.cpp": {"cflags": _switch(cflags_pso, "-sdata 8")},
    "pso/ui/frontend/TAdGameStartGC.cpp": {"cflags": _switch(cflags_pso, "-sdata 8")},
    "pso/ui/frontend/TAdGameStartSubGC.cpp": {"cflags": _switch(cflags_pso, "-sdata 8")},
    # Not deferred (-inline off): the original lays out these files' functions in the order the files define
    # them, first to last (deferred, the same source comes out last to first). TObjEneBeast, TObjEneDimedian,
    # TObjEneLappy, TObjEneShark, TPlyItem, TChallenge and TChallenge4P turn deferral on (`#pragma defer_codegen on`)
    # for the functions they define last.
    "pso/audio/SoundRequests.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/darkfalz/DarkFalzUtil.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/darkfalz/TBoss4ZakoDraw.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/galgryphon/TBoss5GryphonLightningEff.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/olgaflow/TBoss6Demo10_TYPE1_APPEAR.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/boss/olgaflow/TBoss6PlotFalz.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/effect/particle/ParticleResources.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/beast/TObjEneBeast.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/dimedian/TObjEneDimedian.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/lappy/TObjEneLappy.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/panarms/TObjEnePanarmsAtkColli.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/shark/TObjEneShark.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/enemy/TNeedleShoot.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    # TItemDrop::load_drop_tables loads each string with its own lis/addi: -pool off.
    "pso/item/drop/TItemDrop.cpp": {"cflags": _switch(cflags_pso, "-inline off", "-pool off")},
    "pso/network/PSOV3Encryption.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/network/TProtocol.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/network/TradeItemList.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/network/TTcpSocket.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    # -opt nopropagation: load_resources matches only without copy propagation.
    "pso/object/fence/TLazerFenceSw.cpp": {"cflags": _switch(cflags_pso, "-inline off", "-opt nopropagation")},
    "pso/object/fence/TOFenceAncient01.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/object/fence/TOFenceAncient02.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/object/fence/TOFenceAncient03.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/object/fence/TOFenceAncient04.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/object/TActorLight.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/player/PlayerClassParams.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/player/TPlyItem.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/quest/challenge/TChallenge.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/render/reflection.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    # The render helpers (0x801412D0-0x80142770): GC/1.3.2, one .sdata2 pool. Only
    # 1.3.2 keeps approach_vector_fixed_distance's early-out copy unscheduled.
    "pso/render/render_util.cpp": {"mw_version": "GC/1.3.2", "cflags": _switch(cflags_pso, "-inline off")},
    "pso/system/MallocLoadFilePrc.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/system/scene/TEndingAB.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/system/TLanguage.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/technique/TTecRaBarta.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/charcreate/TCharaMaking.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/charcreate/TChCrTagName.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/charcreate/TChCrTagPlBack.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/charcreate/TObjCMProportion.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/frontend/TAdMultiSelGameModeGC.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/window/TWindowBase.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/window/TWindowSubCustomSelect.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/ui/window/TWindowSubTechnique.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/weapon/SpecialProjectileWeapons.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/weapon/TItemWpnCBringer.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/weapon/TItemWpnChainSaw.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/weapon/TItemWeapon.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    "pso/weapon/TItemWeaponMorningGlory.cpp": {"cflags": _switch(cflags_pso, "-inline off")},
    # Optimizer switches for the whole unit: each file compiles identically with the switch on its command
    # line, and the function named matches only with it.
    # -opt nolifetimes: the TBoss6Demo20_TYPE2_APPEAR ctor. -pool off: the ctor reaches each .rodata table with its
    # own lis/addi (no shared base); the unit's other functions compile the same either way.
    "pso/boss/olgaflow/TBoss6Demo20_TYPE2_APPEAR.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes", "-pool off")},
    # -opt nolifetimes: run_task.
    "pso/object/switch/TOSwitchAttack.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes")},
    # -opt nolifetimes: prs_decompress.
    "pso/system/prs.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes")},
    # -opt nolifetimes: the TObjCMHexTile ctor.
    "pso/ui/charcreate/TObjCMHexTile.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes")},
    # -opt nolifetimes: start_part_move.
    "pso/ui/chat/TWindowSubSymbolChatPartsSet.cpp": {"cflags": _switch(cflags_pso, "-opt nolifetimes")},
    # -opt nopropagation: spawn_hit_particle_trio.
    "pso/effect/item/TItemEffLandHit.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation")},
    # -opt nopropagation: TObjSeabedSuisoBrakable::load_resources.
    "pso/object/seabed/TObjSeabedSuisoBrakable.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation")},
    # -opt nopropagation: TEF_LensFlare::render.
    "pso/effect/TEF_LensFlare.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation")},
    # -opt nopropagation: draw_part_choices and draw_part_icons.
    "pso/ui/chat/TWindowSubSymbolChatParts.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation")},
    # -opt nopropagation: show_shortcut.
    "pso/ui/window/TWindowShortCut.cpp": {"cflags": _switch(cflags_pso, "-opt nopropagation")},
    # -opt nocse: classify_actor_view_detail and update_object_view_visibility.
    "pso/object/base/TObjBase.cpp": {"cflags": _switch(cflags_pso, "-opt nocse")},
    # -opt nocse: TObjHashiBase::update_object_view_visibility.
    "pso/object/TObjHashi.cpp": {"cflags": _switch(cflags_pso, "-opt nocse")},
    # -opt nocse: run_task.
    "pso/ui/frontend/TAdMultiPlyChrSelectTransitionGC.cpp": {"cflags": _switch(cflags_pso, "-opt nocse")},
    # -opt level=1: the shop weapon stock functions (generate_shop_weapon_stock and its helpers).
    "pso/item/shop/ShopWeaponStock.cpp": {"cflags": _switch(cflags_pso, "-opt level=1")},
    # -opt level=1: the TCheckRoomSequence ctor, dtor and states (get_room_table_entry, get_room_data and the
    # TWindowInputNumber accessors after them stay at level 4 in the file).
    "pso/ui/city/TCheckRoomSequence.cpp": {"cflags": _switch(cflags_pso, "-opt level=1")},
    # -opt level=2: decompress_quest_list_buffers.
    "pso/quest/TQuestListOnline.cpp": {"cflags": _switch(cflags_pso, "-opt level=2")},
    # -bool off: is_alt_held, is_menu_key_held and is_control_held return their tests as int.
    "pso/ui/keyboard/KeyboardKeyState.cpp": {"cflags": _switch(cflags_pso, "-bool off")},
    # -bool off: has_text returns its test as int.
    "pso/ui/window/TWindowKeyBoardBase.cpp": {"cflags": _switch(cflags_pso, "-bool off")},
    # The TBoss6Demo21_TYPE2_DEAD ctor and run_task reach each .rodata object with its own lis/addi: -pool off.
    "pso/boss/olgaflow/TBoss6Demo21_TYPE2_DEAD.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # init_disc_error_messages reaches each .rodata object with its own lis/addi: -pool off.
    "pso/system/SwitcherLaunch.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The TAdFloorLoadPrtGC ctor reaches each .rodata object with its own lis/addi: -pool off.
    "pso/ui/frontend/TAdFloorLoadPrtGC.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # The TBoss8DragonEffBullet ctor reaches each .rodata object with its own lis/addi: -pool off.
    "pso/boss/goldragon/TBoss8DragonEffBullet.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
    # load_bg_multi_textures reaches each .rodata object with its own lis/addi: -pool off.
    "pso/ui/window/TBGMulti.cpp": {"cflags": _switch(cflags_pso, "-pool off")},
}

# MusyX (Factor 5). Its objects carry extab/extabindex for every non-leaf
# function: C++ with exceptions on reproduces them and leaves .text alone.
cflags_musyx = _switch(cflags_pso, "-O4,p", "-inline off", "-str reuse", "-sdata2 8", "-Cpp_exceptions on", drop=("-sdata", "-sym")) + ["-lang=c++"]

# Prebuilt middleware after MusyX, in link order: (name, first .text address,
# compiler, flags, per-file exceptions). Each library runs to the next one's
# address; the version strings in their data name them.
# Unlike the game code, they keep writable string literals (-str reuse) and the default -sdata 8.
cflags_middleware = _switch(cflags_pso, "-O4,p", "-inline off", "-str reuse", drop=("-sdata", "-sdata2", "-sym"))
# CRI built its libraries with -inline auto (the RE4 decomp builds every CRI file with it).
cflags_cri = _switch(cflags_middleware, "-inline auto")
cflags_ginja = _switch(cflags_middleware, "-O3,p", "-opt nopeephole", "-inline on")
cflags_mcfs = _switch(cflags_middleware, "-inline on")
cflags_ask = _switch(cflags_middleware, "-inline on", "-str reuse,readonly")
cflags_avetcp = _switch(cflags_middleware, "-inline on,level=3")
MIDDLEWARE: List[Tuple[str, int, str, List[str], Dict[str, Dict[str, Any]]]] = [
    # MusyX's synthesizer core, then its service, hardware and effect files.
    ("musyx", 0x803A3858, "GC/1.2.5n", _switch(cflags_musyx, "-opt nocse"), {}),
    ("musyx_hw", 0x803BAC70, "GC/1.2.5n", _switch(cflags_musyx, "-inline auto"), {}),
    # CRI ADX, LSC, SJ, MFCI and GCRNA ("Build:Jun 13 2002").
    ("cri", 0x803BFE50, "GC/2.6", cflags_cri, {
        # These files pool their string literals (-str reuse,readonly).
        "adx/Adxf.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "cvfs/CvFs.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "cvfs/Gcci.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "svm/CriSvm.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        # -str reuse,readonly: the TU's 17 string literals sit in .rodata 0x8047DF90-0x8047E220.
        "mfci/Mfci.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "lsc/LscInit.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        # Their strings (chunk tags, error messages, the build string) are read-only data: .sdata2 and .rodata.
        "adx/AdxAiff.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxAu.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxBsc.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxSpsd.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxtInit.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxEncoder.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxTalk.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxtStart.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxtServer.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
        "adx/AdxManager.cpp": {"cflags": _switch(cflags_cri, "-str reuse,readonly")},
    }),
    # Sega's Ginja model library, built with -inline on.
    ("ginja", 0x803D6214, "GC/2.6", cflags_ginja, {
        # deferred: its named .sdata2 constants (0x805E0E18-0x805E0E3C), defined after the one function,
        # sit before the function's int->double conversion constants (0x805E0E40); only deferred compilation emits that order.
        "GinjaPerspective.c": {"cflags": _switch(cflags_ginja, "-inline on,deferred")},
        # -sdata 4: its last .bss object (0x8058D520) is 8 bytes.
        "gjSystem.c": {"cflags": _switch(cflags_ginja, "-sdata 4")},
        # Saves registers through _savegpr_N everywhere (no stmw in the unit).
        "ChunkModelDraw.c": {"cflags": _switch(cflags_ginja, "-use_lmw_stmw off")},
    }),
    # ACCESS's kana-kanji conversion ("ASK Copyright (C) ACCESS CO.,LTD.", "ASKDIC:ARAM DMA Timeout!!"), built with
    # -inline on. -str reuse,readonly: its string literals sit in .sdata2 and .rodata.
    ("ask", 0x803E5668, "GC/1.2.5", cflags_ask, {
        # -pool off: find_longest_match_entry (0x803E9DE0) and find_segments_at load the string, entry and index
        # tables of the TU's own .rodata each with its own lis/addi.
        "AskDicLookup.cpp": {"cflags": _switch(cflags_ask, "-pool off")},
    }),
    # The keyboard driver: built with GC/1.2.5n (mtlr before the restores in its epilogues), unlike ASK and mcFsGc
    # on either side, and with -inline on (KBDXfer's helpers are declared inline). The disc's debug browser DOL
    # (iwanagaD.dol) names KBDXfer.c in an SDK-style assertion ("!(type & SI_ERROR_BUSY)").
    ("keyboard", 0x803F0C50, "GC/1.2.5n", _switch(cflags_middleware, "-inline on"), {}),
    # mcFsGc ("Ver 1.10.00 Build:Sep 17 2002"), built with -inline on.
    ("mcfs", 0x803F18B8, "GC/1.2.5", cflags_mcfs, {
        # Its loops keep base + index offsets instead of walking pointers
        # (0x803F2F1C, 0x803F31D8); the rest of the file is the same either way.
        # -str reuse,readonly: the version banner and sprintf format strings sit in .rodata.
        "McFsGc.cpp": {"cflags": _switch(cflags_mcfs, "-opt nostrength", "-str reuse,readonly")},
    }),
    # ntInf ("Ver 1.17.00 Build:Jul 9 2002"). GC/1.3: its buffer pointers sit on 32-byte boundaries
    # (.sbss 0x805D79C0, 0x805D79E0) and the two entry points taking the caller's buffer 32-align their
    # frames; 1.3 honours aligned(32) on pointers, 1.3.2-2.7 drop it, and the rest of the code is the same.
    ("ntinf", 0x803F3BF8, "GC/1.3", cflags_middleware, {
        "NetworkInfoEntry.cpp": {"cflags": _switch(cflags_middleware, "-O2", "-use_lmw_stmw off")},
    }),
    # ACCESS AVE-TCP ("avetcp.a Ver.1.16.1 Oct 23 2002"); its PPP files were
    # built without common subexpression elimination. -inline on,level=3: plain -inline on leaves nested inline helpers
    # in NetIpv6Route.c out of line. NetworkMessageTransport.c and SocketProtocolRuntime.c keep their inlining pragmas.
    ("avetcp", 0x803F7678, "GC/1.2.5n", cflags_avetcp, {
        # -str reuse,readonly: the test account's literals sit in .sdata2 ("test", 805E1100) and .rodata ("hogehoge", 8047FD28).
        "NetAuthSecrets.c": {"cflags": _switch(cflags_avetcp, "-str reuse,readonly")},
        "NetConfig.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetworkRuntime.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # -str reuse,readonly: its one string literal, the IPv6CP protocol name "IPv6cp", sits in .sdata2 (805E1150).
        "NetworkThreadRuntime.c": {"cflags": _switch(cflags_avetcp, "-opt nocse", "-str reuse,readonly")},
        "PppApi.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # -str reuse,readonly: CHAP's messages "Request timeout", "Request retry exceeded" and "Wellcome!!" sit in .rodata (8047FDE0).
        "PppChap.c": {"cflags": _switch(cflags_avetcp, "-opt nocse", "-str reuse,readonly")},
        "Ppp.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetPppLink.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "PppFsm.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "PppIpcp.c": {"cflags": _switch(cflags_avetcp, "-opt nocse", "-str reuse,readonly")},
        "PppLcp.c": {"cflags": _switch(cflags_avetcp, "-opt nocse", "-str reuse,readonly")},
        "PppBuffer.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # PppMd5.c was built with CSE: MD5Transform matches only with it and MD5Update as RFC 1321 writes it.
        "NetByteOrder.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "PppPap.c": {"cflags": _switch(cflags_avetcp, "-opt nocse", "-str reuse,readonly")},
        "PppControl.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "PppVj.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # PppVjCompress.c was built with CSE: its VJ compressor matches only with it, init_net_list as BSD writes it.
        "PppFraming.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # NetArp.c was built with CSE: every function matches with it, arp_handle_packet only with it.
        "NetEthernet.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetHandlerTable.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetDns.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetIcmp.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetIcmp6.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetAddrFamily.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetIpv4.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetIpv4Route.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetIpv6.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # NetIpv6Route.c was built with CSE: every function matches with it, NetIPv6GetAddressScopeClass only in
        # its inline-helper form, and seven functions needed opt_common_subs pragma scopes under -opt nocse.
        # NetLoopback.c was built with CSE: every function matches with it, send_loopback_frame only with it.
        # NetBufferPool.c was built with CSE: its free (0x8041579C) and alloc (0x80415954) only match with it.
        "NetIPv6NeighborDiscovery.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        "NetFragment.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
        # NetDispatcher.c was built with CSE: three functions match only with it, the protocol loop as typed C.
        "NetTcp.c": {"cflags": _switch(cflags_avetcp, "-opt nocse")},
    }),
    # ETHLIB, the Broadband Adapter's Ethernet driver, built with -inline on. Not part of AVE-TCP: it calls only the
    # SDK, and the disc's debug browser DOL (iwanagaD.dol) names it in its messages ("ETHLIB: hash func error") and
    # its assertions ("eth.c"), with its code next to the keyboard driver's, away from AVE-TCP's.
    ("eth", 0x80429598, "GC/1.2.5n", _switch(cflags_middleware, "-inline on"), {}),
    # The modem driver (AT command strings), built with -inline on.
    ("modem", 0x8042BF48, "GC/1.2.5", _switch(cflags_middleware, "-inline on"), {}),
    # ntUtl ("Ver 1.16.00 Build:Jul 8 2002"); the SDK's EXI library follows.
    # -str reuse,readonly: its version and message strings sit in .rodata 0x80480240-0x804805C8. -inline on: its
    # helpers are declared inline.
    ("ntutl", 0x8042E8C4, "GC/2.6", _switch(cflags_middleware, "-str reuse,readonly", "-inline on"), {}),
]
MIDDLEWARE_END = 0x8042F13C


# The folder of MIDDLEWARE_FOLDERS that holds each MIDDLEWARE lib (MusyX is two libs).
MIDDLEWARE_DIRS: Dict[str, str] = {"musyx_hw": "musyx", **{folder: folder for folder in MIDDLEWARE_FOLDERS}}
assert set(MIDDLEWARE_DIRS) == {name for name, *_ in MIDDLEWARE}, "every MIDDLEWARE lib needs its folder"


def _middleware_src_dir(unit: str) -> str:
    """The middleware/<folder>/src that holds `unit`, or "" if none does."""
    for folder in MIDDLEWARE_FOLDERS:
        if (Path(__file__).resolve().parent / "middleware" / folder / "src" / unit).is_file():
            return f"middleware/{folder}/src"
    return ""


def _game_lib(objects: List[Object]) -> Dict[str, Any]:
    return {"lib": "psov3_main", "mw_version": GAME_COMPILER, "cflags": cflags_pso,
            "progress_category": "game", "src_dir": "src", "objects": objects}


def _game_and_middleware_libs() -> List[Dict[str, Any]]:
    """The game's units (src/pso/) and the middleware's (middleware/<folder>/src/) in
    splits.txt, sorted into the game lib and the MIDDLEWARE libs by link address."""
    game: List[Object] = []
    libs = [{"lib": name, "mw_version": mw, "cflags": flags, "progress_category": "middleware",
             "src_dir": f"middleware/{MIDDLEWARE_DIRS[name]}/src", "objects": []} for name, _, mw, flags, _ in MIDDLEWARE]
    starts = [start for _, start, _, _, _ in MIDDLEWARE]
    for unit, addr in _units_from_splits(""):
        src_dir = _middleware_src_dir(unit)
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0 or addr >= MIDDLEWARE_END:
            if src_dir:
                sys.exit(f"{src_dir}/{unit} is linked at 0x{addr:08X}, outside the middleware")
            if unit.startswith("pso/"):
                game.append(Unit(unit, **GAME_EXCEPTIONS.get(unit, {})))
            continue
        in_src = unit.startswith("pso/") or (Path(__file__).resolve().parent / "src" / unit).is_file()
        if (in_src and not src_dir) or src_dir not in ("", libs[i]["src_dir"]):
            sys.exit(f"{src_dir or 'src'}/{unit} is linked at 0x{addr:08X}, in {MIDDLEWARE[i][0]}: move it to {libs[i]['src_dir']}")
        # A middleware unit whose source is not written yet joins the library its address is in (built from the
        # original until then).
        if not src_dir:
            print(f"configure.py: no source for {unit} (in {MIDDLEWARE[i][0]}) yet", file=sys.stderr)
        libs[i]["objects"].append(Unit(unit, **MIDDLEWARE[i][4].get(unit, {})))
    return [_game_lib(game), *libs]


# ===================================================================
# Library Helpers
# ===================================================================

def DolphinLib(lib_name: str, objects: list) -> dict:
    """A Dolphin SDK library. Use when registering SDK source files.

    The SDK copy embedded in PsoV3.dol was prebuilt by Nintendo with an
    older compiler than the game code — GC/1.2.5n matches its prologue
    style (mflr/stw/stwu, 0x8 frames), same as tp's DolphinLib.
    """
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dolphin,
        "progress_category": "sdk",
        "src_dir": "libs/dolphin/src",
        "objects": objects,
    }


_msl_math = {
    "mw_version": "GC/1.3",
    "cflags": cflags_runtime,
}


def RuntimeLib(lib_name: str, objects: list) -> dict:
    """A PowerPC EABI runtime / MSL library.

    Unit names carry the full PowerPC_EABI_Support/... prefix (same as tp)
    so src_dir is libs/.
    """
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
        "cflags": cflags_runtime,
        "progress_category": "runtime",
        "src_dir": "libs",
        "objects": objects,
    }


def TRKLib(lib_name: str, objects: list) -> dict:
    """MetroTRK debugger library. Prebuilt like the SDK; flags and compiler
    follow ac-decomp's TRK_MINNOW_DOLPHIN settings (GC/1.3)."""
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3",
        "cflags": cflags_trk,
        "progress_category": "sdk",
        "src_dir": "libs",
        "objects": objects,
    }


# ===================================================================
# Library / Object Definitions
# ===================================================================
# PsoV3.dol's game units (src/pso/) and middleware units (middleware/<library>/src/)
# are read from splits.txt: adding a unit there is all it takes. The SDK and
# runtime units are listed by hand so each one's compiler settings sit next to it.
# ===================================================================

if builds_plus_game:
    config.libs = [
        *_game_and_middleware_libs(),
        DolphinLib(
            "recovered_sdk",
            [
                Unit('mtx/mtx.c', mw_version="GC/1.2.5"),
                Unit('mtx/mtxvec.c'),
                Unit('mtx/mtx44.c'),
                Unit('mtx/vec.c'),
                Unit('dvd/dvdlow.c'),
                Unit('dvd/dvdfs.c'),
                Unit('dvd/dvd.c'),
                Unit('vi/vi.c'),
                Unit('pad/Pad.c'),
                Unit('ai/ai.c'),
                Unit('ar/ar.c'),
                Unit('ar/arq.c'),
                Unit('dsp/dsp.c'),
                Unit('dsp/dsp_debug.c'),
                Unit('dsp/dsp_task.c'),
                Unit('card/CARDBios.c'),
                Unit('card/CARDUnlock.c'),
                Unit('card/CARDRdwr.c'),
                Unit('card/CARDBlock.c'),
                Unit('card/CARDDir.c'),
                Unit('card/CARDCheck.c'),
                Unit('card/CARDMount.c'),
                Unit('card/CARDFormat.c'),
                Unit('card/CARDOpen.c'),
                Unit('card/CARDCreate.c'),
                Unit('card/CARDRead.c'),
                Unit('card/CARDWrite.c'),
                Unit('card/CARDDelete.c'),
                Unit('card/CARDStat.c'),
                Unit('card/CARDRename.c'),
                Unit('card/CARDStatEx.c'),
                Unit('card/CARDNet.c'),
                Unit('gx/GXFifo.c'),
                Unit('gx/GXAttr.c'),
                Unit('gx/GXMisc.c'),
                Unit('gx/GXFrameBuf.c'),
                Unit('gx/GXLight.c'),
                Unit('gx/GXTexture.c'),
                Unit('gx/GXBump.c'),
                Unit('gx/GXPixel.c'),
                Unit("gx/GXStubs.c"),
                Unit('gx/GXDisplayList.c'),
                Unit('gx/GXTransform.c'),
                Unit('gx/GXPerf.c'),
            ],
        ) | {"cflags": cflags_dolphin_recovered},
        TRKLib(
            "recovered_trk",
            [
                Unit("TRK_MINNOW_DOLPHIN/support.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("TRK_MINNOW_DOLPHIN/notify.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("TRK_MINNOW_DOLPHIN/flush_cache.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("TRK_MINNOW_DOLPHIN/mem_TRK.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered_auto),
                Unit("TRK_MINNOW_DOLPHIN/targimpl.c",
                            mw_version="GC/2.6", cflags=[*cflags_native_recovered, "-sdata 0", "-sdata2 0"]),
                Unit("TRK_MINNOW_DOLPHIN/targsupp.s", src_dir=f"build/{config.version}/orig_asm"),
                Unit("TRK_MINNOW_DOLPHIN/exception.s", src_dir=f"build/{config.version}/orig_asm"),
                Unit("TRK_MINNOW_DOLPHIN/dolphin_trk.c",
                            mw_version="GC/2.6", cflags=[*cflags_native_recovered, "-sdata 0", "-sdata2 0"]),
            ],
        ),
        RuntimeLib(
            "recovered_runtime",
            [
                Unit("PowerPC_EABI_Support/Runtime/Src/CPlusLibPPC.cp",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/Runtime/Src/NMWException.cp",
                            mw_version="GC/1.3", cflags=cflags_native_recovered_auto),
                Unit("PowerPC_EABI_Support/Runtime/Src/ptmf.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/Runtime/Src/runtime.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/Runtime/Src/__init_cpp_exceptions.cpp",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/Runtime/Src/__mem.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/ansi_fp.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered_auto),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/ctype.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/locale.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/printf.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/rand.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/scanf.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/string.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/strtoul.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/uart_console_io.c",
                            mw_version="GC/2.6", cflags=cflags_native_recovered),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/float.c",
                            mw_version="GC/1.3", cflags=cflags_native_recovered),
            ],
        ),
        DolphinLib(
            "recovered_sdk_io",
            [
                Unit('exi/EXIBios.c', cflags=cflags_dolphin_recovered),
                Unit('exi/EXIUart.c', cflags=cflags_dolphin_recovered),
                Unit('si/SIBios.c', cflags=cflags_dolphin_recovered),
            ],
        ),
        # ------------------------------------------------------------------
        # PsoV3.dol — Embedded Dolphin SDK copy.
        # TU boundaries transferred from the tp and ac-decomp donors
        # (see WORKFLOW.md's SDK/runtime loop). Source lives in libs/dolphin/src.
        # ------------------------------------------------------------------
        DolphinLib(
            "base",
            [
                Unit("base/PPCArch.c"),
            ],
        ),
        DolphinLib(
            "db",
            [
                Unit("db/db.c"),
            ],
        ),
        DolphinLib(
            "os",
            [
                Unit("os/OS.c", cflags=cflags_dolphin_recovered),
                Unit("os/__start.c", cflags=cflags_dolphin_recovered),
                Unit("os/OSAlarm.c"),
                Unit("os/OSAlloc.c"),
                Unit("os/OSArena.c"),
                Unit("os/OSAudioSystem.c"),
                Unit("os/OSCache.c", cflags=cflags_dolphin_recovered),
                Unit("os/OSContext.c", cflags=cflags_dolphin_recovered),
                Unit("os/OSError.c", cflags=cflags_dolphin_recovered),
                Unit("os/OSFont.c"),
                Unit("os/OSInterrupt.c"),
                Unit("os/OSLink.c"),
                Unit("os/OSMessage.c"),
                Unit("os/OSMemory.c"),
                Unit("os/OSMutex.c"),
                Unit("os/OSReboot.c"),
                Unit("os/OSReset.c"),
                Unit("os/OSResetSW.c"),
                Unit("os/OSRtc.c"),
                Unit("os/OSSync.c"),
                Unit("os/OSThread.c"),
                Unit("os/OSTime.c"),
                Unit("os/__ppc_eabi_init.cpp"),
            ],
        ),
        DolphinLib(
            "dvd",
            [
                Unit("dvd/dvdqueue.c"),
                Unit("dvd/dvderror.c"),
                Unit("dvd/fstload.c", cflags=cflags_dolphin_recovered),
            ],
        ),
        DolphinLib(
            "gx",
            [
                Unit("gx/GXInit.c", cflags=cflags_dolphin_recovered),
                Unit("gx/GXGeometry.c"),
                Unit("gx/GXTev.c"),
            ],
        ),
        DolphinLib(
            "si",
            [
                Unit("si/SISamplingRate.c", cflags=cflags_dolphin_recovered),
            ],
        ),
        DolphinLib(
            "gba",
            [
                Unit("gba/GBA.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBAGetProcessStatus.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBAJoyBoot.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBARead.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBAWrite.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBAXfer.c", cflags=cflags_dolphin_recovered),
                Unit("gba/GBAKey.c", cflags=cflags_dolphin_recovered),
            ],
        ),
        DolphinLib(
            "amcstubs",
            [
                Unit("amcstubs/AmcExi2Stubs.c"),
            ],
        ),
        DolphinLib(
            "odenotstub",
            [
                Unit("odenotstub/odenotstub.c"),
            ],
        ),
        DolphinLib(
            "odemuexi2",
            [
                Unit("odemuexi2/DebuggerDriver.c", cflags=cflags_dolphin_deferred),
            ],
        ),
        TRKLib(
            "TRK_MINNOW_DOLPHIN",
            [
                Unit("TRK_MINNOW_DOLPHIN/mainloop.c"),
                Unit("TRK_MINNOW_DOLPHIN/nubevent.c"),
                Unit("TRK_MINNOW_DOLPHIN/nubinit.c"),
                Unit("TRK_MINNOW_DOLPHIN/msg.c"),
                Unit("TRK_MINNOW_DOLPHIN/msgbuf.c"),
                Unit("TRK_MINNOW_DOLPHIN/msghndlr.c"),
                Unit("TRK_MINNOW_DOLPHIN/serpoll.c"),
                Unit("TRK_MINNOW_DOLPHIN/usr_put.c"),
                Unit("TRK_MINNOW_DOLPHIN/dispatch.c"),
                Unit("TRK_MINNOW_DOLPHIN/mpc_7xx_603e.c"),
                Unit("TRK_MINNOW_DOLPHIN/main_TRK.c"),
                Unit("TRK_MINNOW_DOLPHIN/dolphin_trk_glue.c"),
                Unit("TRK_MINNOW_DOLPHIN/targcont.c"),
                Unit("TRK_MINNOW_DOLPHIN/target_options.c"),
                Unit("TRK_MINNOW_DOLPHIN/mutex_TRK.c"),
                Unit("TRK_MINNOW_DOLPHIN/mslsupp.c"),
            ],
        ),
        RuntimeLib(
            "Runtime.PPCEABI.H",
            [
                Unit("PowerPC_EABI_Support/Runtime/Src/__va_arg.c"),
                Unit("PowerPC_EABI_Support/Runtime/Src/global_destructor_chain.c"),
                Unit("PowerPC_EABI_Support/Runtime/Src/Gecko_ExceptionPPC.cp"),
            ],
        ),
        RuntimeLib(
            "MSL_C.PPCEABI.bare.H",
            [
                # GCN_Mem_Alloc.c: unpooled string literals; the Dolphin OS heap API
                Unit("PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Src/GCN_Mem_Alloc.c",
                     cflags=[*(f for f in cflags_runtime if f != "-str reuse,pool,readonly"),
                             "-str reuse,readonly", "-i libs/dolphin/include", "-DPSO_SDK_COMPACT_MATH"]),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/abort_exit.c"),
                # alloc.c: only GC/1.3 emits `li -5; and` where 1.3.2+ use rlwinm
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/alloc.c",
                            mw_version="GC/1.3"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/ansi_files.c"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/buffer_io.c"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/direct_io.c"),
                # errno.c: data-only (user decision): only errno, .sbss 0x805D7330.
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/errno.c"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/FILE_POS.c"),
                # file_io.c: PSO's fclose keeps a real `bl fflush`; -inline
                # deferred would fold fflush into fclose and reverse the
                # emission order, so this TU drops deferred. extra_cflags
                # can't cancel it (deferred is sticky), hence full override.
                Unit(
                    "PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/file_io.c",
                    cflags=[
                        f if f != "-inline deferred,auto" else "-inline auto"
                        for f in cflags_runtime
                    ],
                ),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/mbstring.c"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/mem.c"),
                # mem_funcs.c: PSO's copy of these MSL copy loops predates the
                # rest of the runtime — GC/2.6 emits clrlwi/pipelined loops
                # that can't match; GC/1.3 with plain -inline auto is exact.
                Unit(
                    "PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/mem_funcs.c",
                    mw_version="GC/1.3",
                    cflags=[
                        f if f != "-inline deferred,auto" else "-inline auto"
                        for f in cflags_runtime
                    ],
                ),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/misc_io.c"),
                Unit("PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Src/wchar_io.c"),
            ],
        ),
        # fdlibm + math_ppc (0x8039F7FC-0x803A2DA0): built like ac's MSL math,
        # GC/1.3 (s_atan only matches under 1.3).
        RuntimeLib(
            "MSL_C.PPCEABI.bare.H.math",
            [
                *[Unit(f"PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/{_n}.c", **_msl_math)
                  for _n in (
                      "e_acos", "e_asin", "e_atan2", "e_log", "e_pow", "e_rem_pio2", "k_cos",
                      "k_rem_pio2", "k_sin", "k_tan", "s_atan", "s_ceil", "s_copysign", "s_cos",
                      "s_floor", "s_frexp", "s_ldexp", "s_modf", "s_nextafter", "s_sin", "s_tan",
                      "w_acos", "w_asin", "w_atan2", "w_log", "w_pow",
                  )],
                Unit("PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Src/math_ppc.c", **_msl_math),
            ],
        ),
    ]
elif args.target == "psov3":
    config.libs = [_game_lib([Unit(unit) for unit, _ in _units_from_splits("pso/")])]
else:
    # main.dol is rebuilt from its original objects.
    config.libs = []

# ===================================================================
# Progress Categories
# ===================================================================
config.progress_categories = [
    ProgressCategory("game", "PSO Game Code"),
    ProgressCategory("middleware", "Middleware"),
    ProgressCategory("sdk", "Dolphin SDK"),
    ProgressCategory("runtime", "Runtime"),
]

# Progress report arguments for objdiff-cli
config.progress_report_args = [
    "--config", "functionRelocDiffs=data_value",
]

# ===================================================================
# Functions written in assembly
# ===================================================================
# The SDK, runtime and MetroTRK functions that Nintendo and Metrowerks wrote in
# assembly are not in this repository. Their bodies are
#     #include "orig_asm/<unit>/<function>.inc"
# and tools/orig_asm.py writes those files from decomp-toolkit's disassembly of
# the original, before anything is compiled. Units that are assembly from start
# to finish are written whole.
_ORIG_ASM = re.compile(r'^#include "(orig_asm/[\w/]+\.inc)"$', re.M)
_ORIG_ASM_UNITS = ["TRK_MINNOW_DOLPHIN/targsupp.s", "TRK_MINNOW_DOLPHIN/exception.s"]


_SOURCE_TEXTS: List[Tuple[Path, str]] = []


def source_texts() -> List[Tuple[Path, str]]:
    # Every source file and header, read once for the include checks below.
    if not _SOURCE_TEXTS:
        for root in (Path("include"), Path("libs"), Path("middleware"), Path("src")):
            for path in sorted(root.rglob("*")):
                if path.suffix in (".c", ".cp", ".cpp", ".h", ".hpp") and path.is_file():
                    _SOURCE_TEXTS.append((path, path.read_text(encoding="utf-8", errors="replace")))
    return _SOURCE_TEXTS


def generated_header_aliases(headers: List[Path]) -> List[Dict[str, Any]]:
    # Compiler depfiles name included headers by absolute path, a different
    # ninja node from the relative output that writes the header. A phony edge
    # from the absolute name to the relative one makes a changed header rebuild
    # its users in the same run, and puts the header in the pre-compile phase.
    return [{"outputs": h.absolute(), "rule": "phony", "inputs": h} for h in headers]


def add_orig_asm_steps(config: ProjectConfig) -> None:
    # Each include names the unit whose disassembly holds the body. A stale
    # build/asm keeps the .s of a unit that was renamed, so check the name here
    # rather than let a clean build fail on the missing file.
    splits = Path("config") / config.version / "psov3" / "splits.txt"
    units = set(re.findall(r"^(\S+)\.(?:c|cp|cpp|s):$", splits.read_text(encoding="utf-8"), re.M))
    outputs: List[Path] = []
    for path, text in source_texts():
        if path.parts[0] != "include" and path.suffix in (".c", ".cp", ".cpp") and "orig_asm/" in text:
            for inc in _ORIG_ASM.findall(text):
                unit = inc[len("orig_asm/"):].rsplit("/", 1)[0]
                if unit not in units:
                    sys.exit(f"{path}: {inc} names unit {unit}, which is not in {splits}")
                outputs.append(config.out_path() / "include" / inc)
    outputs += [config.out_path() / "orig_asm" / unit for unit in _ORIG_ASM_UNITS]
    symbols = Path("config") / config.version / "psov3" / "symbols.txt"
    config.custom_build_rules = [*(config.custom_build_rules or []), {
        "name": "orig_asm",
        "command": "$python tools/orig_asm.py $asm_dir $symbols $out",
        "description": "ORIG_ASM $asm_dir",
        "restat": True,
    }]
    steps = config.custom_build_steps = dict(config.custom_build_steps or {})
    steps["pre-compile"] = [*steps.get("pre-compile", []), {
        "outputs": outputs,
        "rule": "orig_asm",
        "inputs": [config.out_path() / "config.json"],
        "implicit": [Path("tools/orig_asm.py"), symbols],
        "variables": {"asm_dir": str(config.out_path() / "asm"), "symbols": str(symbols)},
    }, *generated_header_aliases([o for o in outputs if o.suffix == ".inc"])]
    config.reconfig_deps = [*(config.reconfig_deps or []), Path("tools/orig_asm.py")]


# ===================================================================
# Files the game embeds
# ===================================================================
# Files the game carries inside the executable (font textures, the MusyX DSP
# program, debug models) are not in this repository either. An `extract` entry
# in config.yml has the split step write the symbol's bytes to
# build/<version>/bin/<binary> and, as an initializer list, to
# build/<version>/include/<header>; the array's definition is
# `{ #include "assets/<name>.inc" }`. An entry with `header_type: none` and a
# `custom_type` gets its header from tools/extract_convert.py instead, as values
# of that type (s16 words, a chunk vertex list) rather than bytes.
_ASSET = re.compile(r'^\s*#\s*include\s*["<](assets/[^">]+)[">]', re.M)


def add_extract_outputs(config: ProjectConfig) -> None:
    # Declare the extracted files as outputs of the split (or of the convert
    # step), so ninja makes them again when one is missing, and check every
    # include names an extract entry.
    from tools.extract_config import extract_values
    from tools.extract_convert import CONVERTERS

    try:
        entries = extract_values(config.config_path.read_text(encoding="utf-8"))
    except ValueError as err:
        sys.exit(f"{config.config_path}: {err}")
    for e in entries:
        name = e.get("symbol", "?")
        if "symbol" not in e or "binary" not in e or "header" not in e:
            sys.exit(f"{config.config_path}: extract entry {name} needs a symbol, a binary and a header")
        for key in ("binary", "header"):
            if sum(other[key] == e[key] for other in entries) > 1:
                sys.exit(f"{config.config_path}: extract {key} {e[key]} is named by more than one entry")
        if "custom_type" not in e and e.get("header_type") != "raw":
            sys.exit(f"{config.config_path}: extract entry {name} needs header_type: raw "
                     "(or header_type: none and a custom_type)")
        if "custom_type" in e and (e["custom_type"] not in CONVERTERS or e.get("header_type") != "none"):
            sys.exit(f"{config.config_path}: extract entry {name}: custom_type must be one of "
                     f"{', '.join(CONVERTERS)}, with header_type: none")
    headers = [e["header"] for e in entries]
    for path, text in source_texts():
        if "assets/" in text:
            for inc in _ASSET.findall(text):
                if inc not in headers:
                    sys.exit(f"{path}: {inc} is not the header of an extract entry in {config.config_path}")
    bin_dir, include_dir = config.out_path() / "bin", config.out_path() / "include"
    config.split_outputs = [bin_dir / e["binary"] for e in entries] + \
        [include_dir / e["header"] for e in entries if "custom_type" not in e]
    steps = config.custom_build_steps = dict(config.custom_build_steps or {})
    converted = [e for e in entries if "custom_type" in e]
    if converted:
        config.custom_build_rules = [*(config.custom_build_rules or []), {
            "name": "extract_convert",
            "command": "$python tools/extract_convert.py $type $in $out",
            "description": "CONVERT $in",
            "restat": True,
        }]
        steps["pre-compile"] = [*steps.get("pre-compile", []), *({
            "outputs": include_dir / e["header"],
            "rule": "extract_convert",
            "inputs": bin_dir / e["binary"],
            "implicit": Path("tools/extract_convert.py"),
            "variables": {"type": e["custom_type"]},
        } for e in converted)]
    steps["pre-compile"] = [*steps.get("pre-compile", []),
                            *generated_header_aliases([include_dir / h for h in headers])]
    config.reconfig_deps = [*(config.reconfig_deps or []), config.config_path,
                            Path("tools/extract_config.py"), Path("tools/extract_convert.py")]


def refuse_fp_contract(config: ProjectConfig) -> None:
    # A fused multiply-add rounds once. The source writes each one as __fmadds,
    # __fmsubs, __fnmadds, __fnmsubs (or the double forms), or, inside a
    # #pragma fp_contract on region, as a FUSED_ macro from include/fused.h, so
    # every compiler computes what the original does (tools/fused_marks.py
    # checks the objects). -fp_contract on lets CodeWarrior fuse where the
    # source does not say so, and no other compiler would follow.
    for lib in config.libs or []:
        for obj in lib["objects"]:
            flags = [*(obj.options["cflags"] or lib.get("cflags") or []), *obj.options["extra_cflags"]]
            if "-fp_contract on" in flags:
                sys.exit(f"configure.py: {obj.name} is built with -fp_contract on; write its fused "
                         "multiply-adds as __fmadds/__fmsubs/__fnmadds/__fnmsubs (or FUSED_ macros "
                         "under #pragma fp_contract on) and drop the flag")


# ===================================================================
# Main Dispatch
# ===================================================================
refuse_fp_contract(config)
if builds_plus_game:
    add_orig_asm_steps(config)
    add_extract_outputs(config)
    # A disc image in orig/GPOE8P/, or the disc extracted there by wit.
    _disc_root = Path("orig/GPOE8P/P-GPOE")
    if not _disc_root.is_dir():
        _disc_root = Path("orig/GPOE8P")
    add_data_build_steps(config, _disc_root, replacements=args.data_replacements)

if args.mode == "configure":
    generate_build(config)
elif args.mode == "progress":
    calculate_progress(config)
else:
    sys.exit(f"Unknown mode: {args.mode}")
