#ifndef PSO_OBJECT_FENCE_LAZERFENCESTATE_H
#define PSO_OBJECT_FENCE_LAZERFENCESTATE_H

// The laser fences' state (TObjLazerFenceNorm, TObjLazerFenceExtra, TObjLazerFence4).
enum lazer_fence_state {
    LAZER_FENCE_CLOSED = 0, // the beam drawn and blocking until the floor switch is set
    LAZER_FENCE_OPEN = 1,   // the switch is set; closes again when it is cleared
};

#endif
