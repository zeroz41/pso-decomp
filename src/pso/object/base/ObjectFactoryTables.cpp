#include "types.h"
#include "pso/object/container/TOContainerAncientEnemyRare.h"
#include "pso/object/collision/TObjRaderHideCol.h"
#include "pso/object/container/TOContainerAncientItemRare.h"
#include "pso/object/container/TObjContainerAbeEnemy.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TObjItemLight.h"
#include "pso/object/collision/TObjBgmCol.h"
#include "pso/object/collision/TObjRaderCol.h"
#include "pso/object/warp/TObjCityMainWarpChallenge.h"
#include "pso/system/task/TObject.h"
#include "pso/object/warp/TObjWarpBoss03.h"
#include "pso/object/door/TODoorFourLightRuins.h"
#include "pso/object/door/TODoorFourLightSpace.h"
#include "pso/object/door/TODoorFourLightSeabed.h"
#include "pso/object/door/TODoorFourLightSeabedU.h"
#include "pso/object/door/TODoorLabo.h"
#include "pso/object/door/TODoorLaboNormal.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/collision/TObjInfoCol.h"
#include "pso/system/vector.h"
#include "pso/object/warp/TObjWarpLobby.h"
#include "pso/object/warp/TObjAreaWarpEnding.h"
#include "pso/object/warp/TObjAreaWarpQuest.h"
#include "pso/object/warp/TObjAreaWarpForest.h"
#include "pso/object/warp/TObjMapWarpForest.h"
#include "pso/object/warp/TObjMapForceWarp.h"
#include "pso/object/switch/TOChatSensor.h"
#include "pso/object/base/ObjectFactoryTables.h"
#include "pso/map/TObjMapCsn.h"
#include "pso/object/fence/TOVS2Wall01.h"
#include "pso/effect/TEffStarLight2D_Base.h"
#include "pso/effect/TKomorebi.h"
#include "pso/object/lab/TObjLaboDesignBase.h"
#include "pso/object/TObjRoomId.h"
#include "pso/object/fence/TLazerFenceSw.h"
#include "pso/object/TMotorcycle.h"
#include "pso/object/cave/TOCakeshopCave01.h"
#include "pso/object/container/TOContainerAncientItemCommon.h"
#include "pso/object/TOHealGeneral.h"
#include "pso/object/trap/TOMineIcon01.h"
#include "pso/object/trap/TOMineIcon02.h"
#include "pso/object/trap/TOMineIcon04.h"
#include "pso/object/mine/TOMonitorMachine01.h"
#include "pso/object/switch/TOSensorGeneral01.h"
#include "pso/object/mine/TOSparkMachine01.h"
#include "pso/object/trap/TOTrapAncient01.h"
#include "pso/object/trap/TOTrapChainSawDamage.h"
#include "pso/object/trap/TOTrapChainSawKey.h"
#include "pso/object/TObjHashi.h"
#include "pso/object/TObjHashiVersus1.h"
#include "pso/object/TObjHashiVersus2.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/object/TObjComputer.h"
#include "pso/object/TObjGbAdvance.h"
#include "pso/object/fence/TObjLazerFence4.h"
#include "pso/object/lobby/TObjSuisouLobby.h"
#include "pso/object/container/TObjContainerIdo.h"
#include "pso/object/key/TOKeyJungleMain.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/container/TObjContainerEnemy.h"
#include "pso/object/container/TObjContainerItem.h"
#include "pso/object/container/TObjContainerJung.h"
#include "pso/object/container/TObjContainerJungEnemy.h"
#include "pso/object/container/TObjContainerJungEx.h"
#include "pso/object/container/TObjContainerNoItem.h"
#include "pso/object/container/TContainerAncient01.h"
#include "pso/object/cave/TOAirconCave01.h"
#include "pso/object/cave/TOAirconCave02.h"
#include "pso/object/collision/TOAttackableCol.h"
#include "pso/object/fence/TOBarrierEnergy01.h"
#include "pso/object/TOBind.h"
#include "pso/boss/darkfalz/TOBoss4Bird.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/boss/darkfalz/TOBoss4Tower.h"
#include "pso/object/ruins/TOCapsuleAncient01.h"
#include "pso/object/lab/TOCapsuleLabo.h"
#include "pso/object/mine/TOCapsuleMachine01.h"
#include "pso/object/mine/TOComputerMachine01.h"
#include "pso/object/container/TOContainerAncientItemNone.h"
#include "pso/object/door/TODoorAncient01.h"
#include "pso/object/door/TODoorAncient03.h"
#include "pso/object/door/TODoorAncient04.h"
#include "pso/object/door/TODoorAncient05.h"
#include "pso/object/door/TODoorAncient06.h"
#include "pso/object/door/TODoorAncient07.h"
#include "pso/object/door/TODoorAncient08.h"
#include "pso/object/door/TODoorAncient09.h"
#include "pso/object/door/TODoorCave01.h"
#include "pso/object/door/TODoorCave02.h"
#include "pso/object/door/TODoorCave03.h"
#include "pso/object/door/TODoorMachine01.h"
#include "pso/object/door/TODoorMachine02.h"
#include "pso/object/door/TODoorVS2Door01.h"
#include "pso/object/door/TODoorVoShip.h"
#include "pso/object/mine/TODragonflyMachine01.h"
#include "pso/object/cave/TODragonflyCave01.h"
#include "pso/object/ambient/TOBiwaMushi.h"
#include "pso/object/TOMekaFish00.h"
#include "pso/object/TOMekaFish01.h"
#include "pso/object/key/TODummyKeyCave01.h"
#include "pso/object/fence/TOFenceAncient01.h"
#include "pso/object/fence/TOFenceAncient02.h"
#include "pso/object/fence/TOFenceAncient03.h"
#include "pso/object/fence/TOFenceAncient04.h"
#include "pso/object/mine/TOHangerMachine01.h"
#include "pso/object/key/TOKeyAncient01.h"
#include "pso/object/key/TOKeyAncient02.h"
#include "pso/object/key/TOKeyAncient03.h"
#include "pso/object/key/TOKeyCave01.h"
#include "pso/object/key/TOKeyCol.h"
#include "pso/object/key/TOKeyGenericSw.h"
#include "pso/object/key/TOKeyMachine01.h"
#include "pso/object/ambient/TOKurage.h"
#include "pso/object/mine/TOLightMachine01.h"
#include "pso/object/trap/TOMineIcon03.h"
#include "pso/object/ruins/TOMonumentAncient01.h"
#include "pso/object/ruins/TOMonumentAncient02.h"
#include "pso/object/cave/TORainbowCave01.h"
#include "pso/object/cave/TORevlightCave01.h"
#include "pso/object/jungle/TORockJungleM01.h"
#include "pso/object/jungle/TORockJungleS01.h"
#include "pso/object/switch/TOSensorAncient01.h"
#include "pso/object/cave/TOSignCave01.h"
#include "pso/object/cave/TOSignCave02.h"
#include "pso/object/cave/TOSignCave03.h"
#include "pso/object/switch/TOSwitchAttack.h"
#include "pso/object/switch/TOSwitchItem.h"
#include "pso/object/switch/TOSwitchTimer.h"
#include "pso/object/collision/TOSymbolchatColli.h"
#include "pso/object/trap/TOTrapAncient02.h"
#include "pso/object/trap/TOTrapAncient02R.h"
#include "pso/object/trap/TOTrapSeabed01.h"
#include "pso/camera/TObjCamera.h"
#include "pso/object/warp/TObjCityAreaWarp.h"
#include "pso/object/warp/TObjCityMapWarp.h"
#include "pso/object/collision/TObjCollision.h"
#include "pso/object/lobby/TObjCurtainLobby.h"
#include "pso/object/lobby/TObjKabochaLobby.h"
#include "pso/object/warp/TObjLaboMapWarp.h"
#include "pso/object/lobby/TObjLobbyMain.h"
#include "pso/object/lobby/TObjParticleLobby.h"
#include "pso/object/lobby/TObjRainbowLobby.h"
#include "pso/object/seabed/TObjSeabedSuisoBrakable.h"
#include "pso/object/seabed/TObjSeabedSuiso_CH.h"
#include "pso/object/lobby/TObjStendGlassLobby.h"
#include "pso/object/lobby/TObjTreeLobby.h"
#include "pso/object/lobby/TObjWeddingLobby.h"
#include "pso/player/TObjPlayerSet.h"
#include "pso/camera/TObjLiveCamera.h"
#include "pso/effect/TBGLightningCtrl.h"
#include "pso/effect/particle/TEffSunShine.h"
#include "pso/object/TObjSinBoard.h"
#include "pso/item/shop/TShopGenerator.h"
#include "pso/object/TObjLuker.h"
#include "pso/object/ambient/TObjEnvSound.h"
#include "pso/object/ambient/TObjEnvSoundEx.h"
#include "pso/object/ambient/TObjEnvSoundGlobal.h"
#include "pso/object/collision/TObjFogCollision.h"
#include "pso/object/collision/TObjEvtCollision.h"
#include "pso/object/quest/TObjQuestCol.h"
#include "pso/object/quest/TObjQuestColA.h"
#include "pso/object/quest/TObjQuestColALock2.h"
#include "pso/object/quest/TObjQuestCol2.h"
#include "pso/object/city/TObjCityDoor_Shop.h"
#include "pso/object/city/TObjCityDoor_Guild.h"
#include "pso/object/warp/TObjCityDoor_Warp.h"
#include "pso/object/city/TObjCityDoor_Med.h"
#include "pso/object/city/TObjCity_Season_EasterEgg.h"
#include "pso/object/city/TObjCity_Season_ValentineHeart.h"
#include "pso/object/city/TObjCity_Season_XmasTree.h"
#include "pso/object/city/TObjCity_Season_XmasWreath.h"
#include "pso/object/city/TObjCity_Season_HalloweenPumpkin.h"
#include "pso/object/city/TObjCity_Season_21_21.h"
#include "pso/object/city/TObjCity_Season_SonicAdv2.h"
#include "pso/object/city/TObjCity_Season_Board.h"
#include "pso/object/city/TObjCity_Season_FireWorkCtrl.h"
#include "pso/object/lobby/TObjCityDoor_Lobby.h"
#include "pso/object/collision/TObjTradeCollision.h"
#include "pso/object/collision/TObjFogCollisionSwitch.h"
#include "pso/object/door/TObjDoor.h"
#include "pso/object/door/TObjDoorKey.h"
#include "pso/object/fence/TObjLazerFenceNorm.h"
#include "pso/object/fence/TObjLazerFenceExtra.h"
#include "pso/object/ambient/TButterfly.h"
#include "pso/object/container/TObjContainerBase.h"
#include "pso/object/container/TObjContainerAbeItem.h"
#include "pso/object/TObjTank.h"
#include "pso/object/cave/TOHangceilingCave01.h"
#include "pso/object/cave/TORockCaveS01.h"
#include "pso/object/cave/TORockCaveM01.h"
#include "pso/object/cave/TORockCaveL01.h"
#include "pso/object/cave/TORockCaveBL01.h"
#include "pso/object/cave/TORockCaveS02.h"
#include "pso/object/cave/TORockCaveM02.h"
#include "pso/object/cave/TORockCaveL02.h"
#include "pso/object/cave/TORockCaveSS02.h"
#include "pso/object/cave/TORockCaveSM02.h"
#include "pso/object/cave/TORockCaveSL02.h"
#include "pso/object/cave/TORockCaveBL02.h"
#include "pso/object/cave/TORockCaveS03.h"
#include "pso/object/cave/TORockCaveM03.h"
#include "pso/object/cave/TORockCaveL03.h"
#include "pso/object/cave/TORockCaveBL03.h"
#include "pso/object/trap/TOExplosiveMachine01.h"
#include "pso/object/trap/TOExplosiveMachine02.h"
#include "pso/object/trap/TOExplosiveMachine03.h"
#include "pso/object/warp/TObjGoalWarpAncient.h"
#include "pso/object/warp/TObjMapWarpAncient.h"
#include "pso/object/container/TContainerAncient01R.h"
#include "pso/object/wreck/TOWreckAncient01.h"
#include "pso/object/wreck/TOWreckAncient02.h"
#include "pso/object/wreck/TOWreckAncient03.h"
#include "pso/object/wreck/TOWreckAncient04.h"
#include "pso/object/wreck/TOWreckAncient05.h"
#include "pso/object/wreck/TOWreckAncient06.h"
#include "pso/object/wreck/TOWreckAncient07.h"
#include "pso/object/container/TOContainerAncientEnemyCommon.h"
#include "pso/object/wreck/TOWreckAncientBrakable05.h"
#include "pso/object/ambient/TObjFish.h"
#include "pso/object/lobby/TObjButterflyLobby.h"
#include "pso/object/TObjTuitate.h"
#include "pso/object/TObjBigTuitate.h"
#include "pso/object/TObjDoaEx01.h"
#include "pso/object/TOVS2Wreck01.h"
#include "pso/object/TOVS2Wreck02.h"
#include "pso/object/TOVS2Wreck03.h"
#include "pso/object/TOVS2Wreck04.h"
#include "pso/object/TOVS2Wreck05.h"
#include "pso/object/TOVS2Wreck06.h"
#include "pso/ui/hud/TObjRaderIcon.h"
#include "pso/object/warp/TObjWarpJung.h"
#include "pso/object/door/TObjDoorJung.h"
#include "pso/object/door/TODoorJungleMain.h"
#include "pso/object/jungle/TORockJungleL01.h"
#include "pso/object/jungle/TOGrassJungle.h"
#include "pso/object/warp/TObjWarpJungMain.h"
#include "pso/object/jungle/TOJungleDesign.h"
#include "pso/object/warp/TObjAreaWarpEndingJung.h"
#include "pso/object/collision/TObjFogCollisionPoison.h"
#include "pso/object/warp/TObjWarpBoss.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/TObjParticle.h"
#include "pso/effect/TEF_LensFlare.h"
#include "pso/object/TObjPathDolphin.h"
#include "pso/object/TObjPathKamome.h"
#include "pso/object/TObjPathBird.h"
#include "pso/object/TObjPathEbi.h"
#include "pso/object/TObjLobbyPigeon.h"
#include "pso/object/warp/Boss7TunnelAreaWarp.h"
#include "pso/object/city/TObjCityElevator.h"

TObjBase *TObjCityMainWarpChallenge::create(ObjectSetData *set_data) {
    return new TObjCityMainWarpChallenge(tl_05, set_data);
}

TObjBase *TObjItemLight::create(ObjectSetData *set_data) {
    return new TObjItemLight(tl_05, set_data);
}

TObjBase *TObjBgmCol::create(ObjectSetData *set) {
    return new TObjBgmCol(tl_05, set);
}

TObjBase *TObjContainerAbeEnemy::create(ObjectSetData *set_data) {
    return new TObjContainerAbeEnemy(tl_05, set_data);
}

TObjBase *TObjRaderHideCol::create(ObjectSetData *set_data) {
    return new TObjRaderHideCol(tl_05, set_data);
}

TObjBase *TObjRaderCol::create(ObjectSetData *set_data) {
    return new TObjRaderCol(tl_05, set_data);
}

TObjBase *TOContainerAncientEnemyRare::create(ObjectSetData *set_data) {
    return new TOContainerAncientEnemyRare(set_data);
}

TObjBase *TOContainerAncientItemRare::create(ObjectSetData *set_data) {
    return new TOContainerAncientItemRare(set_data);
}

TObjBase *TObjWarpBoss03::create(ObjectSetData *set_data) {
    return new TObjWarpBoss03(tl_05, set_data);
}

TObjBase *TObjMapForceWarp::create(ObjectSetData *set_data) {
    return new TObjMapForceWarp(tl_05, set_data);
}

TObjBase *TObjMapWarpForest::create(ObjectSetData *set_data) {
    return new TObjMapWarpForest(tl_05, set_data);
}

TObjBase *TObjAreaWarpForest::create(ObjectSetData *set_data) {
    return new TObjAreaWarpForest(tl_05, set_data);
}

TObjBase *TObjAreaWarpQuest::create(ObjectSetData *set_data) {
    return new TObjAreaWarpQuest(tl_05, set_data);
}

TObjBase *TObjAreaWarpEnding::create(ObjectSetData *set_data) {
    return new TObjAreaWarpEnding(tl_05, set_data);
}

TObjBase *TObjWarpLobby::create(ObjectSetData *set_data) {
    return new TObjWarpLobby(tl_05, set_data);
}

TObjBase *TObjInfoCol::create(ObjectSetData *set_data) {
    TObjBase *o = new TObjInfoCol(tl_05, set_data);
    return o;
}

TObjBase *TODoorFourLightSpace::create(ObjectSetData *set_data) {
    TObjBase *o = new TODoorFourLightSpace(tl_05, set_data);
    return o;
}

TObjBase *TODoorFourLightRuins::create(ObjectSetData *set_data) {
    TObjBase *o = new TODoorFourLightRuins(tl_05, set_data);
    return o;
}

TObjBase *TODoorLaboNormal::create(ObjectSetData *set_data) {
    return new TODoorLaboNormal(tl_05, set_data);
}

TObjBase *TODoorLabo::create(ObjectSetData *set_data) {
    return new TODoorLabo(tl_05, set_data);
}

TObjBase *TODoorFourLightSeabedU::create(ObjectSetData *set_data) {
    return new TODoorFourLightSeabedU(tl_05, set_data);
}

TObjBase *TODoorFourLightSeabed::create(ObjectSetData *set_data) {
    return new TODoorFourLightSeabed(tl_05, set_data);
}

ObjectFactoryEntry object_factories_floor_00[50] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIN_BOARD, TObjSinBoard::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_SHOP_GENERATOR, TShopGenerator::create, 250000.0f, 0 },
    { OBJECT_TYPE_LUKER, TObjLuker::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_BGM_COL, TObjBgmCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAIN_WARP, TObjCityMainWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_AREA_WARP, TObjCityAreaWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAP_WARP, TObjCityMapWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_DOOR_SHOP, TObjCityDoor_Shop::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_DOOR_GUILD, TObjCityDoor_Guild::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_DOOR_WARP, TObjCityDoor_Warp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_DOOR_MED, TObjCityDoor_Med::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_VERTICAL_MODEL, TObjCityElevator::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_EASTER_EGG, TObjCity_Season_EasterEgg::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_VALENTINE_HEART, TObjCity_Season_ValentineHeart::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_XMAS_TREE, TObjCity_Season_XmasTree::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_XMAS_WREATH, TObjCity_Season_XmasWreath::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_HALLOWEEN_PUMPKIN, TObjCity_Season_HalloweenPumpkin::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_21_21, TObjCity_Season_21_21::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_SONIC_ADV_2, TObjCity_Season_SonicAdv2::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_BOARD, TObjCity_Season_Board::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_FIRE_WORK_CTRL, TObjCity_Season_FireWorkCtrl::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_DOOR_LOBBY, TObjCityDoor_Lobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAIN_WARP_CHALLENGE, TObjCityMainWarpChallenge::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRADE_COLLISION, TObjTradeCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_GB_ADVANCE, TObjGbAdvance::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_01[63] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_EFF_STAR_LIGHT_2D_BASE, TEffStarLight2D_Base::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_DOOR, TObjDoor::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_BUTTERFLY, TButterfly::create, 250000.0f, 0 },
    { OBJECT_TYPE_MOTORCYCLE, create_stage_motorcycle, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_TANK, TObjTank::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_IDO, TObjContainerIdo::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI, TObjHashi::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_02[64] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_DOOR, TObjDoor::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_BUTTERFLY, TButterfly::create, 250000.0f, 0 },
    { OBJECT_TYPE_MOTORCYCLE, create_stage_motorcycle, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_TANK, TObjTank::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_IDO, TObjContainerIdo::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI, TObjHashi::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_02, TOMonumentAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_03[59] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_01, TODoorCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_02, TODoorCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_03, TODoorCave03::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_S_01, TORockCaveS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_M_01, TORockCaveM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_L_01, TORockCaveL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_IDO, TObjContainerIdo::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_BL_01, TORockCaveBL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_04[75] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_01, TODoorCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_02, TODoorCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_03, TODoorCave03::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_01, TOSignCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_02, TOSignCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_03, TOSignCave03::create, 250000.0f, 0 },
    { OBJECT_TYPE_AIRCON_CAVE_01, TOAirconCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_AIRCON_CAVE_02, TOAirconCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_REVLIGHT_CAVE_01, TORevlightCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_RAINBOW_CAVE_01, TORainbowCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_KURAGE, TOKurage::create, 250000.0f, 0 },
    { OBJECT_TYPE_DRAGONFLY_CAVE_01, TODragonflyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_S_02, TORockCaveS02::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_M_02, TORockCaveM02::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_L_02, TORockCaveL02::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_SS_02, TORockCaveSS02::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_SM_02, TORockCaveSM02::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_SL_02, TORockCaveSL02::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_02, TOMonumentAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_BL_02, TORockCaveBL02::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_05[69] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_01, TODoorCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_02, TODoorCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_CAVE_03, TODoorCave03::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_01, TOSignCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_02, TOSignCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIGN_CAVE_03, TOSignCave03::create, 250000.0f, 0 },
    { OBJECT_TYPE_AIRCON_CAVE_01, TOAirconCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_AIRCON_CAVE_02, TOAirconCave02::create, 250000.0f, 0 },
    { OBJECT_TYPE_REVLIGHT_CAVE_01, TORevlightCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAKESHOP_CAVE_01, TOCakeshopCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_S_03, TORockCaveS03::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_M_03, TORockCaveM03::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_L_03, TORockCaveL03::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_CAVE_BL_03, TORockCaveBL03::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_06[64] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_MACHINE_01, TODoorMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_MACHINE_02, TODoorMachine02::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_MACHINE_01, TOCapsuleMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER_MACHINE_01, TOComputerMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONITOR_MACHINE_01, TOMonitorMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DRAGONFLY_MACHINE_01, TODragonflyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_MACHINE_01, TOLightMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_01, TOExplosiveMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_02, TOExplosiveMachine02::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_03, TOExplosiveMachine03::create, 250000.0f, 0 },
    { OBJECT_TYPE_SPARK_MACHINE_01, TOSparkMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGER_MACHINE_01, TOHangerMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_07[66] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BARRIER_ENERGY_01, TOBarrierEnergy01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_GENERAL_01, TOSensorGeneral01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_MACHINE_01, TODoorMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_MACHINE_02, TODoorMachine02::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_MACHINE_01, TOCapsuleMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER_MACHINE_01, TOComputerMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONITOR_MACHINE_01, TOMonitorMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DRAGONFLY_MACHINE_01, TODragonflyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_MACHINE_01, TOLightMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_01, TOExplosiveMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_02, TOExplosiveMachine02::create, 250000.0f, 0 },
    { OBJECT_TYPE_EXPLOSIVE_MACHINE_03, TOExplosiveMachine03::create, 250000.0f, 0 },
    { OBJECT_TYPE_SPARK_MACHINE_01, TOSparkMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGER_MACHINE_01, TOHangerMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_02, TOMonumentAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_NO_ITEM, TObjContainerNoItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_08[71] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_ANCIENT_01, TOSensorAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GOAL_WARP_ANCIENT, TObjGoalWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_ANCIENT, TObjMapWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_02, TOKeyAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_03, TOKeyAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_01, TODoorAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_05, TODoorAncient05::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_08, TODoorAncient08::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_09, TODoorAncient09::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_01, TOKeyAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_01, TOFenceAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_02, TOFenceAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_03, TOFenceAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_04, TOFenceAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_01, TOTrapAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02, TOTrapAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_01, TOMonumentAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_01, TOWreckAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_02, TOWreckAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_03, TOWreckAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_04, TOWreckAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_05, TOWreckAncient05::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_06, TOWreckAncient06::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_07, TOWreckAncient07::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_BRAKABLE_05, TOWreckAncientBrakable05::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_09[70] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_ANCIENT_01, TOSensorAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GOAL_WARP_ANCIENT, TObjGoalWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_ANCIENT, TObjMapWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_02, TOKeyAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_03, TOKeyAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_04, TODoorAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_06, TODoorAncient06::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_08, TODoorAncient08::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_09, TODoorAncient09::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_01, TOKeyAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_01, TOFenceAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_02, TOFenceAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_03, TOFenceAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_04, TOFenceAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_01, TOTrapAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02, TOTrapAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_01, TOMonumentAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_01, TOWreckAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_02, TOWreckAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_03, TOWreckAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_04, TOWreckAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_05, TOWreckAncient05::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_06, TOWreckAncient06::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_07, TOWreckAncient07::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_BRAKABLE_05, TOWreckAncientBrakable05::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_10[71] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_SENSOR_ANCIENT_01, TOSensorAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GOAL_WARP_ANCIENT, TObjGoalWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_ANCIENT, TObjMapWarpAncient::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_02, TOKeyAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_03, TOKeyAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_03, TODoorAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_07, TODoorAncient07::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_08, TODoorAncient08::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_ANCIENT_09, TODoorAncient09::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_ANCIENT_01, TOKeyAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_01, TOFenceAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_02, TOFenceAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_03, TOFenceAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_FENCE_ANCIENT_04, TOFenceAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_01, TOTrapAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02, TOTrapAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONUMENT_ANCIENT_01, TOMonumentAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_01, TOWreckAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_02, TOWreckAncient02::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_03, TOWreckAncient03::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_04, TOWreckAncient04::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_05, TOWreckAncient05::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_06, TOWreckAncient06::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_07, TOWreckAncient07::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_WRECK_ANCIENT_BRAKABLE_05, TOWreckAncientBrakable05::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floors_11_12[18] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 360000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_13[24] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_VO_SHIP, TODoorVoShip::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_ANCIENT_01, TOCapsuleAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS_03, TObjWarpBoss03::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_14[22] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 2250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_QUEST, TObjAreaWarpQuest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_ENDING, TObjAreaWarpEnding::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_BOSS4_BIRD, TOBoss4Bird::create, 250000.0f, 0 },
    { OBJECT_TYPE_BOSS4_TOWER, TOBoss4Tower::create, 250000.0f, 0 },
    { OBJECT_TYPE_BOSS4_ROCK, TOBoss4Rock::create, 2250000.0f, 0 },
    { OBJECT_TYPE_LENS_FLARE, TEF_LensFlare::create, 100000000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_15[20] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_INFO_COL, TObjInfoCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_LOBBY, TObjWarpLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_LOBBY_MAIN, TObjLobbyMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_LOBBY_PIGEON, TObjLobbyPigeon::create, 250000.0f, 0 },
    { OBJECT_TYPE_BUTTERFLY_LOBBY, TObjButterflyLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_RAINBOW_LOBBY, TObjRainbowLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_KABOCHA_LOBBY, TObjKabochaLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_STEND_GLASS_LOBBY, TObjStendGlassLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_CURTAIN_LOBBY, TObjCurtainLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_WEDDING_LOBBY, TObjWeddingLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_TREE_LOBBY, TObjTreeLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_SUISOU_LOBBY, TObjSuisouLobby::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE_LOBBY, TObjParticleLobby::create, 160000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_16[44] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_BOSS4_BIRD, TOBoss4Bird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAMERA, TObjCamera::create, 250000.0f, 0 },
    { OBJECT_TYPE_TUITATE, TObjTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIG_TUITATE, TObjBigTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOA_EX_01, TObjDoaEx01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DRAGONFLY_CAVE_01, TODragonflyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_17[50] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE_SWITCH, TEffSunShineCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_DOOR_VS2_DOOR_01, TODoorVS2Door01::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_01, TOVS2Wreck01::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_02, TOVS2Wreck02::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_03, TOVS2Wreck03::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_04, TOVS2Wreck04::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_05, TOVS2Wreck05::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_06, TOVS2Wreck06::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WALL_01, TOVS2Wall01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_NORM, TObjLazerFenceNorm::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI_VERSUS_1, TObjHashiVersus1::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI_VERSUS_2, TObjHashiVersus2::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floors_21_22[60] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOA_EX_01, TObjDoaEx01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_BOSS4_BIRD, TOBoss4Bird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAMERA, TObjCamera::create, 250000.0f, 0 },
    { OBJECT_TYPE_TUITATE, TObjTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIG_TUITATE, TObjBigTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_DRAGONFLY_CAVE_01, TODragonflyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_01, TOTrapAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_SPACE, TODoorFourLightSpace::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_18[54] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_SIN_BOARD, TObjSinBoard::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_SHOP_GENERATOR, TShopGenerator::create, 250000.0f, 0 },
    { OBJECT_TYPE_LUKER, TObjLuker::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_COLLISION, TObjCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_BGM_COL, TObjBgmCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAIN_WARP, TObjCityMainWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_AREA_WARP, TObjCityAreaWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAP_WARP, TObjCityMapWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_EASTER_EGG, TObjCity_Season_EasterEgg::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_VALENTINE_HEART, TObjCity_Season_ValentineHeart::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_XMAS_TREE, TObjCity_Season_XmasTree::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_XMAS_WREATH, TObjCity_Season_XmasWreath::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_HALLOWEEN_PUMPKIN, TObjCity_Season_HalloweenPumpkin::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_21_21, TObjCity_Season_21_21::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_SONIC_ADV_2, TObjCity_Season_SonicAdv2::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_BOARD, TObjCity_Season_Board::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_FIRE_WORK_CTRL, TObjCity_Season_FireWorkCtrl::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_MAIN_WARP_CHALLENGE, TObjCityMainWarpChallenge::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_LABO, TODoorLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_BASE, TObjLaboDesignBase::create, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_COMPUTER_NORM, TObjLaboDesignBase::create_computer_norm, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_DESK, TObjLaboDesignBase::create_desk, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_PARTITION_ARMY, TObjLaboDesignBase::create_partition_army, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_PARTITION_NORM, TObjLaboDesignBase::create_partition_norm, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_DESIGN_TABLE, TObjLaboDesignBase::create_table, 250000.0f, 0 },
    { OBJECT_TYPE_GB_ADVANCE, TObjGbAdvance::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRADE_COLLISION, TObjTradeCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_LABO_NORMAL, TODoorLaboNormal::create, 250000.0f, 0 },
    { OBJECT_TYPE_LABO_MAP_WARP, TObjLaboMapWarp::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floors_19_20[66] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_KEY, TObjDoorKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_MACHINE_01, TOKeyMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_VS2_DOOR_01, TODoorVS2Door01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_COMMON, TOContainerAncientEnemyCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ENEMY_RARE, TOContainerAncientEnemyRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_NONE, TOContainerAncientItemNone::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE_SWITCH, TEffSunShineCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_01, TOVS2Wreck01::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_02, TOVS2Wreck02::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_03, TOVS2Wreck03::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_04, TOVS2Wreck04::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_05, TOVS2Wreck05::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WRECK_06, TOVS2Wreck06::create, 250000.0f, 0 },
    { OBJECT_TYPE_VS2_WALL_01, TOVS2Wall01::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI_VERSUS_1, TObjHashiVersus1::create, 250000.0f, 0 },
    { OBJECT_TYPE_HASHI_VERSUS_2, TObjHashiVersus2::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_01, TOTrapAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_RUINS, TODoorFourLightRuins::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_23[65] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNGLE_MAIN, TODoorJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_BG_LIGHTNING_CTRL, TBGLightningCtrl::create, 100000000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIWA_MUSHI, TOBiwaMushi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_24[67] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_EBI, TObjPathEbi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_BIRD, TObjPathBird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIWA_MUSHI, TOBiwaMushi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_DESIGN, TOJungleDesign::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_25[66] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_EBI, TObjPathEbi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_BIRD, TObjPathBird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIWA_MUSHI, TOBiwaMushi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_DESIGN, TOJungleDesign::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_26[63] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_DESIGN, TOJungleDesign::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_27[66] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_KOMOREBI, TKomorebi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01, TContainerAncient01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_EBI, TObjPathEbi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_BIRD, TObjPathBird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_DESIGN, TOJungleDesign::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_34[61] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_S_01, TORockJungleS01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_M_01, TORockJungleM01::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROCK_JUNGLE_L_01, TORockJungleL01::create, 250000.0f, 0 },
    { OBJECT_TYPE_GRASS_JUNGLE, TOGrassJungle::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_EBI, TObjPathEbi::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_DESIGN, TOJungleDesign::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_CITY_SEASON_FIRE_WORK_CTRL, TObjCity_Season_FireWorkCtrl::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_35[64] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_JUNG, TObjDoorJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_JUNGLE_MAIN, TOKeyJungleMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG_MAIN, TObjWarpJungMain::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_01R, TContainerAncient01R::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_EBI, TObjPathEbi::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_BIRD, TObjPathBird::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_ENEMY, TObjContainerJungEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_JUNGLE_KAMOME, TObjPathKamome::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_MONITOR_MACHINE_01, TOMonitorMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_MACHINE_01, TOCapsuleMachine01::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIND, TOBind::create, 250000.0f, 0 },
    { OBJECT_TYPE_HANGCEILING_CAVE_01, TOHangceilingCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_TUITATE, TObjTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_BIG_TUITATE, TObjBigTuitate::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_SUISO_CH, TObjSeabedSuiso_CH::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER_MACHINE_01, TOComputerMachine01::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_28[62] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_SEABED, TODoorFourLightSeabed::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_SEABED_U, TODoorFourLightSeabedU::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_SUISO_CH, TObjSeabedSuiso_CH::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_SUISO_BRAKABLE, TObjSeabedSuisoBrakable::create_instance, 250000.0f, 0 },
    { OBJECT_TYPE_MEKA_FISH_00, TOMekaFish00::create, 250000.0f, 0 },
    { OBJECT_TYPE_MEKA_FISH_01, TOMekaFish01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_DOLPHIN, TObjPathDolphin::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KURAGE, TOKurage::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_29[62] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT, TObjLight::create, 84100.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 160000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_CSN, TObjMapCsn::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_01, TOMineIcon01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_02, TOMineIcon02::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_03, TOMineIcon03::create, 250000.0f, 0 },
    { OBJECT_TYPE_MINE_ICON_04, TOMineIcon04::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_HIDE_COL, TObjRaderHideCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_COL, TOKeyCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ITEM, TOSwitchItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_SYMBOLCHAT_COLLI, TOSymbolchatColli::create, 250000.0f, 0 },
    { OBJECT_TYPE_COMPUTER, create_stage_computer, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_TIMER, TOSwitchTimer::create, 250000.0f, 0 },
    { OBJECT_TYPE_CHAT_SENSOR, TOChatSensor::create, 250000.0f, 0 },
    { OBJECT_TYPE_FISH, TObjFish::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_SEABED, TODoorFourLightSeabed::create, 250000.0f, 0 },
    { OBJECT_TYPE_DOOR_FOUR_LIGHT_SEABED_U, TODoorFourLightSeabedU::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_SUISO_CH, TObjSeabedSuiso_CH::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_SUISO_BRAKABLE, TObjSeabedSuisoBrakable::create_instance, 250000.0f, 0 },
    { OBJECT_TYPE_MEKA_FISH_00, TOMekaFish00::create, 250000.0f, 0 },
    { OBJECT_TYPE_MEKA_FISH_01, TOMekaFish01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ENEMY, TObjContainerEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ENEMY, TObjContainerAbeEnemy::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_ANCIENT_02R, TOTrapAncient02R::create, 250000.0f, 0 },
    { OBJECT_TYPE_SEABED_DOLPHIN, TObjPathDolphin::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_EXTRA, TObjLazerFenceExtra::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_4, TObjLazerFence4::create, 250000.0f, 0 },
    { OBJECT_TYPE_HEAL_GENERAL, TOHealGeneral::create, 250000.0f, 0 },
    { OBJECT_TYPE_LAZER_FENCE_SW, TLazerFenceSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_GENERIC_SW, TOKeyGenericSw::create, 250000.0f, 0 },
    { OBJECT_TYPE_KEY_CAVE_01, TOKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_DUMMY_KEY_CAVE_01, TODummyKeyCave01::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_WARP_FOREST, TObjMapWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_BOSS, TObjWarpBoss::create, 250000.0f, 0 },
    { OBJECT_TYPE_MAP_FORCE_WARP, TObjMapForceWarp::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_SEABED_01, TOTrapSeabed01::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_DAMAGE, TOTrapChainSawDamage::create, 250000.0f, 0 },
    { OBJECT_TYPE_TRAP_CHAIN_SAW_KEY, TOTrapChainSawKey::create, 250000.0f, 0 },
    { OBJECT_TYPE_ATTACKABLE_COL, TOAttackableCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_KURAGE, TOKurage::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_POISON, TObjFogCollisionPoison::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_30[22] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 360000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG, TObjContainerJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_JUNG_EX, TObjContainerJungEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_BG_LIGHTNING_CTRL, TBGLightningCtrl::create, 100000000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    // A second particle id, used only in this table next to OBJECT_TYPE_PARTICLE, with a far larger creation distance.
    { 0x0240, TObjParticle::create, 100000000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_31[25] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 360000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_ENDING, TObjAreaWarpEnding::create, 250000.0f, 0 },
    { OBJECT_TYPE_WARP_JUNG, TObjWarpJung::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ITEM, TObjContainerItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ABE_ITEM, TObjContainerAbeItem::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND, TObjEnvSound::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_EX, TObjEnvSoundEx::create, 250000.0f, 0 },
    { OBJECT_TYPE_ENV_SOUND_GLOBAL, TObjEnvSoundGlobal::create, 1.0e12f, 0 },
    { OBJECT_TYPE_AREA_WARP_ENDING_JUNG, TObjAreaWarpEndingJung::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_32[24] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 360000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE_SWITCH, TEffSunShineCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE, TEffSunShine::create, 100000000.0f, 0 },
    { OBJECT_TYPE_LIGHT_GLARE_SWITCH, TEffSunShineCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_BOSS7_TUNNEL, TObjAreaWarpBoss7Tunnel::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry object_factories_floor_33[20] = {
    { OBJECT_TYPE_PLAYER_SET, TObjPlayerSet::create, 250000.0f, 0 },
    { OBJECT_TYPE_PARTICLE, TObjParticle::create, 360000.0f, 0 },
    { OBJECT_TYPE_AREA_WARP_FOREST, TObjAreaWarpForest::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION, TObjFogCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_ROOM_ID, TObjRoomId::create, 250000.0f, 0 },
    { OBJECT_TYPE_EVT_COLLISION, TObjEvtCollision::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL, TObjQuestCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A, TObjQuestColA::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_A_LOCK_2, TObjQuestColALock2::create, 250000.0f, 0 },
    { OBJECT_TYPE_QUEST_COL_2, TObjQuestCol2::create, 250000.0f, 0 },
    { OBJECT_TYPE_ITEM_LIGHT, TObjItemLight::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_COL, TObjRaderCol::create, 250000.0f, 0 },
    { OBJECT_TYPE_FOG_COLLISION_SWITCH, TObjFogCollisionSwitch::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_COMMON, TOContainerAncientItemCommon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CONTAINER_ANCIENT_ITEM_RARE, TOContainerAncientItemRare::create, 250000.0f, 0 },
    { OBJECT_TYPE_LIVE_CAMERA, TObjLiveCamera::create, 250000.0f, 0 },
    { OBJECT_TYPE_RADER_ICON, TObjRaderIcon::create, 250000.0f, 0 },
    { OBJECT_TYPE_CAPSULE_LABO, TOCapsuleLabo::create, 250000.0f, 0 },
    { OBJECT_TYPE_SWITCH_ATTACK, TOSwitchAttack::create, 250000.0f, 0 },
    { -1, 0, 250000.0f, 0 },
};

ObjectFactoryEntry *floor_object_factory_tables[AREA_COUNT] = {
    object_factories_floor_00,     object_factories_floor_01,     object_factories_floor_02,
    object_factories_floor_03,     object_factories_floor_04,     object_factories_floor_05,
    object_factories_floor_06,     object_factories_floor_07,     object_factories_floor_08,
    object_factories_floor_09,     object_factories_floor_10,     object_factories_floors_11_12,
    object_factories_floors_11_12, object_factories_floor_13,     object_factories_floor_14,
    object_factories_floor_15,     object_factories_floor_16,     object_factories_floor_17,
    object_factories_floor_18,     object_factories_floors_19_20, object_factories_floors_19_20,
    object_factories_floors_21_22, object_factories_floors_21_22, object_factories_floor_23,
    object_factories_floor_24,     object_factories_floor_25,     object_factories_floor_26,
    object_factories_floor_27,     object_factories_floor_28,     object_factories_floor_29,
    object_factories_floor_30,     object_factories_floor_31,     object_factories_floor_32,
    object_factories_floor_33,     object_factories_floor_34,     object_factories_floor_35,
};
