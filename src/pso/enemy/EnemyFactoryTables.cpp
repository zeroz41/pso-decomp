#include "pso/enemy/EnemyFactoryTables.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/enemy/bringer/TObjEneDf2Bringer.h"
#include "pso/enemy/illgill/TObjEneIllGill.h"
#include "pso/enemy/stelth/TObjEneMe3Stelth.h"
#include "pso/enemy/morfos/TObjEneMorfos.h"
#include "pso/enemy/sorcerer/TObjEneRe4Sorcerer.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/npc/TObjNpcBringer.h"
#include "pso/npc/TObjNpcFemaleBase.h"
#include "pso/npc/TObjNpcFemaleChild.h"
#include "pso/npc/TObjNpcFemaleDwarf.h"
#include "pso/npc/TObjNpcFemaleFat.h"
#include "pso/npc/TObjNpcFemaleMacho.h"
#include "pso/npc/TObjNpcFemaleOld.h"
#include "pso/npc/TObjNpcFemaleTall.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/enemy/saver/SaverLifecycle.h"
#include "pso/enemy/dellbiter/TObjEneDellBiter.h"
#include "pso/enemy/dolmolm/TObjEneDolmOlm.h"
#include "pso/enemy/merilllia/TObjEneMerillLia.h"
#include "pso/enemy/recon/TObjEneRecobox.h"
#include "pso/quest/TQuestListChallenge.h"
#include "pso/npc/TObjNpcAHM01.h"
#include "pso/npc/TObjNpcARM00.h"
#include "pso/npc/TObjNpcConnoisseur.h"
#include "pso/npc/TObjNpcGovernorBase.h"
#include "pso/npc/TObjNpcHFW00.h"
#include "pso/npc/TObjNpcHFW01.h"
#include "pso/npc/TObjNpcHHM00.h"
#include "pso/npc/TObjNpcHRM00.h"
#include "pso/npc/TObjNpcHRM01.h"
#include "pso/npc/TObjNpcHosa.h"
#include "pso/npc/TObjNpcKenkyu.h"
#include "pso/npc/TObjNpcKenkyu2.h"
#include "pso/npc/TObjNpcMaleChild.h"
#include "pso/npc/TObjNpcMaleDwarf.h"
#include "pso/npc/TObjNpcMaleFat.h"
#include "pso/npc/TObjNpcMaleMacho.h"
#include "pso/npc/TObjNpcMaleOld.h"
#include "pso/npc/TObjNpcNFM01.h"
#include "pso/npc/TObjNpcNFW00.h"
#include "pso/npc/TObjNpcNFW01.h"
#include "pso/npc/TObjNpcNHW00.h"
#include "pso/npc/TObjNpcNHW01.h"
#include "pso/npc/TObjNpcNurseBase.h"
#include "pso/npc/TObjNpcSecretaryBase.h"
#include "pso/npc/TObjNpcSoldierBase.h"
#include "pso/ui/frontend/TAdSelectTxtSubGC.h"
#include "pso/npc/TObjNpcMaleBase.h"
#include "pso/npc/TObjNpcMaleTall.h"
#include "pso/npc/TObjNpcNFM00.h"
#include "pso/npc/TObjNpcLappy.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/TObjNpcSoldierMacho.h"
#include "pso/npc/TObjNpcARW00.h"
#include "pso/npc/TObjNpcExpertBase.h"
#include "pso/npc/TObjNpcHosa2.h"
#include "pso/npc/TObjNpcKenkyuW.h"
#include "pso/npc/TObjNpcSoutokufu.h"
#include "pso/enemy/epsilon/TObjEneEpsilonBody.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/enemy/balclaw/TObjEneBalClawBody.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/npc/TObjNpcMoja.h"
#include "pso/npc/TObjNpcNgcBase.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/enemy/beast/TObjEneBeast.h"
#include "pso/enemy/fly/TObjEneBm3FlyNest.h"
#include "pso/enemy/gibon/TObjEneBm5GibonU.h"
#include "pso/enemy/wolf/TObjEneBm5Wolf.h"
#include "pso/enemy/mericarol/TObjEneBm9Mericarol.h"
#include "pso/enemy/darkgunner/TObjEneDarkGunCenter.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/enemy/gibbles/TObjEneGibbles.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin.h"
#include "pso/enemy/canadin/TObjEneMe1CanadinLeader.h"
#include "pso/enemy/gigue/TObjEneMe1GiGue.h"
#include "pso/enemy/moja/TObjEneMoja.h"
#include "pso/enemy/nanodrago/TObjEneNanoDrago.h"
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/enemy/shark/TObjEneShark.h"
#include "pso/enemy/dubchik/TOCtrlDubchik.h"
#include "pso/enemy/dubchik/TObjEneDubchik.h"
#include "pso/enemy/darkgunner/TObjEneDarkGunner.h"
#include "pso/npc/TObjNpcCloakroomBase.h"
#include "pso/object/ambient/TObjGrass.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/deldepth/TObjEneDelDepth.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/enemy/slime/TObjEneSlime.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaMirage.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"

extern "C" {

EnemyFactoryEntry enemy_factories_floor_00[40] = {
    { ENEMY_TYPE_NPC_FEMALE_BASE, TObjNpcFemaleBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_CHILD, TObjNpcFemaleChild::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_DWARF, TObjNpcFemaleDwarf::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_FAT, TObjNpcFemaleFat::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_MACHO, TObjNpcFemaleMacho::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_OLD, TObjNpcFemaleOld::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_TALL, TObjNpcFemaleTall::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_BASE, TObjNpcMaleBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_CHILD, TObjNpcMaleChild::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_DWARF, TObjNpcMaleDwarf::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_FAT, TObjNpcMaleFat::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_MACHO, TObjNpcMaleMacho::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_OLD, TObjNpcMaleOld::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_TALL, TObjNpcMaleTall::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_CONNOISSEUR, TObjNpcConnoisseur::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SOLDIER_BASE, TObjNpcSoldierBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SOLDIER_MACHO, TObjNpcSoldierMacho::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_GOVERNOR_BASE, TObjNpcGovernorBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_CLOAKROOM_BASE, TObjNpcCloakroomBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_EXPERT_BASE, TObjNpcExpertBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NURSE_BASE, TObjNpcNurseBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SECRETARY_BASE, TObjNpcSecretaryBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HHM00, TObjNpcHHM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NHW00, TObjNpcNHW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HRM00, TObjNpcHRM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ARM00, TObjNpcARM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ARW00, TObjNpcARW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HFW00, TObjNpcHFW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFM00, TObjNpcNFM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFW00, TObjNpcNFW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NHW01, TObjNpcNHW01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_AHM01, TObjNpcAHM01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HRM01, TObjNpcHRM01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HFW01, TObjNpcHFW01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFM01, TObjNpcNFM01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFW01, TObjNpcNFW01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KENKYU, TObjNpcKenkyu::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SOUTOKUFU, TObjNpcSoutokufu::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_01[8] = {
    { ENEMY_TYPE_BOOMA, TObjEneBeast::create, 250000.0f, 0 },
    { ENEMY_TYPE_RAG_RAPPY, TObjEneLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_MONEST, TObjEneBm3FlyNest::create, 250000.0f, 30 },
    { ENEMY_TYPE_SAVAGE_WOLF, TObjEneBm5Wolf::create, 250000.0f, 0 },
    { ENEMY_TYPE_BOOMA, TObjEneBeast::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LAPPY, TObjNpcLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_02[9] = {
    { ENEMY_TYPE_HILDEBEAR, TObjEneMoja::create, 250000.0f, 0 },
    { ENEMY_TYPE_RAG_RAPPY, TObjEneLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_MONEST, TObjEneBm3FlyNest::create, 250000.0f, 30 },
    { ENEMY_TYPE_SAVAGE_WOLF, TObjEneBm5Wolf::create, 250000.0f, 0 },
    { ENEMY_TYPE_BOOMA, TObjEneBeast::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LAPPY, TObjNpcLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MOJA, TObjNpcMoja::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_03[7] = {
    { ENEMY_TYPE_GRASS_ASSASSIN, TObjGrass::create, 250000.0f, 0 },
    { ENEMY_TYPE_POISON_LILY, TObjEneRe2Flower::create, 250000.0f, 0 },
    { ENEMY_TYPE_NANO_DRAGON, TObjEneNanoDrago::create, 250000.0f, 0 },
    { ENEMY_TYPE_EVIL_SHARK, TObjEneShark::create, 250000.0f, 0 },
    { ENEMY_TYPE_PAN_ARMS, TObjEnePanarms::create, 250000.0f, 2 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_04[7] = {
    { ENEMY_TYPE_GRASS_ASSASSIN, TObjGrass::create, 250000.0f, 0 },
    { ENEMY_TYPE_POISON_LILY, TObjEneRe2Flower::create, 250000.0f, 0 },
    { ENEMY_TYPE_NANO_DRAGON, TObjEneNanoDrago::create, 250000.0f, 0 },
    { ENEMY_TYPE_EVIL_SHARK, TObjEneShark::create, 250000.0f, 0 },
    { ENEMY_TYPE_POFUILLY_SLIME, TObjEneSlime::create, 250000.0f, 4 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_05[8] = {
    { ENEMY_TYPE_POISON_LILY, TObjEneRe2Flower::create, 250000.0f, 0 },
    { ENEMY_TYPE_NANO_DRAGON, TObjEneNanoDrago::create, 250000.0f, 0 },
    { ENEMY_TYPE_EVIL_SHARK, TObjEneShark::create, 250000.0f, 0 },
    { ENEMY_TYPE_POFUILLY_SLIME, TObjEneSlime::create, 250000.0f, 4 },
    { ENEMY_TYPE_PAN_ARMS, TObjEnePanarms::create, 250000.0f, 2 },
    { ENEMY_TYPE_NPC_CLOAKROOM_BASE, TObjNpcCloakroomBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floors_06_07[8] = {
    { ENEMY_TYPE_DUBCHIC, TObjEneDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_GARANZ, TObjEneGyaranzo::create, 250000.0f, 0 },
    { ENEMY_TYPE_SINOW_BEAT, TObjEneMe3ShinowaMirage::create_real, 250000.0f, 4 },
    { ENEMY_TYPE_CANADINE, TObjEneMe1Canadin::create, 250000.0f, 0 },
    { ENEMY_TYPE_CANANE, TObjEneMe1CanadinLeader::create, 250000.0f, 8 },
    { ENEMY_TYPE_DUBCHIC_CONTROL, TOCtrlDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_08[8] = {
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_SORCERER, TObjEneRe4Sorcerer::create, 250000.0f, 2 },
    { ENEMY_TYPE_DARK_BELRA, TObjEneRe7Berura::create, 250000.0f, 0 },
    { ENEMY_TYPE_DIMENIAN, TObjEneDimedian::create, 250000.0f, 0 },
    { ENEMY_TYPE_BULCLAW, TObjEneBalClawBody::create, 250000.0f, 4 },
    { ENEMY_TYPE_CLAW, TObjEneBalClawClaw::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_09[10] = {
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_DARK_GUNNER, TObjEneDarkGunner::create, 250000.0f, 0 },
    { ENEMY_TYPE_DARK_GUN_CENTER, TObjEneDarkGunCenter::create, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_BRINGER, TObjEneDf2Bringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_DIMENIAN, TObjEneDimedian::create, 250000.0f, 0 },
    { ENEMY_TYPE_BULCLAW, TObjEneBalClawBody::create, 250000.0f, 4 },
    { ENEMY_TYPE_CLAW, TObjEneBalClawClaw::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_BRINGER, TObjNpcBringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_10[11] = {
    { ENEMY_TYPE_CHAOS_SORCERER, TObjEneRe4Sorcerer::create, 250000.0f, 2 },
    { ENEMY_TYPE_DARK_GUNNER, TObjEneDarkGunner::create, 250000.0f, 0 },
    { ENEMY_TYPE_DARK_GUN_CENTER, TObjEneDarkGunCenter::create, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_BRINGER, TObjEneDf2Bringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_DARK_BELRA, TObjEneRe7Berura::create, 250000.0f, 0 },
    { ENEMY_TYPE_DIMENIAN, TObjEneDimedian::create, 250000.0f, 0 },
    { ENEMY_TYPE_BULCLAW, TObjEneBalClawBody::create, 250000.0f, 4 },
    { ENEMY_TYPE_CLAW, TObjEneBalClawClaw::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_BRINGER, TObjNpcBringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_11[3] = {
    { 0x00C0, TBoss1Dragon::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_12[3] = {
    { ENEMY_TYPE_DE_ROL_LE, TBoss2DeRolLe::create, 250000.0f, 19 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_13[8] = {
    { ENEMY_TYPE_VOL_OPT, TBoss3Volopt::create, 250000.0f, 35 },
    { ENEMY_TYPE_VOL_OPT_P01, TBoss3VoloptP01::create, 250000.0f, 0 },
    { ENEMY_TYPE_VOL_OPT_CORE, TBoss3VoloptCore::create, 250000.0f, 0 },
    { ENEMY_TYPE_VOL_OPT_P02, TBoss3VoloptP02::create, 250000.0f, 0 },
    { ENEMY_TYPE_VOL_OPT_MONITOR, TBoss3VoloptMonitor::create, 250000.0f, 0 },
    { ENEMY_TYPE_VOL_OPT_HIRAISIN, TBoss3VoloptHiraisin::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_14[3] = {
    { ENEMY_TYPE_DARK_FALZ, TBoss4DarkFalz::create, 250000.0f, 512 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_31[3] = {
    { ENEMY_TYPE_OLGA_FLOW, TBoss6PlotFalz::create, 250000.0f, 512 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_32[3] = {
    { ENEMY_TYPE_BARBA_RAY, TBoss7DeRolLeC::create, 250000.0f, 47 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_33[3] = {
    { ENEMY_TYPE_GOL_DRAGON, TBoss8Dragon::create, 250000.0f, 5 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_15[3] = {
    { ENEMY_TYPE_NPC_MALE_BASE, TObjNpcMaleBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_16[8] = {
    { ENEMY_TYPE_HILDEBEAR, TObjEneMoja::create, 250000.0f, 0 },
    { ENEMY_TYPE_EVIL_SHARK, TObjEneShark::create, 250000.0f, 0 },
    { ENEMY_TYPE_GRASS_ASSASSIN, TObjGrass::create, 250000.0f, 0 },
    { ENEMY_TYPE_SINOW_BEAT, TObjEneMe3ShinowaMirage::create_real, 250000.0f, 4 },
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_BRINGER, TObjEneDf2Bringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_17[8] = {
    { ENEMY_TYPE_HILDEBEAR, TObjEneMoja::create, 250000.0f, 0 },
    { ENEMY_TYPE_EVIL_SHARK, TObjEneShark::create, 250000.0f, 0 },
    { ENEMY_TYPE_GRASS_ASSASSIN, TObjGrass::create, 250000.0f, 0 },
    { ENEMY_TYPE_SINOW_BEAT, TObjEneMe3ShinowaMirage::create_real, 250000.0f, 4 },
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_BRINGER, TObjEneDf2Bringer::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_18[39] = {
    { ENEMY_TYPE_NPC_FEMALE_DWARF, TObjNpcFemaleDwarf::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_FEMALE_OLD, TObjNpcFemaleOld::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_CHILD, TObjNpcMaleChild::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_FAT, TObjNpcMaleFat::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_OLD, TObjNpcMaleOld::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MALE_TALL, TObjNpcMaleTall::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_CONNOISSEUR, TObjNpcConnoisseur::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SOLDIER_BASE, TObjNpcSoldierBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_GOVERNOR_BASE, TObjNpcGovernorBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_CLOAKROOM_BASE, TObjNpcCloakroomBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NURSE_BASE, TObjNpcNurseBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SECRETARY_BASE, TObjNpcSecretaryBase::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_MICHEL_T, TObjNpcNgcBase::create_michel_t, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KAREN_T, TObjNpcNgcBase::create_karen_t, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ARM00, TObjNpcARM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ARW00, TObjNpcARW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HFW00, TObjNpcHFW00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFM00, TObjNpcNFM00::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LEO_W, TObjNpcNgcBase::create_leo_w, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_PAGANINI_T, TObjNpcNgcBase::create_paganini_t, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_DELTA_W, TObjNpcNgcBase::create_delta_w, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NFM01, TObjNpcNFM01::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NOL_T, TObjNpcNgcBase::create_nol_t, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KENKYU, TObjNpcKenkyu::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_SOUTOKUFU, TObjNpcSoutokufu::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HOSA, TObjNpcHosa::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KENKYU_W, TObjNpcKenkyuW::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_HOSA2, TObjNpcHosa2::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KENKYU2, TObjNpcKenkyu2::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ELLY_T, TObjNpcNgcBase::create_elly_t, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCCHILD, TObjNpcNgcBase::create_ncchild, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCWOMAN, TObjNpcNgcBase::create_ncwoman, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCMAN, TObjNpcNgcBase::create_ncman, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_GUNSINEI, TObjNpcNgcBase::create_gunsinei, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCTRUNK, TObjNpcNgcBase::create_nctrunk, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCTRUNK2, TObjNpcNgcBase::create_nctrunk2, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_KENKYU_W2, TObjNpcNgcBase::create_kenkyuw2, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_21[8] = {
    { ENEMY_TYPE_DUBCHIC_CONTROL, TOCtrlDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_DUBCHIC, TObjEneDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_GARANZ, TObjEneGyaranzo::create, 250000.0f, 0 },
    { ENEMY_TYPE_SAVAGE_WOLF, TObjEneBm5Wolf::create, 250000.0f, 0 },
    { ENEMY_TYPE_PAN_ARMS, TObjEnePanarms::create, 250000.0f, 2 },
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_22[8] = {
    { ENEMY_TYPE_DUBCHIC_CONTROL, TOCtrlDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_DUBCHIC, TObjEneDubchik::create, 250000.0f, 0 },
    { ENEMY_TYPE_SAVAGE_WOLF, TObjEneBm5Wolf::create, 250000.0f, 0 },
    { ENEMY_TYPE_PAN_ARMS, TObjEnePanarms::create, 250000.0f, 2 },
    { ENEMY_TYPE_DELSABER, create_ene_saver, 250000.0f, 0 },
    { ENEMY_TYPE_CHAOS_SORCERER, TObjEneRe4Sorcerer::create, 250000.0f, 2 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floors_19_20[9] = {
    { ENEMY_TYPE_RAG_RAPPY, TObjEneLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_HILDEBEAR, TObjEneMoja::create, 250000.0f, 0 },
    { ENEMY_TYPE_GRASS_ASSASSIN, TObjGrass::create, 250000.0f, 0 },
    { ENEMY_TYPE_POISON_LILY, TObjEneRe2Flower::create, 250000.0f, 0 },
    { ENEMY_TYPE_MONEST, TObjEneBm3FlyNest::create, 250000.0f, 30 },
    { ENEMY_TYPE_DIMENIAN, TObjEneDimedian::create, 250000.0f, 0 },
    { ENEMY_TYPE_DARK_BELRA, TObjEneRe7Berura::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floors_23_24_25_26_27[12] = {
    { ENEMY_TYPE_SINOW_BERILL, TObjEneMe3Stelth::create_real, 250000.0f, 4 },
    { ENEMY_TYPE_MERILLIA, TObjEneMerillLia::create, 250000.0f, 0 },
    { ENEMY_TYPE_MERICAROL, TObjEneBm9Mericarol::create, 250000.0f, 0 },
    { ENEMY_TYPE_UL_GIBBON, TObjEneBm5GibonU::create, 250000.0f, 0 },
    { ENEMY_TYPE_GIBBLES, TObjEneGibbles::create, 250000.0f, 0 },
    { ENEMY_TYPE_GEE, TObjEneMe1Gee::create, 250000.0f, 0 },
    { ENEMY_TYPE_GI_GUE, TObjEneMe1GiGue::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_DELTA_W, TObjNpcNgcBase::create_delta_w, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCTRUNK, TObjNpcNgcBase::create_nctrunk, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LAPPY, TObjNpcLappy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_34[9] = {
    { ENEMY_TYPE_DOLMOLM, TObjEneDolmOlm::create, 250000.0f, 0 },
    { ENEMY_TYPE_RECOBOX, TObjEneRecobox::create, 250000.0f, 0 },
    { ENEMY_TYPE_MERILLIA, TObjEneMerillLia::create, 250000.0f, 0 },
    { ENEMY_TYPE_UL_GIBBON, TObjEneBm5GibonU::create, 250000.0f, 0 },
    { ENEMY_TYPE_GEE, TObjEneMe1Gee::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_NCTRUNK, TObjNpcNgcBase::create_nctrunk, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LAPPY, TObjNpcLappy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_35[11] = {
    { ENEMY_TYPE_MERICAROL, TObjEneBm9Mericarol::create, 250000.0f, 0 },
    { ENEMY_TYPE_GIBBLES, TObjEneGibbles::create, 250000.0f, 0 },
    { ENEMY_TYPE_GI_GUE, TObjEneMe1GiGue::create, 250000.0f, 0 },
    { ENEMY_TYPE_RECOBOX, TObjEneRecobox::create, 250000.0f, 0 },
    { ENEMY_TYPE_DELBITER, TObjEneDellBiter::create, 250000.0f, 0 },
    { 0x00E0, create_TObjEneEpsilonBody, 250000.0f, 4 },
    { ENEMY_TYPE_POISON_LILY, TObjEneRe2Flower::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_DELTA_W, TObjNpcNgcBase::create_delta_w, 250000.0f, 0 },
    { ENEMY_TYPE_ILL_GILL, TObjEneIllGill::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floors_28_29[9] = {
    { ENEMY_TYPE_DOLMOLM, TObjEneDolmOlm::create, 250000.0f, 0 },
    { ENEMY_TYPE_MORFOS, TObjEneMorfos::create, 250000.0f, 0 },
    { ENEMY_TYPE_RECOBOX, TObjEneRecobox::create, 250000.0f, 0 },
    { 0x00E0, TObjEneMe3SinowZoa::create_real, 250000.0f, 0 },
    { ENEMY_TYPE_DELDEPTH, TObjEneDelDepth::create, 250000.0f, 0 },
    { ENEMY_TYPE_DELBITER, TObjEneDellBiter::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_LEO_W, TObjNpcNgcBase::create_leo_w, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

EnemyFactoryEntry enemy_factories_floor_30[3] = {
    { 0x00C0, TBoss5Gryphon::create, 250000.0f, 0 },
    { ENEMY_TYPE_NPC_ENEMY, TObjNpcEnemy::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};
}
EnemyFactoryEntry *enemy_factory_area_table[AREA_COUNT] = {
    enemy_factories_floor_00,
    enemy_factories_floor_01,
    enemy_factories_floor_02,
    enemy_factories_floor_03,
    enemy_factories_floor_04,
    enemy_factories_floor_05,
    enemy_factories_floors_06_07,
    enemy_factories_floors_06_07,
    enemy_factories_floor_08,
    enemy_factories_floor_09,
    enemy_factories_floor_10,
    enemy_factories_floor_11,
    enemy_factories_floor_12,
    enemy_factories_floor_13,
    enemy_factories_floor_14,
    enemy_factories_floor_15,
    enemy_factories_floor_16,
    enemy_factories_floor_17,
    enemy_factories_floor_18,
    enemy_factories_floors_19_20,
    enemy_factories_floors_19_20,
    enemy_factories_floor_21,
    enemy_factories_floor_22,
    enemy_factories_floors_23_24_25_26_27,
    enemy_factories_floors_23_24_25_26_27,
    enemy_factories_floors_23_24_25_26_27,
    enemy_factories_floors_23_24_25_26_27,
    enemy_factories_floors_23_24_25_26_27,
    enemy_factories_floors_28_29,
    enemy_factories_floors_28_29,
    enemy_factories_floor_30,
    enemy_factories_floor_31,
    enemy_factories_floor_32,
    enemy_factories_floor_33,
    enemy_factories_floor_34,
    enemy_factories_floor_35,
};
