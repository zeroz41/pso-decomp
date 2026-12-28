#include "pso/enemy/nanodrago/TObjEneNanoDrago.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/boss/dragon/TBoss1DragonDemo.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/boss/goldragon/TBoss8DragonLeaderPart.h"
#include "pso/enemy/saver/TObjEneSaver.h"
#include "pso/enemy/darkgunner/TObjEneDarkGunCenter.h"
#include "pso/enemy/darkgunner/TObjEneDarkGunner.h"
#include "pso/enemy/EnemyStateSync.h"
#include "pso/network/TGameProtocol.h"
#include "pso/npc/TObjNpcFemale.h"
#include "pso/npc/TObjNpcForce.h"
#include "pso/npc/TObjNpcMale.h"
#include "pso/enemy/dubchik/TObjEneDubchik.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin.h"
#include "pso/npc/ChaoNpcSpawn.h"
#include "pso/npc/NightsNpcResource.h"
#include "pso/system/byteswap.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/enemy/stelth/TObjEneMe3Stelth.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/map/FloorArea.h"

#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"

#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/enemy/balclaw/TObjEneBalClaw.h"
#include "pso/enemy/balclaw/TObjEneBalClawBody.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/enemy/beast/TObjEneBeast.h"
#include "pso/enemy/fly/TObjEneBm3FlyNest.h"
#include "pso/enemy/gibon/TObjEneBm5GibonU.h"
#include "pso/enemy/wolf/TObjEneBm5Wolf.h"
#include "pso/enemy/mericarol/TObjEneBm9Mericarol.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/deldepth/TObjEneDelDepth.h"
#include "pso/enemy/dellbiter/TObjEneDellBiter.h"
#include "pso/enemy/bringer/TObjEneDf2Bringer.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/enemy/dolmolm/TObjEneDolmOlm.h"
#include "pso/enemy/epsilon/TObjEneEpsilonGuard.h"
#include "pso/enemy/gibbles/TObjEneGibbles.h"
#include "pso/enemy/illgill/TObjEneIllGill.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/enemy/gigue/TObjEneMe1GiGue.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaMirage.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/merilllia/TObjEneMerillLia.h"
#include "pso/enemy/moja/TObjEneMoja.h"
#include "pso/enemy/morfos/TObjEneMorfos.h"
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/enemy/sorcerer/TObjEneRe4Sorcerer.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/enemy/recon/TObjEneRecobox.h"
#include "pso/enemy/shark/TObjEneShark.h"
#include "pso/enemy/slime/TObjEneSlime.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/dubchik/TOCtrlDubchik.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/npc/TObjNpcAHM01.h"
#include "pso/npc/TObjNpcARM00.h"
#include "pso/npc/TObjNpcARW00.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/npc/TObjNpcCloakroomBase.h"
#include "pso/npc/TObjNpcConnoisseur.h"
#include "pso/npc/TObjNpcExpertBase.h"
#include "pso/npc/TObjNpcFemaleBase.h"
#include "pso/npc/TObjNpcFemaleChild.h"
#include "pso/npc/TObjNpcFemaleDwarf.h"
#include "pso/npc/TObjNpcFemaleFat.h"
#include "pso/npc/TObjNpcFemaleMacho.h"
#include "pso/npc/TObjNpcFemaleOld.h"
#include "pso/npc/TObjNpcFemaleTall.h"
#include "pso/npc/TObjNpcGovernorBase.h"
#include "pso/npc/TObjNpcHFW00.h"
#include "pso/npc/TObjNpcHFW01.h"
#include "pso/npc/TObjNpcHHM00.h"
#include "pso/npc/TObjNpcHRM00.h"
#include "pso/npc/TObjNpcHRM01.h"
#include "pso/npc/TObjNpcHosa.h"
#include "pso/npc/TObjNpcHosa2.h"
#include "pso/npc/TObjNpcKenkyu.h"
#include "pso/npc/TObjNpcKenkyu2.h"
#include "pso/npc/TObjNpcKenkyuW.h"
#include "pso/npc/TObjNpcMaleBase.h"
#include "pso/npc/TObjNpcMaleChild.h"
#include "pso/npc/TObjNpcMaleDwarf.h"
#include "pso/npc/TObjNpcMaleFat.h"
#include "pso/npc/TObjNpcMaleMacho.h"
#include "pso/npc/TObjNpcMaleOld.h"
#include "pso/npc/TObjNpcMaleTall.h"
#include "pso/npc/TObjNpcNFM00.h"
#include "pso/npc/TObjNpcNFM01.h"
#include "pso/npc/TObjNpcNFW00.h"
#include "pso/npc/TObjNpcNFW01.h"
#include "pso/npc/TObjNpcNHW00.h"
#include "pso/npc/TObjNpcNHW01.h"
#include "pso/npc/TObjNpcNgcBase.h"
#include "pso/npc/TObjNpcNurseBase.h"
#include "pso/npc/TObjNpcSecretaryBase.h"
#include "pso/npc/TObjNpcSoldierBase.h"
#include "pso/npc/TObjNpcSoldierMacho.h"
#include "pso/npc/TObjNpcSoutokufu.h"
#include "pso/object/ambient/TObjCGrass.h"
#include "pso/object/ambient/TObjGrass.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/LegacyEnemyKill.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/EnemyFactoryTables.h"
#include "pso/npc/TObjNpcBringer.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/quest/TQuestListChallenge.h"
#include "pso/ui/frontend/TAdSelectTxtSubGC.h"
#include "pso/npc/TObjNpcLappy.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/enemy/epsilon/TObjEneEpsilonBody.h"
#include "pso/npc/TObjNpcMoja.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/enemy/canadin/TObjEneMe1CanadinLeader.h"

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

s32 load_current_floor_resources(void) {
    return load_floor_resources(get_current_floor_area());
}

void unload_current_floor_resources(void) {
    unload_floor_resources(get_current_floor_area());
}

s32 load_floor_resources(s32 area) {
    FloorResourceCallbacks *p = floor_resource_callback_tables[area];
    void (*fn)();
    if (p == 0) {
        return 1;
    }
    while ((fn = p->load) != 0) {
        if (is_load_reset_pending()) {
            return 0;
        }
        fn();
        p++;
    }
    return 1;
}

void unload_floor_resources(s32 area) {
    FloorResourceCallbacks *p = floor_resource_callback_tables[area];
    s32 n;
    s32 i;
    if (p != 0) {
        n = 0;
        while (p->unload != 0) {
            p++;
            n++;
        }
        for (i = 0; i < n; i++) {
            void (*fn)() = p[-1].unload;
            p--;
            fn();
        }
    }
}

extern "C" {

FloorResourceCallbacks floor_resource_callbacks_selector_00[43] = {
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcFemaleBase::load_shared_resource, TObjNpcFemaleBase::free_static_data },
    { TObjNpcFemaleChild::load_shared_resource, TObjNpcFemaleChild::release_static_instance },
    { TObjNpcFemaleDwarf::load_static_resource, TObjNpcFemaleDwarf::unload_static_data },
    { TObjNpcFemaleFat::load_static_resource, TObjNpcFemaleFat::free_static_model },
    { TObjNpcFemaleMacho::load_resources, TObjNpcFemaleMacho::close_dialog_window },
    { TObjNpcFemaleOld::load_resource_instance, TObjNpcFemaleOld::destroy_static_instance },
    { TObjNpcFemaleTall::load_resource_instance, TObjNpcFemaleTall::destroy_instance },
    { TObjNpcMaleBase::load_shared_resource, TObjNpcMaleBase::free_static_data },
    { TObjNpcMaleChild::load_shared_resource, TObjNpcMaleChild::release_static_instance },
    { TObjNpcMaleDwarf::load_shared_resource, TObjNpcMaleDwarf::unload_static_data },
    { TObjNpcMaleFat::load_static_resource, TObjNpcMaleFat::free_static_model },
    { TObjNpcMaleMacho::load_static_resource, TObjNpcMaleMacho::close_dialog_window },
    { TObjNpcMaleOld::load_resource_instance, TObjNpcMaleOld::destroy_static_instance },
    { TObjNpcMaleTall::load_resource_instance, TObjNpcMaleTall::destroy_instance },
    { TObjNpcConnoisseur::load_section_motion, TObjNpcConnoisseur::destroy_instance },
    { TObjNpcSoldierBase::load_shared_resource, TObjNpcSoldierBase::release_static_instance },
    { TObjNpcSoldierMacho::load_shared_resource, TObjNpcSoldierMacho::unload_static_data },
    { TObjNpcGovernorBase::load_shared_resource, TObjNpcGovernorBase::free_shared_data },
    { TObjNpcCloakroomBase::load_shared_resource, TObjNpcCloakroomBase::destroy_static_instance },
    { TObjNpcExpertBase::load_shared_resource, TObjNpcExpertBase::free_shared_data },
    { TObjNpcNurseBase::load_shared_data, TObjNpcNurseBase::free_shared_data },
    { TObjNpcSecretaryBase::load_static_data, TObjNpcSecretaryBase::free_static_data },
    { TObjNpcHHM00::load_resources, TObjNpcHHM00::free_resources },
    { TObjNpcNHW00::load_resources, TObjNpcNHW00::free_static_resources },
    { TObjNpcHRM00::load_resources, TObjNpcHRM00::destroy_resources },
    { TObjNpcARM00::load_resources, TObjNpcARM00::free_resources },
    { TObjNpcARW00::load_resources, TObjNpcARW00::free_resources },
    { TObjNpcHFW00::load_resources, TObjNpcHFW00::free_resources },
    { TObjNpcNFM00::load_assets, TObjNpcNFM00::free_resources },
    { TObjNpcNFW00::load_assets, TObjNpcNFW00::free_resources },
    { TObjNpcNHW01::load_resources, TObjNpcNHW01::free_resources },
    { TObjNpcAHM01::load_resources, TObjNpcAHM01::free_resources },
    { TObjNpcHRM01::load_resources, TObjNpcHRM01::free_shared_objects },
    { TObjNpcHFW01::load_resources, TObjNpcHFW01::free_static_resources },
    { TObjNpcNFM01::load_resources, TObjNpcNFM01::free_resources },
    { TObjNpcNFW01::load_resources, TObjNpcNFW01::free_resources },
    { TObjNpcKenkyu::load_shared_resource, TObjNpcKenkyu::free_static_model },
    { TObjNpcSoutokufu::load_shared_resource, TObjNpcSoutokufu::close_dialog_window },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_01[8] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneBeast::load_resources, free_beast_resources },
    { TObjEneLappy::load_resources, TObjEneLappy::free_resources },
    { TObjEneBm3FlyNest::load_resources, TObjEneBm3FlyNest::free_fly },
    { TObjEneBm5Wolf::load_resources, TObjEneBm5Wolf::free_resources },
    { load_and_spawn_chao_npc, TPlyPhotonChair::free_instance },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_02[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneMoja::load_resources, TObjEneMoja::free_resources },
    { TObjEneLappy::load_resources, TObjEneLappy::free_resources },
    { TObjEneBm3FlyNest::load_resources, TObjEneBm3FlyNest::free_fly },
    { TObjEneBm5Wolf::load_resources, TObjEneBm5Wolf::free_resources },
    { TObjEneBeast::load_resources, free_beast_resources },
    { load_and_spawn_chao_npc, TPlyPhotonChair::free_instance },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_03[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjGrass::load_resources, TObjGrass::destroy_all },
    { TObjCGrass::load_resources, TObjCGrass::free_resources },
    { load_re2_flower_resources, TObjEneRe2Flower::destroy_instance },
    { TObjEneNanoDrago::load_resources, TObjEneNanoDrago::free_resources },
    { TObjEneShark::load_resources, TObjEneShark::free_resources },
    { TObjEnePanarms::load_and_spawn_npc, TObjEnePanarms::free_data },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_04[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjGrass::load_resources, TObjGrass::destroy_all },
    { TObjCGrass::load_resources, TObjCGrass::free_resources },
    { load_re2_flower_resources, TObjEneRe2Flower::destroy_instance },
    { TObjEneNanoDrago::load_resources, TObjEneNanoDrago::free_resources },
    { TObjEneShark::load_resources, TObjEneShark::free_resources },
    { TObjEneSlime::spawn_pair, TObjEneSlime::free_instance },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_05[12] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { load_re2_flower_resources, TObjEneRe2Flower::destroy_instance },
    { TObjEneNanoDrago::load_resources, TObjEneNanoDrago::free_resources },
    { TObjEneShark::load_resources, TObjEneShark::free_resources },
    { TObjEneSlime::spawn_pair, TObjEneSlime::free_instance },
    { TObjEnePanarms::load_and_spawn_npc, TObjEnePanarms::free_data },
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcCloakroomBase::load_shared_resource, TObjNpcCloakroomBase::destroy_static_instance },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selectors_06_07[9] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneDubchik::load_resources, TObjEneDubchik::free_resources },
    { TObjEneGyaranzo::load_resources, TObjEneGyaranzo::free_static_instances },
    { load_shinowa_mirage_resources, TObjEneMe3ShinowaMirage::free_shared_resources },
    { TObjEneMe1Canadin::load_resources, TObjEneMe1Canadin::free_resources },
    { TOCtrlDubchik::load_shared_resource, TOCtrlDubchik::destroy_instance },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_08[11] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { TObjEneRe4Sorcerer::load_resources, TObjEneRe4Sorcerer::free_bits },
    { TObjEneRe7Berura::load_static_resources, TObjEneRe7Berura::destroy_children },
    { TObjEneDimedian::load_resources, TObjEneDimedian::free_resources },
    { TObjEneBalClaw::load_resources, TObjEneBalClaw::free_resources },
    { TObjEneBalClawBody::load_resources, TObjEneBalClawBody::free_resources },
    { TObjEneBalClawClaw::load_resources, TObjEneBalClawClaw::free_resources },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_09[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { load_darkgunner_effect_resources, TObjEneDarkGunner::cleanup_effects },
    { TObjEneDarkGunCenter::load_resources, TObjEneDarkGunCenter::free_resources },
    { TObjEneDf2Bringer::load_resources, TObjEneDf2Bringer::free_resources },
    { TObjEneDimedian::load_resources, TObjEneDimedian::free_resources },
    { TObjEneBalClaw::load_resources, TObjEneBalClaw::free_resources },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_10[11] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneRe4Sorcerer::load_resources, TObjEneRe4Sorcerer::free_bits },
    { load_darkgunner_effect_resources, TObjEneDarkGunner::cleanup_effects },
    { TObjEneDarkGunCenter::load_resources, TObjEneDarkGunCenter::free_resources },
    { TObjEneDf2Bringer::load_resources, TObjEneDf2Bringer::free_resources },
    { TObjEneRe7Berura::load_static_resources, TObjEneRe7Berura::destroy_children },
    { TObjEneDimedian::load_resources, TObjEneDimedian::free_resources },
    { TObjEneBalClaw::load_resources, TObjEneBalClaw::free_resources },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_11[6] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TBoss1DragonDemo::load_assets, TBoss1DragonDemo::free_assets },
    { TBoss1Dragon::load_resources, TBoss1Dragon::free_resources },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_12[5] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TBoss2DeRolLe::load_resources, TBoss2DeRolLe::reset_parts },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_13[4] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TBoss3Volopt::load_resources, TBoss3Volopt::free_parts },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_14[2] = {
    { TBoss4DarkFalz::load_resources, TBoss4DarkFalz::cleanup_global },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_31[2] = {
    { TBoss6PlotFalz::load_resources, TBoss6PlotFalz::free_all },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_32[5] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TBoss7DeRolLeC::load_resources, TBoss7DeRolLeC::run_exit_callbacks },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_33[6] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { clear_boss8_dragon_leader_part, release_boss8_dragon_leader_part },
    { TBoss8Dragon::load_resources, TBoss8Dragon::free_static },
    { reset_camera_override, restore_cameras_if_overridden },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_15[1] = {
    { 0, 0 },
};
}

FloorResourceCallbacks floor_resource_callbacks_selector_16[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneMoja::load_resources, TObjEneMoja::free_resources },
    { TObjGrass::load_resources, TObjGrass::destroy_all },
    { TObjCGrass::load_resources, TObjCGrass::free_resources },
    { TObjEneShark::load_resources, TObjEneShark::free_resources },
    { load_shinowa_mirage_resources, TObjEneMe3ShinowaMirage::free_shared_resources },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { TObjEneDf2Bringer::load_resources, TObjEneDf2Bringer::free_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_17[10] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneMoja::load_resources, TObjEneMoja::free_resources },
    { TObjGrass::load_resources, TObjGrass::destroy_all },
    { TObjCGrass::load_resources, TObjCGrass::free_resources },
    { TObjEneShark::load_resources, TObjEneShark::free_resources },
    { load_shinowa_mirage_resources, TObjEneMe3ShinowaMirage::free_shared_resources },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { TObjEneDf2Bringer::load_resources, TObjEneDf2Bringer::free_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_18[29] = {
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcFemaleDwarf::load_static_resource, TObjNpcFemaleDwarf::unload_static_data },
    { TObjNpcFemaleOld::load_resource_instance, TObjNpcFemaleOld::destroy_static_instance },
    { TObjNpcMaleChild::load_shared_resource, TObjNpcMaleChild::release_static_instance },
    { TObjNpcMaleFat::load_static_resource, TObjNpcMaleFat::free_static_model },
    { TObjNpcMaleOld::load_resource_instance, TObjNpcMaleOld::destroy_static_instance },
    { TObjNpcMaleTall::load_resource_instance, TObjNpcMaleTall::destroy_instance },
    { TObjNpcConnoisseur::load_section_motion, TObjNpcConnoisseur::destroy_instance },
    { TObjNpcSoldierBase::load_shared_resource, TObjNpcSoldierBase::release_static_instance },
    { TObjNpcGovernorBase::load_shared_resource, TObjNpcGovernorBase::free_shared_data },
    { TObjNpcCloakroomBase::load_shared_resource, TObjNpcCloakroomBase::destroy_static_instance },
    { TObjNpcNurseBase::load_shared_data, TObjNpcNurseBase::free_shared_data },
    { TObjNpcSecretaryBase::load_static_data, TObjNpcSecretaryBase::free_static_data },
    { TObjNpcARM00::load_resources, TObjNpcARM00::free_resources },
    { TObjNpcARW00::load_resources, TObjNpcARW00::free_resources },
    { TObjNpcHFW00::load_resources, TObjNpcHFW00::free_resources },
    { TObjNpcNFM00::load_assets, TObjNpcNFM00::free_resources },
    { TObjNpcNFM01::load_resources, TObjNpcNFM01::free_resources },
    { TObjNpcKenkyu::load_shared_resource, TObjNpcKenkyu::free_static_model },
    { TObjNpcSoutokufu::load_shared_resource, TObjNpcSoutokufu::close_dialog_window },
    { TObjNpcHosa::load_static_resource, TObjNpcHosa::destroy_static_instance },
    { TObjNpcKenkyuW::load_resource_instance, TObjNpcKenkyuW::destroy_instance },
    { TObjNpcHosa2::load_shared_resource, TObjNpcHosa2::close_dialog_window },
    { TObjNpcKenkyu2::load_shared_resource, TObjNpcKenkyu2::free_static_model },
    { TObjNpcNgcBase::load_resources, TObjNpcNgcBase::free_shared_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_21[9] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneDubchik::load_resources, TObjEneDubchik::free_resources },
    { TOCtrlDubchik::load_shared_resource, TOCtrlDubchik::destroy_instance },
    { TObjEneGyaranzo::load_resources, TObjEneGyaranzo::free_static_instances },
    { TObjEneBm5Wolf::load_resources, TObjEneBm5Wolf::free_resources },
    { TObjEnePanarms::load_and_spawn_npc, TObjEnePanarms::free_data },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_22[9] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneDubchik::load_resources, TObjEneDubchik::free_resources },
    { TOCtrlDubchik::load_shared_resource, TOCtrlDubchik::destroy_instance },
    { TObjEneBm5Wolf::load_resources, TObjEneBm5Wolf::free_resources },
    { TObjEnePanarms::load_and_spawn_npc, TObjEnePanarms::free_data },
    { initialize_saver_resources, TObjEneSaver::free_resources },
    { TObjEneRe4Sorcerer::load_resources, TObjEneRe4Sorcerer::free_bits },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selectors_19_20[11] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneLappy::load_resources, TObjEneLappy::free_resources },
    { TObjEneMoja::load_resources, TObjEneMoja::free_resources },
    { TObjGrass::load_resources, TObjGrass::destroy_all },
    { TObjCGrass::load_resources, TObjCGrass::free_resources },
    { load_re2_flower_resources, TObjEneRe2Flower::destroy_instance },
    { TObjEneBm3FlyNest::load_resources, TObjEneBm3FlyNest::free_fly },
    { TObjEneDimedian::load_resources, TObjEneDimedian::free_resources },
    { TObjEneRe7Berura::load_static_resources, TObjEneRe7Berura::destroy_children },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selectors_23_24_25_26_27[16] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneMe3Stelth::load_shared_resources, TObjEneMe3Stelth::free_shared_resources },
    { TObjEneMerillLia::load_resources, TObjEneMerillLia::free_resources },
    { TObjEneBm9Mericarol::load_resources, TObjEneBm9Mericarol::free_shared_instances },
    { TObjEneBm5GibonU::load_resources, TObjEneBm5GibonU::release_static_resource },
    { TObjEneGibbles::load_resources, TObjEneGibbles::free_static },
    { TObjEneMe1Gee::load_resources, TObjEneMe1Gee::free_globals },
    { TObjEneMe1GiGue::load_resources, TObjEneMe1GiGue::delete_barrier },
    { TObjEneLappy::load_resources, TObjEneLappy::free_resources },
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcNgcBase::load_resources, TObjNpcNgcBase::free_shared_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_34[15] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneDolmOlm::load_shared_resources, TObjEneDolmOlm::free_shared_resources },
    { TObjEneRecobox::load_resources, TObjEneRecobox::release_static_instance },
    { TObjEneMerillLia::load_resources, TObjEneMerillLia::free_resources },
    { TObjEneBm5GibonU::load_resources, TObjEneBm5GibonU::release_static_resource },
    { TObjEneMe1Gee::load_resources, TObjEneMe1Gee::free_globals },
    { load_nights_npc_resource, free_nights_npc_resource },
    { TObjEneLappy::load_resources, TObjEneLappy::free_resources },
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcNgcBase::load_resources, TObjNpcNgcBase::free_shared_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_35[16] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneBm9Mericarol::load_resources, TObjEneBm9Mericarol::free_shared_instances },
    { TObjEneGibbles::load_resources, TObjEneGibbles::free_static },
    { TObjEneMe1GiGue::load_resources, TObjEneMe1GiGue::delete_barrier },
    { TObjEneRecobox::load_resources, TObjEneRecobox::release_static_instance },
    { TObjEneDellBiter::load_resources, TObjEneDellBiter::destroy_static_instance },
    { TObjEneEpsilon::load_assets, TObjEneEpsilon::free_shared_resources },
    { load_re2_flower_resources, TObjEneRe2Flower::destroy_instance },
    { TObjEneIllGill::load_shared_resources, TObjEneIllGill::free_effect },
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcNgcBase::load_resources, TObjNpcNgcBase::free_shared_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selectors_28_29[14] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { TObjEneDolmOlm::load_shared_resources, TObjEneDolmOlm::free_shared_resources },
    { TObjEneMorfos::load_static_data, TObjEneMorfos::unload_static_data },
    { TObjEneRecobox::load_resources, TObjEneRecobox::release_static_instance },
    { TObjEneMe3SinowZoa::load_resources, TObjEneMe3SinowZoa::free_resources },
    { TObjEneDelDepth::load_assets, TObjEneDelDepth::free_shared_data },
    { TObjEneDellBiter::load_resources, TObjEneDellBiter::destroy_static_instance },
    { TObjNpcBase::load_resources, TObjNpcBase::free_static },
    { TObjNpcFemale::load_resources, TObjNpcFemale::free_resources },
    { TObjNpcForce::load_resources, TObjNpcForce::free_resources },
    { TObjNpcMale::load_resources, TObjNpcMale::free_resources },
    { TObjNpcNgcBase::load_resources, TObjNpcNgcBase::free_shared_resources },
    { 0, 0 },
};

FloorResourceCallbacks floor_resource_callbacks_selector_30[4] = {
    { TDeadSpot::load_resource, TDeadSpot::free_resource },
    { TObjEneDD::create_instance, TObjEneDD::release_resource },
    { load_boss5_gryphon_resources, TBoss5Gryphon::cleanup },
    { 0, 0 },
};

FloorResourceCallbacks *floor_resource_callback_tables[AREA_COUNT] = {
    floor_resource_callbacks_selector_00,
    floor_resource_callbacks_selector_01,
    floor_resource_callbacks_selector_02,
    floor_resource_callbacks_selector_03,
    floor_resource_callbacks_selector_04,
    floor_resource_callbacks_selector_05,
    floor_resource_callbacks_selectors_06_07,
    floor_resource_callbacks_selectors_06_07,
    floor_resource_callbacks_selector_08,
    floor_resource_callbacks_selector_09,
    floor_resource_callbacks_selector_10,
    floor_resource_callbacks_selector_11,
    floor_resource_callbacks_selector_12,
    floor_resource_callbacks_selector_13,
    floor_resource_callbacks_selector_14,
    floor_resource_callbacks_selector_15,
    floor_resource_callbacks_selector_16,
    floor_resource_callbacks_selector_17,
    floor_resource_callbacks_selector_18,
    floor_resource_callbacks_selectors_19_20,
    floor_resource_callbacks_selectors_19_20,
    floor_resource_callbacks_selector_21,
    floor_resource_callbacks_selector_22,
    floor_resource_callbacks_selectors_23_24_25_26_27,
    floor_resource_callbacks_selectors_23_24_25_26_27,
    floor_resource_callbacks_selectors_23_24_25_26_27,
    floor_resource_callbacks_selectors_23_24_25_26_27,
    floor_resource_callbacks_selectors_23_24_25_26_27,
    floor_resource_callbacks_selectors_28_29,
    floor_resource_callbacks_selectors_28_29,
    floor_resource_callbacks_selector_30,
    floor_resource_callbacks_selector_31,
    floor_resource_callbacks_selector_32,
    floor_resource_callbacks_selector_33,
    floor_resource_callbacks_selector_34,
    floor_resource_callbacks_selector_35,
};
