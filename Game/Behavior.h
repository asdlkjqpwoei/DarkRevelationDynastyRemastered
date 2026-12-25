#pragma once
#include "Logic.h"

class Behavior
{
	public:
		static void ActionPanelCancel(Engine& Runtime, GameValue Self);
		static void ActionPanelConfirm(Engine& Runtime, GameValue Self);
		static bool ActorEffectHasExpired(Engine& Runtime, GameValue Self);
		static bool ActorFilterMatches(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void ActorOwnerAttack(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerAttackPower(Engine& Runtime, GameValue Self);
		static void ActorOwnerClearStatuses(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerCreateStatusEntry(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerFindReplacementTarget(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerFindTarget(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerHitReactionTicks(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerHorizontalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerHorizontalRangeStart(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerMaxHealth(Engine& Runtime, GameValue Self);
		static void ActorOwnerOnStateChange(Engine& Runtime, GameValue Self, GameValue IntA);
		static GameValue ActorOwnerPrimaryActionChance(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerSecondaryActionChance(Engine& Runtime, GameValue Self);
		static void ActorOwnerSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static GameValue ActorOwnerTargetRangeX(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerTargetRangeY(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerVerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue ActorOwnerVerticalRangeStart(Engine& Runtime, GameValue Self);
		static bool ActorStatusAdvanceDuration(Engine& Runtime, GameValue Self);
		static void ActorStatusApplyToUnit(Engine& Runtime, GameValue Self);
		static void ActorStatusOnExpire(Engine& Runtime, GameValue Self);
		static GameValue ActorStatusStatusCode(Engine& Runtime, GameValue Self);
		static bool AnimatedObjectCanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void AnimatedObjectDraw3(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Width,
			GameValue Height,
			GameValue Color,
			GameValue Anchor);
		static GameValue AnimatedObjectImageAtIndex(Engine& Runtime, GameValue Self, GameValue Index);
		static void AnimatedObjectOnActionChanged(
			Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action);
		static void AnimatedObjectOnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void AnimatedObjectOnAttach(Engine& Runtime, GameValue Self);
		static void AnimatedObjectOnDetach(Engine& Runtime, GameValue Self);
		static void AnimatedObjectOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void AnimatedObjectSetFacing(Engine& Runtime, GameValue Self, GameValue IntH);
		static bool AnimatedObjectShouldLoop(Engine& Runtime, GameValue Self);
		static void AnimatedObjectTick(Engine& Runtime, GameValue Actor);
		static GameValue BattleObjectAccuracy(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectApplyDamageResistance(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType);
		static GameValue BattleObjectAttackerLevel(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectAttackPower(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectCalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static bool BattleObjectCanReceiveEffects(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectCombatLevel(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectCriticalChance(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectCriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectDefenderLevel(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectDefensePower(Engine& Runtime, GameValue Self);
		static void BattleObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void BattleObjectDraw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue BattleObjectEvasion(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectFindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue BattleObjectFirstResistance(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectGetX(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectHealth(Engine& Runtime, GameValue Self);
		static bool BattleObjectIntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static bool BattleObjectIsHittable(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectMana(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectMaxHealth(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectMaxMana(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectModifyOutgoingDamage(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue Damage);
		static void BattleObjectOnEffectHit(
			Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit);
		static void BattleObjectOnHit(
			Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static void BattleObjectOnImpact(Engine& Runtime, GameValue Self);
		static void BattleObjectOnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static void BattleObjectOnTick(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectPhysicalResistance(Engine& Runtime, GameValue Self);
		static void BattleObjectResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue BattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static bool BattleObjectRollHit(Engine& Runtime, GameValue Self, GameValue BattleObject);
		static GameValue BattleObjectSecondResistance(Engine& Runtime, GameValue Self);
		static void BattleObjectSetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
		static void BattleObjectSetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY);
		static GameValue BattleObjectStateModifier(Engine& Runtime, GameValue Self);
		static GameValue BattleObjectThirdResistance(Engine& Runtime, GameValue Self);
		static GameValue BattleUnitAdditionalDamage(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject);
		static void BattleUnitAttack(Engine& Runtime, GameValue Self);
		static bool BattleUnitCanAttack(Engine& Runtime, GameValue Self);
		static bool BattleUnitCanLaunch(Engine& Runtime, GameValue Self);
		static bool BattleUnitCanMove(Engine& Runtime, GameValue Self);
		static bool BattleUnitCanSetAttribute(Engine& Runtime, GameValue Self);
		static GameValue BattleUnitCollectTargets(Engine& Runtime, GameValue Self);
		static GameValue BattleUnitCreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX);
		static void BattleUnitDeactivate(Engine& Runtime, GameValue Self);
		static GameValue BattleUnitDeathDelay(Engine& Runtime, GameValue Self);
		static GameValue BattleUnitEffectiveHorizontalValue(Engine& Runtime, GameValue Self);
		static void BattleUnitMove(Engine& Runtime, GameValue Self, GameValue MoveCode);
		static void BattleUnitOnContact(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject);
		static void BattleUnitResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue BattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static void BattleUnitSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static void BattleUnitSetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints);
		static void BattleUnitStartDefeat(Engine& Runtime, GameValue Self);
		static void BattleUnitTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static void BattleUnitUpdateActionState(Engine& Runtime, GameValue Self);
		static void CombatAddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static void CombatAwardDrops(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static bool CombatCanAct(Engine& Runtime, GameValue Self);
		static bool CombatCanAwardDrops(Engine& Runtime, GameValue Self);
		static bool CombatCanTravelToRoom(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue CombatCreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue WorldX,
			GameValue WorldY,
			GameValue ActionIndex,
			GameValue Facing);
		static GameValue CombatCreateInterfaceImages(Engine& Runtime, GameValue Self);
		static GameValue CombatCreateMapObject(Engine& Runtime, GameValue Self);
		static GameValue CombatCurrentEnemy(Engine& Runtime, GameValue Self);
		static void CombatEnterRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue CombatExitRoomIndex(Engine& Runtime, GameValue Self);
		static GameValue CombatGetMenu(Engine& Runtime, GameValue Self);
		static bool CombatHasRoomEvent(Engine& Runtime, GameValue Self);
		static bool CombatIsRoomAvailable(Engine& Runtime, GameValue Self);
		static bool CombatIsRoomCleared(Engine& Runtime, GameValue Self, GameValue Index);
		static bool CombatIsRoomKnown(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue CombatMapWidth(Engine& Runtime, GameValue Self);
		static GameValue CombatNextRoomIndex(Engine& Runtime, GameValue Self);
		static void CombatOnActorChanged(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static void CombatOnActorRemoved(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static void CombatOnAreaResolved(Engine& Runtime, GameValue Self);
		static void CombatOnCombatEntry(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry);
		static void CombatOnCombatState(Engine& Runtime, GameValue Self, GameValue IncomingCombatState);
		static void CombatOnEntryComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry);
		static void CombatOnMapContact(Engine& Runtime, GameValue Self, GameValue MapObject);
		static void CombatOnStateComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatState);
		static void CombatPositionObject(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue WorldX);
		static void CombatRemoveBreakableReference(Engine& Runtime, GameValue Self, GameValue BreakableObject);
		static void CombatRemoveEnemyReference(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static GameValue CombatRoomAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue CombatRoomCount(Engine& Runtime, GameValue Self);
		static GameValue CombatRoomDisplayValue(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static void CombatSetMap(Engine& Runtime, GameValue Self, GameValue MapObject);
		static GameValue CombatStageName(Engine& Runtime, GameValue Self);
		static GameValue CombatStartRoom(Engine& Runtime, GameValue Self);
		static GameValue CompanionVerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue CompanionVerticalRangeStart(Engine& Runtime, GameValue Self);
		static void DialoguePanelCancel(Engine& Runtime, GameValue Self);
		static void DialoguePanelConfirm(Engine& Runtime, GameValue Self);
		static void EnemyActorUpdateEnemyAction(Engine& Runtime, GameValue Self);
		static GameValue GameLoopCreatePauseOverlay(Engine& Runtime, GameValue Self);
		static bool GameLoopIsBack(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static bool GameLoopIsConfirm(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void GameLoopOnShutdown(Engine& Runtime, GameValue Self);
		static void GameLoopOnStart(Engine& Runtime, GameValue Self);
		static void GameLoopPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void GameLoopPointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void GameLoopPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void HeroActorDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath);
		static GameValue HeroActorEnergyInterval(Engine& Runtime, GameValue Self);
		static void HeroActorOnDetach(Engine& Runtime, GameValue Self);
		static void HeroActorOnHit(
			Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static GameValue HeroActorRecoveryInterval(Engine& Runtime, GameValue Self);
		static void HeroActorSelectAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static GameValue HeroActorSkillCooldown(Engine& Runtime, GameValue Self);
		static void HeroActorUpdateSkillCost(Engine& Runtime, GameValue Self);
		static void HeroPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y);
		static bool HeroPanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static GameValue HeroPanelPanelImage(Engine& Runtime, GameValue Self);
		static GameValue InteractiveObjectCreateActorGroup(Engine& Runtime, GameValue Self, GameValue Capacity);
		static GameValue InteractiveObjectCreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue SpriteIndex);
		static GameValue InteractiveObjectCreateCollisionBounds(Engine& Runtime,
			GameValue Self,
			GameValue Radius,
			GameValue Text,
			GameValue Enabled,
			GameValue CollisionBoundsData);
		static void InteractiveObjectOnAttach(Engine& Runtime, GameValue Self);
		static void InteractiveObjectOnDetach(Engine& Runtime, GameValue Self);
		static void InterfaceImagesDraw3(Engine& Runtime, GameValue Self, GameValue Context);
		static void InterfaceImagesRefresh(Engine& Runtime, GameValue Self);
		static void InterfaceImagesReleaseImages(Engine& Runtime, GameValue Self);
		static void ItemApplyBonuses(Engine& Runtime, GameValue Self, GameValue ApplyBonusesData);
		static GameValue ItemAttackPower(Engine& Runtime, GameValue Self);
		static GameValue ItemBasePrice(Engine& Runtime, GameValue Self);
		static bool ItemCanEquip(Engine& Runtime, GameValue Self);
		static bool ItemCanUpgrade(Engine& Runtime, GameValue Self);
		static GameValue ItemClassMask(Engine& Runtime, GameValue Self);
		static void ItemCopyFrom(Engine& Runtime, GameValue Self, GameValue Item);
		static void ItemCopyTo(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue ItemCreateMessagePanel(Engine& Runtime, GameValue Self);
		static GameValue ItemDefensePower(Engine& Runtime, GameValue Self);
		static GameValue ItemDisplayName(Engine& Runtime, GameValue Self);
		static void ItemDraw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawIndex);
		static void ItemDraw2(
			Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode);
		static void ItemDraw3(
			Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode);
		static void ItemDraw4(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void ItemDraw5(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue Draw5Index, GameValue Y, GameValue DrawMode);
		static void ItemDraw6(Engine& Runtime,
			GameValue Self,
			GameValue DrawContext,
			GameValue Draw6Index,
			GameValue IncomingUnused,
			GameValue DrawMode);
		static GameValue ItemItemName(Engine& Runtime, GameValue Self);
		static GameValue ItemItemType(Engine& Runtime, GameValue Self);
		static GameValue ItemLevelDescription(Engine& Runtime, GameValue Self);
		static bool ItemMatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex);
		static bool ItemMeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level);
		static GameValue ItemModifierAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue ItemModifierCount(Engine& Runtime, GameValue Self);
		static GameValue ItemNameColor(Engine& Runtime, GameValue Self);
		static GameValue ItemNameColorCode(Engine& Runtime, GameValue Self);
		static void ItemPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y);
		static GameValue ItemPurchasePrice(Engine& Runtime, GameValue Self);
		static GameValue ItemQualityRank(Engine& Runtime, GameValue Self);
		static GameValue ItemRequiredLevel(Engine& Runtime, GameValue Self);
		static void ItemRollAttributes(Engine& Runtime, GameValue Self);
		static void ItemRollModifiers(Engine& Runtime, GameValue Self);
		static GameValue ItemSellPrice(Engine& Runtime, GameValue Self);
		static GameValue ItemSkillIndex(Engine& Runtime, GameValue Self);
		static GameValue ItemSlot(Engine& Runtime, GameValue Self);
		static GameValue ItemStatDescription(Engine& Runtime, GameValue Self);
		static void ItemSwapWith(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue ItemTypeDescription(Engine& Runtime, GameValue Self);
		static GameValue ItemTypeName(Engine& Runtime, GameValue Self);
		static void ItemUpgrade(Engine& Runtime, GameValue Self);
		static GameValue ItemUpgradePercent(Engine& Runtime, GameValue Self);
		static GameValue ItemUpgradePrice(Engine& Runtime, GameValue Self);
		static void ItemUpgradeToLimit(Engine& Runtime, GameValue Self);
		static void ItemWriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
		static void LabelRowDraw(Engine& Runtime,
			GameValue Self,
			GameValue DrawContext,
			GameValue DrawIndex,
			GameValue Y,
			GameValue DrawMode);
		static GameValue LabelRowMeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue LabelRowMeasureWidth(Engine& Runtime, GameValue Self);
		static void MiniMapPanelDraw2(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue MovementTargetActorChance(Engine& Runtime, GameValue Self);
		static bool MovementTargetCanGrantRewards(Engine& Runtime, GameValue Self);
		static bool MovementTargetCanUseSkill(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetFinalRoom(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetInitialRoom(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetNextEnemyType(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue MovementTargetRoomParameter(Engine& Runtime, GameValue Self, GameValue ParameterIndex);
		static GameValue MovementTargetStageMaximumLevel(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetStageMinimumLevel(Engine& Runtime, GameValue Self);
		static GameValue MovementTargetStageVariant(Engine& Runtime, GameValue Self);
		static void MovementTargetUpdateRewards(Engine& Runtime, GameValue Self);
		static void OptionPanelActivateChoice(Engine& Runtime, GameValue Self);
		static void OptionPanelHandleAction(Engine& Runtime, GameValue Self);
		static void OverlayDraw(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static bool OverlayHandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool OverlayPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void OverlayTick(Engine& Runtime, GameValue Self);
		static void PanelClose(Engine& Runtime, GameValue Self);
		static void PanelDraw(Engine& Runtime, GameValue Self, GameValue Context);
		static void PanelDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static GameValue PanelEventsLabels(Engine& Runtime, GameValue Self);
		static bool PanelHandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool PanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void PanelOnDetach(Engine& Runtime, GameValue Self);
		static bool PanelPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static bool PanelPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PanelSetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void PanelStackOnTick(Engine& Runtime, GameValue Self);
		static void PanelTick(Engine& Runtime, GameValue Self);
		static void PortraitDialogueFinishDialogue(Engine& Runtime, GameValue Self);
		static void RewardDialogGrant(Engine& Runtime, GameValue Self, GameValue GrantInput);
		static void SceneAdvanceIntro(Engine& Runtime, GameValue Self);
		static void SceneDraw(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static void SceneDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static void SceneDrawIntro(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static bool SceneHasIntro(Engine& Runtime, GameValue Self);
		static void SceneLoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static void SceneOnSceneEvent(Engine& Runtime, GameValue Self);
		static void SceneOnTick(Engine& Runtime, GameValue Self);
		static void SceneTick(Engine& Runtime, GameValue Self);
		static void SlotPanelActivateSlot(Engine& Runtime, GameValue Self);
		static void SlotPanelCancel(Engine& Runtime, GameValue Self);
		static GameValue SlotPanelCreatePreview(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SlotPanelSlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput);
		static GameValue SlotPanelSlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput);
		static void StoryScenePrepareStory(Engine& Runtime, GameValue Self);
		static void TextListenerOnFailure(Engine& Runtime, GameValue Self, GameValue InputText);
		static void TextListenerOnSuccess(Engine& Runtime, GameValue Self);
		static void WorldObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void WorldObjectDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath);
		static GameValue WorldObjectGetX(Engine& Runtime, GameValue Self);
		static void WorldObjectOnAttach(Engine& Runtime, GameValue Self);
		static void WorldObjectOnDetach(Engine& Runtime, GameValue Self);
		static void WorldObjectSetActive(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void WorldObjectSetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue Elevation, GameValue WorldY);
		static void WorldObjectTick(Engine& Runtime, GameValue Self);
};
