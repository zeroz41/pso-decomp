#ifndef PSO_ITEM_PHOTONBLAST_H
#define PSO_ITEM_PHOTONBLAST_H

// The photon blasts a mag can learn, in the order of their names in the
// text file (TEXT_GROUP_PHOTON_BLAST_NAMES) and of the summons
// TPhotonBlastSequence creates for them.
enum photon_blast_id {
    PHOTON_BLAST_FARLLA = 0,
    PHOTON_BLAST_ESTLLA = 1,
    PHOTON_BLAST_GOLLA = 2,
    PHOTON_BLAST_PILLA = 3,
    PHOTON_BLAST_LEILLA = 4,
    PHOTON_BLAST_MYLLA_YOULLA = 5,
    PHOTON_BLAST_COUNT = 6,
};

#endif
