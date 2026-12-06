#include "pso/weapon/TItemWeaponTwinChakram.h"
#include "pso/weapon/TItemWeaponRocketPunch.h"
#include "pso/player/TEquippedWeaponDrawTask.h"
#include "pso/player/TEquippedItemDrawTask.h"
#include "pso/enemy/EnemyStateRecord.h"
#include "pso/network/client_id.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/network/TGameProtocol.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/data/FlagWord.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/ItemCreateFunction.h"
#include "pso/item/item_create.h"
#include "pso/item/TItemObject.h"
#include "pso/system/byteswap.h"
#include "pso/network/protocol/ItemDropPacket.h"
#include "pso/enemy/TObjEnemy.h"
#include <stddef.h>
#include "pso/network/TLobby.h"
#include "pso/item/TItemData.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemToolMate.h"
#include "pso/item/TItemToolFluid.h"
#include "pso/item/TItemToolTechniqueDisk.h"
#include "pso/item/TItemToolSolAtomizer.h"
#include "pso/item/TItemToolMoonAtomizer.h"
#include "pso/item/TItemToolStarAtomizer.h"
#include "pso/item/TItemToolStatusCure.h"
#include "pso/item/TItemToolTelepipe.h"
#include "pso/item/TItemToolTrapVision.h"
#include "pso/item/TItemToolGrinder.h"
#include "pso/item/TItemToolMaterial.h"
#include "pso/item/TItemToolMagCell.h"
#include "pso/item/TItemToolAddSlot.h"
#include "pso/item/ItemUseEffects.h"
#include "pso/item/TItemToolRandomItem.h"
#include "pso/item/TItemToolQuestBgm.h"
#include "pso/item/TItemToolKillCounter.h"
#include "pso/item/TItem.h"
#include "pso/item/FloorItemSync.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjChara.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include "pso/item/TItemDisconnectCtrl.h"
#include "pso/item/TItemLoad.h"
#include "pso/item/drop/TItemDrop.h"
#include "pso/map/FloorArea.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/item/MagStats.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/PlayerRequirementStats.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/item/TItemMoney.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/item/armor/TItemProUnit.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/effect/item/TItemEffPG.h"
#include "pso/weapon/TItemWeaponPanzerFaust.h"
#include "pso/weapon/TItemWeaponSRankCard.h"
#include "pso/weapon/TItemWeaponPhotonLauncher.h"
#include "pso/weapon/TItemWeaponSRankLauncher.h"
#include "pso/weapon/TItemWeaponHeavenPunisher.h"
#include "pso/weapon/TItemWeaponDarkMeteor.h"
#include "pso/weapon/TItemWeaponNug2000Bazooka.h"
#include "pso/weapon/TItemWeaponSBerillsHands.h"
#include "pso/weapon/TItemWeaponTsumikiri.h"
#include "pso/system/scene/TEnding.h"
#include "pso/weapon/TItemWeaponRubyBullet.h"
#include "pso/weapon/SpecialProjectileWeapons.h"
#include "pso/weapon/TItemWeaponEvilCurst.h"
#include "pso/weapon/TItemWeaponMechgun.h"
#include "pso/weapon/TItemWeaponSpecialGun.h"
#include "pso/weapon/TItemWeaponBelraCannon.h"
#include "pso/weapon/TItemWeaponGuldMilla.h"
#include "pso/weapon/TItemWeaponDagger.h"
#include "pso/weapon/TItemWeaponHildebluesCane.h"
#include "pso/weapon/TItemWeaponFlowerBouquet.h"
#include "pso/weapon/TItemWeaponWand.h"
#include "pso/weapon/TItemWeaponStrikerOfChao.h"
#include "pso/weapon/TItemWeaponWokOfAkikosShop.h"
#include "pso/weapon/TItemWeaponClaw.h"
#include "pso/weapon/TItemWeaponSorcerersCane.h"
#include "pso/weapon/TItemWeaponDelsabersBuster.h"
#include "pso/weapon/TItemWeaponFlameVisit.h"
#include "pso/weapon/TItemWeaponFrozenShooter.h"
#include "pso/weapon/TItemWeaponHandgun.h"
#include "pso/weapon/TItemWeaponAgito.h"
#include "pso/weapon/TItemWeaponLavisBlade.h"
#include "pso/weapon/TItemWeaponMagicalPiece.h"
#include "pso/weapon/TItemWeaponYamigarasu.h"
#include "pso/weapon/TItemWeaponSRankJCutter.h"
#include "pso/weapon/TItemWeaponSRankSlicer.h"
#include "pso/weapon/TItemWeaponLavisCannon.h"
#include "pso/weapon/TItemWeaponPartisan.h"
#include "pso/weapon/TItemWeaponPsychoWand.h"
#include "pso/weapon/TItemWeaponRod.h"
#include "pso/weapon/TItemWeaponSaber.h"
#include "pso/weapon/TItemWeaponSambaMaracas.h"
#include "pso/weapon/TItemWeaponSBeatsBlade.h"
#include "pso/weapon/TItemWeaponSoulEater.h"
#include "pso/weapon/TItemWeaponSealedJSword.h"
#include "pso/weapon/TItemWeaponSlicer.h"
#include "pso/weapon/TItemWeaponShot.h"
#include "pso/weapon/TItemWeaponStingTip.h"
#include "pso/weapon/TItemWeaponMadamsParasol.h"
#include "pso/weapon/TItemWeaponSword.h"
#include "pso/weapon/TItemWeaponTwinPsychogun.h"
#include "pso/weapon/TItemWeaponCane.h"
#include "pso/weapon/TItemWeaponYasminkov9000M.h"
#include "pso/weapon/TItemWeaponYasminkov3000R.h"
#include "pso/weapon/TItemWeaponYasminkov2000H.h"
#include "pso/weapon/TItemWeaponYasminkov7000V.h"
#include "pso/weapon/TItemWeaponMusashi.h"
#include "pso/weapon/TItemWeaponCard.h"
#include "pso/weapon/TItemWeaponRainbowBaton.h"
#include "pso/weapon/TItemWeaponDarkBridge.h"
#include "pso/weapon/TItemWeaponMorningGlory.h"
#include "pso/weapon/TItemWeaponDarkFlow.h"
#include "pso/weapon/TItemWeaponGuardianna.h"
#include "pso/weapon/TItemWeaponNeisClaw.h"
#include "pso/weapon/TItemWeaponRikasClaw.h"
#include "pso/weapon/TItemWeaponSRankKnuckle.h"
#include "pso/item/ItemChunkBuffers.h"
#include "pso/item/LoadUnloadSet.h"
#include "pso/item/TItemBuff.h"
#include "pso/item/item_pmt.h"
#include "pso/item/TItemLockCountCtrl.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/item/TItemTexLoad.h"
#include "pso/effect/item/TItemEffectWeapon.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/item/drop/TItemDropSub.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/player/PlayerSlots.h"
#include "pso/weapon/TItemWeaponAngelHarp.h"
#include "pso/weapon/TItemWeaponBranchOfPakupaku.h"
#include "pso/weapon/TItemWeaponBringersRifle.h"
#include "pso/weapon/TItemWeaponBroom.h"
#include "pso/weapon/TItemWeaponCaduceus.h"
#include "pso/weapon/TItemWeaponChainSawd.h"
#include "pso/weapon/TItemWeaponChameleonScythe.h"
#include "pso/weapon/TItemWeaponDemolitionComet.h"
#include "pso/weapon/TItemWeaponDoubleCannon.h"
#include "pso/weapon/TItemWeaponDragonsClaw.h"
#include "pso/weapon/TItemWeaponEggBlaster.h"
#include "pso/weapon/TItemWeaponElysion.h"
#include "pso/weapon/TItemWeaponFlightFan.h"
#include "pso/weapon/TItemWeaponFlowerCane.h"
#include "pso/weapon/TItemWeaponGAssassinsSabers.h"
#include "pso/weapon/TItemWeaponGiGueBazooka.h"
#include "pso/weapon/TItemWeaponHarisenBattleFan.h"
#include "pso/weapon/TItemWeaponHeartOfPoumn.h"
#include "pso/weapon/TItemWeaponHildebearsCane.h"
#include "pso/weapon/TItemWeaponHolyRay.h"
#include "pso/weapon/TItemWeaponHugeBattleFan.h"
#include "pso/weapon/TItemWeaponImperialPick.h"
#include "pso/weapon/TItemWeaponInfernoBazooka.h"
#include "pso/weapon/TItemWeaponMadamsUmbrella.h"
#include "pso/weapon/TItemWeaponMarinasBag.h"
#include "pso/weapon/TItemWeaponMaserBeam.h"
#include "pso/weapon/TItemWeaponMeteorCudgel.h"
#include "pso/weapon/TItemWeaponMonkeyKingBar.h"
#include "pso/weapon/TItemWeaponPArmsBlade.h"
#include "pso/weapon/TItemWeaponPanthersClaw.h"
#include "pso/weapon/TItemWeaponPartisanOfLightning.h"
#include "pso/weapon/TItemWeaponPlantainFan.h"
#include "pso/weapon/TItemWeaponPlantainHugeFan.h"
#include "pso/weapon/TItemWeaponProphetsOfMotav.h"
#include "pso/weapon/TItemWeaponRabbitWand.h"
#include "pso/weapon/TItemWeaponRappysFan.h"
#include "pso/weapon/TItemWeaponRifle.h"
#include "pso/weapon/TItemWeaponSRankBazooka.h"
#include "pso/weapon/TItemWeaponSRankClaw.h"
#include "pso/weapon/TItemWeaponSRankMechgun.h"
#include "pso/weapon/TItemWeaponSRankNeedle.h"
#include "pso/weapon/TItemWeaponSRankPsychogun.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/weapon/TItemWeaponSRankScythe.h"
#include "pso/weapon/TItemWeaponSRankShot.h"
#include "pso/weapon/TItemWeaponSRankWand.h"
#include "pso/weapon/TItemWeaponSRankWindmill.h"
#include "pso/weapon/TItemWeaponSRedsBlade.h"
#include "pso/weapon/TItemWeaponSpreadNeedle.h"
#include "pso/weapon/TItemWeaponTechnicalCrozier.h"
#include "pso/weapon/TItemWeaponTheSighOfAGod.h"
#include "pso/weapon/TItemWeaponTwinBlaze.h"
#include "pso/weapon/TItemWeaponWindmill.h"
#include "pso/weapon/TItemWeaponBaranzLauncher.h"
#include "pso/weapon/TItemWeaponDrillLauncher.h"
#include "pso/weapon/TItemWeaponFist.h"
#include "pso/weapon/TItemWeaponFlightCutter.h"
#include "pso/weapon/TItemWeaponSRank.h"
#include "pso/weapon/TItemWeaponSRankBlade.h"
#include "pso/weapon/TItemWeaponSRankGun.h"
#include "pso/weapon/TItemWeaponSRankHarisen.h"
#include "pso/weapon/TItemWeaponTwinkleStar.h"
#include "pso/system/GameModeQueries.h"
#include "pso/item/StatusImmunityLocks.h"
#include "pso/map/Episode.h"
#include "pso/item/Meseta.h"
#include "ArrayCount.h"
#include "pso/item/ItemType.h"
#include "pso/enemy/EnemyRtIndex.h"

// This unit's .sbss, in address order.
ObjectSetData *item_object_set_data;
s32 item_ground_placement_enabled;
FlagWord floor_item_respawn_requested;
LoadUnloadSet *item_class_load_handle;
int lobby_drop_flag;

// Weapon item factories, indexed by the weapon type byte (get_weapon_factory_for_item); 0 = none.
ItemCreateFunction weapon_factory_table[WEAPON_GROUP_COUNT] = {
    NULL,
    TItemWeaponSaber::create,
    TItemWeaponSword::create,
    TItemWeaponDagger::create,
    TItemWeaponPartisan::create,
    TItemWeaponSlicer::create,
    TItemWeaponHandgun::create,
    TItemWeaponRifle::create,
    TItemWeaponMechgun::create,
    TItemWeaponShot::create,
    TItemWeaponCane::create,
    TItemWeaponRod::create,
    TItemWeaponWand::create,
    TItemWeaponClaw::create,
    create_common_weapon,
    TItemWeaponFist::create,
    TItemWeaponAgito::create,
    TItemWeaponSoulEater::create,
    TItemWeaponSpreadNeedle::create,
    TItemWeaponHolyRay::create,
    TItemWeaponInfernoBazooka::create,
    TItemWeaponFlameVisit::create,
    create_common_weapon,
    TItemWeaponSorcerersCane::create,
    TItemWeaponSBeatsBlade::create,
    TItemWeaponPArmsBlade::create,
    TItemWeaponDelsabersBuster::create,
    TItemWeaponBringersRifle::create,
    TItemWeaponEggBlaster::create,
    TItemWeaponPsychoWand::create,
    create_heaven_punisher,
    TItemWeaponLavisCannon::create,
    create_common_weapon,
    TItemWeaponChainSawd::create,
    TItemWeaponCaduceus::create,
    TItemWeaponStingTip::create,
    TItemWeaponMagicalPiece::create,
    TItemWeaponTechnicalCrozier::create,
    TItemWeaponSuppressedGun::create,
    create_common_weapon,
    TItemWeaponHarisenBattleFan::create,
    TItemWeaponYamigarasu::create,
    create_common_weapon,
    create_common_weapon,
    TItemWeaponElysion::create,
    create_common_weapon,
    TItemWeaponMeteorCudgel::create,
    TItemWeaponMonkeyKingBar::create,
    TItemWeaponDoubleCannon::create,
    TItemWeaponHugeBattleFan::create,
    create_photon_field_weapon,
    TItemWeaponSealedJSword::create,
    create_common_weapon,
    create_common_weapon,
    TItemWeaponTwinChakram::create,
    TItemWeaponWokOfAkikosShop::create,
    TItemWeaponLavisBlade::create,
    TItemWeaponDagger::create,
    TItemWeaponMadamsParasol::create,
    TItemWeaponMadamsUmbrella::create,
    TItemWeaponImperialPick::create,
    create_photon_field_weapon,
    TItemWeaponPartisan::create,
    TItemWeaponFlightCutter::create,
    TItemWeaponFlightFan::create,
    TItemWeaponSlicer::create,
    TItemWeaponSpecialGun::create,
    TItemWeaponSpecialGun::create,
    TItemWeaponHandgun::create,
    TItemWeaponFrozenShooter::create,
    TItemWeaponSpecialGun::create,
    TItemWeaponRocketPunch::create,
    TItemWeaponSambaMaracas::create,
    TItemWeaponTwinPsychogun::create,
    TItemWeaponDrillLauncher::create,
    TItemWeaponGuldMilla::create,
    TItemWeaponMechgun::create,
    TItemWeaponBelraCannon::create,
    create_panzer_faust,
    create_common_weapon,
    TItemWeaponWindmill::create,
    TItemWeaponEvilCurst::create,
    TItemWeaponFlowerCane::create,
    TItemWeaponHildebearsCane::create,
    TItemWeaponHildebluesCane::create,
    TItemWeaponRabbitWand::create,
    create_common_weapon,
    create_common_weapon,
    TItemWeaponStrikerOfChao::create,
    TItemWeaponBroom::create,
    TItemWeaponProphetsOfMotav::create,
    TItemWeaponTheSighOfAGod::create,
    TItemWeaponTwinkleStar::create,
    TItemWeaponPlantainFan::create,
    TItemWeaponTwinBlaze::create,
    TItemWeaponMarinasBag::create,
    TItemWeaponDragonsClaw::create,
    TItemWeaponPanthersClaw::create,
    TItemWeaponSRedsBlade::create,
    TItemWeaponPlantainHugeFan::create,
    TItemWeaponChameleonScythe::create,
    TItemWeaponYasminkov3000R::create,
    TItemWeaponSpecialGun::create,
    TItemWeaponBaranzLauncher::create,
    TItemWeaponBranchOfPakupaku::create,
    TItemWeaponHeartOfPoumn::create,
    TItemWeaponYasminkov2000H::create,
    TItemWeaponYasminkov7000V::create,
    TItemWeaponYasminkov9000M::create,
    TItemWeaponMaserBeam::create,
    create_common_weapon,
    TItemWeaponFlowerBouquet::create,
    TItemWeaponSRank::create,
    TItemWeaponSRank::create,
    TItemWeaponSRankBlade::create,
    TItemWeaponSRank::create,
    create_s_rank_slicer_weapon,
    TItemWeaponSRankGun::create,
    TItemWeaponSRankGun::create,
    TItemWeaponSRankMechgun::create,
    TItemWeaponSRankShot::create,
    TItemWeaponSRank::create,
    TItemWeaponSRank::create,
    TItemWeaponSRankWand::create,
    TItemWeaponSRank::create,
    TItemWeaponSRankClaw::create,
    TItemWeaponSRankBazooka::create,
    TItemWeaponSRankNeedle::create,
    TItemWeaponSRankScythe::create,
    TItemWeaponSRank::create,
    TItemWeaponSRank::create,
    TItemWeaponSRankPsychogun::create,
    TItemWeaponSRankPunch::create,
    TItemWeaponSRankWindmill::create,
    TItemWeaponSRankHarisen::create,
    TItemWeaponSRank::create,
    create_s_rank_j_cutter_weapon,
    TItemWeaponMusashi::create,
    create_common_weapon,
    TItemWeaponPhotonLauncher::create,
    TItemWeaponCard::create,
    create_nug2000_bazooka,
    create_s_berills_hands_weapon,
    TItemWeaponSword::create,
    TItemWeaponSaber::create,
    TItemWeaponGiGueBazooka::create,
    create_guardianna,
    TItemWeaponCard::create,
    TItemWeaponMorningGlory::create,
    TItemWeaponPartisanOfLightning::create,
    TItemWeaponCard::create,
    create_common_weapon,
    TItemWeaponRikasClaw::create,
    TItemWeaponAngelHarp::create,
    TItemWeaponDemolitionComet::create,
    TItemWeaponNeisClaw::create,
    TItemWeaponRainbowBaton::create,
    TItemWeaponDarkFlow::create,
    create_dark_meteor_weapon,
    TItemWeaponDarkBridge::create,
    TItemWeaponGAssassinsSabers::create,
    TItemWeaponRappysFan::create,
    create_common_weapon,
    TItemWeaponRubyBullet::create,
    TItemWeaponCard::create,
    TItemWeaponSRankBlade::create,
    TItemWeaponSRankLauncher::create,
    TItemWeaponSRankCard::create,
    TItemWeaponSRankKnuckle::create,
    TItemWeaponSRank::create,
};
// Tool item factories, indexed by the tool type byte.
ItemCreateFunction item_tool_factory_table[TOOL_GROUP_COUNT] = {
    TItemToolMate::create,        TItemToolFluid::create,        TItemToolTechniqueDisk::create,
    TItemToolSolAtomizer::create, TItemToolMoonAtomizer::create, TItemToolStarAtomizer::create,
    TItemToolStatusCure::create,  TItemToolTelepipe::create,     TItemToolTrapVision::create,
    TItemObject::create,          TItemToolGrinder::create,      TItemToolMaterial::create,
    TItemToolMagCell::create,     TItemObject::create,           TItemObject::create,
    TItemToolAddSlot::create,     TItemObject::create,           TItemObject::create,
    TItemObject::create,          TItemObject::create,           TItemToolUseEffect::create,
    TItemToolRandomItem::create,  TItemToolQuestBgm::create,     TItemToolKillCounter::create,
};

// The item class resource sets, one {load, unload} pair each, ended by a null pair;
// init_game_resources hands the table to create_load_unload_set.
ItemClassLoadUnloadEntry item_class_load_unload_table[15] = {
    { load_items, unload_items },
    { TItemWeapon::load_data, TItemWeapon::free },
    { TItemMag::load_data_files, TItemMag::cleanup },
    { TItemProArmor::load_data, TItemProArmor::free },
    { TItemProShield::load_data, TItemProShield::free },
    { TItemProUnit::load_data, TItemProUnit::free },
    { alloc_objects, free_boss_rocks },
    { item_class_slot7_load, NULL },
    { TItemLockCountCtrl::create_instance, TItemTimerEvent::clear_active },
    { TItemLockCountCtrl::init_effect_table, free_all },
    { load_item_kt_afs, TItemTexLoad::free_textures },
    { TItemEffectWeapon::initialize_static_effects, TItemEffectWeapon::free_static_effects },
    { init_item_drop_globals, unload_item_drop_globals },
    { handle_select_confirm, select_confirm_exit_stub },
    { NULL, NULL },
};

extern "C" {
// Item factories by item group (item[0]) and, for armor, by subgroup (item[1]).
ItemCreateFunction item_pro_create_fn_table[4] = {
    0,
    TItemProArmor::create,
    TItemProShield::create,
    TItemProUnit::create,
};
ItemCreateFunction item_create_fn_table[ITEM_TYPE_COUNT] = {
    create_weapon_for_item, create_armor_for_item, TItemMag::create, TItemObject::create_tool, TItemMoney::create,
};
}

void item_class_slot7_load(void) {
    lbl_805D54E0 = 0;
}

G_SpecializableItemDropRequest_6xA2 *G_SpecializableItemDropRequest_6xA2::init() {
    __base_G_StandardDropItemRequest_PC_V3_BB_6x60.init();
    G_UnusedHeader &header =
        __base_G_StandardDropItemRequest_PC_V3_BB_6x60.__base_G_StandardDropItemRequest_DC_6x60.header;
    header.subcommand = SUBCMD_6xA2_SPECIALIZABLE_ITEM_DROP_REQUEST;
    header.size = 10;
    return this;
}

void G_SpecializableItemDropRequest_6xA2::bswap() {
    __base_G_StandardDropItemRequest_PC_V3_BB_6x60.__base_G_StandardDropItemRequest_DC_6x60.bswap();
    bswap_32(reinterpret_cast<u32 *>(&scale_z));
    bswap_32(reinterpret_cast<u32 *>(&set_params[0]));
    bswap_32(reinterpret_cast<u32 *>(&set_params[1]));
    bswap_32(reinterpret_cast<u32 *>(&set_params[2]));
}

void G_SpecializableItemDropRequest_6xA2::send() {
    bswap();
    send_subcommand_to_leader(this);
}

void G_StandardDropItemRequest_DC_6x60::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    room = 0;
    ignore_def = 0;
    rt_index = 0;
    floor = 0;
    header.subcommand = SUBCMD_6x60_STANDARD_DROP_ITEM_REQUEST;
    header.size = 5;
}

G_StandardDropItemRequest_PC_V3_BB_6x60 *G_StandardDropItemRequest_PC_V3_BB_6x60::init() {
    __base_G_StandardDropItemRequest_DC_6x60.init();
    __base_G_StandardDropItemRequest_DC_6x60.header.subcommand = SUBCMD_6x60_STANDARD_DROP_ITEM_REQUEST;
    __base_G_StandardDropItemRequest_DC_6x60.header.size = 6;
    return this;
}

void G_StandardDropItemRequest_DC_6x60::bswap() {
    reinterpret_cast<G_ClientIDHeader *>(&header)->bswap();
    bswap_16(reinterpret_cast<u16 *>(&entity_index));
    bswap_16(reinterpret_cast<u16 *>(&room));
    bswap_16(reinterpret_cast<u16 *>(&ignore_def));
    bswap_32(reinterpret_cast<u32 *>(&pos.x));
    bswap_32(reinterpret_cast<u32 *>(&pos.z));
}

void G_StandardDropItemRequest_PC_V3_BB_6x60::send() {
    __base_G_StandardDropItemRequest_DC_6x60.bswap();
    send_subcommand_to_leader(this);
}

extern "C" {

s32 TItemMenuCtrl::query_flag(s32 flag_bit) {
    if (TItemMenuCtrl::instance != NULL) {
        return TItemMenuCtrl::instance->menu_flags.test_flags_any(1 << flag_bit);
    }
    return 0;
}
}

void PlayerRequirementStats::clear_fields() {
    atp = dfp = mst = ata = evp = lck = 0;
    resist[0] = resist[1] = resist[2] = resist[3] = resist[4] = 0;
}

MagStats *MagStats::init() {
    clear();
    return this;
}

TItem *TObjPlayer::get_equipped_armor() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_ARMOR);
}

TItem *TObjPlayer::get_equipped_shield() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_SHIELD);
}

TItem *TObjPlayer::get_equipped_mag() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_MAG);
}

s32 TObjPlayer::is_script_controlled() {
    return this->control_state == CONTROL_STATE_SCRIPT;
}

void set_first_inventory_item_flag(TPlyCharData *chr) {
    chr->m_inventory.m_items[0].m_present[3] |= 1;
}

void init_game_resources() {
    init_item_chunk_buffers();
    TItemLoad::init_resources();
    item_class_load_handle = create_load_unload_set(item_class_load_unload_table);
    floor_item_respawn_requested.reset();
}

void free_item_globals() {
    delete item_class_load_handle;
    item_class_load_handle = 0;
    TItemLoad::free_all();
    TItemBuff::free_all_and_init();
}

TItem *spawn_dropped_item_from_msg(FloorItem *drop, s32 quiet) {
    TItem *item;
    s8 me;
    s32 act;
    u8 ok;
    item = NULL;
    if (drop != NULL) {
        me = get_current_floor();
        act = is_local_player_off_current_floor();
        ok = 0;
        if (drop->floor == me && act != 1) {
            ok = 1;
        }
        if (ok != 0) {
            item = construct_item(&drop->item);
            if (item != NULL) {
                item->position.x = drop->x;
                item->position.z = drop->z;
                item->room = drop->room_id;
                item->place_on_ground(drop->floor, &item->position.x, 1);
            }
        }
        if (quiet == 0) {
            ((void (*)(s32, s32, TItemData *, f32, f32))add_item_condition)(drop->floor, drop->room_id, &drop->item,
                                                                            drop->x, drop->z);
        }
    }
    return item;
}

void TObjChara::request_box_item_drop(const Vec *, s32 random_item) {
    TObjPlayer *p1;
    TObjPlayer *p2;
    if (this != NULL) {
        p1 = get_player_by_client_id(designated_client_id);
        p2 = get_player_by_client_id(local_client_id);
        if (p1 != 0 && p2 != 0 && is_valid_area_id(get_current_floor_area()) != AREA_PIONEER2_EP1 &&
            (p1->get_floor() != p2->get_floor() || designated_client_id == local_client_id)) {
            if (this->set_index != -1) {
                QuestObjectEntry e = quest_object_entries[this->set_index];
                if (e.drop_id_base != 0xFFFF) {
                    G_SpecializableItemDropRequest_6xA2 packet;
                    G_StandardDropItemRequest_PC_V3_BB_6x60 &extended =
                        packet.__base_G_StandardDropItemRequest_PC_V3_BB_6x60;
                    G_StandardDropItemRequest_DC_6x60 &drop = extended.__base_G_StandardDropItemRequest_DC_6x60;
                    packet.init();
                    drop.floor = get_current_floor();
                    drop.rt_index = RT_INDEX_BOX;
                    drop.pos.x = position.x;
                    drop.pos.z = position.z;
                    drop.room = room;
                    drop.ignore_def = random_item;
                    drop.entity_index = set_index;
                    extended.effective_area = get_current_floor_area();
                    packet.scale_z = scale.z;
                    packet.set_params[0] = set_params[0];
                    packet.set_params[1] = set_params[1];
                    packet.set_params[2] = set_params[2];
                    packet.send();
                }
            }
        }
    }
}

void send_6x60_standard_drop_item_request(TObjEnemy *enemy) {
    TObjPlayer *p1;
    TObjPlayer *p2;
    if (enemy != 0) {
        p1 = get_player_by_client_id(designated_client_id);
        p2 = get_player_by_client_id(local_client_id);
        if (p1 != 0 && p2 != 0) {
            if (is_valid_drop_floor(get_current_floor()) &&
                (p1->get_floor() != p2->get_floor() || designated_client_id == local_client_id)) {
                if (enemy->set_index != -1) {
                    EnemyStateRecord e = enemy_state_records[enemy->set_index];
                    if (e.drop_id != 0xFFFF) {
                        G_StandardDropItemRequest_PC_V3_BB_6x60 pkt;
                        G_StandardDropItemRequest_DC_6x60 &drop = pkt.__base_G_StandardDropItemRequest_DC_6x60;
                        pkt.init();
                        drop.floor = get_current_floor();
                        drop.rt_index = enemy->rt_index;
                        drop.entity_index = enemy->set_index;
                        drop.pos.x = enemy->position.x;
                        drop.pos.z = enemy->position.z;
                        drop.room = enemy->room;
                        pkt.effective_area = get_current_floor_area();
                        Vec v;
                        v.x = drop.pos.x;
                        v.y = 100.0f;
                        v.z = drop.pos.z;
                        if (csnVecterUnder(&v, 1) != 0) {
                            pkt.send();
                        }
                    }
                }
            }
        }
    }
}

// Clears a drop request's position. Dead-stripped from the game: only its 0.0f literal remains.
extern "C" void clear_drop_request_position(Vec *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

TItem *create_armor_for_item(u8 *item) {
    if (item != 0) {
        if (item[1] < ARRAY_COUNT(item_pro_create_fn_table)) {
            if (item_pro_create_fn_table[item[1]] != 0) {
                return item_pro_create_fn_table[item[1]](item);
            }
        }
    }
    return 0;
}

TItem *construct_item(TItemData *data) {
    TItemData *src = data;
    ItemCreateFunction fn;
    if (src != 0) {
        TItemData item = *src;
        item.decode_from_network();
        if (item.isValidGroundDrop()) {
            if (src->data1.data_u8[0] < ITEM_TYPE_COUNT) {
                fn = item_create_fn_table[src->data1.data_u8[0]];
                if (fn != 0) {
                    observe_item_id(item.id);
                    return fn((u8 *)&item);
                }
            }
        }
    }
    return 0;
}

u8 roll_weapon_special_channel15(u8 stars) {
    return roll_weapon_special_for_stars(stars);
}

int check_class_equip_permission(TObjPlayer *player, s32 perm) {
    s32 t = player->appearance.classFlags;
    if (t & CLASS_FLAG_HUNTER) {
        if (!(perm & EQUIP_CLASS_HUNTER))
            return 0;
    } else if (t & CLASS_FLAG_RANGER) {
        if (!(perm & EQUIP_CLASS_RANGER))
            return 0;
    } else if (!(perm & EQUIP_CLASS_FORCE)) {
        return 0;
    }
    if (t & CLASS_FLAG_ANDROID) {
        if (!(perm & EQUIP_CLASS_ANDROID))
            return 0;
    } else if (t & CLASS_FLAG_NEWMAN) {
        if (!(perm & EQUIP_CLASS_NEWMAN))
            return 0;
    } else if (t & CLASS_FLAG_HUMAN) {
        if (!(perm & EQUIP_CLASS_HUMAN))
            return 0;
    }
    if (t & CLASS_FLAG_MALE) {
        if (!(perm & EQUIP_CLASS_MALE))
            return 0;
    } else if (t & CLASS_FLAG_FEMALE) {
        if (!(perm & EQUIP_CLASS_FEMALE))
            return 0;
    }
    return 1;
}

s32 check_equip_requirements(void *self, TItemData *item, s32 *out) {
    TObjPlayer *player_alias;
    s32 flags;
    PlayerRequirementStats st;
    u32 k;
    int meseta_limit;
    s32 r;
    void *player;
    if ((self == 0) || (item == 0)) {
        if (out != 0) {
            *out |= 0x20;
        }
        return 0;
    }
    player = self;
    if (((TObjChara *)player)->obj_isState3_324() || (player_alias = (TObjPlayer *)player)->is_script_controlled()) {
        if (out != 0) {
            *out = 0;
        }
        return 1;
    }
    if (is_quest_active()) {
        k = 0;
        switch (item->data1.data_u8[0]) {
        case ITEM_TYPE_WEAPON:
            k = 1;
            break;

        case ITEM_TYPE_ARMOR:
            switch (item->data1.data_u8[1]) {
            case ARMOR_GROUP_FRAME:
                k = 2;
                break;

            case ARMOR_GROUP_SHIELD:
                k = 3;
                break;

            case ARMOR_GROUP_UNIT:
                k = 4;
                break;
            }

            break;

        case ITEM_TYPE_MAG:
            k = 5;
            break;
        }

        if ((k != 0) && (TItemMenuCtrl::query_flag(k) == 1)) {
            return 0;
        }
    }
    flags = 0;
    switch (item->data1.data_u8[0]) {
    case ITEM_TYPE_WEAPON: {
        WeaponParams *weapon;
        if ((weapon = (WeaponParams *)lookup_item_pmt_record((u8 *)item)) != NULL) {
            if (!check_class_equip_permission((TObjPlayer *)player, (s16)weapon->class_flags)) {
                flags |= 1;
            }
            st.clear_fields();
            player_alias->build_player_equipment_requirement_stats(&st);
            if (st.atp < weapon->atp_required) {
                flags |= 2;
            }
            if (st.ata < weapon->ata_required) {
                flags |= 4;
            }
            if (st.mst < weapon->mst_required) {
                flags |= 8;
            }
        } else {
            flags |= 0x20;
        }
        break;
    }

    case ITEM_TYPE_ARMOR:
        if (item->data1.data_u8[1] != ARMOR_GROUP_UNIT) {
            ArmorPmtEntry *armor;
            if ((armor = (ArmorPmtEntry *)lookup_item_pmt_record((u8 *)item)) != NULL) {
                if (check_class_equip_permission(player_alias, (s16)armor->class_flags) == ((0, 0))) {
                    flags |= 1;
                }
                r = player_alias->get_actor_level_index();
                if (r < armor->required_level) {
                    flags |= 0x10;
                }
            } else {
                flags |= 0x20;
            }
        } else if (check_class_equip_permission((TObjPlayer *)player, EQUIP_CLASS_ANY_ANDROID)) {
            UnitPmtEntry *unit;
            if ((unit = (UnitPmtEntry *)lookup_item_pmt_record((u8 *)item)) != 0) {
                switch (unit->stat) {
                case UNIT_EFFECT_MST:

                case UNIT_EFFECT_TP:

                case UNIT_EFFECT_TP_REGEN:

                case UNIT_EFFECT_TECHNIQUE_LEVELS:

                case UNIT_EFFECT_TIMER_EVENT:
                    flags |= 1;
                    break;

                default:
                    break;
                }

            } else {
                flags |= 0x20;
            }
        }
        break;

    case ITEM_TYPE_MAG: {
        MagPmtRecord *mag;
        if ((mag = (MagPmtRecord *)lookup_item_pmt_record((u8 *)item)) != 0) {
            if (!check_class_equip_permission(player_alias, (s16)mag->class_flags)) {
                flags |= 1;
            }
        } else {
            flags |= 0x20;
        }
        break;
    }

    case ITEM_TYPE_TOOL:
        switch (item->data1.data_u8[1]) {
        case TOOL_GROUP_TECHNIQUE_DISK:
            r = item->data1.data_u8[4];
            {
                u8 lim = get_technique_learn_limit(*(u8 *)&((TObjPlayer *)player)->appearance.classId, r);
                if ((lim == 0xff) || (lim < item->data1.data_u8[2])) {
                    flags |= 1;
                }
            }
            break;

        case TOOL_GROUP_TRAP_VISION:
            if (check_class_equip_permission((TObjPlayer *)player, EQUIP_CLASS_ANY_ANDROID)) {
                flags |= 1;
            }
            break;
        }

        break;

    case ITEM_TYPE_MESETA:
        meseta_limit = MESETA_MAX;
        if (meseta_limit < item->data2.price) {
            flags |= 0x20;
        }
        break;
    }

    if (out != 0) {
        *out = flags;
    }
    if (flags == 0) {
        return 1;
    }
    return 0;
}

TItem *find_unique_combination_target(TObjPlayer *player, TItemData *item) {
    s32 count = 0;
    TItem *found;
    s32 i;
    TItem *e;
    for (i = 0; i != EQUIP_SLOT_COUNT; i++) {
        e = player->get_equipped_item(i);
        if (find_item_combination_recipe(item->data1.data_u8, e) != NULL) {
            found = e;
            count++;
        }
    }
    if (count != 1) {
        found = NULL;
    }
    return found;
}

ItemCombination *find_eligible_combination_recipe(TObjPlayer *player, TItemData *item) {
    TItemData d;
    TItemData d2;
    MagStats mag;
    s16 m;
    ItemCombination *rec;
    TItem *it;
    u8 v;
    rec = NULL;
    if (player != NULL && item != NULL) {
        it = find_unique_combination_target(player, item);
        if (it != NULL) {
            d.init();
            it->copy_to_item_data(&d);
            rec = find_item_combination_recipe(item->data1.data_u8, it);
        } else {
            return 0;
        }
        if (rec->mag_level != 0xFF) {
            if (d.data1.data_u8[0] != ITEM_TYPE_MAG) {
                return 0;
            }
            mag.init();
            d.deserialize_mag(&mag);
            m = rec->mag_level;
            if (mag.get_level() < m) {
                return 0;
            }
        }
        if (rec->grind != 0xFF) {
            if (d.data1.data_u8[0] != ITEM_TYPE_WEAPON) {
                return 0;
            }
            if (d.data1.data_u8[3] < rec->grind) {
                return 0;
            }
        }
        v = rec->level;
        if (v != 0xFF) {
            if (player->get_actor_level_index() < v - 1) {
                return 0;
            }
        }
        v = rec->section_id;
        if (v != 0xFF) {
            if (v != player->get_section_id()) {
                return 0;
            }
        }
        d2.init();
        d2.data1.data_u8[0] = rec->result_item[0];
        d2.data1.data_u8[1] = rec->result_item[1];
        d2.data1.data_u8[2] = rec->result_item[2];
        if (check_equip_requirements(player, &d2, NULL) == 0) {
            return 0;
        }
    }
    return rec;
}

s32 TItemData::is_item_usable(TObjPlayer *player, TItemData *item) {
    if (item->is_wrapped()) {
        return (u8)(1U);
    }
    if ((u8)item->data1.data_u8[0] == ITEM_TYPE_TOOL) {
        if (((ItemToolPmt *)lookup_item_pmt_record(item->data1.data_u8))->flags & 1) {
            return (u8)(1U);
        }
        return (u8)((u8)(find_eligible_combination_recipe(player, item) != 0));
    }
    return (u8)((u8)(find_eligible_combination_recipe(player, item) != 0));
}

void cleanup_game_objects() {
    s32 floor;
    s32 main_phase;
    s32 area;

    reset_ending_stub();
    TItemLoad::create();
    TEquippedWeaponDrawTask::create(tl_particlemodel);
    TEquippedItemDrawTask::create(tl_item_equip);
    main_phase = get_main_phase();
    area = get_current_floor_area();
    floor = get_current_floor();
    item_ground_placement_enabled = 0;
    clear_object_count();
    respawn_missing_floor_items(floor);
    if ((area == AREA_PIONEER2_EP1) || (area == AREA_PIONEER2_EP2)) {
        floor_item_respawn_requested.set(1);
        if ((main_phase != MAIN_PHASE_OFFLINE_GAME) && (main_phase == MAIN_PHASE_ONLINE)) {
            TItemDrop::refresh_drop_table_if_changed();
        }
    }
    if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
        TItemDrop::refresh_drop_table_if_changed();
    }
    if (main_phase == MAIN_PHASE_ONLINE) {
        new TItemDisconnectCtrl;
    }
    item_ground_placement_enabled = 1;
}

s32 compare_item_data_masked(void *item, void *other, s32 mode) {
    u8 *a = (u8 *)item;
    u8 *b = (u8 *)other;
    s32 r;
    s32 m;
    s32 t;
    s32 m2;
    s32 t2;
    r = 0;
    if (a[0] == b[0] && a[1] == b[1]) {
        r = 1;
        if (mode & 7) {
            t = 0;
            if (mode & 1) {
                t = (u8)(a[2] == b[2]);
            }
            m = mode & 2;
            if (m != 0 && !(mode & 4)) {
                t |= a[2] < b[2];
            }
            if (m == 0 && (mode & 4)) {
                t |= a[2] > b[2];
            }
            if (m != 0 && (mode & 4)) {
                t |= (u8)(a[2] != b[2]);
            }
        } else {
            t = 1;
        }
        r &= t;
        if (mode & 0x38) {
            t2 = 0;
            if (mode & 8) {
                t2 = a[3] == b[3];
            }
            m2 = mode & 0x10;
            if (m2 != 0 && !(mode & 0x20)) {
                t2 |= a[3] < b[3];
            }
            if (m2 == 0 && (mode & 0x20)) {
                t2 |= a[3] > b[3];
            }
            if (m2 != 0 && (mode & 0x20)) {
                t2 |= (u8)(a[3] != b[3]);
            }
        } else {
            t2 = 1;
        }
        r &= t2;
        if (mode & 0x40) {
            t = a[4] == b[4];
        } else {
            t = 1;
        }
        r &= t;
    }
    return r;
}

s32 item_identity_matches(u8 *item, u8 *other) {
    s32 result;
    u8 item_type;
    u8 item_group;
    if (item != NULL && other != NULL && (item_type = item[0], item_type == other[0]) &&
        (item_group = item[1], item_group == other[1])) {
        switch ((s32)item_type) {
        case ITEM_TYPE_WEAPON:
            item_type = 0x41;
            return compare_item_data_masked(item, other, 0x41);
        case ITEM_TYPE_ARMOR:
            item_type = 1;
            return compare_item_data_masked(item, other, 1);
        case ITEM_TYPE_MAG:
            item_type = 0;
            return compare_item_data_masked(item, other, 0);
        case ITEM_TYPE_TOOL:
            if (item_group == TOOL_GROUP_TECHNIQUE_DISK) {
                item_type = 0x41;
                return compare_item_data_masked(item, other, 0x41);
            }
            item_type = 1;
            return compare_item_data_masked(item, other, 1);
        case ITEM_TYPE_MESETA:
            item_type = 0;
            return compare_item_data_masked(item, other, 0);
        }
    } else {
        result = 0;
    }
    return 0;
}

u8 get_next_matching_special_index(u8 slot) {
    s16 type;
    s16 next_type;
    s16 amount;
    int next;
    get_weapon_special_type_amount(slot, &type, &amount);
    next = slot + 1;
    get_weapon_special_type_amount((u8)next, &next_type, &amount);
    if ((type != -1) && (next_type != -1)) {
        if (type == next_type) {
            return (u8)next;
        }
        return slot;
    }
    return slot;
}

u8 find_adjacent_matching_slot(u8 slot) {
    s16 prev_type;
    s16 type;
    s16 amount;
    int prev;

    prev = slot - 1;
    get_weapon_special_type_amount((u8)prev, &prev_type, &amount);
    get_weapon_special_type_amount(slot, &type, &amount);
    if ((prev_type != -1) && (type != -1)) {
        if (prev_type == type) {
            return (u8)prev;
        }
        return slot;
    }
    return slot;
}

s32 is_local_player_off_current_floor() {
    TObjPlayer *player;
    s32 floor;

    if (is_split_screen()) {
        return 0;
    }
    player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        floor = get_current_floor();
        return floor - player->get_floor() ? 1 : 0;
    }
    return 0;
}

s32 is_valid_area_id(s32 index) {
    if ((index >= 0) && (index < AREA_COUNT)) {
        return 1;
    }
    return 0;
}

s32 is_valid_drop_floor(s32 floor) {
    if ((floor >= 0) && (floor < FLOOR_COUNT)) {
        return 1;
    }
    return 0;
}

s32 calc_price_of(TItemData *data) {
    if (data != NULL) {
        return data->calc_price();
    }
    return 0;
}

s32 TShopEquipmentSellWindow::get_item_data_value(TItem *item) {
    TItemData data;

    if (item != NULL) {
        item->copy_to_item_data(&data);
        return data.calc_price();
    }
    return 0;
}

void handle_player_event(s32 client, s32 slot) {
    TObjPlayer *player;
    TItem *item;
    player = get_player_by_client_id((u16)client);
    if ((player != NULL) &&
        ((player->is_locally_controlled() == 1) ||
         ((player->obj_isState3_324() == 1) && ((s32)local_client_id == (s32)designated_client_id)) ||
         ((player->is_script_controlled() == 1) && ((s32)local_client_id == (s32)designated_client_id)))) {
        item = NULL;
        switch (slot) {
        case 0:
            item = player->get_equipped_weapon();
            break;
        case 1:
            item = player->get_equipped_armor();
            break;
        case 2:
            item = player->get_equipped_shield();
            break;
        case 3:
            item = player->get_equipped_mag();
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            // Units 4-7 -> EQUIP_SLOT_UNIT_1..EQUIP_SLOT_UNIT_4.
            item = player->get_equipped_item(slot + 5);
            break;
        default:
            break;
        }
        if (item != NULL) {
            player->send_6x26_unequip_item(item->get_item_id());
        }
    }
}

void forward_to_player(int id, TItemData *item) {
    TObjPlayer *player;
    if (item != NULL) {
        player = get_player_by_client_id((u16)id);
        if ((player != NULL) &&
            ((player->is_locally_controlled() == 1) ||
             ((player->obj_isState3_324() == 1) && ((s32)local_client_id == (s32)designated_client_id)) ||
             ((player->is_script_controlled() == 1) && ((s32)local_client_id == (s32)designated_client_id)))) {
            player->request_inventory_item(item);
            send_6x25_equip_item(player, item->id, 0);
        }
    }
}

void normalize_drop_area(s32 *p) {
    s32 v;
    if (is_quest_active() && p != NULL) {
        switch (*p) {
        case AREA_BATTLE1:
        case AREA_BATTLE2:
            *p = TItemDropSub::get_box_drop_area();
            return;
        }
    }
    if (get_episode() == EPISODE_1) {
        if (p != NULL) {
            v = *p;
            if (v > AREA_RUINS3) {
                switch (v) {
                case AREA_DRAGON:
                    *p = AREA_CAVE1;
                    break;
                case AREA_DE_ROL_LE:
                    *p = AREA_MINE1;
                    break;
                case AREA_VOL_OPT:
                    *p = AREA_RUINS1;
                    break;
                default:
                    *p = AREA_RUINS3;
                    break;
                }
            } else if (v < AREA_FOREST1) {
                *p = AREA_FOREST1;
            }
        }
    } else if (p != NULL) {
        v = *p;
        if (v >= AREA_VR_TEMPLE_ALPHA && v < AREA_COUNT) {
            // The Episode 1 area whose drops each Episode 2 area uses.
            s32 remap[AREA_COUNT - AREA_VR_TEMPLE_ALPHA] = {
                AREA_FOREST1, // VR Temple Alpha
                AREA_FOREST2, // VR Temple Beta
                AREA_CAVE1,   // VR Spaceship Alpha
                AREA_CAVE2,   // VR Spaceship Beta
                AREA_RUINS1,  // Central Control Area
                AREA_CAVE3,   // Jungle North
                AREA_MINE1,   // Jungle East
                AREA_MINE2,   // Mountain
                AREA_RUINS1,  // Seaside
                AREA_RUINS2,  // Seabed Upper
                AREA_RUINS3,  // Seabed Lower
                AREA_RUINS2,  // Gal Gryphon
                AREA_RUINS3,  // Olga Flow
                AREA_CAVE1,   // Barba Ray
                AREA_CAVE3,   // Gol Dragon
                AREA_RUINS1,  // Seaside Night
                AREA_RUINS3,  // Tower
            };
            *p = remap[(u32)(v - AREA_VR_TEMPLE_ALPHA)];
        }
    }
}

void handle_select_confirm() {
    TPlyCharData *chr;

    if ((quest_hack_check_a_stub() == 1) || (quest_hack_check_b_stub() == 1)) {
        mark_selected();
        chr = (TPlyCharData *)TAdSinglePlyChrSelectGC::get_char_index(0xFFFF);
        if (chr != NULL) {
            set_first_inventory_item_flag(chr);
        }
    }
}

void select_confirm_exit_stub(void) {}

ItemCreateFunction get_weapon_factory_for_item(u8 *item) {
    u8 i = item[1];
    if (i < ARRAY_COUNT(weapon_factory_table)) {
        return weapon_factory_table[i];
    }
    return create_common_weapon;
}

ItemCreateFunction get_tool_factory_for_item(u8 *item) {
    u8 i = item[1];
    if (i < ARRAY_COUNT(item_tool_factory_table)) {
        return item_tool_factory_table[i];
    }
    return TItemObject::create;
}

int get_drop_flag() {
    return lobby_drop_flag;
}

void mark_selected() {
    lobby_drop_flag = 1;
}

void forward_message(char *buf, TItemData *item) {
    if (item != 0U) {
        item->format_item_name(buf);
    }
}

s32 get_item_data(const TItemData *item) {
    if (item != NULL) {
        return get_item_icon_index(item);
    }
    return 0;
}

int get_sync_counter(u16 index) {
    return item_sync_counter_table[index];
}

void set_boss_buf_entry(int value, u16 index) {
    item_sync_counter_table[index] = value;
}
