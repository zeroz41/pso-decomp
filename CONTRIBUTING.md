# Contributing

This is a matching decompilation: a function counts when its compiled code is byte-identical to the original,
lives in the unit that owns its address, is a real member of its class and is named on evidence. objdiff's report
(`build/GPOE8P/report.json`) is the only measure of progress. Use whatever tools you like; send a clean pull
request.

## Setup

Follow [Building](README.md#building) in the README. Never commit the original or anything extracted or built from
it: `orig/` and `build/` are ignored.

## What a change can do

- **Match functions.** C or C++ for functions that were not matched before, which objdiff reports as exact.
- **Define data.** A unit's tables, strings and other data objects in source, so its data sections match.
- **Link a unit.** Once every function and data section in a unit matches, `tools/link_units.py scan --write` adds
  it to `config/GPOE8P/psov3/linked_units.txt` so the build takes it from source.
- **Fold or split units.** Move functions and data into the unit that owns them, merging ranges that belong to one
  original object file or splitting ones that don't, and update `config/GPOE8P/psov3/splits.txt` to match.
- **Name things.** Real names for functions, classes, members and data, in the same change as the evidence for them.

[docs/architecture.md](docs/architecture.md) explains units, linking and the source layout.

## Recovering a function

1. Find the unit that owns its address in `config/GPOE8P/psov3/splits.txt`; its source file has the same path
   under `src/` (under `libs/<library>/src/` for the SDK, `middleware/<library>/src/` for the middleware).
2. Write the function as a member of its class, using the class's header in `include/` and the declarations of what
   it calls. If the class has no header yet, add one: fields, the virtual functions in slot order, the methods.
3. Open the repository in objdiff, select the unit and compare. objdiff rebuilds the unit when you save.
   A data section can stay below 100% there for bytes the linker drops; `report.json` leaves those out.
4. Keep the bodies in the order the unit's flags need. A unit built with deferred code generation (`deferred` in its
   `-inline` flags: the game code apart from the files `GAME_EXCEPTIONS` in configure.py builds with `-inline off`,
   and some library units) generates its functions at the end of the file, last defined first, so its source lists
   them from the highest address down; any other unit lists them in address order. Functions between
   a `#pragma defer_codegen on` and the `#pragma pop` that ends it (`TPlyItem.cpp`) are again written from the highest
   address down; those after the `pop` are in address order.

## Checking a change

Build the commit your change starts from and save its report:

    python configure.py
    ninja
    ninja baseline

Then make your change, format game code (CI checks it; see [Formatting](#formatting)) and run:

    python tools/lint/format.py
    python tools/check_pr.py

It must end in `PASS`. `tools/check_pr.py` runs these checks, which you can also run one at a time:

- `ninja` rebuilds `PsoV3.dol` and checks it against the original's SHA-1.
- `python tools/report_delta.py build/GPOE8P/baseline.json build/GPOE8P/report.json --check` compares the reports by
  original address, so renames and folds can't hide a loss: no exact function, linked unit or data range may go
  missing. Alignment padding that drops out of every unit when you split one off is shown but allowed, since its
  bytes are zero and nothing lives there. `ninja changes` lists the per-function differences.
- `python tools/link_units.py check` checks that every unit in `linked_units.txt` still links from source. objdiff
  can score a unit 100% while its object won't link. One example is a constant or string turned into a literal
  that `symbols.txt` still exports as a global. It fails at once when `symbols.txt` is newer than the last build
  (after `sym_sync.py --write`), since the split objects still carry the old names: run `ninja` first.
- `python tools/sym_sync.py` checks that `symbols.txt` names and sizes each data object the way the source does,
  and that every `force_active` entry in `config.yml` still names a symbol. After you rename a table, split one
  into several or rename a function, run `python tools/sym_sync.py --write`; it renames `force_active` and
  `extract` entries too.
- `python tools/fused_marks.py` checks that every fused multiply-add (`fmadds` and the rest) in the built objects is
  written in its source, as an intrinsic or a `FUSED_` macro, so every compiler rounds it once. See the
  `fp_contract` row below.
- `python tools/shared_inlines.py` checks that an `inline` defined in a .cpp or helper header, whose weak copy
  another unit calls, is written `SHARED_INLINE` (`include/types.h`). CodeWarrior still places it after `__sinit`.
  Other compilers emit an inline only where they need it, so without the macro that unit's call has no definition.

When `link_units.py` reports a problem, run `python tools/link_units.py scan`. It writes every reason for each unit
to `config/GPOE8P/psov3/linked_units_blocked.json`:

- `missing <symbol>`: the original exports a symbol your source no longer defines. Run
  `python tools/localize_split_globals.py --write <unit>`, then rebuild. It marks the symbol `scope:local` in
  `symbols.txt` after checking that no other object refers to it. If something else does refer to it, define it
  in source under that name instead.
- `section <name>`: the compiled object has data the unit's split doesn't own yet. Claim that range in
  `splits.txt`.
- `size`, `alignment`, `order` or `data-layout`: the object's layout still differs from the original's.
- `data <section>:<percent>`: that section's data doesn't match yet.

`localize_split_globals.py` only marks symbols in units whose reasons are all `missing`, since any other reason
would keep the unit from linking anyway.

When your change makes a whole unit match, run `python tools/link_units.py scan --write` to link it, then
`python configure.py` and `ninja` again, and commit the updated `linked_units.txt` and `config.yml`.

## Source quality

A byte match proves the code compiles to the original. It says nothing about whether the source reads as the
program's own C++. `tools/source_quality.py` counts what is still decompiler output in `src/`, `include/` and the
middleware's `middleware/<library>/` and compares your change with the commit it branched from on `master`:

    python tools/source_quality.py                         # working tree against master
    python tools/source_quality.py --base master --head my-branch
    python tools/source_quality.py --tree                  # whole-tree counts and the worst files

CI runs the same script on every pull request and adds the result to the CI comment: a table of the checks the
change moved, with what it removed and added, and every check by category in a collapsed table under it. It never
fails a pull request. Aim to remove more than you add and to add
nothing on the lines you write. Every check is a rule: a pattern on the text, a file name, or a relation read from
the declarations, `symbols.txt` and `splits.txt`, so a finding is never a guess. A finding is matched with the line
it is on: a line that only moves between files or functions, or a rename within the lines a hunk rewrites, counts
as neither added nor removed, while a finding on a new line is added even when its text matches debt removed
elsewhere.

**Debt**, the total:

| Check | Finds | Write instead |
|---|---|---|
| `extern_c`, `local_decl` | `extern "C"` declarations, prototypes and `extern` data written in a source file (also inside a function body), of what another file defines | include the owner's header |
| `decl_mismatch` | a declaration of a free function (at file scope or inside a function body, `extern "C"` included) or an `extern` variable that disagrees with its one definition, typedefs resolved: `extern s32 draw_sprite(s32 id);` where the definition is `void draw_sprite(u8 id)`, `extern Vec scratch_vec;` for `f32 scratch_vec[8]`. Each unit compiles against its own declaration, so callers pass, and read back, what the definition does not take or return. Parameter names, `register`, attributes and a top-level `const` on a by-value parameter do not count | include the owner's header instead of the local declaration; where the two disagree, use the type the evidence proves (data format, loader, definition, SDK signature) and put one comment at the declaration stating the game fact that pins it |
| `header_extern_c` | `extern "C"` in a header on a function a C++ unit defines, read from `symbols.txt` and `splits.txt`: `extern "C" void widget_update(TWidget *);`. The middleware in `configure.py` is exempt: those libraries are C | declare it with C++ linkage, as a member where it is one |
| `self_param` | `self` receivers in C++ files (`.cpp`, `.cc`, `.cp`, `.cxx`, `.hpp`, `.hh`, `.hxx`; a `.h` may be C): `void widget_update(TWidget *self)` | a member function using `this` |
| `extern_c_cxx` | functions defined inside `extern "C"` whose symbol in `symbols.txt` is mangled, and any `extern "C"` declaration or definition in a C++ source file of a free function that an earlier declaration in the unit (in the file, or in a header an earlier `#include` brings in, as the game's include folders find it) gave C++ linkage with the same parameter types: CodeWarrior keeps the first linkage, so the build matches while the source says C; other compilers reject it. A function declared `extern "C++"` inside the block is C++ | define it outside the `extern "C"` block and drop the `extern "C"` prototypes of it; if its symbol is C, give the header's prototype `extern "C"` instead |
| `extern_c_member_def` | an `extern "C" {` block in a C++ source file around class member definitions: `extern "C" { void TBoss4DarkFalz::update_demo_warp1() {`, `extern "C" { G_PlayerRevived_6x4F &G_PlayerRevived_6x4F::operator=(...) {`. A member keeps C++ linkage wherever it is defined, so the block does nothing for it. One finding per block | drop the block around the members; a free function in it whose symbol is C gets `extern "C"` from its header's prototype (`extern_c_cxx` counts the ones whose symbol is mangled) |
| `sdk_types` | an `#include` in game code (`src/pso`, `include/pso`) of a library header that includes the SDK's `<dolphin/types.h>`, itself or through other library headers, as the game's include folders find them (`#ifdef __cplusplus` arms followed): `#include <dolphin.h>`, which includes it. That `types.h` brings in the SDK's libc headers, which game code takes from `include/clib`, and the inline `sqrtf`'s statics with them, which change a game unit's `.sdata2`. The finding names the library header to fix | in that library header write `#include <types.h>` for `<dolphin/types.h>`, as `dolphin/card.h` does: the game's include folders find `include/types.h`, the SDK's its own. Not `"types.h"`: g++ looks next to the header first and finds the SDK's copy. Check every includer's object with `tools/check_pr.py` |
| `static_init` | hand-written static initializers: `__declspec(section ".ctors") static void *const init = (void *)__sinit_TWidget_cpp;` | the global's constructor or initializer; the compiler writes `__sinit` and the `.ctors` entry |
| `mangled_member`, `mangled_free`, `mangled_itanium` | hand-mangled names in source: `update__6TEnemyFv(p)` | the member: `p->update()` |
| `flat_name` | members spelled as C names: `TEnemy__update(void *self)`, `TEnemy__instance` | a member or static member of the class |
| `raw_offset`, `offset_cast`, `punned_deref` | `(u8 *)p + 0x30`, `(Vec *)(p + 0x178)`, `*(f32 *)(p + 0x18)`, `*(s32 *)&x`. A body of a C `<math.h>` function or of MSL's `__fpclassifyf`/`__signbitf` helpers, `modff` reading `*(int *)&x`, is the library's and its punned reads are not counted. Nor is `atoi((char *)line + 8)`: a `char *` cast of a text buffer plus a decimal character count, passed whole as the first argument of a libc parser (`atoi`, `atol`, `atof`, `strtol`, `strtoul`, `strtod`, `sscanf`), reads the text after a matched prefix | a field of the right type |
| `offset_member` | fields named after their offset: `unk_30`, `m_30c`, `field_96`, `unresolved_20`, `set_field_378`, `p->x7A`, `s.f3A`, `p->b9` | a name from evidence, or `pad_<offset>` for bytes nothing uses |
| `pad_access` | `pad_<offset>` fields the code reads or writes: `p->pad_3E = 0` | a named field: bytes the code uses are not padding |
| `offsetof_access`, `scalar_view` | `offsetof` used as an address, `p + offsetof(TWidget, pos)`, `bytes[offsetof(TWidget, pos)]`, and an object read as an array of scalars, `((s16 *)this)[9]`, `((u32 *)widget)[i]` where `widget` points to a class or struct | the field: `p->pos` |
| `value_offset` | a byte offset added to a call's result or a cast expression: `*(s32 *)((s8 *)get_array_entry(1) + 0x20) = meseta`, `(s8 *)((u8 *)table + row) + 0`. The offset is the console's: with 8-byte pointers or the vtable pointer first it lands on another field | give the function or field the type it holds, `TWindowItem *get_array_entry(s32)`, and use the member, `static_cast<TWindowItemNumber *>(get_array_entry(1))->value = meseta` |
| `scalar_deref` | a class or struct object read through a scalar pointer to it: `*(u16 *)entry \|= 2` with `TWindowItem *entry`. CodeWarrior keeps a class's first field at 0 and its vtable pointer after the fields; the Itanium ABI keeps the vtable pointer at 0 | the first field by name, `entry->flags \|= 2` |
| `byte_view` | a value read or written a byte at a time through a byte pointer to it: `((u8 *)&value)[3]`, `((u8 *)&flags)[1] = 0`. The code says which bytes of the value it uses, not what they mean | the field the bytes belong to, or a shift and mask on the value; use the type the evidence proves and put one comment at the declaration stating the game fact that pins it |
| `byte_count` | memory copies, fills, cache calls and allocations given their byte count as a number: `memcpy(dst, src, 0x30)`, `DCFlushRange(buf, 0x400)`, `sys_alloc(0x1C)`. The number goes stale when the type changes, and says nothing about what is copied | `sizeof` the object, type or field (or `count * sizeof` one element). A count of 4 that clears or copies one pointer-sized slot is that slot's size, `memset(messages[i], 0, sizeof(*messages[i]))` |
| `byte_arg` | an object's address passed to a function as bytes, as a whole argument: `copy_join_lobby_entry((u8 *)&e, (u8 *)entries)`, `init_player_substructs(reinterpret_cast<u8 *>(&record->m_config))`, `find_card_file(slot, (const char *)&pso_character_card_filename)`. The callee takes bytes where it works on the object. Not counted: a macro of the file that indexes its argument, as musyx's `READ_LE32((u8 *)&adsr->data.dls.atime)` reads a little-endian word a byte at a time (0x803AF47C, four `lbz`); a `(char *)` cast of an array element, text in a byte buffer where only the signedness changes (`NetCopyString((char *)&chap_state.hash_input[1], secret)`, the MD5 input after its id byte); and NetDhcp's `parse_dhcp_lease_times((u8 *)&reply.hdr.cookie)`, which walks the options that follow the magic cookie (0x80424088 `addi r3,r31,1736`) | give the parameter the object's type, `const TPlyJoinLobbyEntry *`, and pass `&e` (through a function pointer, `fn((u8 *)&item)`, it is the typedef's parameter); pass the field the bytes are, `pso_character_card_filename.filename`; a copy of a whole object is an assignment or its class's copy constructor |
| `byte_param_view` | a byte pointer parameter (`u8 *`, `char *`, `s8 *`) the body casts whole to a pointer to a record: `TItem::TItem(u8 *item)` with `((TItemData *)item)->`, `reinterpret_cast<TItemData *>(item)`, `TObjPlayer::init_player_substructs(u8 *data)` with `(TPlyDispConfig *)data`. A parameter the body also indexes or walks as bytes (`p[4]`, `p + 8`, `p++`, `*p`) is a buffer and is not counted, nor is a function the file passes as a callback (`register_protocol_handler(0x806, arp_handle_packet)`: the handler type fixes its parameters), nor are casts to integer or float pointers (`scalar_view`'s) | declare the parameter as the record, `TItemData *item`, and pass the record. Where callers hold a raw file or packet (the set files `reserve_enemy_set_actor_ids` reads), the bytes become records where the file is read, with one cast there |
| `cast_chain` | a pointer cast applied directly to a byte or `void` pointer cast: `(Vec *)(u8 *)&boss3_volopt_spawn_pos`, `reinterpret_cast<const Vec *>((u8 *)&this->position)`, `(PppFsm *)(u8 *)self`. The inner cast changes nothing the outer one does not. Byte arithmetic between the two, `(T *)((u8 *)p + 0x10)`, is `raw_offset`'s and `offset_cast`'s, and casts in a `#define` are not counted | one cast to the type wanted, `(PppFsm *)self`, or none where the value has the type: `&this->position` |
| `size_assert`, `blob_type` | hand-written `typedef char check[sizeof(T) == 8 ? 1 : -1];`, size-named copy types `struct ByteBlock_28 { u8 b[0x28]; };`, and a struct of bytes of the same size that a change adds in place of one it removes (the blob renamed) | `LAYOUT_ASSERT` from `types.h`; the real type being copied |
| `overlay_type` | structs no file uses as a type, only casts pointers to, that start with padding or are one array: `struct PhaseView { u8 pad[0x28]; s32 phase; };` read as `((PhaseView *)p)->phase` | the fields in the class or data they overlay |
| `endian_union` | a union overlaying a 32-bit integer with a four-byte struct whose fields are not ordered by `PSO_LITTLE_ENDIAN`: `union Color { u32 value; struct { u8 a, r, g, b; } channels; };`. On a little-endian CPU the named byte fields read the wrong lanes of the 32-bit word | order the four byte fields under `#if PSO_LITTLE_ENDIAN` from `include/ByteOrder.h` (and name the inner struct when adding a new one to a header so MWCC's unnamed-tag numbering stays unchanged) |
| `duplicate_type` | two record types of one library (the game, or one middleware folder) with the same bases and field types in order (integer signedness and spelling aside), where the code shows they are one thing: a cast hands an object of one to code that reads it as the other, `(RadarDot *)&radar_marker_buffer` with `RadarMarker radar_marker_buffer[128];` (counted once a file as "RadarDot / RadarMarker", the cast's type first); a game typedef names a game record again, `typedef gc_tag ActionPaletteTag;` ("ActionPaletteTag / gc_tag"); or a source file keeps its own record of five fields or more that a header of its library declares, `struct TcpWireHeader` in `NetTcpReadHeader` beside `TcpHdr` ("TcpWireHeader / TcpHdr"). A class with a virtual, a destructor or an out-of-line member is never one, a game type beside an SDK or middleware type is two libraries' types, and two `G_*` packets are two commands | the type the owner header declares, every use of the copy converted to it and the cast dropped; run `tools/sym_sync.py --write` if a mangled name changes |
| `fp_cast`, `string_cast` | calls through function-pointer casts, string literals cast to integers or `void *`: `(saddr)"file.gvm"`, `(void *)"file.gvm"` | a declared function or a typed pointer; a `const char *` parameter |
| `address_int` | `saddr` and `uaddr` outside `include/types.h`: `uaddr handler;`, `(saddr)value`. An address held as an integer loses the type of what it points to. Casts another check already counts, arguments of SDK calls that take an address as `u32`, and parameters of callbacks whose caller fixes the type are left out | a pointer to what the address holds; use the type the evidence proves and put one comment at the declaration stating the game fact that pins it |
| `call_cast` | a call of a function cast to the type the function returns, or to it with `const` added or dropped: `(const char *)get_guild_text(index)`, `reinterpret_cast<const char *>(get_localized_text_entry(group, 0))`, `(TParticleCtrl *)spawn_particle_effect(...)`, `(char *)get_partner_custom_text(id, player)` of a `const char *`. Every declaration of the name in the tree must give it the same return type (a unit's own `f32 pow(f32, f32)` beside the C library's is left out); calls of members through an object are not counted | drop the cast. Where it drops a `const`, the text is read only: declare the local, parameter or field that holds it `const char *` |
| `fn_cast` | a function, or a value, cast to a function-pointer type it does not have: `{0x48, (PsoCommandFn)handle_6x48}` where the handler takes its own packet type, `(StateAction)&TBoss::update` where the member takes `s32` and the typedef `int`, `((s32 (*)(TEnemy *, Vec *))copy_position)(this, &v)`, `(DnsLookupCallback)mode`. The call goes through a type the function was not compiled for. A cast of a function that already has the target type is not counted, nor is the one cast of an element of a type-erased table: an array initializer whose elements each store one function cast to one slot typedef, `{ qst_getargs_u8, (QuestOpcodeHandler)qst_op_set }`, holding functions of two or more signatures, where the function's own signature is one the tree casts back to from that array (`(QuestHandlerU8)qst_opcode_table[op].handler`). A second or nested cast in an element, and a function no cast-back matches, still count | give the function, or the table or parameter holding it, the signature it is called with; use the type the evidence proves and put one comment at the declaration stating the game fact that pins it |
| `this_alias`, `alias_macro`, `cast_macro`, `ptr_int_roundtrip` | `TWidget *self = (TWidget *)this;` and `TWidget *self = this;`, object macros for values `#define obj ((T *)this)`, `#define SELF ((T *)this)`, function macros that cast an argument to a pointer type other than `void *` or a byte pointer `#define HP(p) (((TObjAction *)(p))->hp)`, casts between pointers and integers `(T *)(u32)p`, `(u32)(T *)p`, `(T *)((u32)p + 0x10)` | `this` and the class's fields; real declarations and members; the pointer's real type |
| `repeat_cast` | one name or member chain cast to the same pointer type more than once in a function: `((PppFsm *)self)->abort(); ((PppFsm *)self)->state = 0;`. Casts of `this` and to byte or `void` pointers are left out, and so are casts of a walker that moves between them (`d += 3`) | a parameter, local or field declared with that type |
| `paren_cast_ident` | a cast whose operand is a parenthesized name, member chain, address, negation or number: `(s32)(count)`, `(int)(this->rotation.y)`, `(TObject *)(&end_of_render_root)`, `(s16)(4)`. The parentheses group nothing. All-caps names (a macro may need them), casts of casts, `(f32)(s32)x`, and casts in a `#define` are not counted | `(s32)count`; drop the cast too where the value has the type, and write a number in the type it is: `(s16)4` is `4` where an `s16` is wanted |
| `zero_u` | an unsigned zero, `0U`, `0UL`, used as a whole value: `flags != 0U`, `x = 0U;`, `return 0U;`, `f(0U)`, `case 0U:`. As an operand of arithmetic or of `?:` it can set the expression's type and is not counted | plain `0`. A `0U` that turns a signed compare into an unsigned one (`cmplwi`) says the compared value is unsigned: declare the field, local or return type `u32`/`u8` instead |
| `redundant_cast`, `void_value`, `cross_cast`, `pointer_as_int` | casts judged by the declared type of the local, parameter or file-scope variable they cast: to the type it already has, `TWidget w; f((TWidget *)&w);`, `u16 id; return (u16)id;` (not `(T *)&array`, whose operand is a pointer to the array); a `void *` parameter or local cast back to a type other than a byte pointer, `void *w; ((TWidget *)w)->x` (`const void *` buffers, and functions the file passes as callbacks, are left out); a class pointer cast to a class it is not related to, `TPlayer *p; ((TWidget *)p)->f()`; a pointer, array, `this` or address cast to an integer outside arithmetic, `f((saddr)&pos)`, `(u32)widget` | drop a cast to the type the value has; declare it with its type: the field, base or member it is; `uaddr` only where the integer is an address, as in `(uaddr)p & 31`. For `void_value`, type the parameter or field the value comes from, `TWidget *w`, and convert its callers: a byte view of a `void *` parameter, `((u8 *)w)[i]`, only trades `byte_count` for `void_value` |
| `void_arg`, `void_table`, `byte_new`, `static_this` | `void *` casts on arguments, `f((void *)widget)` (a pointer converts by itself; anything else was not a pointer). A cast that only takes the const off a `const void *`, `const_cast<void *>(src)` or `(void *)src` for `const void *src`, is not counted; `(void *)&table[i]` on const data of another type also changes the type and is; tables of `void *`, `void *handlers[] = {`; allocations by byte count, `operator new(0x1C)`; members called as statics with `this`, `TWidget::update(this, dt)` | typed parameters, and a const parameter where the function only reads const data (else `const_cast` to the data's own pointer type); a typed table or struct; `new TWidget`; `update(dt)` |
| `self_qual_call` | a member of a class calling another member of the same class through the class name: `TWindowDD::append_char(buf, &pos)` inside `TWindowDD::format_french_message`. Not counted: the constructor and destructor, a first argument `this` (`static_this` counts those), a member declared `virtual` in the class or a base (there the qualifier calls that class's own body and skips dispatch), a name the function also uses as a local or parameter, and `Base::f()` from an override (another class) | drop `C::`: a member calls its own class's members unqualified; keep it only to call a virtual non-virtually |
| `base_qual_call` | a member of a class calling a member it inherits through the base class's name: `TObjEneDD::check_v2_mode(...)` inside a member of a class derived from `TObjEneDD`, `TObject::is_parents_unqueued(orbit)` in a `TObject`. Not counted: a member declared `virtual` in the class or any of its bases, a name the class or a class between it and the base (or another base) also declares, which the qualifier steps past, the base's constructor and destructor, a first argument `this`, and a name the function also uses as a local or parameter | drop `Base::`: a member calls what its class inherits unqualified; keep it to call a virtual non-virtually or to reach a member the class or a class between hides |
| `self_qual_data` | a member of a class naming its own class's static members, enumerators or nested types through the class name: `m_name = TObjBoss7Dust::name;`, `TChCrCharSelect::selected_char_index` inside a `TChCrCharSelect` member. Not counted: a pointer to member, `&C::x`, a longer name, `C::Inner::x` or `C::x<T>`, and a name the function also declares as a local or parameter, which hides the member | drop `C::`: inside a member of C, `name` already finds C's statics, enumerators and nested types; keep it only where a local of the same name hides the member |
| `base_this_cast` | `this` cast to a class its own class derives from, then used: `((TObjEneDD_ST *)this)->enemy_clear_target()`, `((TObject *)this)->queue_destruction()` in a class derived from them (a cast to an unrelated class is `this_cast`'s) | the member as it is, `enemy_clear_target()`, or `TObject::queue_destruction()` where the class hides a non-virtual member of that name; a virtual call stays virtual either way |
| `int_double_cast` | `(T)(U)v` where `U` holds every value of `v`'s declared integer type, so the inner cast changes nothing: `(f32)(s32)adv` for `u8 adv`, `(s32)(u16)ch` for `u16 ch`. `v` is a parameter, local or file-scope variable that is not a pointer or array; plain `char` is left out | convert the value as it is declared, `(f32)adv`; if the bytes need the widening, the declaration has the wrong type (a parameter declared `s32` that is an `s16`) |
| `rvalue_addr` | taking the address of a cast-to-`const &` or direct function-call temporary outside `#ifdef __MWERKS__`: `VecCopy(&dst, &static_cast<const Vec &>(get_pos()))`, `copy_argb(&dst, &get_weapon_color())`. CodeWarrior accepts it with a `not an lvalue` warning, while standard C++ compilers reject it | assign the returned value to a named local and take its address; where MWCC's bytes require the temporary, guard it with `#ifdef __MWERKS__` and use a named local in the `#else` arm |
| `void_function` | functions kept as `void *`: a function's name cast to `void *`, `params->on_hit = (void *)spawn_hit_effect;`, put in a `void *` variable, or stored in a field every class declaring it declares `void *` | a typedef of the function's type for the field, variable or parameter |
| `dummy_local` | a local array a function declares and never uses: `u8 unused[8];`, `u32 pad[3];`. It only moves the other locals' stack offsets | the real local the space belongs to (a struct passed by address, a buffer of the right type), or the right size of a type |
| `fake_array` | a local array of more than one element whose every use is element 0, `buf[0]` or `&buf[0]`: `s16 buf[8]; buf[0] = DNS_TYPE_A; NetMemcpy(dst, &buf[0], 2);`, `s32 item_data[7]; copy_to_item_data((TItemData *)&item_data[0]);`. The decompiler sized a scalar by the stack space after it | a scalar of the element type, `s16 type;`; where `&buf[0]` is cast to another type, a local of that type, `TItemData item_data;`. The rest of the space belongs to another local or to an inline's locals |
| `open_coded_inline` | a function that writes out the body of an inline function its own source file defines: `tmp.len = e->msg->len; tmp.buff = e->msg->data; ret = udp_send(e->socket, NULL, found, 0, NULL, 1, &tmp);` beside `static inline s16 dns_send_query(DnsQuery *e, NetworkAddress *dst)` with that body. The inline's parameters stand for any expressions and its locals for any names; a returned value may be stored (`ret = ...`). An inline with no call and one statement, or fewer than three names and numbers of its own, is too common to count, and a one-statement body needs three names besides its numbers (musyx's `mcmdStopSample`, `hwBreak(svoice->id & 0xFF);`, is not counted). The longest inline at a place wins | a call of the inline, `ret = dns_send_query(e, found);`, without the locals the copy declared for it (often `dummy_local` or `fake_array` hits); a function whose whole body is the inline's calls it |
| `volatile_pun` | a cast in the game's code (`src/`, `include/`) that reads or writes a plain object through a pointer to volatile: `*(const volatile f32 *)&panarms_beam_up_speed`, `((volatile u16 *)volopt_target_entity_ids)[i]`, `(vu32 *)&counter`. The volatile only keeps a load or a store in place. Not counted: a cast of an integer address (a hardware register, `*(volatile u16 *)0xCC002000`), the SDK's register macros (`GXRegs.h`'s `*(volatile u16 *)(__cpReg + offset)`), the SDK's and middleware's own casts (`nubinit.c`'s `(volatile u8 **)&gTRKInputPendingPtr`, `ntUtl.cpp`'s `*(LaunchDolContext *volatile *)&launch_dol_context`) | the object as it is declared, `panarms_beam_up_speed`. A pinned load or store stands for the original's statement order or a local it kept; a hardware register is volatile in its own declaration (`vu16 *`). `punned_deref` counts `*(volatile T *)&x` too: dropping the volatile leaves the pun |
| `repeat_define` | a `#define` of a macro the same file has already defined, with no `#undef` between, where the first is reached whenever the second is (the same or an outer level of the same `#if` branches): `#define TPROTOCOL_CPP` before one include and again three lines later. A macro defined once in each branch of an `#if`/`#else` is not counted | drop the second `#define`; keep the first before the first include that tests the macro |
| `goto` | `goto` in the game's code (`src/`, `include/`): `goto busy;`, `goto fail;`. Middleware keeps its library's own gotos (BSD's `goto drop` in avetcp), and a goto to a numbered label is `decomp_label`'s | the flow the branches make: if/else, a loop with `break` or `continue`, an early return. CW lays out a `while` as `b test; body; test: ...; bne body` |
| `once_loop` | a `while` or `for` whose braced body always leaves: its last statement, outside every brace and not under an `if`, is a `return` or `break`, and nothing in it continues: `while (busy()) { code = -1; return -1; }`, `while (timer >= 180) { ...; break; }`. The body runs at most once | an `if`; a loop that never repeats is a form picked for CW's block order: find the flow the original had (the test is often inlined or shared with a real loop) |
| `comma_expr` | parenthesized comma expressions: `obj = (0, &request);`, `if ((flags &= ~1, !(flags & 2)))`, `return (a, b);`. Argument and parameter lists, template arguments, `for` heads and attribute lists are not counted | the value alone, `obj = &request;`; a statement the comma sequenced goes on its own line before it |
| `this_null` | `this` tested against a null pointer in C++: `if (this == NULL \|\| !is_active())`, `if (this != NULL) {`, `(u8 *)this != NULL`, `!this`. `this` is never null, so the test is a caller's null-checked call (`obj != NULL && obj->f()`) written out in the member | a static inline of the class that takes the pointer and tests it, called where the caller had the pointer; the member itself loses the test |
| `self_cast_assign` | `x = (T)(x op rest);` where `T` is a 32-bit integer type and every operator at the top of `rest` binds tighter than `op`: `this->flags = (s32)(this->flags \| 0xC00);`, `mask = (u32)(mask & ~bit);`. `op` must be a bit operator or shift, or `x` a local, parameter or file-scope integer of 32 bits or fewer declared in the file. Casts to 16 or 8 bits are real truncations and are not counted (CW lays out `rotation.y = (u16)(rotation.y + 0x400)` differently from `+=`). A member's type cannot be seen, so `x = (s32)(x + 1)` on a member, and casts of `x` to its own type outside an assignment, are left to review | the compound assignment, `this->flags \|= 0xC00;` |
| `zero_multiply` | a multiplication by zero: `u8 *lo = &p[(name_cache_page_index == page) * 0];`, `flag = 0x830 * 0;`. The value is always 0; the other operand is kept only for the code it makes | the value it is (`p`, `0`). If bytes change, the other operand is code the original runs: write the call or statement it belongs to, often an inline whose result goes unused |
| `cntlzw_bool` | a count of leading zeros shifted down by 5, `__cntlzw(flags & 4) >> 5`, `(u32)__cntlzw(1 - type) >> 5`: the decompiler's spelling of `x == 0`. A count used as a count, `31 - __cntlzw(width)`, is not counted | the test it computes, `(flags & 4) == 0`; CW emits the same `cntlzw`/`srwi`. If a returned `bool` comes out as `rlwinm`, the value was an int: `x == 0 ? 1 : 0` |
| `complement_mask` | a 32-bit mask whose top byte is all ones, written as the bits it keeps: `state_flags &= 0xFFFFFEFF;`, `(size + 0x1F) & 0xFFFFFFE0`. Masks whose cleared bits are whole bytes (`& 0xFFFF00FF`, a colour channel or byte field) and all-ones are not counted | the complement of what is cleared, `state_flags &= ~0x100;` or the bit's name, `&= ~STATE_ACTIVE`; `& ~0x1F` for an alignment. CW folds `~` at compile time, so the bytes stay |
| `yoda_float_cmp` | a float literal on the left of `==` or `!=` with a value on the right: `0.0f == get_health()`, `(1.0f != scale)`. Ordered compares, `0.0f < x`, are not counted: CW's `fcmpo` takes the operands in the order written, so there the literal-first form is the original's | the value first, `get_health() == 0.0f` |
| `ternary_bool` | `c ? 1 : 0`, `c ? 0 : 1` or `c ? true : false` used whole, as a statement's value, an argument or a condition: `return phase >= DIE ? 1 : 0;`, `active = (flags & 4) ? 1 : 0;`. Not counted: one used in arithmetic or as a case label (a number), and the lines `KEPT_FORMS` lists, where the `?:` is the original's (CW branches over `li 1`/`li 0`, while the plain test sets the value, or goes through `bool` with a `clrlwi`; an int-valued `x == k ? 1 : 0` gives `cntlzw`/`srwi`) | the test itself, `return phase >= DIE;`; `!c` for `c ? 0 : 1`. If bytes change, keep the `?:` and list the line in `KEPT_FORMS` with the reason |
| `flag_var_bool` | a truth value built in a local and returned: `frozen = 0; if (owner != NULL && owner->is_frozen()) { frozen = 1; } return frozen;`, or 1 then 0 | return the test, `return owner != NULL && owner->is_frozen();` (`!c` for 1 then 0). In a function that returns an int the local's form can be the original's (returning the test adds a `clrlwi`); then keep it and list it in `KEPT_FORMS` |
| `empty_then` | an `if` whose then branch is empty and whose else does the work: `if (count <= limit) { } else { count = limit; }` | the opposite test, `if (count > limit) { count = limit; }`; CW lays out both the same |
| `bare_block_body` | a function body that opens with a bare block: `void f() { { g(); } }`. The braces group nothing | drop the inner braces; locals the block declared go to the top of the body |
| `dest_cast_assign` | `x = (T)(e);` where `x` is a local, parameter or file-scope integer declared as `T` in the same file and `e` is integer arithmetic: `s16 n; ... n = (s16)(a + b);`. The assignment converts to `T` anyway. An operand with a float term, or with a name the function declares as a pointer, array or float, is not counted (that conversion stays explicit) | the value alone, `n = a + b;` |
| `shift_mask_test` | a single-bit test written as a shift and a mask, used as a truth value (returned, assigned, tested by `if`/`while` or `?:`): `return (flags >> 8) & 1;`, `if ((state >> 3) & 1)`. A shift and mask used as a number (an argument, an index, a term of a sum) is not counted | the bit's mask, `return (flags & 0x100) != 0;`, `if (state & 8)`, or the bit's name. Where bytes change, keep the shift and list the line in `KEPT_FORMS` |
| `two_step_build` | a value built in two statements on consecutive lines, `x = a;` then `x \|= b;` (or `&=`, `+=`, `<<=`, `^=`): `size = count; size <<= 2;`, `p = base; p += offset;`. A second step that reads `x` again is not counted, nor the lines `KEPT_FORMS` lists, where CW keeps the two steps (a pointer's two adds, the first value in its own register) | one assignment, `size = count << 2;`, `p = base + offset;`. If bytes change, keep the two statements and list the first line in `KEPT_FORMS` |
| `pragma_balance` | a `#pragma push` with no `#pragma pop` after it in the same file, and a pop with no push before it. The settings leak into the rest of the unit or into whatever includes the header | a `#pragma pop` closing each push in the same file, around just the code that needs it |
| `stale_kept` | a `KEPT_FORMS` entry in `tools/source_quality.py` naming a line that holds no finding of its check: the kept form moved when lines above it were added or removed, or was cleaned away. The form it kept is counted again at its new line | point the entry at the line the form is on now (re-key `KEPT_FORMS` whenever you edit a file it lists), or drop the entry when the form is gone |
| `decomp_temp`, `stack_local`, `arg_name`, `ghidra_temp`, `ghidra_type`, `m2c_macro` | `temp_r3`, `sp1C`, `arg0`, `arg2_`, `param1`, `iVar1`, `undefined4`, `M2C_FIELD` | names for what they hold, real types |
| `register_name`, `decomp_label`, `permuter_var`, `no_op` | locals and parameters with register names, `f32 f31;`, `void f(s32 r3)`, `goto block_12;`, `new_var2`, `phi_r3`, `x = x;`, `if (0)`, `if (1)`, `while (0)`, an empty `extern "C" {}` | names for what they hold, structured control flow, nothing |
| `address_comment` | comments naming an address in the executable or a placeholder: `// moved from 0x8043E828`, `// was fn_80123456` | nothing; see the comment rule below |
| `data_label`, `function_placeholder`, `address_in_name`, `address_type`, `address_ident`, `hash_type`, `hex_name` | names built from addresses: `lbl_8045A010`, `fn_80123456`, `TEnemy__sub_80123456`, `TUnk_804806E8`, and any other identifier holding one, `Thing_80123456`; types named after a hash, `VObj_18_4a35f9`; names holding a hex number, `set_mode_0x15`, `has_flag_0x800` | a name from evidence; without evidence, keep the placeholder |
| `number_name` | names built on a constant: `set_flag_400`, `run_step_4430`, `check_flag_800000`, `test_flag30_512`. The number is what the code tests or passes, not what it means | name what the constant means; name by evidence; a name the code proves wrong is renamed even if it's old |
| `vague_name` | names holding a word that says nothing (unknown, unk, stuff, thing, something, smth, whatever, mystery, placeholder): `controller_stuff`, `m_smth`, `G_Unknown_6x57`, `do_something`. Offset names such as `unk_30` are `offset_member`'s | name by evidence; a name the code proves wrong is renamed even if it's old |
| `param_name_split` | a parameter with a placeholder name on one side and a real name on the other, in a prototype and its definition: `void f(int arg0);` with `void f(int count) {` | the real name on both sides; if that name is `self`, don't copy it (`self_param` flags it): make the function a member of that class instead |
| `vtable_symbol`, `hand_vtable`, `filler_virtual`, `slot_name`, `local_virtual` | vtables written by hand, `vfunc_67`, `p->m4()`, virtual functions declared in a source file | virtual functions declared in the class's header |
| `address_unit` | units and headers named after an address: `TEnemy_80123456.cpp`, `TEnemy_80123456.h` (a header only when no unit has its name), a piece of code not yet in the unit that owns it | fold it into its unit, or name the unit from evidence |
| `local_class`, `duplicate_class` | classes declared in a C++ source file, and classes declared in more than one file: stand-in views such as `struct EnemyView { u8 pad_0[0x30]; f32 speed; };` | one declaration per class, in its header; a view's fields belong in the class it views |
| `duplicate_decl` | a free function's prototype in more than one header. The copy that stays is a public library header's, else the C library's, else the one in the header named after the defining unit, else the nearest in that unit's component | delete the other copies and include the header that keeps it. Including an SDK header can change a unit's object (`dolphin/vi.h`'s two anonymous enums take two numbers from the compiler's counter, which renumbers the unit's `$N` locals); there keep the local prototype |
| `misplaced_unit` | units filed in the wrong folder: a unit under `unk/`, a unit whose header is in another folder, a family's part (`TWidget_Timer.cpp`) away from its family's unit; `src/` and `include/` mirror each other, as do `middleware/<library>/src/` and `middleware/<library>/include/<library>/` | move the unit and its header to the folder of the system it belongs to |
| `undefined_member` | member functions and static data members a class declares that nothing defines: no file has a body for `Class::name` (in the class or out of it) or names it, and no `symbols.txt` has a symbol for that class and name, such as `static void set_mode(void *, int);` in `TLobby`. Constructors, destructors, operators, virtuals (their slots shape the vtable), friends, templates' members, pointer declarators and constants initialized in the class are left out; overloads are not told apart | drop the declaration: the game has no such function or variable. If something needs it, it is another member's name or another overload |
| `misowned_member` | member functions that belong to another class, read from the bodies, `symbols.txt` and `splits.txt`: the body touches no field of its class or of the classes it derives from or that derive from it, and few of its callers are in that hierarchy, such as `TWidget::set_sound_volume(int)` writing only the sound driver's data. Not flagged: units named after the class or holding its name or vtable, small functions placed after their only callers, bodies that pass `this` on or call the class's members, empty bodies (no other class to move them to), and static members whose every global and callee is a static member of their class | move the function to the class whose data it uses; make it static, or a free function, when it uses no `this` |
| `retype_macro`, `inline_asm` | `#define` re-typings of globals, assembly in source | real declarations; see the assembly rule below |
| `fp_contract` | `#pragma fp_contract on` whose region spells no fused operation (configure.py refuses `-fp_contract on`): CodeWarrior fuses `a * b + c` into one instruction that rounds once, and nothing in the source says where, so other compilers round twice | write each fused multiply-add as `__fmadds(a, c, b)` (a*c + b), `__fmsubs` (a*c - b), `__fnmadds` (-(a*c + b)) or `__fnmsubs` (b - a*c), in the operand order of `fmadds D, A, C, B` (`__fmadd` etc. in double), and drop the pragma. Where only contraction gives the original's literal order, keep the pragma and wrap each fused expression in the `FUSED_` macro from `include/fused.h` named after it as written (`FUSED_ADD_MUL(b, a, c)` for `b + a * c`). `tools/fused_marks.py` checks the objects |
| `mixed_case_labels` | a bare number among a switch's enumerators in the game's code: `case ENEMY_STATE_ENTER: ... case 2:`, `switch (mode) { case VOLOPT_P02_MODE_IDLE: ... case 3:`. The number is a value of the same enum written without its name. A number kept on purpose is in `LITERAL_LABELS_KEPT` with its reason (EnemyStateEvent 1 and 10 and quest list state 10: nothing sends or sets them, and the empty case still shapes the switch) | the enumerator that holds the value, `case ENEMY_STATE_PAD_DECIDE:`; a value the enum lacks gets an enumerator named for what sends or sets it |
| `literal_state_use` | a number for a state in a member of a class whose header declares `enum <Class>_state` (or `_mode`; a class without one takes its base's): `transition_enemy_state(10);`, `set_next_mode(3);`, `if (mode == 11)`, a `case 2:` in `switch (mode)`, where the enum has an enumerator of that value and the class already uses that setter or field with an enumerator. A local or parameter of the field's name is not the field; ordering compares (`mode >= NPC_STATE_COUNT`) are not counted | the enumerator, `transition_enemy_state(LILY_STATE_DIE);`, `if (mode == LILY_STATE_DESTROY)`; keep a count bound's compare as it is written |
| `tool_hash_typedef` | names ending in a hash: `typedef void (*RecoveredCallback_1268626c296b)(void *);`, `RecoveredCallback_2be3cacebb2e adxt_destroy_callback;`, any `Recovered*_` plus 8 or more hex digits, or a name ending in 12 or more lower-case hex digits | a name for what the type holds, `AhxNotifyCallback`, or the type spelled out where one object has it |
| `addr_arrow` | a member reached through the address of an object in hand: `(&fade)->has_visible_opacity()`, `(&reward_items[i])->init();`, `&(&controller_input_state)->keyboard` | the member on the object itself, `fade.has_visible_opacity()`, `reward_items[i].init();`, `&controller_input_state.keyboard` |

C files may keep a struct that only that file uses, so `local_class` counts C++ source files, and a name declared
only in C files is not a duplicate.

**Members in the wrong class** are reported next to the total, not in it:

- `this_cast`: `this` cast to a declared class that is not its own class, a base or a derived class, such as
  `((TObjPlayer *)this)->init_position_vectors()` inside a `TObjNpcNFW00` member, or a stand-in such as
  `(Self_80238EC8 *)this`. Either the function belongs to that other class, or the cast hides a base or a field
  the class should declare.
- `subobject_call`: a function named for the calling class but called on part of it,
  `TEnemy__set_task((char *)this + 0x3C, task)`. It is a member of whatever object lives at that offset:
  declare the field with its class and call `tasks.set_task(task)`.

**Symbols.** Renamed or new names in `symbols.txt` are flagged when they are flat C names, still built from an
address, or members of a class still named after one. A member's symbol is its CodeWarrior name,
`poll_default__9TLoadCtrlFv`, which the compiler produces once the function is a real member. New or renamed
symbols that leave a `force_active` or `extract` entry in `config.yml` naming nothing are listed too: rename both
together.

**Numbered case labels** are listed by `python tools/case_labels.py`, not counted in the total: `switch`
statements whose labels are bare numbers (`case 3:`), by directory, by what they switch on, and the largest. Where
the executable names the values (text ids, tables, the code that sends them), write an enum. Most are one class's
own state machine with no names to give yet; leave those as numbers rather than invent `STATE_3`. The CI comment
shows the counts before and after a pull request and lists the switches it adds or changes.

## Formatting

Game code (`src/pso`, `include/pso`, `include/*.h`) follows `tools/lint/clang-format.yml`. Install the version it is
checked with, `pip install clang-format==19.1.7`, and run `python tools/lint/format.py` before you commit;
`--check` lists what is not formatted without changing anything, and CI fails a pull request that is not formatted.
The style changes only layout (whitespace, line breaks, comments, long strings split into adjacent literals, `> >`), but
check a formatted change with `tools/check_pr.py` like any other. A table that reads better laid out by hand goes
between `// clang-format off` and `// clang-format on`. Library and SDK code keep their own layout.

`python tools/lint/run.py` runs report-only checks that need no build, such as `force_active` names that no longer
exist in a version's `symbols.txt`; the CI comment shows their counts before and after a pull request
(`tools/lint/README.md`).

## Rules

- Nothing that matches or links today may stop matching or linking: `tools/check_pr.py` must pass.
- One source file per unit, functions in the order step 4 of "Recovering a function" gives (game units from the
  highest address down), class declarations in `include/`.
- No assembly, anywhere. A function Nintendo or Metrowerks wrote in assembly keeps its C signature with the body
  `#include "orig_asm/<unit>/<function>.inc"`, and `tools/orig_asm.py` generates that body from the disc during the
  build. Never write assembly by hand; a function that can only be matched that way stays unmatched.
- No data copied out of the game: no byte dumps of textures, models, sounds or other assets. A file the game
  embeds in the executable gets an `extract` entry in its version's `config.yml`, and the array's initializer is
  `#include "assets/<name>.inc"` (the binary's name without its extension), the header the split step writes from
  the disc. Data that isn't bytes keeps its type: the entry gets `header_type: none` and a `custom_type`
  (`s16`, `NJD_CV_VN`), and `tools/extract_convert.py` writes the header as values of that type.
- Write source, not decompiler output: use class members and real types instead of raw pointer offsets,
  `void *` parameters, hand-mangled names, decompiler helper macros or hand-written vtables.
  [Source quality](#source-quality) lists what counts and how to check a change.
- No commented-out code, address comments, or notes about how a match was found. Comment only what the code
  can't say itself.
- Names come from evidence in the executable: strings, class-name tables, vtables, call patterns. Keep the
  placeholder (`fn_<address>`) rather than guess. Names from other projects are not evidence.
- A unit takes its true name when the game carries one: most classes store their own name in `m_name` in their
  constructor, and a unit holding that constructor, or defining that class-name string, is named after the class
  (`TObjEneSaver.cpp`). Name a unit after what its code does (`ChallengeRank.cpp`) only when no such string names
  it. `python tools/true_unit_names.py` lists the units named otherwise.
- Code copied or adapted from another project keeps its notices. Add the project to `third_party/README.md`,
  with its license text under `third_party/LICENSES/` if its terms require a copy.

## Pull requests

- One coherent piece of work per pull request, such as one class or one unit.
- Title it with the result: `Match TObjEneDimedian`, `Link TLobby.cpp`, `Split TBoss8Dragon into its units`.
- Say what changed: matched functions and code and data bytes before and after (the first lines of
  `report_delta.py`), and the evidence for any unit boundary or name.
- Base it on the current `master` and run `tools/check_pr.py` again after rebasing.
- Commits are one short line in plain words, under your own name. Pull requests are squash-merged.
