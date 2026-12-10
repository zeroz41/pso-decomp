#include "types.h"
#include <string.h>
#include <ntutl/SharedMemory.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSError.h>
#include <dolphin/os/OSReset.h>

s32 shared_memory_ready;

// Reset-payload relocator: copies the header+image at `arg` to 0x80003100,
// stores it, OSResetSystem(2,0,0), clears the [0xd8] region, replays the
// 7-entry (delta,dst,len) move/store/invalidate table at base+0x00/+0x48/
// +0x90 and the 11-entry move/store table at +0x1c/+0x64/+0xac (base =
// arg->0x104), then tail-jumps into the reloaded image at base+0xE0.
//
// The tail jumps into the reloaded image (lwz r0,0xE0(r26); isync; mtlr r0;
// blr) and never returns.  The compiler still emitted the frame restore after
// that jump (lmw r26, mtlr, addi r1, blr); nothing reaches it, but those
// are the last 5 words of this function.  The body stays
// function-level asm until its two section loops are written as C: they
// compare each offset against a register holding 0 and index the address
// and size arrays with lwzx.

extern "C" {

asm void LaunchDol(register LaunchDolContext *context) {
#include "orig_asm/LaunchDol/LaunchDol.inc"
}

}
