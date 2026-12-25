#pragma once
#include "Engine.h"

class ActorGroupLogic
{
	public:
		static void ClearObjects(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Enable(Engine& Runtime, GameValue Self);
		static GameValue FilterActors(Engine& Runtime, GameValue Self, GameValue ActorGroup, GameValue ActorFilter);
		static void InitializeActorGroup(Engine& Runtime, GameValue Self);
		static GameValue ObjectAt(Engine& Runtime, GameValue Self, GameValue ObjectIndex);
		static GameValue ObjectCount(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static GameValue SelectWorldObject(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BattleEffectLogic
{
	public:
		static GameValue GetEffectValue(Engine& Runtime, GameValue Self);
		static GameValue GetFrameTextAt(Engine& Runtime, GameValue GetFrameTextAtCode);
		static GameValue GetHitMode(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeBattleEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue EffectType,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void InitializeBattleEffectByType(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue BattleEffectType,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction,
			GameValue DurationTicks);
		static void InitializeDefaultBattleEffect(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
		static void SetEffectValue(Engine& Runtime, GameValue Self, GameValue IntB);
};

class CombatLogic
{
	public:
		static GameValue ActorAt(Engine& Runtime, GameValue Self, GameValue ActorIndex);
		static GameValue ActorCount(Engine& Runtime, GameValue Self);
		static GameValue ActorsOfType(Engine& Runtime, GameValue Self, GameValue ActorsOfTypeCode);
		static void AddActor(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void AddBreakable(Engine& Runtime, GameValue Self, GameValue BreakableObject);
		static void AddCompanion(Engine& Runtime, GameValue Self, GameValue Companion);
		static void AddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static void AddMapDecoration(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void AddMapEffect(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void AddSceneEffect(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void AwardDrops(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static bool CanAct(Engine& Runtime, GameValue Self);
		static bool CanAwardDrops(Engine& Runtime, GameValue Self);
		static bool CanTravelToRoom(Engine& Runtime, GameValue Self, GameValue);
		static void ClearActors(Engine& Runtime, GameValue Self);
		static void ClearBreakables(Engine& Runtime, GameValue Self);
		static GameValue CollectAllies(Engine& Runtime, GameValue Self);
		static GameValue CollectOpponents(Engine& Runtime, GameValue Self);
		static GameValue CreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue WorldX,
			GameValue WorldY,
			GameValue ActionIndex,
			GameValue Facing);
		static void CreateBattleEffect(Engine& Runtime, GameValue Self, GameValue HeroActor);
		static GameValue CreateCollisionBounds(
			Engine& Runtime, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData);
		static GameValue CreateCombatActor(Engine& Runtime,
			GameValue Self,
			GameValue EnemyIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Facing);
		static GameValue CreateCombatEntry(Engine& Runtime, GameValue Item, GameValue SpawnX, GameValue Elevation);
		static GameValue CreateInterfaceImages(Engine& Runtime, GameValue Self);
		static GameValue CreateMapObject(Engine& Runtime, GameValue Self);
		static GameValue CurrentActorGroup(Engine& Runtime, GameValue Self);
		static GameValue CurrentEnemy(Engine& Runtime, GameValue Self);
		static GameValue CurrentRoomIndex(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue EnemyAt(Engine& Runtime, GameValue Self, GameValue EnemyIndex);
		static void EnterRoom(Engine& Runtime, GameValue Self, GameValue);
		static GameValue ExitRoomIndex(Engine& Runtime, GameValue Self);
		static GameValue FindAlliesInBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue FindOpponentsInBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue GetActors(Engine& Runtime, GameValue Self);
		static GameValue GetEnemies(Engine& Runtime, GameValue Self);
		static GameValue GetInterfaceImages(Engine& Runtime, GameValue Self);
		static GameValue GetMapObject(Engine& Runtime, GameValue Self);
		static GameValue GetMenu(Engine& Runtime, GameValue Self);
		static GameValue GetPlayer(Engine& Runtime, GameValue Self);
		static GameValue GetRoomLabel(Engine& Runtime);
		static bool HandleHeldKey(Engine& Runtime, GameValue Scene, GameValue Key);
		static bool HandleKey(Engine& Runtime, GameValue Scene, GameValue Key);
		static bool HasRoomEvent(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeCombat(Engine& Runtime, GameValue Self);
		static bool IsRoomActive(Engine& Runtime, GameValue Self);
		static bool IsRoomAvailable(Engine& Runtime, GameValue Self);
		static bool IsRoomCleared(Engine& Runtime, GameValue Self, GameValue);
		static bool IsRoomKnown(Engine& Runtime, GameValue Self, GameValue);
		static void LoadMap(Engine& Runtime, GameValue Self, GameValue MapObject);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static GameValue MapWidth(Engine& Runtime, GameValue Self);
		static GameValue NextEnemyType(Engine& Runtime, GameValue Self);
		static GameValue NextRoomIndex(Engine& Runtime, GameValue Self);
		static void OnActorChanged(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static void OnActorRemoved(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static void OnAreaResolved(Engine& Runtime, GameValue Self);
		static void OnCombatEntry(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry);
		static void OnCombatState(Engine& Runtime, GameValue Self, GameValue IncomingCombatState);
		static void OnEntryComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry);
		static void OnMapContact(Engine& Runtime, GameValue Self, GameValue IncomingMapObject);
		static void OnSceneEvent(Engine& Runtime, GameValue Self);
		static void OnStateComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatState);
		static void OnTick(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static bool PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PositionObject(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue WorldX);
		static GameValue QueryMap(Engine& Runtime,
			GameValue Self,
			GameValue QueryMapInput,
			GameValue QueryMapInput2,
			GameValue,
			GameValue,
			GameValue QueryMapInput3,
			GameValue QueryMapInput4);
		static void ReleaseRoomData(Engine& Runtime);
		static void RemoveActor(Engine& Runtime, GameValue Self, GameValue Companion);
		static void RemoveBreakableReference(Engine& Runtime, GameValue Self, GameValue BreakableObject);
		static void RemoveEnemyReference(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static GameValue RoomAt(Engine& Runtime, GameValue Self, GameValue);
		static GameValue RoomCount(Engine& Runtime, GameValue Self);
		static GameValue RoomDisplayValue(Engine& Runtime, GameValue Self, GameValue);
		static GameValue RoomObjectCount(Engine& Runtime, GameValue Self);
		static void SelectRoom(Engine& Runtime, GameValue Self, GameValue);
		static void SetMap(Engine& Runtime, GameValue Self, GameValue MapObject);
		static void SetRoomLabel(Engine& Runtime, GameValue ObjectLabel);
		static GameValue StageMaximumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageMinimumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageName(Engine& Runtime, GameValue Self);
		static GameValue StageVariant(Engine& Runtime, GameValue Self);
		static GameValue StartRoom(Engine& Runtime, GameValue Self);
};

class CombatActorLogic
{
	public:
		static GameValue ActorDefinitionIndex(Engine& Runtime, GameValue Self);
		static GameValue ActorHeight(Engine& Runtime, GameValue Self);
		static GameValue ActorWidth(Engine& Runtime, GameValue Self);
		static void AimAtPosition(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY);
		static void Attack(Engine& Runtime, GameValue Self);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static bool CanReceiveEffects(Engine& Runtime, GameValue Self);
		static bool CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static GameValue CollectTargets(Engine& Runtime, GameValue Self);
		static GameValue CreateCombatActor(Engine& Runtime,
			GameValue Combat,
			GameValue Index,
			GameValue EnemyIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue FindReplacementTarget(Engine& Runtime, GameValue Self);
		static GameValue FindTarget(Engine& Runtime, GameValue Self);
		static GameValue FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue GetActorIndex(Engine& Runtime, GameValue Self);
		static GameValue GetPortraitIndex(Engine& Runtime, GameValue Self);
		static GameValue GetSpawnData(Engine& Runtime, GameValue Self);
		static bool HasSpecialName(Engine& Runtime, GameValue Self);
		static GameValue HitReactionTicks(Engine& Runtime, GameValue Self);
		static void InitializeCombatActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Index,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Facing);
		static bool IsAlternateDefinition(Engine& Runtime, GameValue Self);
		static bool IsBasicAction(Engine& Runtime, GameValue Self);
		static bool IsStandardActor(Engine& Runtime, GameValue Self);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnEffectHit(Engine& Runtime, GameValue Self, GameValue IncomingBattleEffect, GameValue BattleUnit);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex);
		static bool Overlaps(Engine& Runtime, GameValue Self, GameValue BattleObject);
		static GameValue PrimaryActionChance(Engine& Runtime, GameValue Self);
		static void RefreshStats(Engine& Runtime, GameValue Self);
		static void ResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue BattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static GameValue SecondaryActionChance(Engine& Runtime, GameValue Self);
		static void SetActive(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static void SetSpawnData(Engine& Runtime, GameValue Self, GameValue SetSpawnDataData);
		static void SetTargetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY);
		static void StartDefeat(Engine& Runtime, GameValue Self);
		static GameValue TargetRangeX(Engine& Runtime, GameValue Self);
		static GameValue TargetRangeY(Engine& Runtime, GameValue Self);
		static void UpdateHitReaction(Engine& Runtime, GameValue Self);
		static bool UsesStandardDefinition(Engine& Runtime, GameValue Self);
		static bool UsesStandardRules(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeStart(Engine& Runtime, GameValue Self);
};

class CombatTutorialLogic
{
	public:
		static void AdvanceLesson(Engine& Runtime, GameValue Scene);
		static void AwardDrops(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static bool CanAwardDrops(Engine& Runtime, GameValue Self);
		static GameValue CreateHud(Engine& Runtime, GameValue Self);
		static GameValue CreateMap(Engine& Runtime, GameValue Self);
		static GameValue CreateMapObject(Engine& Runtime,
			GameValue Scene,
			GameValue Name,
			GameValue RoomIndex,
			GameValue WorldX,
			GameValue WorldY,
			GameValue ActionIndex,
			GameValue Facing);
		static void Draw(Engine& Runtime, GameValue Scene, GameValue Context);
		static void EnemyDefeated(Engine& Runtime, GameValue Scene, GameValue IncomingCombatActor);
		static GameValue GetMenu(Engine& Runtime, GameValue Scene);
		static bool HandleHeldKey(Engine& Runtime, GameValue Scene, GameValue Button);
		static bool HandleKey(Engine& Runtime, GameValue Scene, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeCombatTutorial(Engine& Runtime, GameValue Scene);
		static void InitializeMap(Engine& Runtime, GameValue Scene, GameValue Map);
		static void LeaveTutorial(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Scene, GameValue StepIndex);
		static void SetPhase(Engine& Runtime, GameValue Scene, GameValue Step);
		static void ShowTarget(Engine& Runtime, GameValue Self, GameValue Target);
		static void UpdateLesson(Engine& Runtime, GameValue Scene);
		static GameValue WorldWidth(Engine& Runtime, GameValue Self);

	protected:
		static GameValue CreateMessage(Engine& Runtime, const Wide& Message);
		static int LessonForButton(GameValue Button);

	private:
		enum Phase : int
		{
			Welcome,
			Practice,
			LevelUp,
			OpenMenu,
			Countdown,
			Battle
		};

		static constexpr int SkillLesson = 5;
};

class DrawingContextLogic
{
	public:
		static GameValue CaptureClip(Engine& Runtime, GameValue Self);
		static GameValue ClipHeight(Engine& Runtime, GameValue Self);
		static GameValue ClipWidth(Engine& Runtime, GameValue Self);
		static GameValue ClipX(Engine& Runtime, GameValue Self);
		static GameValue ClipY(Engine& Runtime, GameValue Self);
		static void DrawArc(Engine& Runtime,
			GameValue Self,
			GameValue X,
			GameValue Y,
			GameValue Width,
			GameValue Height,
			GameValue,
			GameValue);
		static void DrawCharacter(
			Engine& Runtime, GameValue Self, GameValue Character, GameValue X, GameValue Y, GameValue);
		static void DrawImage(
			Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue X, GameValue Y, GameValue Anchor);
		static void DrawLine(
			Engine& Runtime, GameValue Self, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		static void DrawPixels(Engine& Runtime,
			GameValue Self,
			GameValue DrawPixelsData,
			GameValue,
			GameValue OriginX,
			GameValue,
			GameValue OriginY,
			GameValue Width,
			GameValue Height,
			GameValue);
		static void DrawRectangle(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void DrawRegion(Engine& Runtime,
			GameValue Self,
			GameValue SpriteImage,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue X,
			GameValue Y,
			GameValue Anchor);
		static void DrawString(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue X, GameValue Y, GameValue Anchor);
		static void DrawStyledText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue OutlineColor,
			GameValue TextColor,
			GameValue X,
			GameValue Y,
			GameValue Anchor);
		static void DrawTransformedImage(Engine& Runtime,
			GameValue Self,
			GameValue SpriteImage,
			GameValue Transform,
			GameValue X,
			GameValue Y,
			GameValue Anchor);
		static void FillArc(Engine& Runtime,
			GameValue Self,
			GameValue X,
			GameValue Y,
			GameValue Width,
			GameValue Height,
			GameValue,
			GameValue);
		static void FillRectangle(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static GameValue GetClip(Engine& Runtime, GameValue Self, GameValue IncomingBounds);
		static GameValue GetFont(Engine& Runtime);
		static GameValue GetGraphics(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeDrawingContext(Engine& Runtime, GameValue Self, GameValue Canvas);
		static void IntersectClip(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void RestoreClip(Engine& Runtime, GameValue Self, GameValue Bounds);
		static void SetClip(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void SetColor(Engine& Runtime, GameValue Self, GameValue Color);
		static void SetRgb(Engine& Runtime, GameValue Self, GameValue Red, GameValue Green, GameValue Blue);
		static void Translate(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY);
};

class DynastyAppLogic
{
	public:
		static GameValue CreatePauseOverlay(Engine& Runtime, GameValue Self);
		static GameValue GetStartupMessages(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeDynastyApp(Engine& Runtime, GameValue Self);
		static bool IsBack(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static bool IsConfirm(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void OnShutdown(Engine& Runtime, GameValue Self);
		static void OnStart(Engine& Runtime, GameValue Self);
		static void PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class GameCanvasLogic
{
	public:
		static void HideNotify(Engine& Runtime, GameValue Self);
		static void InitializeGameCanvas(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeGameCanvasDefaults(Engine& Runtime, GameValue Self);
		static GameValue KeyMask(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void KeyPressed(Engine& Runtime, GameValue Self, GameValue Key);
		static void KeyReleased(Engine& Runtime, GameValue Self, GameValue Key);
		static void Paint(Engine& Runtime, GameValue Self, GameValue Canvas);
		static void PointerDragged(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerPressed(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerReleased(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void ShowNotify(Engine& Runtime, GameValue Self);
		static void SizeChanged(Engine& Runtime, GameValue Self, GameValue Width, GameValue Height);
};

class GameLoopLogic
{
	public:
		static GameValue AdvanceTransitionStep(Engine& Runtime, GameValue GameLoop);
		static GameValue AssignHeight(Engine& Runtime, GameValue GameLoop, GameValue Height);
		static GameValue AssignWidth(Engine& Runtime, GameValue GameLoop, GameValue Width);
		static void ClearHeldKey(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static bool ClearPauseOverlayVisible(Engine& Runtime, GameValue GameLoop, GameValue);
		static GameValue ClearPendingScene(Engine& Runtime, GameValue GameLoop, GameValue IncomingScene);
		static void ClosePauseOverlay(Engine& Runtime, GameValue Self);
		static void CreateDiagnostics(Engine& Runtime);
		static GameValue CreatePauseOverlay(Engine& Runtime, GameValue Self);
		static GameValue CurrentScene(Engine& Runtime);
		static void DestroyApp(Engine& Runtime, GameValue Self, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool FinishTransition(Engine& Runtime, GameValue GameLoop, GameValue);
		static GameValue GetActiveScene(Engine& Runtime, GameValue GameLoop);
		static GameValue GetInstance(Engine& Runtime);
		static GameValue GetPendingScene(Engine& Runtime, GameValue GameLoop);
		static GameValue GetTransitionStep(Engine& Runtime, GameValue GameLoop);
		static void Initialize(Engine& Runtime);
		static void InitializeGameLoop(Engine& Runtime, GameValue Self);
		static GameValue Instance(Engine& Runtime);
		static GameValue LoadBitmapResource(Engine& Runtime, GameValue Path);
		static void OnShutdown(Engine& Runtime, GameValue Self);
		static void OnStart(Engine& Runtime, GameValue Self);
		static void PauseApp(Engine& Runtime, GameValue Self);
		static void PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PressKey(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void ReleaseKey(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void RequestExit(Engine& Runtime, GameValue Self);
		static void RequestScene(Engine& Runtime, GameValue Scene);
		static GameValue ResetTransitionStep(Engine& Runtime, GameValue GameLoop, GameValue);
		static void Resume(Engine& Runtime, GameValue Self);
		static void Run(Engine& Runtime, GameValue Loop);
		static GameValue ScreenHeight(Engine& Runtime);
		static GameValue ScreenWidth(Engine& Runtime);
		static void SelectMusic(Engine& Runtime, GameValue Self, GameValue TrackIndex);
		static GameValue SetActiveScene(Engine& Runtime, GameValue GameLoop, GameValue Scene);
		static void SetTickRate(Engine& Runtime, GameValue);
		static void StartApp(Engine& Runtime, GameValue Self);
		static void Suspend(Engine& Runtime, GameValue Self);
		static GameValue TicksPerSecond(Engine& Runtime);
};

class HeroActorLogic
{
	public:
		static void AddEffect(
			Engine& Runtime, GameValue Self, GameValue EffectIndex, GameValue Strength, GameValue DurationTicks);
		static GameValue AdditionalDamage(Engine& Runtime, GameValue Self, GameValue BattleObject);
		static void AimAtPosition(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY);
		static GameValue ApplyDamageResistance(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType);
		static GameValue AttackMode(Engine& Runtime);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static void AwardExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain);
		static GameValue CalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static bool CanLaunch(Engine& Runtime, GameValue Self);
		static bool CanMove(Engine& Runtime, GameValue Self);
		static void CheckRevival(Engine& Runtime, GameValue Self);
		static bool CheckSkillActivation(Engine& Runtime, GameValue Self);
		static void ClearActionFlag(Engine& Runtime, GameValue Self);
		static GameValue CollectTargets(Engine& Runtime, GameValue Self);
		static GameValue CollisionExtent(Engine& Runtime, GameValue Self);
		static GameValue CollisionLeft(Engine& Runtime, GameValue Self);
		static GameValue CollisionTop(Engine& Runtime, GameValue Self);
		static GameValue CreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX);
		static GameValue CreateHero(
			Engine& Runtime, GameValue Combat, GameValue ClassIndex, GameValue SpawnX, GameValue, GameValue);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime,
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
		static void Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue IncomingRangeMath);
		static void Draw3(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue EffectiveHorizontalValue(Engine& Runtime, GameValue Self);
		static void EnableActionFlag(Engine& Runtime, GameValue Self);
		static void EnableMapEntry(Engine& Runtime, GameValue Self, GameValue);
		static GameValue EnergyInterval(Engine& Runtime, GameValue Self);
		static GameValue FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue FirstResistance(Engine& Runtime, GameValue Self);
		static GameValue Health(Engine& Runtime, GameValue Self);
		static GameValue HitChance(Engine& Runtime, GameValue Self);
		static GameValue HitModifier(Engine& Runtime);
		static GameValue ImageAtIndex(Engine& Runtime, GameValue Self, GameValue ImageIndex);
		static void Initialize(Engine& Runtime);
		static void InitializeHeroActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Index,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static bool IsActionReady(Engine& Runtime, GameValue Self);
		static GameValue Mana(Engine& Runtime, GameValue Self);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static GameValue MaxMana(Engine& Runtime, GameValue Self);
		static GameValue ModifyOutgoingDamage(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnTick(Engine& Runtime, GameValue Self);
		static GameValue PhysicalResistance(Engine& Runtime, GameValue Self);
		static void QueueCaption(Engine& Runtime, GameValue Self, GameValue Text, GameValue Color);
		static GameValue RecoveryInterval(Engine& Runtime, GameValue Self);
		static void RefreshStats(Engine& Runtime, GameValue Self);
		static void ResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue BattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static void RollSkillEffect(Engine& Runtime, GameValue Self);
		static GameValue RollSkillValue(Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue EffectIndex);
		static GameValue SecondResistance(Engine& Runtime, GameValue Self);
		static void SelectAction(Engine& Runtime, GameValue Self, GameValue);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static void SetHitState(Engine& Runtime, GameValue Self, GameValue IntE);
		static void SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints);
		static void SetTargetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY);
		static void SetTargetPosition(Engine& Runtime, GameValue Self, GameValue TargetX);
		static void ShowCaption(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue SkillCooldown(Engine& Runtime, GameValue Self);
		static GameValue StateModifier(Engine& Runtime, GameValue Self);
		static void TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static GameValue ThirdResistance(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdateEnergy(Engine& Runtime, GameValue Self);
		static void UpdateSkillCost(Engine& Runtime, GameValue Self);
		static void UpdateSkillState(Engine& Runtime, GameValue Self);
		static void UseHealthPotion(Engine& Runtime, GameValue Self);
		static void UseSkill(Engine& Runtime, GameValue Self, GameValue SkillIndex);
};

class HeroStatsLogic
{
	public:
		static void ApplyItemBonuses(Engine& Runtime, GameValue Self, GameValue Item);
		static void AssignShortcut(Engine& Runtime, GameValue Self, GameValue Slot, GameValue SkillIndex);
		static GameValue AttackMode(Engine& Runtime, GameValue Self);
		static GameValue AttributeValue(Engine& Runtime, GameValue Index);
		static GameValue BaseExtraStat(Engine& Runtime, GameValue Self);
		static bool CanLearnSkill(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue CombinedStatFive(Engine& Runtime, GameValue Self);
		static GameValue CombinedStatFour(Engine& Runtime, GameValue Self);
		static GameValue CombinedStatSix(Engine& Runtime, GameValue Self);
		static GameValue CreateHeroStats(Engine& Runtime, GameValue HeroStatsCode);
		static GameValue CurrentClass(Engine& Runtime, GameValue Self);
		static GameValue CurrentExperience(Engine& Runtime);
		static GameValue CurrentLevelByte(Engine& Runtime);
		static GameValue DisplayStat(Engine& Runtime, GameValue Self, GameValue StatIndex);
		static GameValue ExtraStat(Engine& Runtime, GameValue Self);
		static GameValue FirstEffectChance(Engine& Runtime, GameValue Self);
		static GameValue FormatStat(Engine& Runtime, GameValue Self, GameValue StatIndex);
		static bool GainExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain);
		static GameValue GetAttackModeBonus(Engine& Runtime, GameValue Self);
		static GameValue GetAttackModifier(Engine& Runtime, GameValue Self);
		static GameValue GetAttackPower(Engine& Runtime, GameValue Self);
		static GameValue GetAttributeAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetAttributePoints(Engine& Runtime, GameValue Self);
		static GameValue GetClassIndex(Engine& Runtime, GameValue Self);
		static GameValue GetCombatLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue GetDefensePower(Engine& Runtime, GameValue Self);
		static GameValue GetExperienceThreshold(Engine& Runtime, GameValue Self);
		static GameValue GetFirstDamage(Engine& Runtime, GameValue Self);
		static GameValue GetFirstResistance(Engine& Runtime, GameValue Self);
		static GameValue GetFirstSkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue GetHealth(Engine& Runtime, GameValue Self);
		static GameValue GetHeroAnimation(Engine& Runtime, GameValue Self);
		static GameValue GetHitModifier(Engine& Runtime, GameValue Self);
		static GameValue GetIncomingBonus(Engine& Runtime, GameValue Self);
		static GameValue GetIncomingModifier(Engine& Runtime, GameValue Self);
		static GameValue GetItemDropModifier(Engine& Runtime, GameValue Self);
		static GameValue GetMana(Engine& Runtime, GameValue Self);
		static GameValue GetMaxHealth(Engine& Runtime, GameValue Self);
		static GameValue GetMaxMana(Engine& Runtime, GameValue Self);
		static GameValue GetOutgoingBonus(Engine& Runtime, GameValue Self);
		static GameValue GetOutgoingModifier(Engine& Runtime, GameValue Self);
		static GameValue GetPhysicalResistance(Engine& Runtime, GameValue Self);
		static GameValue GetRewardModifier(Engine& Runtime, GameValue Self);
		static GameValue GetSecondDamage(Engine& Runtime, GameValue Self);
		static GameValue GetSecondResistance(Engine& Runtime, GameValue Self);
		static GameValue GetSecondSkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue GetSkillAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetSkillLevelBonus(Engine& Runtime, GameValue Self);
		static GameValue GetSkillModifier(Engine& Runtime, GameValue Self);
		static GameValue GetSkillPoints(Engine& Runtime, GameValue Self);
		static GameValue GetSkillStateBonus(Engine& Runtime, GameValue Self);
		static GameValue GetStatAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetStateModifier(Engine& Runtime, GameValue Self);
		static GameValue GetThirdDamage(Engine& Runtime, GameValue Self);
		static GameValue GetThirdResistance(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeHeroStats(Engine& Runtime, GameValue Self, GameValue Index);
		static bool IsSkillAvailable(Engine& Runtime, GameValue Self, GameValue Index);
		static bool IsUnlocked(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2);
		static void LearnSkill(Engine& Runtime, GameValue Self, GameValue SkillDefinition);
		static GameValue ManaUnits(Engine& Runtime, GameValue Self);
		static GameValue MaxManaUnits(Engine& Runtime, GameValue Self);
		static void Recalculate(Engine& Runtime, GameValue Self);
		static void RecalculateEquipmentStats(Engine& Runtime, GameValue Self);
		static void RefreshShortcutSkills(Engine& Runtime, GameValue Self);
		static void ResetShortcuts(Engine& Runtime);
		static void RestoreHealthAndMana(Engine& Runtime, GameValue Self);
		static GameValue SecondEffectChance(Engine& Runtime, GameValue Self);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static void SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints);
		static GameValue SkillAt(Engine& Runtime, GameValue Self, GameValue SkillIndex);
		static GameValue SkillRequirement(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SkillTableEntry(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue StatusTier(Engine& Runtime, GameValue Self, GameValue StatIndex);
};

class KeyMapLogic
{
	public:
		static bool CheckEncoding(Engine& Runtime);
		static bool CheckTextSupport(Engine& Runtime);
		static GameValue GetFont(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeKeyMap(Engine& Runtime, GameValue Self);
};

class MovementLogic
{
	public:
		static bool CanAct(Engine& Runtime, GameValue Self);
		static GameValue CreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue SpriteIndex);
		static GameValue CreateMapObject(Engine& Runtime, GameValue Self);
		static GameValue CreateMovement(Engine& Runtime);
		static GameValue CreateMovement2(Engine& Runtime);
		static GameValue CreateMovement3(Engine& Runtime);
		static GameValue GetMenu(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeMovement(Engine& Runtime, GameValue Self, GameValue AnimationIndex);
		static bool IsRoomActive(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static void PositionObject(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue WorldX, GameValue WorldY);
};

class MovementTargetLogic
{
	public:
		static GameValue ActorChance(Engine& Runtime, GameValue Self);
		static void AddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static bool CanAwardDrops(Engine& Runtime, GameValue Self);
		static bool CanGrantRewards(Engine& Runtime, GameValue Self);
		static bool CanTravel(Engine& Runtime, GameValue Self);
		static bool CanTravelToRoom(Engine& Runtime, GameValue Self, GameValue Index);
		static bool CanUseSkill(Engine& Runtime, GameValue Self);
		static void CheckRoomExit(Engine& Runtime, GameValue Self);
		static void CopyLocation(
			Engine& Runtime, GameValue MovementTarget, GameValue MapIndex, GameValue RoomIndex, GameValue EntryIndex);
		static GameValue CreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue Index,
			GameValue SpawnY);
		static GameValue CreateCombatActor(Engine& Runtime,
			GameValue Self,
			GameValue EnemyIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Facing);
		static GameValue CreateInterfaceImages(Engine& Runtime, GameValue Self);
		static GameValue CreateMapObject(Engine& Runtime, GameValue Self);
		static void CreateMapObject2(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue CreateMovementTarget(Engine& Runtime, GameValue MovementTargetIndex);
		static GameValue CreateMovementTarget2(Engine& Runtime, GameValue Index);
		static GameValue CreateMovementTarget3(Engine& Runtime);
		static GameValue CreateMovementTarget4(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue CurrentEnemy(Engine& Runtime, GameValue Self);
		static GameValue CurrentRoom(Engine& Runtime, GameValue Self);
		static GameValue CurrentRoomFlag(Engine& Runtime, GameValue Self);
		static GameValue CurrentRoomIndex(Engine& Runtime, GameValue Self);
		static GameValue CurrentRoomType(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void EnterRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue ExitRoomIndex(Engine& Runtime, GameValue Self);
		static GameValue FinalRoom(Engine& Runtime, GameValue Self);
		static GameValue GetRooms(Engine& Runtime, GameValue MovementTarget);
		static GameValue GetRoomsAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetStageIndex(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HasRoomEvent(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeMovementTarget(Engine& Runtime, GameValue Self);
		static void InitializeRooms(Engine& Runtime, GameValue Self);
		static GameValue InitialRoom(Engine& Runtime, GameValue Self);
		static bool IsCurrentRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static bool IsRoomActive(Engine& Runtime, GameValue Self);
		static bool IsRoomAvailable(Engine& Runtime, GameValue Self);
		static bool IsRoomCleared(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadMapObject(Engine& Runtime, GameValue Self, GameValue MapObject);
		static void LoadRoom(Engine& Runtime, GameValue Self, GameValue InRoomIndex);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static GameValue NextEnemyType(Engine& Runtime, GameValue Self);
		static GameValue NextRoom(Engine& Runtime, GameValue Self);
		static GameValue NextRoomIndex(Engine& Runtime, GameValue Self);
		static void OnActorChanged(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static void OnActorRemoved(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static void OnAreaResolved(Engine& Runtime, GameValue Self);
		static void OnCombatEntry(Engine& Runtime, GameValue Self, GameValue CombatEntry);
		static void OnCombatState(Engine& Runtime, GameValue Self, GameValue CombatState);
		static void OnEntryComplete(Engine& Runtime, GameValue Self, GameValue CombatEntry);
		static void OnMapContact(Engine& Runtime, GameValue Self, GameValue MapObject);
		static void OnStateComplete(Engine& Runtime, GameValue Self, GameValue CombatState);
		static void PositionObject(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue WorldX, GameValue WorldY);
		static GameValue ReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static void RemoveBreakable(Engine& Runtime, GameValue Self, GameValue BreakableObject);
		static void RemoveEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor);
		static GameValue ResolveRoom(Engine& Runtime, GameValue MovementTarget);
		static GameValue RoomCount(Engine& Runtime, GameValue Self);
		static GameValue RoomDisplayValue(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue RoomName(Engine& Runtime, GameValue Self);
		static GameValue RoomObjectCount(Engine& Runtime, GameValue Self);
		static GameValue RoomParameter(Engine& Runtime, GameValue Self, GameValue);
		static GameValue RoomType(Engine& Runtime, GameValue Index);
		static void SelectLocation(
			Engine& Runtime, GameValue Self, GameValue MapIndex, GameValue RoomIndex, GameValue EntryIndex);
		static void SelectRoom(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SelectRoom2(Engine& Runtime, GameValue MovementTarget, GameValue RoomIndex);
		static void SetRoomVisibility(Engine& Runtime, GameValue Self, GameValue Enabled);
		static bool SetTravelFlag(Engine& Runtime, GameValue MovementTarget, GameValue);
		static GameValue StageMaximumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageMinimumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageName(Engine& Runtime, GameValue Self);
		static GameValue StageVariant(Engine& Runtime, GameValue Self);
		static GameValue StartRoom(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdateRewards(Engine& Runtime, GameValue Self);
};

class MusicPlayerLogic
{
	public:
		static void Disable(Engine& Runtime);
		static void Enable(Engine& Runtime);
		static GameValue GetVolume(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeMusicPlayer(Engine& Runtime, GameValue Self);
		static bool IsEnabled(Engine& Runtime);
		static bool Play(Engine& Runtime, GameValue Track);
		static void SetPlaylist(Engine& Runtime, GameValue SetPlaylistData);
		static bool SetVolume(Engine& Runtime, GameValue Volume);
		static bool Stop(Engine& Runtime);
		static void UpdateTrack(Engine& Runtime, GameValue Track);
};

class NotificationLogic
{
	public:
		static void Cancel(Engine& Runtime, GameValue Self);
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeNotification(
			Engine& Runtime, GameValue Self, GameValue IncomingStorySlides, GameValue Text, GameValue);
};

class OfflineClientLogic
{
	public:
		static void BindApplication(Engine& Runtime, GameValue Self, GameValue Application);
		static void Initialize(Engine& Runtime);
		static void InitializeOfflineClient(Engine& Runtime, GameValue Self, GameValue Application);
		static void Shutdown(Engine& Runtime, GameValue Self);
		static GameValue UnavailableAlternateRange(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static GameValue UnavailableBytes(Engine& Runtime, GameValue);
		static GameValue UnavailableFieldB(Engine& Runtime);
		static GameValue UnavailableFieldC(Engine& Runtime);
		static GameValue UnavailableFieldD(Engine& Runtime);
		static GameValue UnavailableFieldE(Engine& Runtime);
		static GameValue UnavailableName(Engine& Runtime);
		static GameValue UnavailablePage(Engine& Runtime, GameValue);
		static GameValue UnavailablePageText(Engine& Runtime, GameValue, GameValue InputText);
		static GameValue UnavailableRange(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static GameValue UnavailableStatus(Engine& Runtime, GameValue InputText);
		static GameValue UnavailableText(Engine& Runtime, GameValue InputText);
		static GameValue UnavailableTextPair(Engine& Runtime, GameValue InputText, GameValue SecondaryText);
		static GameValue UnavailableValue(Engine& Runtime);
};

class OfflineRequestLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeOfflineRequest(Engine& Runtime, GameValue Self, GameValue);
		static GameValue UnavailableFieldB(Engine& Runtime, GameValue Self);
		static GameValue UnavailableFieldC(Engine& Runtime, GameValue Self);
		static GameValue UnavailableList(Engine& Runtime, GameValue Self);
};

class OfflineServiceLogic
{
	public:
		static void InitializeOfflineService(Engine& Runtime, GameValue Self, GameValue);
		static GameValue UnavailableFieldB(Engine& Runtime, GameValue Self);
		static GameValue UnavailableFieldC(Engine& Runtime, GameValue Self);
};

class PanelStackLogic
{
	public:
		static GameValue AddPanel(Engine& Runtime, GameValue Self, GameValue Panel);
		static void DetachChildren(Engine& Runtime, GameValue Stack);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawChildren(Engine& Runtime, GameValue Stack, GameValue Context);
		static GameValue ElementAtChildren(Engine& Runtime, GameValue Self, GameValue ElementAtChildrenInput);
		static void InitializePanelStack(Engine& Runtime, GameValue Self);
		static bool IsEmptyChildren(Engine& Runtime, GameValue Self);
		static GameValue LastElementChildren(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static bool RemovePanel(Engine& Runtime, GameValue Self, GameValue Panel);
		static GameValue SizeChildren(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void TickChildren(Engine& Runtime, GameValue Stack);
};

class ResourceCacheLogic
{
	public:
		static void Clear(Engine& Runtime);
		static void Evict(Engine& Runtime, GameValue Text);
		static GameValue FindStoryById(Engine& Runtime, GameValue LoadStoryData2Input);
		static GameValue GetImage(Engine& Runtime, GameValue Text);
		static GameValue GetMapLayer(Engine& Runtime, GameValue Text);
		static GameValue GetScriptResource(Engine& Runtime, GameValue Text);
		static GameValue GetSpriteResource(Engine& Runtime, GameValue Text);
		static GameValue GetTileResource(Engine& Runtime, GameValue Text);
		static void Initialize(Engine& Runtime);
		static void InitializeResourceCache(Engine& Runtime, GameValue Self);
		static GameValue LoadImageResource(Engine& Runtime, GameValue Text);
		static GameValue LoadScriptResource(Engine& Runtime, GameValue Text);
		static void LoadScripts(Engine& Runtime);
		static GameValue LoadSpriteResource(Engine& Runtime, GameValue Text);
		static void LoadSprites(Engine& Runtime);
		static void LoadStoryData(Engine& Runtime);
		static GameValue LoadTileResource(Engine& Runtime, GameValue Text);
		static void LoadTiles(Engine& Runtime);
};

class RewardDialogLogic
{
	public:
		static void AcceptReward(Engine& Runtime, GameValue Self);
		static void ApplyReward(Engine& Runtime, GameValue Dialog);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Grant(Engine& Runtime, GameValue Self, GameValue RewardIndex);
		static bool HandleInput(Engine& Runtime, GameValue Dialog, GameValue Button);
		static void InitializeRewardDialog(Engine& Runtime, GameValue Self, GameValue Code);
		static void ShowFailure(Engine& Runtime, GameValue Self, GameValue Text);
};

class SaveGameLogic
{
	public:
		static GameValue ActiveInventory(Engine& Runtime);
		static void AddExperience(Engine& Runtime, GameValue ExperienceGain);
		static void AddGold(Engine& Runtime, GameValue GoldDelta);
		static void AddItemCount(Engine& Runtime, GameValue ItemIndex, GameValue CountDelta);
		static GameValue Attributes(Engine& Runtime);
		static GameValue ClassAtSlot(Engine& Runtime, GameValue Index);
		static void ClearExperience(Engine& Runtime, GameValue);
		static void ClearSlot(Engine& Runtime);
		static void Commit(Engine& Runtime);
		static GameValue CurrentClass(Engine& Runtime);
		static GameValue CurrentHero(Engine& Runtime);
		static GameValue CurrentLevel(Engine& Runtime);
		static GameValue CurrentLevel2(Engine& Runtime);
		static GameValue CurrentProgress(Engine& Runtime);
		static void EquipItem(Engine& Runtime, GameValue Item);
		static GameValue EquippedItems(Engine& Runtime);
		static GameValue Experience(Engine& Runtime);
		static GameValue GetDifficulty(Engine& Runtime);
		static GameValue Gold(Engine& Runtime);
		static bool HasFlag(Engine& Runtime, GameValue FlagIndex);
		static bool HasSlot(Engine& Runtime, GameValue Index);
		static void IncreaseSkill(Engine& Runtime, GameValue SkillIndex);
		static void Initialize(Engine& Runtime);
		static void InitializeSaveGame(Engine& Runtime, GameValue Self);
		static void InitializeSlot(Engine& Runtime, GameValue Index, GameValue Index2);
		static void InitializeSlots(Engine& Runtime);
		static GameValue ItemCount(Engine& Runtime, GameValue ItemIndex);
		static GameValue ItemValue(Engine& Runtime, GameValue Item);
		static GameValue LevelAtSlot(Engine& Runtime, GameValue Index);
		static bool LoadHeroSlots(Engine& Runtime);
		static void LoadInventory(Engine& Runtime, GameValue Index);
		static bool LoadReserveInventory(Engine& Runtime);
		static bool LoadRewardData(Engine& Runtime);
		static void LoadSlot(Engine& Runtime, GameValue Index);
		static GameValue ReadItemRewards(Engine& Runtime);
		static void ResetInventory(Engine& Runtime);
		static void ResetSkill(Engine& Runtime, GameValue SkillIndex, GameValue);
		static void SaveHeroSlots(Engine& Runtime);
		static void SaveInventory(Engine& Runtime);
		static void SaveReserveInventory(Engine& Runtime);
		static GameValue SelectedSlot(Engine& Runtime);
		static void SelectSlot(Engine& Runtime, GameValue Slot);
		static void SetAttribute(Engine& Runtime, GameValue AttributeIndex, GameValue Amount);
		static void SetDifficulty(Engine& Runtime, GameValue IntI);
		static void SetLevel(Engine& Runtime, GameValue NewLevel);
		static void SetProgress(Engine& Runtime, GameValue Progress);
		static void SetSelectedSlot(Engine& Runtime, GameValue IntH);
		static void SetShortcut(Engine& Runtime, GameValue ShortcutIndex, GameValue SkillIndex);
		static GameValue Shortcut(Engine& Runtime, GameValue ShortcutIndex);
		static GameValue SkillLevel(Engine& Runtime, GameValue SkillIndex);
		static GameValue SlotName(Engine& Runtime);
		static GameValue SlotOffset(Engine& Runtime, GameValue Slot);
		static GameValue SlotValue(Engine& Runtime);
		static GameValue StoredInventory(Engine& Runtime);
		static void UnlockFlag(Engine& Runtime, GameValue FlagIndex);
};

class SceneLogic
{
	public:
		static void AdvanceIntro(Engine& Runtime, GameValue Self);
		static GameValue Backdrop(Engine& Runtime, GameValue Self);
		static void ClosePanels(Engine& Runtime, GameValue Self);
		static void DispatchHeld(Engine& Runtime, GameValue Self, GameValue DispatchHeldInput);
		static void DispatchPress(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static void DispatchRelease(Engine& Runtime, GameValue Self, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static void Draw3(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawInitialFrame(Engine& Runtime, GameValue Self);
		static void DrawIntro(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static GameValue GetPanels(Engine& Runtime, GameValue Self);
		static bool HasIntro(Engine& Runtime, GameValue Self);
		static void InitializeScene(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue);
		static void OnSceneEvent(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void OpenPanel(Engine& Runtime, GameValue Self, GameValue Panel);
		static void PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void PointerUp(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void ReleaseBuffers(Engine& Runtime, GameValue Self);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void StartShake(Engine& Runtime, GameValue Self, GameValue Amplitude, GameValue DurationTicks);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdatePanels(Engine& Runtime, GameValue Self);
};

class SceneTransitionLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Transition, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue);
		static bool HandlePointer(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void InitializeSceneTransition(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Transition);

	protected:
		static void LoadScene(Engine& Runtime, GameValue Transition, GameValue Loop);
		static void SetOpacity(Engine& Runtime, GameValue Transition, GameValue Opacity);
		static void UnloadScene(Engine& Runtime, GameValue Loop);

	private:
		enum Phase : int
		{
			Begin = -1,
			FadeOut,
			Loading,
			FadeIn,
			Intro
		};

		static constexpr int StripHeight = 16;
};

class SoundPromptLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeSoundPrompt(Engine& Runtime,
			GameValue Self,
			GameValue IncomingDynastyApp,
			GameValue,
			GameValue,
			GameValue SpawnX,
			GameValue Elevation);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class StoryDataLogic
{
	public:
		static void InitializeStoryData(
			Engine& Runtime, GameValue Self, GameValue InputText, GameValue DataInputStream);
};

class StorySceneLogic
{
	public:
		static void AddObject(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void AdvanceIntro(Engine& Runtime, GameValue Self);
		static void AdvanceStoryEvent(Engine& Runtime, GameValue StoryScene);
		static GameValue ClearDialogueMode(Engine& Runtime, GameValue StoryScene, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context);
		static void FinishEvent(Engine& Runtime, GameValue Self);
		static GameValue GetDialogueIndex(Engine& Runtime, GameValue StoryScene);
		static GameValue GetDialogueStep(Engine& Runtime, GameValue StoryScene);
		static GameValue GetStory(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HasIntro(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeStoryScene(Engine& Runtime, GameValue Self, GameValue EventIndex, GameValue Enabled);
		static bool IsDoorArrow(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static void OnSceneEvent(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void PrepareStory(Engine& Runtime, GameValue Self);
		static void StartEvent(Engine& Runtime, GameValue Self);
		static void StartStoryEvent(Engine& Runtime, GameValue StoryScene);
};

class StorySlidesLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void FinishStory(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeStorySlides(Engine& Runtime, GameValue Self, GameValue SlideIndex);
		static void SetSlide(Engine& Runtime, GameValue Self, GameValue Offset);
		static void Tick(Engine& Runtime, GameValue Self);
};

class TextLayoutLogic
{
	public:
		static GameValue AbsoluteValue(Engine& Runtime, GameValue SignedAmount);
		static GameValue ClampValue(Engine& Runtime, GameValue Amount, GameValue Minimum, GameValue Maximum);
		static GameValue Cosine(Engine& Runtime, GameValue Angle);
		static GameValue DirectionAngle(
			Engine& Runtime, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		static void Initialize(Engine& Runtime);
		static void InitializeTextLayout(Engine& Runtime, GameValue Self);
		static GameValue LookupAngle(Engine& Runtime, GameValue DeltaX, GameValue DeltaY);
		static GameValue Maximum(Engine& Runtime, GameValue Left, GameValue Right);
		static GameValue Minimum(Engine& Runtime, GameValue Left, GameValue Right);
		static GameValue RandomBelow(Engine& Runtime, GameValue ExclusiveLimit);
		static GameValue RandomInRange(Engine& Runtime, GameValue Minimum, GameValue Maximum);
		static GameValue ScaleRatio(Engine& Runtime, GameValue Numerator, GameValue Scale, GameValue Denominator);
		static GameValue Sine(Engine& Runtime, GameValue Angle);
		static GameValue WrapText(Engine& Runtime, GameValue Text, GameValue LineWidth);
		static GameValue WrapWithFont(Engine& Runtime, GameValue Text, GameValue Font, GameValue LineWidth);
};

class NextSceneLogic
{
	public:
		static void InitializeNextScene(Engine& Runtime,
			GameValue Self,
			GameValue MovementTarget,
			GameValue SpawnX,
			GameValue,
			GameValue StageIndex);
		static void PrepareStory(Engine& Runtime, GameValue Self);
};

class TownActionsLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeTownActions(Engine& Runtime, GameValue Self, GameValue Code);
		static void OpenService(Engine& Runtime, GameValue Text);
};

class MessagePanelLogic
{
	public:
		static void AddRow(Engine& Runtime, GameValue Self, GameValue LabelRow);
		static void BuildRows(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeMessagePanel(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue PointerX);
};

class FusionPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue);
		static GameValue GetFusionMode(Engine& Runtime, GameValue FusionPanel);
		static GameValue GetMaterialIndices(Engine& Runtime, GameValue FusionPanel);
		static GameValue GetMaterials(Engine& Runtime, GameValue FusionPanel);
		static GameValue GetResults(Engine& Runtime, GameValue FusionPanel);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeFusionPanel(Engine& Runtime, GameValue Self);
		static GameValue SelectedPanel(Engine& Runtime, GameValue Self);
		static void SelectEquipment(Engine& Runtime, GameValue Self, GameValue Index);
};

class InventoryImagesLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Initialize(Engine& Runtime);
		static void InitializeInventoryImages(Engine& Runtime, GameValue Self, GameValue Combat);
		static void Refresh(Engine& Runtime, GameValue Self);
		static void ReleaseImages(Engine& Runtime, GameValue Self);
		static void ShowActor(Engine& Runtime, GameValue Self, GameValue CombatActor);
};

class TargetActorLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeTargetActor(
			Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text, GameValue SpawnX, GameValue Elevation);
		static void Tick(Engine& Runtime, GameValue Self);
};

class StoryDialogueLogic
{
	public:
		static void Cancel(Engine& Runtime, GameValue Self);
		static void FinishDialogue(Engine& Runtime, GameValue Self);
		static void InitializeStoryDialogue(
			Engine& Runtime, GameValue Self, GameValue StoryScene, GameValue StoryDialogueIndex, GameValue Code);
};

class LinkedModifierLogic
{
	public:
		static void InitializeLinkedModifier(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void StartEffect(Engine& Runtime, GameValue Self, GameValue);
};

class CompanionLogic
{
	public:
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static bool CanLaunch(Engine& Runtime, GameValue Self);
		static bool CanMove(Engine& Runtime, GameValue Self);
		static bool CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static GameValue CollisionBottom(Engine& Runtime, GameValue Self);
		static GameValue CollisionLeft(Engine& Runtime, GameValue Self);
		static GameValue CollisionRight(Engine& Runtime, GameValue Self);
		static GameValue CollisionTop(Engine& Runtime, GameValue Self);
		static GameValue CreateCompanion(Engine& Runtime,
			GameValue BattleUnit,
			GameValue CompanionCode,
			GameValue SpawnX,
			GameValue,
			GameValue SpawnY);
		static GameValue CreateStatusEntry(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static GameValue FindTarget(Engine& Runtime, GameValue Self);
		static GameValue FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue GetCompanionType(Engine& Runtime, GameValue Self);
		static GameValue GetOwner(Engine& Runtime, GameValue Self);
		static GameValue HitChance(Engine& Runtime, GameValue Self);
		static GameValue HitReactionTicks(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeCompanion(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue Code,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static GameValue PrimaryActionChance(Engine& Runtime, GameValue Self);
		static GameValue SecondaryActionChance(Engine& Runtime, GameValue Self);
		static void StartDefeat(Engine& Runtime, GameValue Self);
		static GameValue TargetRangeX(Engine& Runtime, GameValue Self);
		static GameValue TargetRangeY(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeStart(Engine& Runtime, GameValue Self);
};

class StoryObjectLogic
{
	public:
		static void Activate(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeStoryObject(Engine& Runtime, GameValue Self, GameValue StoryScene, GameValue Index);
		static bool IsActive(Engine& Runtime, GameValue Self);
		static void LoadEvent(Engine& Runtime, GameValue Self, GameValue Index);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
};

class BattlefieldPickerLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeBattlefieldPicker(Engine& Runtime, GameValue Self, GameValue SelectedStage);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class TargetModifierLogic
{
	public:
		static void InitializeTargetModifier(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
};

class AttachedEnemyLogic
{
	public:
		static void InitializeAttachedEnemy(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue, GameValue Action);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateAttachment(Engine& Runtime, GameValue Self);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class TravelActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeTravelAction(Engine& Runtime,
			GameValue Self,
			GameValue MovementTarget,
			GameValue Text,
			GameValue,
			GameValue DestinationX,
			GameValue StageIndex,
			GameValue RoomIndex,
			GameValue DestinationY,
			GameValue EntryMode);
};

class EnemyActorLogic
{
	public:
		static void Attack(Engine& Runtime, GameValue Self);
		static void Deactivate(Engine& Runtime, GameValue Self);
		static GameValue DeathDelay(Engine& Runtime, GameValue Self);
		static GameValue HorizontalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue HorizontalRangeStart(Engine& Runtime, GameValue Self);
		static void InitializeEnemyActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction,
			GameValue DurationTicks);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class ClassHelpLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeClassHelp(Engine& Runtime, GameValue Self, GameValue HeroPicker);
};

class GameMenuLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeGameMenu(Engine& Runtime, GameValue Self, GameValue Index);
};

class CombatEntryLogic
{
	public:
		static void InitializeCombatEntry(
			Engine& Runtime, GameValue Self, GameValue Item, GameValue StageIndex, GameValue RoomIndex);
};

class DifficultyPickerLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeDifficultyPicker(Engine& Runtime, GameValue Self);
};

class PanelLogic
{
	public:
		static void Close(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static GameValue GetHeight(Engine& Runtime, GameValue Self);
		static GameValue GetInsetX(Engine& Runtime, GameValue Self);
		static GameValue GetInsetY(Engine& Runtime, GameValue Self);
		static GameValue GetLeft(Engine& Runtime, GameValue Self);
		static GameValue GetParentStack(Engine& Runtime, GameValue Self);
		static GameValue GetTop(Engine& Runtime, GameValue Self);
		static GameValue GetWidth(Engine& Runtime, GameValue Self);
		static void HandleAction(Engine& Runtime, GameValue Self);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue);
		static void InitializePanel(Engine& Runtime, GameValue Self);
		static void InitializePanelAtPosition(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static bool IsVisible(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static bool PointerUp(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void SetBounds(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void SetOffset(Engine& Runtime, GameValue Self, GameValue InsetX, GameValue InsetY);
		static void SetParentStack(Engine& Runtime, GameValue Self, GameValue PanelStack);
		static void SetPosition(Engine& Runtime, GameValue Self, GameValue Position, GameValue);
		static void SetVisible(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ItemLogic
{
	public:
		static void ApplyBonuses(Engine& Runtime, GameValue Self, GameValue);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue BasePrice(Engine& Runtime, GameValue Self);
		static bool CanEquip(Engine& Runtime, GameValue Self);
		static bool CanUpgrade(Engine& Runtime, GameValue Self);
		static GameValue ClassMask(Engine& Runtime, GameValue Self);
		static void Clear(Engine& Runtime, GameValue Self);
		static GameValue CollectEquipment(
			Engine& Runtime, GameValue CollectEquipmentInput, GameValue CollectEquipmentInput2, GameValue Index);
		static GameValue CollectItemRewards(Engine& Runtime, GameValue Index);
		static GameValue CollectShopItems(Engine& Runtime, GameValue Index);
		static GameValue ColoredName(Engine& Runtime, GameValue Self);
		static void CopyFrom(Engine& Runtime, GameValue Self, GameValue Item);
		static void CopyTo(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue CreateItem(Engine& Runtime);
		static GameValue CreateMessagePanel(Engine& Runtime, GameValue Self);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue);
		static void Draw3(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue);
		static void Draw4(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw5(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void Draw6(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue);
		static GameValue EquipmentType(Engine& Runtime, GameValue Self);
		static GameValue GetDefinitionIndex(Engine& Runtime, GameValue Self);
		static GameValue GetQuantity(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeEmptyItem(Engine& Runtime, GameValue Self);
		static void InitializeItem(Engine& Runtime, GameValue Self, GameValue ItemIndex);
		static void InitializeItemFromDataInputStream(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void InitializeItemFromDefinition(Engine& Runtime, GameValue Self, GameValue DefinitionIndex);
		static bool IsEmpty(Engine& Runtime, GameValue Self);
		static GameValue ItemName(Engine& Runtime, GameValue Self);
		static GameValue ItemType(Engine& Runtime, GameValue Self);
		static GameValue LevelDescription(Engine& Runtime, GameValue Self);
		static bool MatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex);
		static bool MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level);
		static GameValue ModifierAt(Engine& Runtime, GameValue Self, GameValue);
		static GameValue ModifierCount(Engine& Runtime, GameValue Self);
		static GameValue ModifierTotal(Engine& Runtime, GameValue Self, GameValue);
		static GameValue NameColor(Engine& Runtime, GameValue Self);
		static GameValue NameColorCode(Engine& Runtime, GameValue Self);
		static GameValue PurchasePrice(Engine& Runtime, GameValue Self);
		static GameValue QualityRank(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel2(Engine& Runtime, GameValue Self);
		static void RollAttributes(Engine& Runtime, GameValue Self);
		static GameValue RollEquipment(Engine& Runtime, GameValue RollEquipmentInput, GameValue Index);
		static GameValue RollHeroDrops(Engine& Runtime, GameValue RollHeroDropsInput, GameValue Index);
		static void RollModifiers(Engine& Runtime, GameValue Self);
		static GameValue SellPrice(Engine& Runtime, GameValue Self);
		static void SetQuantity(Engine& Runtime, GameValue Self, GameValue IntB);
		static GameValue SkillIndex(Engine& Runtime, GameValue Self);
		static GameValue Slot(Engine& Runtime, GameValue Self);
		static GameValue SpecialValue(Engine& Runtime, GameValue Self);
		static GameValue StatDescription(Engine& Runtime, GameValue Self);
		static void SwapWith(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue TypeDescription(Engine& Runtime, GameValue Self);
		static GameValue TypeName(Engine& Runtime, GameValue Self);
		static void Upgrade(Engine& Runtime, GameValue Self);
		static GameValue UpgradePercent(Engine& Runtime, GameValue Self);
		static GameValue UpgradePrice(Engine& Runtime, GameValue Self);
		static GameValue UpgradeSuffix(Engine& Runtime, GameValue Self);
		static void UpgradeToLimit(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class MotionEffectLogic
{
	public:
		static void InitializeMotionEffect(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Companion);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
};

class LoadSlotPanelLogic
{
	public:
		static void ActivateSlot(Engine& Runtime, GameValue Self);
		static GameValue CreatePreview(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeLoadSlotPanel(Engine& Runtime, GameValue Self, GameValue);
		static GameValue SlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput);
		static GameValue SlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput);
};

class EquipmentLogic
{
	public:
		static void ApplyBonuses(Engine& Runtime, GameValue Self, GameValue ApplyBonusesData);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue BasePrice(Engine& Runtime, GameValue Self);
		static bool CanUpgrade(Engine& Runtime, GameValue Self);
		static GameValue ClassMask(Engine& Runtime, GameValue Self);
		static void CopyFrom(Engine& Runtime, GameValue Self, GameValue Item);
		static void CopyTo(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue CreateMessagePanel(Engine& Runtime, GameValue Self);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue);
		static void Draw2(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw3(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw4(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw5(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void Draw6(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue, GameValue DrawMode);
		static GameValue EquipmentType(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeEmptyEquipment(Engine& Runtime, GameValue Self);
		static void InitializeEquipment(Engine& Runtime, GameValue Self, GameValue EquipmentIndex);
		static void InitializeEquipmentFromDataInputStream(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static void InitializeEquipmentFromDefinition(Engine& Runtime, GameValue Self, GameValue DefinitionIndex);
		static bool IsBelowUpgradeLimit(Engine& Runtime, GameValue Self);
		static GameValue ItemName(Engine& Runtime, GameValue Self);
		static GameValue ItemType(Engine& Runtime, GameValue Self);
		static GameValue LevelDescription(Engine& Runtime, GameValue Self);
		static GameValue MainStat(Engine& Runtime, GameValue Self);
		static bool MatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex);
		static bool MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level);
		static GameValue ModifierAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue ModifierCount(Engine& Runtime, GameValue Self);
		static GameValue ModifierTotal(Engine& Runtime, GameValue Self, GameValue ModifierType);
		static GameValue NameColor(Engine& Runtime, GameValue Self);
		static GameValue NameColorCode(Engine& Runtime, GameValue Self);
		static GameValue PurchasePrice(Engine& Runtime, GameValue Self);
		static GameValue QualityRank(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel2(Engine& Runtime, GameValue Self);
		static void RollAttributes(Engine& Runtime, GameValue Self);
		static void RollModifiers(Engine& Runtime, GameValue Self);
		static void RollQuality(Engine& Runtime, GameValue Self, GameValue RollQualityCode);
		static GameValue SellPrice(Engine& Runtime, GameValue Self);
		static void SetSpecialItem(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SkillIndex(Engine& Runtime, GameValue Self);
		static GameValue Slot(Engine& Runtime, GameValue Self);
		static GameValue SpecialValue(Engine& Runtime, GameValue Self);
		static GameValue StatDescription(Engine& Runtime, GameValue Self);
		static void SwapWith(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue TypeDescription(Engine& Runtime, GameValue Self);
		static GameValue TypeName(Engine& Runtime, GameValue Self);
		static void Upgrade(Engine& Runtime, GameValue Self);
		static GameValue UpgradePercent(Engine& Runtime, GameValue Self);
		static GameValue UpgradePrice(Engine& Runtime, GameValue Self);
		static GameValue UpgradeSuffix(Engine& Runtime, GameValue Self);
		static void UpgradeToLimit(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class PricePanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializePricePanel(Engine& Runtime, GameValue Self, GameValue Text, GameValue Code);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class UpgradeActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeUpgradeAction(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue, GameValue Text2);
};

class ActorTextEffectLogic
{
	public:
		static GameValue CalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static void InitializeActorTextEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue Code,
			GameValue OriginX,
			GameValue Elevation,
			GameValue OriginY,
			GameValue Direction,
			GameValue PositionOffset);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static void OnImpact(Engine& Runtime, GameValue Self);
		static void OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
		static void UpdatePosition(Engine& Runtime, GameValue Self);
};

class TravelSceneLogic
{
	public:
		static void CreateMovement(Engine& Runtime, GameValue Self);
		static void InitializeTravelScene(
			Engine& Runtime, GameValue Self, GameValue IncomingMovement, GameValue TravelSceneIndex, GameValue);
};

class FollowEffectLogic
{
	public:
		static void InitializeFollowEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
};

class PortalSpriteLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializePortalAnimation(Engine& Runtime, GameValue Self, GameValue Combat);
		static void InitializePortalSprite(Engine& Runtime, GameValue Self, GameValue Combat, GameValue);
};

class BuyActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeBuyAction(Engine& Runtime,
			GameValue Self,
			GameValue InventoryActions,
			GameValue Text,
			GameValue,
			GameValue BuyActionIndex);
};

class MovingActorLogic
{
	public:
		static void InitializeMovingActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class TitleSceneLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeTitleScene(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static void OnSceneEvent(Engine& Runtime, GameValue Self);
		static void OnTick(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static bool PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class StatusActorLogic
{
	public:
		static void InitializeStatusActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class ActorStatusLogic
{
	public:
		static bool AdvanceDuration(Engine& Runtime, GameValue Self);
		static void ApplyToUnit(Engine& Runtime, GameValue Self);
		static GameValue GetStatusName(Engine& Runtime, GameValue Self);
		static GameValue GetTarget(Engine& Runtime, GameValue Self);
		static void InitializeActorStatus(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue BattleUnit,
			GameValue BattleUnit2,
			GameValue Strength,
			GameValue ElapsedTicks,
			GameValue TickInterval);
		static void OnExpire(Engine& Runtime, GameValue Self);
		static GameValue StatusCode(Engine& Runtime, GameValue Self);
};

class PortraitDialogueLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void FinishDialogue(Engine& Runtime, GameValue Self);
		static void InitializePortraitDialogue(Engine& Runtime, GameValue Self, GameValue Index, GameValue Code);
};

class CampaignLogic
{
	public:
		static GameValue ActorChance(Engine& Runtime, GameValue Self);
		static void AddReward(Engine& Runtime, GameValue Self, GameValue Index);
		static void AwardDrops(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor);
		static bool CanGrantRewards(Engine& Runtime, GameValue Self);
		static bool CanUseSkill(Engine& Runtime, GameValue Self);
		static void CreateVictoryPanel(Engine& Runtime, GameValue Self);
		static GameValue FinalRoom(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeCampaign(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue InitialRoom(Engine& Runtime, GameValue Self);
		static GameValue NextEnemyType(Engine& Runtime, GameValue Self);
		static GameValue ReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue RoomParameter(Engine& Runtime, GameValue Self, GameValue ParameterIndex);
		static GameValue StageMaximumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageMinimumLevel(Engine& Runtime, GameValue Self);
		static GameValue StageName(Engine& Runtime, GameValue Self);
		static GameValue StageVariant(Engine& Runtime, GameValue Self);
};

class WorldMapSceneLogic
{
	public:
		static void CreateCombatAura(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetMapX(Engine& Runtime, GameValue Self);
		static GameValue GetMapY(Engine& Runtime, GameValue Self);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static GameValue ImageHeight(Engine& Runtime, GameValue Self);
		static GameValue ImageWidth(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeWorldMapScene(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static bool PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void SetViewport(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2);
		static void Tick(Engine& Runtime, GameValue Self);
};

class BreakableObjectLogic
{
	public:
		static void BreakApart(Engine& Runtime, GameValue Self);
		static GameValue DropParameter(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue DropValue(Engine& Runtime, GameValue Self);
		static GameValue Health(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeBreakableObject(Engine& Runtime, GameValue Self, GameValue Combat, GameValue DropEntry);
		static bool IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static GameValue RewardParameter(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue RewardType(Engine& Runtime, GameValue Self);
};

class ConsumableLogic
{
	public:
		static GameValue BasePrice(Engine& Runtime, GameValue Self);
		static GameValue CreateMessagePanel(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw2(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static GameValue EffectForType(Engine& Runtime, GameValue EffectType);
		static void Initialize(Engine& Runtime);
		static void InitializeConsumable(Engine& Runtime, GameValue Self, GameValue ConsumableIndex);
		static void InitializeSingleConsumable(Engine& Runtime, GameValue Self, GameValue ConsumableIndex, GameValue);
		static GameValue ItemName(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
};

class StyledRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeStyledRow(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class IconRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeIconRow(Engine& Runtime, GameValue Self, GameValue SkillDefinition);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class SelectionIconLogic
{
	public:
		static GameValue CreateSelectionIcon(
			Engine& Runtime, GameValue PositionX, GameValue PositionY, GameValue IconIndex);
		static GameValue CreateSelectionIcon2(
			Engine& Runtime, GameValue Text, GameValue PositionX, GameValue PositionY, GameValue IconIndex);
		static GameValue CreateSelectionIcon3(
			Engine& Runtime, GameValue Text, GameValue PositionX, GameValue PositionY, GameValue IconIndex);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Initialize(Engine& Runtime);
		static void InitializeSelectionIcon(Engine& Runtime,
			GameValue Self,
			GameValue Code,
			GameValue Text,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HitActorLogic
{
	public:
		static void InitializeHitActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class PanelEventsLogic
{
	public:
		static void InitializePanelEvents(Engine& Runtime, GameValue Self);
};

class QuestMarkerLogic
{
	public:
		static bool CheckTrigger(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeQuestMarker(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Text,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation);
		static bool IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
};

class HelpPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeHelpPanel(Engine& Runtime, GameValue Self);
		static void SelectTopic(Engine& Runtime, GameValue Self, GameValue Index);
};

class DiagnosticsLogic
{
	public:
		static bool Equals(Engine& Runtime, GameValue Self, GameValue IncomingObject);
		static void InitializeDiagnostics(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeDiagnosticsDefaults(Engine& Runtime, GameValue Self);
};

class ActionPanelLogic
{
	public:
		static void Cancel(Engine& Runtime, GameValue Self);
		static void Confirm(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeActionPanel(Engine& Runtime, GameValue Self);
};

class OptionPanelLogic
{
	public:
		static void ActivateChoice(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue DrawContext);
		static GameValue GetOptionAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetSelection(Engine& Runtime, GameValue Self);
		static void HandleAction(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeOptionPanel(Engine& Runtime, GameValue Self, GameValue Data);
		static GameValue OptionCount(Engine& Runtime, GameValue Self);
		static GameValue SelectedText(Engine& Runtime, GameValue Self);
		static void SetSelection(Engine& Runtime, GameValue Self, GameValue IntA);
};

class TextRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeTextRow(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class SelectionPanelLogic
{
	public:
		static void ActivateChoice(Engine& Runtime, GameValue Self);
		static void Close(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeSelectionPanel(Engine& Runtime, GameValue Self, GameValue Data);
		static bool IsSingleSelection(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
		static void Tick(Engine& Runtime, GameValue Self);
		static GameValue VisibleRows(Engine& Runtime, GameValue Self);
};

class CombatStateLogic
{
	public:
		static void InitializeCombatState(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue StateIndex,
			GameValue StageIndex,
			GameValue RoomIndex);
};

class SkillRowLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue);
		static void InitializeSkillRow(Engine& Runtime, GameValue Self, GameValue SkillDefinition);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class ConfirmRewardActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeConfirmRewardAction(
			Engine& Runtime, GameValue Self, GameValue RewardDialog, GameValue Text, GameValue);
};

class BattleUnitLogic
{
	public:
		static GameValue AdditionalDamage(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject);
		static void AddMana(Engine& Runtime, GameValue Self, GameValue ManaGain);
		static void AddStatus(Engine& Runtime, GameValue Self, GameValue ActorStatus);
		static GameValue AdjustedX(Engine& Runtime, GameValue Self);
		static GameValue AdjustedY(Engine& Runtime, GameValue Self);
		static void Attack(Engine& Runtime, GameValue Self);
		static void BeginAttack(Engine& Runtime, GameValue Self);
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static bool CanLaunch(Engine& Runtime, GameValue Self);
		static bool CanMove(Engine& Runtime, GameValue Self);
		static bool CanReceiveEffects(Engine& Runtime, GameValue Self);
		static bool CanSetAttribute(Engine& Runtime, GameValue Self);
		static bool CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void CapturePosition(Engine& Runtime, GameValue Self);
		static bool CheckEffectTimers(Engine& Runtime, GameValue Self);
		static void CheckOrigin(Engine& Runtime, GameValue Self);
		static bool CheckUnitState(Engine& Runtime, GameValue Self);
		static void ClearHitState(Engine& Runtime, GameValue Self);
		static void ClearStatuses(Engine& Runtime, GameValue Self);
		static GameValue CollectTargets(Engine& Runtime, GameValue Self);
		static GameValue CreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX);
		static GameValue CreateTimedStatus(Engine& Runtime, GameValue Self);
		static void Deactivate(Engine& Runtime, GameValue Self);
		static GameValue DeathDelay(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue EffectiveHorizontalValue(Engine& Runtime, GameValue Self);
		static GameValue EffectiveVerticalValue(Engine& Runtime, GameValue Self);
		static GameValue GetHitState(Engine& Runtime, GameValue Self);
		static bool HasStateFlag(Engine& Runtime, GameValue Self);
		static bool HasStatus(Engine& Runtime, GameValue Self, GameValue Text);
		static void Heal(Engine& Runtime, GameValue Self, GameValue HealthGain);
		static void InitializeBattleUnit(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Text,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void Launch(Engine& Runtime, GameValue Self, GameValue Speed);
		static void Move(Engine& Runtime, GameValue Self, GameValue MoveCode);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnContact(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void RemoveStatus(Engine& Runtime, GameValue Self, GameValue Text);
		static void ResetHeight(Engine& Runtime, GameValue Self);
		static void ResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue IncomingBattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static void RestoreHealth(Engine& Runtime, GameValue Self);
		static void RestoreMana(Engine& Runtime, GameValue Self);
		static void SetAttribute(Engine& Runtime, GameValue Self, GameValue Index, GameValue AttributeIndex);
		static void SetDelay(Engine& Runtime, GameValue Self, GameValue DelayTicks);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue);
		static void SetHeight(Engine& Runtime, GameValue Self, GameValue Height);
		static void SetHorizontalValue(Engine& Runtime, GameValue Self, GameValue IntF);
		static void SetMana(Engine& Runtime, GameValue Self, GameValue);
		static void SetOrigin(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY);
		static void SetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY);
		static void SetVelocity(Engine& Runtime, GameValue Self, GameValue SpeedX, GameValue SpeedY);
		static void SetVerticalValue(Engine& Runtime, GameValue Self, GameValue IntG);
		static void SetWorldPosition(
			Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY);
		static bool ShouldLoop(Engine& Runtime, GameValue Self);
		static void SpendMana(Engine& Runtime, GameValue Self, GameValue ManaCost);
		static void StartDefeat(Engine& Runtime, GameValue Self);
		static void StartMovement(Engine& Runtime, GameValue Self, GameValue DestinationX, GameValue DestinationY);
		static void TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static void Tick(Engine& Runtime, GameValue Self);
		static void TranslateFacing(Engine& Runtime,
			GameValue Self,
			GameValue OffsetX,
			GameValue Elevation,
			GameValue OffsetY,
			GameValue Enabled);
		static void UpdateActionState(Engine& Runtime, GameValue Self);
};

class DataCodecLogic
{
	public:
		static GameValue CreateString(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue ExpandWords(Engine& Runtime, GameValue Self, GameValue ExpandWordsData);
		static void InitializeDataCodec(Engine& Runtime, GameValue Self);
		static GameValue InvertWord(Engine& Runtime, GameValue Word);
		static GameValue MultiplyWords(Engine& Runtime, GameValue LeftWord, GameValue RightWord);
		static GameValue PadBlocks(Engine& Runtime, GameValue PadBlocksData, GameValue BitLength);
		static GameValue ParseHex(Engine& Runtime, GameValue ParseHexData);
		static GameValue PrepareBytes(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue ProcessBlocks(
			Engine& Runtime, GameValue Self, GameValue ProcessBlocksData, GameValue InProcessBlocksData, GameValue);
		static GameValue ReadBigEndianWord(Engine& Runtime, GameValue ReadBigEndianWordData, GameValue Index);
		static void WriteInteger(Engine& Runtime, GameValue Number, GameValue WriteIntegerData, GameValue Index);
};

class BoundsLogic
{
	public:
		static bool ContainsPoint(
			Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height);
		static void InitializeBounds(
			Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height);
		static void InitializeBoundsDefaults(Engine& Runtime, GameValue Self);
};

class ColoredRowLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue);
		static void InitializeColoredRow(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue TextColor, GameValue Width);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class TrackingActorLogic
{
	public:
		static void InitializeTrackingActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class BleedStatusLogic
{
	public:
		static void ApplyToUnit(Engine& Runtime, GameValue Self);
		static void InitializeBleedStatus(
			Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue BleedStatusIndex);
		static GameValue StatusCode(Engine& Runtime, GameValue Self);
};

class FontRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeFontRow(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class HudPainterLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeHudPainter(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void Tick(Engine& Runtime, GameValue Self);
};

class SceneEffectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static void InitializeSceneEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue,
			GameValue SpawnY);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class SceneDialogueLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeSceneDialogue(Engine& Runtime, GameValue Self, GameValue DialogueIndex, GameValue Index);
};

class ActorModifierLogic
{
	public:
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static void InitializeActorModifier(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue EndValue,
			GameValue,
			GameValue ElapsedTicks,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class HitTextLogic
{
	public:
		static void InitializeHitText(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex);
};

class PositionEffectLogic
{
	public:
		static void InitializePositionEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue OffsetX,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
};

class SkillPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue EnableSkillMode(Engine& Runtime, GameValue SkillPanel, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeSkillPanel(Engine& Runtime, GameValue Self);
		static GameValue PanelImage(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class SpriteResourceLogic
{
	public:
		static void InitializeSpriteResource(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue LoadSpriteResource(Engine& Runtime, GameValue Path);
		static GameValue ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream);
};

class RichTextRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeRichTextRow(Engine& Runtime, GameValue Self, GameValue Text, GameValue LineHeight);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class BattleObjectLogic
{
	public:
		static GameValue Accuracy(Engine& Runtime, GameValue Self);
		static void AddEffect(Engine& Runtime, GameValue Self, GameValue BattleEffect);
		static GameValue ApplyDamageResistance(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue Damage, GameValue DamageType);
		static void AttackBounds(Engine& Runtime,
			GameValue Self,
			GameValue HitBounds,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight);
		static void AttackBoundsWithOptions(Engine& Runtime,
			GameValue Self,
			GameValue HitBounds,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight,
			GameValue HitMode);
		static GameValue AttackerLevel(Engine& Runtime, GameValue Self);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue CalculateHitValue(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue);
		static bool CanReceiveEffects(Engine& Runtime, GameValue Self);
		static void ChangeFacing(Engine& Runtime, GameValue Self, GameValue Facing);
		static GameValue CombatLevel(Engine& Runtime, GameValue Self);
		static GameValue CreateHitBounds(Engine& Runtime, GameValue Self);
		static GameValue CreateHitBounds2(Engine& Runtime,
			GameValue Self,
			GameValue OffsetX,
			GameValue Elevation,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight,
			GameValue Depth);
		static GameValue CriticalChance(Engine& Runtime, GameValue Self);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue DefenderLevel(Engine& Runtime, GameValue Self);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void EnableSpecialRendering(Engine& Runtime, GameValue Self, GameValue);
		static GameValue Evasion(Engine& Runtime, GameValue Self);
		static GameValue FacingAngle(Engine& Runtime, GameValue Self);
		static GameValue FacingToward(Engine& Runtime, GameValue Self, GameValue TargetX);
		static GameValue FindTargets(Engine& Runtime, GameValue Self, GameValue IncomingHitBounds);
		static GameValue FirstResistance(Engine& Runtime, GameValue Self);
		static GameValue GetCombat(Engine& Runtime, GameValue Self);
		static GameValue GetDamageType(Engine& Runtime, GameValue Self);
		static GameValue GetDrawState(Engine& Runtime, GameValue Self);
		static GameValue GetLifeState(Engine& Runtime, GameValue Self);
		static GameValue GetTimer(Engine& Runtime, GameValue Self);
		static GameValue GetX(Engine& Runtime, GameValue Self);
		static GameValue Health(Engine& Runtime, GameValue Self);
		static void InitializeBattleObject(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Text,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static bool IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static bool IsHittable(Engine& Runtime, GameValue Self);
		static GameValue Mana(Engine& Runtime, GameValue Self);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static GameValue MaxMana(Engine& Runtime, GameValue Self);
		static GameValue ModifyOutgoingDamage(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue Damage);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnEffectHit(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleEffect, GameValue IncomingBattleUnit);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue IncomingBattleUnit, GameValue, GameValue);
		static void OnImpact(Engine& Runtime, GameValue Self);
		static void OnTargetHit(Engine& Runtime, GameValue Self, GameValue IncomingBattleUnit);
		static void OnTick(Engine& Runtime, GameValue Self);
		static GameValue PhysicalResistance(Engine& Runtime, GameValue Self);
		static GameValue ReduceFirstChannel(Engine& Runtime, GameValue Self, GameValue ReduceFirstChannelInput);
		static void ResolveAreaHits(Engine& Runtime,
			GameValue Self,
			GameValue HitBounds,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight,
			GameValue AttackPower,
			GameValue);
		static void ResolveContact(
			Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue, GameValue);
		static GameValue RollAttack(Engine& Runtime, GameValue Self, GameValue MinimumAttack, GameValue MaximumAttack);
		static bool RollCriticalHit(Engine& Runtime, GameValue Self);
		static bool RollHit(Engine& Runtime, GameValue Self, GameValue BattleObject);
		static GameValue ScaleAttack(Engine& Runtime, GameValue Self, GameValue AttackPower);
		static GameValue ScaleCriticalDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static GameValue SecondResistance(Engine& Runtime, GameValue Self);
		static void SetDamageType(Engine& Runtime, GameValue Self, GameValue SetDamageTypeCode);
		static void SetDelayTicks(Engine& Runtime, GameValue Self, GameValue DelayTicks);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
		static void SetHeading(Engine& Runtime, GameValue Self, GameValue IntC);
		static void SetHitExtents(
			Engine& Runtime, GameValue Self, GameValue HalfWidth, GameValue Height, GameValue Depth);
		static void SetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY);
		static void SetWorldPosition(
			Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY);
		static GameValue StateModifier(Engine& Runtime, GameValue Self);
		static GameValue ThirdResistance(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class SceneObjectLogic
{
	public:
		static void InitializeSceneObject(Engine& Runtime,
			GameValue Self,
			GameValue IncomingAimingHero,
			GameValue Text,
			GameValue,
			GameValue,
			GameValue);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
};

class CaptionEffectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeCaptionEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue ElapsedTicks,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
};

class RichTextLogic
{
	public:
		static void AdvanceText(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static void InitializeRichText(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation);
		static void InitializeRichTextFromText(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue, GameValue SpawnX, GameValue Elevation);
		static bool IsPageComplete(Engine& Runtime, GameValue Self);
		static bool IsTextComplete(Engine& Runtime, GameValue Self);
		static void LayoutLines(Engine& Runtime, GameValue Self);
		static void ResetPage(Engine& Runtime, GameValue Self);
		static void SetAnchor(Engine& Runtime, GameValue Self, GameValue);
		static void SetText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue SetTextInput,
			GameValue TextLength,
			GameValue LineCount);
		static GameValue TextHeight(Engine& Runtime, GameValue Self);
		static void UpdateLineHeight(Engine& Runtime, GameValue Self);
};

class HeroPickerLogic
{
	public:
		static void AddClassHelp(Engine& Runtime, GameValue Self);
		static GameValue CreatePreview(Engine& Runtime, GameValue Self, GameValue Index);
		static void InitializeHeroPicker(Engine& Runtime, GameValue Self, GameValue HeroPickerIndex);
		static GameValue SlotImage(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SlotText(Engine& Runtime, GameValue Self, GameValue Index);
};

class ScriptResourceLogic
{
	public:
		static void InitializeScriptResource(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue LoadScriptResource(Engine& Runtime, GameValue Path);
		static GameValue ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream);
};

class ItemRewardsLogic
{
	public:
		static GameValue CreateItemRewards(Engine& Runtime);
		static void GrantRewards(Engine& Runtime, GameValue Self);
		static bool HasReward(Engine& Runtime, GameValue Self, GameValue Index);
		static void Initialize(Engine& Runtime);
		static void InitializeItemRewards(Engine& Runtime, GameValue Self);
		static void InitializeItemRewardsFromDataInputStream(
			Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static bool MeetsCondition(Engine& Runtime, GameValue Self, GameValue MeetsConditionInput);
		static GameValue ReadRecord(Engine& Runtime, GameValue DataInputStream);
		static GameValue RewardIndex(Engine& Runtime, GameValue Self);
		static GameValue RewardParameter(Engine& Runtime, GameValue Self, GameValue RewardParameterInput);
		static GameValue RewardQuantity(Engine& Runtime);
		static GameValue RewardType(Engine& Runtime, GameValue Self);
		static GameValue RewardValue(Engine& Runtime, GameValue Self);
		static void UpdateProgress(Engine& Runtime, GameValue Self, GameValue);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class SkillActionsLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeSkillActions(Engine& Runtime, GameValue Self, GameValue Index, GameValue SkillDefinition);
};

class DisplacementEffectLogic
{
	public:
		static void InitializeDisplacementEffect(
			Engine& Runtime, GameValue Self, GameValue Combat, GameValue SpawnX, GameValue Elevation, GameValue SpawnY);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class CurseCasterLogic
{
	public:
		static GameValue CalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static void InitializeCurseCaster(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static GameValue SkillCooldown(Engine& Runtime, GameValue Self);
};

class ProgressPainterLogic
{
	public:
		static bool Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeProgressPainter(Engine& Runtime, GameValue Self, GameValue Text, GameValue Maximum);
};

class EffectPulseLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeEffectPulse(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void Tick(Engine& Runtime, GameValue Self);
};

class CollisionBoundsLogic
{
	public:
		static void InitializeCollisionBounds(
			Engine& Runtime, GameValue Self, GameValue, GameValue InputText, GameValue, GameValue Data);
};

class InventoryLogic
{
	public:
		static GameValue Capacity(Engine& Runtime, GameValue Self);
		static GameValue ColumnOffset(Engine& Runtime, GameValue Self, GameValue CellIndex);
		static GameValue CreateInventory(Engine& Runtime, GameValue, GameValue);
		static GameValue CreateInventory2(Engine& Runtime, GameValue ItemList, GameValue, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static GameValue FindFreeSlot(Engine& Runtime, GameValue Self);
		static GameValue FindItem(Engine& Runtime, GameValue Self, GameValue ItemIndex);
		static GameValue GetColumns(Engine& Runtime, GameValue Self);
		static GameValue GetItemAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetSelection(Engine& Runtime, GameValue Self);
		static GameValue GridHeight(Engine& Runtime, GameValue Self);
		static GameValue GridWidth(Engine& Runtime, GameValue Self);
		static void InitializeInventory(
			Engine& Runtime, GameValue Self, GameValue ItemList, GameValue Columns, GameValue Rows);
		static void InitializeInventoryFromDataInputStream(
			Engine& Runtime, GameValue Self, GameValue DataInputStream, GameValue Columns, GameValue Rows);
		static void InitializeInventoryGrid(Engine& Runtime, GameValue Self, GameValue Columns, GameValue Rows);
		static GameValue InsertItem(Engine& Runtime, GameValue Self, GameValue Item);
		static bool MoveDown(Engine& Runtime, GameValue Self);
		static bool MoveLeft(Engine& Runtime, GameValue Self);
		static bool MoveRight(Engine& Runtime, GameValue Self);
		static bool MoveUp(Engine& Runtime, GameValue Self);
		static GameValue OrderItems(Engine& Runtime,
			GameValue Self,
			GameValue OrderItemsInput,
			GameValue OrderItemsInput2,
			GameValue OrderItemsInput3,
			GameValue OrderItemsInput4);
		static GameValue ReadRecord(Engine& Runtime, GameValue DataInputStream, GameValue, GameValue);
		static GameValue RowOffset(Engine& Runtime, GameValue Self, GameValue CellIndex);
		static void SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex);
		static GameValue SelectedColumn(Engine& Runtime, GameValue Self);
		static GameValue SelectedItem(Engine& Runtime, GameValue Self);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class InterfaceImagesLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Draw2(Engine& Runtime, GameValue Context);
		static void Draw3(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetCombat(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeInterfaceImages(Engine& Runtime, GameValue Self, GameValue Combat);
		static void Refresh(Engine& Runtime, GameValue Self);
		static void ReleaseImages(Engine& Runtime, GameValue Self);
		static void StartHitFlash(Engine& Runtime, GameValue Self);
};

class MapObjectLogic
{
	public:
		static GameValue CreateActorGroup(Engine& Runtime, GameValue Self, GameValue Capacity);
		static GameValue CreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue SpriteIndex);
		static GameValue CreateCollisionBounds(Engine& Runtime,
			GameValue Self,
			GameValue Radius,
			GameValue Text,
			GameValue Enabled,
			GameValue CollisionBoundsData);
		static void InitializeMapObject(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
};

class TradePanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeTradePanel(Engine& Runtime, GameValue Self, GameValue Text);
		static void OnDetach(Engine& Runtime, GameValue Self);
};

class SellActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeSellAction(Engine& Runtime,
			GameValue Self,
			GameValue InventoryActions,
			GameValue Text,
			GameValue,
			GameValue SellActionIndex);
};

class AimingHeroLogic
{
	public:
		static void Aim(Engine& Runtime, GameValue Self, GameValue AimCode, GameValue TargetX, GameValue TargetY);
		static void AimAtPosition(Engine& Runtime,
			GameValue Self,
			GameValue AimAtPositionCode,
			GameValue TargetX,
			GameValue TargetY,
			GameValue AimAtPositionInput3);
		static void Attack(Engine& Runtime, GameValue Self);
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue GetX(Engine& Runtime, GameValue Self);
		static void InitializeAimingHero(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue ClassIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void Move(Engine& Runtime, GameValue Self, GameValue MoveCode);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnContact(Engine& Runtime, GameValue Self, GameValue BattleObject);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static void SelectAction(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static GameValue SkillCooldown(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void UpdateActionState(Engine& Runtime, GameValue Self);
		static void UpdateSkillCost(Engine& Runtime, GameValue Self);
};

class DamageActorLogic
{
	public:
		static void InitializeDamageActor(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class HitBoundsLogic
{
	public:
		static bool ContainsPoint(Engine& Runtime,
			GameValue Self,
			GameValue Left,
			GameValue Top,
			GameValue Width,
			GameValue Height,
			GameValue PointX,
			GameValue PointY);
		static void InitializeHitBounds(Engine& Runtime,
			GameValue Self,
			GameValue X,
			GameValue Y,
			GameValue Width,
			GameValue Height,
			GameValue SpawnX,
			GameValue DepthExtent);
		static void InitializeHitBoundsDefaults(Engine& Runtime, GameValue Self);
		static bool Intersects(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static void SetPosition(Engine& Runtime,
			GameValue Self,
			GameValue WorldX,
			GameValue WorldY,
			GameValue SetPositionInput3,
			GameValue,
			GameValue,
			GameValue);
};

class StagePickerLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetStageIndex(Engine& Runtime, GameValue StagePicker);
		static GameValue GetStageOrder(Engine& Runtime, GameValue StagePicker);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeStagePicker(Engine& Runtime, GameValue Self, GameValue Data);
		static void OnDetach(Engine& Runtime, GameValue Self);
};

class QuantityPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetQuantity(Engine& Runtime, GameValue Self);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeQuantityPanel(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation);
		static void InitializeQuantityPanelFromText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue Quantity,
			GameValue RepeatDelay,
			GameValue RepeatStep);
};

class VictoryPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeVictoryPanel(Engine& Runtime, GameValue Self, GameValue Campaign);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HighlightRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeHighlightRow(Engine& Runtime, GameValue Self);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class RoomLayoutLogic
{
	public:
		static bool ContainsCell(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row);
		static GameValue Height(Engine& Runtime, GameValue Self);
		static void InitializeRoomLayout(Engine& Runtime, GameValue Self, GameValue RoomIndex);
		static GameValue Width(Engine& Runtime, GameValue Self);
};

class StageEntrySceneLogic
{
	public:
		static void InitializeStageEntryScene(
			Engine& Runtime, GameValue Self, GameValue StagePicker, GameValue StageEntrySceneIndex, GameValue);
		static void PrepareStory(Engine& Runtime, GameValue Self);
};

class GoldPickupLogic
{
	public:
		static void InitializeGoldPickup(Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatState);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
		static void TryCollect(Engine& Runtime, GameValue Self);
};

class ObjectLabelLogic
{
	public:
		static void InitializeObjectLabel(Engine& Runtime,
			GameValue Self,
			GameValue RoomIndex,
			GameValue EntryIndex,
			GameValue MapX,
			GameValue MapY,
			GameValue Enabled);
		static bool IsVisible(Engine& Runtime, GameValue Self, GameValue BattleObject);
};

class FusionOptionsLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void InitializeFusionOptions(
			Engine& Runtime, GameValue Self, GameValue FusionPanel, GameValue, GameValue Item);
};

class StatsPanelLogic
{
	public:
		static void AllocatePoint(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeStatsPanel(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static GameValue PanelImage(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class CurseHeroLogic
{
	public:
		static void Attack(Engine& Runtime, GameValue Self);
		static void AttackArea(Engine& Runtime,
			GameValue Self,
			GameValue OffsetX,
			GameValue,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight);
		static GameValue CalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static bool CanReceiveEffects(Engine& Runtime, GameValue Self);
		static GameValue EnergyInterval(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeCurseHero(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue ClassIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void Move(Engine& Runtime, GameValue Self, GameValue MoveCode);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static GameValue RecoveryInterval(Engine& Runtime, GameValue Self);
		static void ResolveContact(Engine& Runtime,
			GameValue Self,
			GameValue BattleObject,
			GameValue ContactX,
			GameValue ContactY,
			GameValue Enabled);
		static GameValue SkillCooldown(Engine& Runtime, GameValue Self);
		static GameValue SkillHitBounds(Engine& Runtime, GameValue Self, GameValue Index);
		static void UpdateActionState(Engine& Runtime, GameValue Self);
};

class MiniMapPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetCombat(Engine& Runtime, GameValue Self);
		static GameValue GetRoomAt(Engine& Runtime, GameValue Self, GameValue Index);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeCenteredMiniMap(Engine& Runtime, GameValue Self, GameValue Combat, GameValue, GameValue);
		static void InitializeMiniMapPanel(Engine& Runtime, GameValue Self, GameValue Combat);
		static void SetViewport(
			Engine& Runtime, GameValue Self, GameValue SetViewportInput, GameValue SetViewportInput2);
};

class QuestPanelLogic
{
	public:
		static GameValue ColorForValue(Engine& Runtime, GameValue ColorForValueInput);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeQuestPanel(Engine& Runtime, GameValue Self, GameValue Selection);
};

class UpgradeRewardLogic
{
	public:
		static void Grant(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeUpgradeReward(Engine& Runtime, GameValue Self, GameValue UpgradeOptions, GameValue);
};

class StatusEntryLogic
{
	public:
		static void InitializeStatusEntry(
			Engine& Runtime, GameValue Self, GameValue DamageValue, GameValue ReactionValue);
		static void InitializeStatusEntryDefaults(Engine& Runtime, GameValue Self);
};

class NamedResourceLogic
{
	public:
		static GameValue GetName(Engine& Runtime, GameValue Self);
		static void InitializeNamedResource(Engine& Runtime, GameValue Self, GameValue Text);
};

class SaveActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeSaveAction(
			Engine& Runtime, GameValue Self, GameValue IncomingGameMenu, GameValue Text, GameValue);
};

class ScreenPulseLogic
{
	public:
		static void InitializeScreenPulse(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
};

class EffectTargetLogic
{
	public:
		static void InitializeEffectTarget(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue EndX,
			GameValue,
			GameValue EndY,
			GameValue StartY,
			GameValue Direction,
			GameValue FrameStep);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class InteractiveObjectLogic
{
	public:
		static GameValue CreateActorGroup(Engine& Runtime, GameValue Self, GameValue);
		static GameValue CreateActorGroup2(Engine& Runtime, GameValue Self, GameValue ActorFilter);
		static GameValue CreateAnimatedObject(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue AnimatedObjectCode,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue SpriteIndex);
		static GameValue CreateCollisionBounds(Engine& Runtime,
			GameValue Self,
			GameValue Radius,
			GameValue Text,
			GameValue Enabled,
			GameValue CollisionBoundsData);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static GameValue GetActorGroupAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetActors(Engine& Runtime, GameValue Self);
		static GameValue GetMapLayer(Engine& Runtime, GameValue Self);
		static GameValue GetRange(Engine& Runtime, GameValue Self);
		static void InitializeInteractiveObject(Engine& Runtime, GameValue Self, GameValue Text);
		static void InitializeInteractiveObjectFromScriptResource(
			Engine& Runtime, GameValue Self, GameValue ScriptResource);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static GameValue QueryTile(Engine& Runtime,
			GameValue Self,
			GameValue TileX,
			GameValue TileY,
			GameValue Index,
			GameValue Index2,
			GameValue Width,
			GameValue Height);
		static void Tick(Engine& Runtime, GameValue Self);
};

class CaptionRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeCaptionRow(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class TextRunLogic
{
	public:
		static void InitializeTextRun(Engine& Runtime, GameValue Self, GameValue, GameValue TextHeight);
		static void InitializeTextRunDefaults(Engine& Runtime, GameValue Self);
};

class VolumePanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeVolumePanel(Engine& Runtime, GameValue Self);
		static void SetVolume(Engine& Runtime, GameValue Self, GameValue Volume);
};

class LevelWarningLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeLevelWarning(Engine& Runtime, GameValue Self, GameValue Data, GameValue Selection);
};

class TextPanelLogic
{
	public:
		static GameValue CreateTextPanel(Engine& Runtime, GameValue MovementTarget, GameValue TextPanelIndex);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeTextPanel(Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue TextWidth);
		static void Tick(Engine& Runtime, GameValue Self);
};

class InventoryActionsLogic
{
	public:
		static GameValue GetActionIndex(Engine& Runtime, GameValue InventoryActions);
		static void HandleItemAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeInventoryActions(Engine& Runtime, GameValue Self, GameValue Code, GameValue ActionIndex);
};

class TimedEffectLogic
{
	public:
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static void InitializeTimedEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class DropEntryLogic
{
	public:
		static void InitializeDropEntry(Engine& Runtime,
			GameValue Self,
			GameValue RewardIndex,
			GameValue PositionX,
			GameValue PositionY,
			GameValue Enabled);
};

class TextPainterLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeTextPainter(Engine& Runtime, GameValue Self);
		static void SetPosition(Engine& Runtime, GameValue Self, GameValue WorldX, GameValue WorldY);
};

class SlotPanelLogic
{
	public:
		static void ActivateSlot(Engine& Runtime, GameValue Self);
		static void Cancel(Engine& Runtime, GameValue Self);
		static GameValue CreatePreview(Engine& Runtime, GameValue Self, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetImageAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetSlotIndex(Engine& Runtime, GameValue Self);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeSlotPanel(Engine& Runtime, GameValue Self, GameValue SlotIndex, GameValue Text);
		static void SelectSlot(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetSlotImage(Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue Index);
		static void SetSlotText(Engine& Runtime, GameValue Self, GameValue SetSlotTextData, GameValue Index);
		static GameValue SlotImage(Engine& Runtime, GameValue Self, GameValue);
		static GameValue SlotText(Engine& Runtime, GameValue Self, GameValue);
		static void Tick(Engine& Runtime, GameValue Self);
};

class MapLayerLogic
{
	public:
		static GameValue CreateBounds(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw3(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Width,
			GameValue Height);
		static void DrawTiles(Engine& Runtime,
			GameValue Self,
			GameValue OriginX,
			GameValue OriginY,
			GameValue InClipX,
			GameValue InClipY,
			GameValue InWidth,
			GameValue InHeight);
		static void InitializeMapLayer(Engine& Runtime, GameValue Self);
		static GameValue LoadMapLayerResource(Engine& Runtime, GameValue Path);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static GameValue PixelHeight(Engine& Runtime, GameValue Self);
		static GameValue PixelWidth(Engine& Runtime, GameValue Self);
		static GameValue QueryTile(Engine& Runtime,
			GameValue Self,
			GameValue TileX,
			GameValue TileY,
			GameValue Width,
			GameValue Height,
			GameValue OffsetX,
			GameValue OffsetY);
};

class CreateSlotPanelLogic
{
	public:
		static void AddHeroPicker(Engine& Runtime, GameValue Self);
		static void AddSlotAction(Engine& Runtime, GameValue Self);
		static void AddStoryAction(Engine& Runtime, GameValue Self);
		static GameValue CreatePreview(Engine& Runtime, GameValue Self, GameValue);
		static void InitializeCreateSlotPanel(Engine& Runtime, GameValue Self, GameValue SelectedClass);
		static GameValue SlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput);
		static GameValue SlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput);
		static void StartStory(Engine& Runtime, GameValue CreateSlotPanel);
};

class ItemPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue);
		static void InitializeItemPanel(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation);
		static void InitializeItemPanelFromText(Engine& Runtime, GameValue Self, GameValue Text);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class ChoiceActionLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void InitializeChoiceAction(Engine& Runtime, GameValue Self, GameValue Text, GameValue Code);
};

class LogoSequenceLogic
{
	public:
		static bool Advance(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeLogoSequence(Engine& Runtime, GameValue Self, GameValue PositionX, GameValue PositionY);
		static bool IsComplete(Engine& Runtime, GameValue Self);
		static void Render(Engine& Runtime, GameValue Self, GameValue Canvas);
		static void SetLogo(Engine& Runtime, GameValue Self, GameValue SpriteImage);
		static bool StartAudio(Engine& Runtime, GameValue Self);
};

class PoisonStatusLogic
{
	public:
		static void InitializePoisonStatus(
			Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue PoisonStatusIndex);
		static GameValue StatusCode(Engine& Runtime, GameValue Self);
};

class PursuitActorLogic
{
	public:
		static GameValue ActionOffsetX(Engine& Runtime, GameValue Self);
		static GameValue ActionOffsetY(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Initialize(Engine& Runtime);
		static void InitializePursuitActor(
			Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text, GameValue SpawnX, GameValue Elevation);
		static bool IsTargetInRange(Engine& Runtime, GameValue Self, GameValue RangeX, GameValue RangeY);
};

class SkillHeroLogic
{
	public:
		static void Attack(Engine& Runtime, GameValue Self);
		static void AttackArea(Engine& Runtime,
			GameValue Self,
			GameValue OffsetX,
			GameValue,
			GameValue OffsetY,
			GameValue HitWidth,
			GameValue HitHeight);
		static bool CanAttack(Engine& Runtime, GameValue Self);
		static bool CanReceiveEffects(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Initialize(Engine& Runtime);
		static void InitializeSkillHero(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue ClassIndex,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static bool IsHittable(Engine& Runtime, GameValue Self);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static GameValue SkillCooldown(Engine& Runtime, GameValue Self);
		static GameValue SkillHitBounds(Engine& Runtime, GameValue Self, GameValue Index);
};

class EquipmentPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeEquipmentPanel(Engine& Runtime, GameValue Self, GameValue Text, GameValue);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class CombatSceneEffectLogic
{
	public:
		static void InitializeCombatSceneEffect(
			Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue CombatActor);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
};

class CompanionEffectLogic
{
	public:
		static void Attack(Engine& Runtime, GameValue Self);
		static void ClearStatuses(Engine& Runtime, GameValue Self);
		static void InitializeCompanionEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex);
		static GameValue VerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeStart(Engine& Runtime, GameValue Self);
};

class RangeMathLogic
{
	public:
		static void CenterOn(Engine& Runtime, GameValue Self, GameValue CenterX, GameValue CenterY);
		static void ClampPosition(Engine& Runtime, GameValue Self, GameValue Position, GameValue Limit);
		static GameValue GetHeight(Engine& Runtime, GameValue Self);
		static GameValue GetWidth(Engine& Runtime, GameValue Self);
		static GameValue GetX(Engine& Runtime, GameValue Self);
		static GameValue GetY(Engine& Runtime, GameValue Self);
		static void InitializeRangeMath(Engine& Runtime, GameValue Self, GameValue Bounds, GameValue Bounds2);
		static void SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetOwner(Engine& Runtime, GameValue Self, GameValue WorldObject);
		static void UpdateFromTarget(Engine& Runtime, GameValue Self);
};

class AnimatedObjectLogic
{
	public:
		static bool CanStartAction(Engine& Runtime, GameValue Self, GameValue);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void Draw2(Engine& Runtime,
			GameValue Self,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue OriginX,
			GameValue OriginY);
		static void Draw3(Engine& Runtime,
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
		static GameValue GetAction(Engine& Runtime, GameValue Self);
		static GameValue GetFacing(Engine& Runtime, GameValue Self);
		static GameValue GetFrameIndex(Engine& Runtime, GameValue Self);
		static GameValue GetImagesAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue GetRoomIndex(Engine& Runtime, GameValue Self);
		static GameValue GetSprite(Engine& Runtime, GameValue Self);
		static GameValue ImageAtIndex(Engine& Runtime, GameValue Self, GameValue Index);
		static void InitializeAnimatedObject(
			Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation, GameValue SpawnY);
		static void InitializeAnimatedObjectFromSpriteResource(Engine& Runtime,
			GameValue Self,
			GameValue SpriteResource,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnActionChanged(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue IntH);
		static void SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void SetImage(Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue InSpriteImage);
		static void SetRoomIndex(Engine& Runtime, GameValue Self, GameValue ByteB);
		static bool ShouldLoop(Engine& Runtime, GameValue Self);
		static void StartAction(Engine& Runtime, GameValue Self, GameValue Action);
		static void Tick(Engine& Runtime, GameValue Actor);
		static void UpdateTiles(Engine& Runtime, GameValue Self);
};

class SkillDefinitionLogic
{
	public:
		static GameValue CreateMessagePanel(Engine& Runtime, GameValue Self);
		static GameValue CurrentEffect(Engine& Runtime, GameValue Self, GameValue EffectIndex);
		static GameValue CurrentLevel(Engine& Runtime, GameValue Self);
		static GameValue CurrentName(Engine& Runtime, GameValue Self);
		static GameValue DefinitionIndex(Engine& Runtime, GameValue Self);
		static GameValue DefinitionValue(Engine& Runtime, GameValue Index, GameValue Index2);
		static GameValue DisplayName(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Context, GameValue X, GameValue Y);
		static void Draw2(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode);
		static void Draw3(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue);
		static GameValue EffectAtLevel(Engine& Runtime, GameValue Self, GameValue EffectIndex, GameValue Level);
		static GameValue FormatEffect(Engine& Runtime, GameValue Self, GameValue Text, GameValue EffectIndex);
		static GameValue GetSkillIndex(Engine& Runtime, GameValue Self);
		static bool HasFirstFlag(Engine& Runtime, GameValue Self);
		static bool HasSecondFlag(Engine& Runtime, GameValue Self);
		static void IncreaseLevel(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeSkillDefinition(Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue Level);
		static bool IsAtLevelLimit(Engine& Runtime, GameValue Self);
		static GameValue Level(Engine& Runtime, GameValue Self);
		static GameValue LevelRequirement(Engine& Runtime, GameValue Self);
		static GameValue ManaCost(Engine& Runtime, GameValue Self);
		static bool MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level);
		static bool MeetsPrerequisite(Engine& Runtime, GameValue Self);
		static GameValue NameForLevel(Engine& Runtime, GameValue Self, GameValue Level);
		static GameValue PrerequisiteText(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel(Engine& Runtime, GameValue Self);
		static GameValue RequiredLevel2(Engine& Runtime, GameValue Self);
		static GameValue RequiredSkill(Engine& Runtime, GameValue Self);
		static GameValue RequirementAt(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue SkillFlag(Engine& Runtime, GameValue Self);
		static GameValue SkillGroup(Engine& Runtime, GameValue Self);
		static GameValue SkillType(Engine& Runtime, GameValue Self);
};

class WorldObjectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void DrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue IncomingRangeMath);
		static GameValue GetVerticalOffset(Engine& Runtime, GameValue Self);
		static GameValue GetX(Engine& Runtime, GameValue Self);
		static GameValue GetX2(Engine& Runtime, GameValue Self);
		static GameValue GetY(Engine& Runtime, GameValue Self);
		static GameValue GetY2(Engine& Runtime, GameValue Self);
		static void InitializeWorldObject(Engine& Runtime, GameValue Self);
		static void InitializeWorldPosition(
			Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY);
		static bool IsActive(Engine& Runtime, GameValue Self);
		static void OnAttach(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void SetActive(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue Elevation, GameValue WorldY);
		static void Tick(Engine& Runtime, GameValue Self);
		static void Translate(
			Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue Elevation, GameValue OffsetY);
};

class LabelRowLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue);
		static void InitializeLabelRow(Engine& Runtime, GameValue Self);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class CompanionGlowLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeCompanionGlow(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class ActorOwnerLogic
{
	public:
		static void AcquireTarget(Engine& Runtime, GameValue Self);
		static void AdvanceTimers(Engine& Runtime, GameValue Self);
		static void Attack(Engine& Runtime, GameValue Self);
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static bool CanActInPhase(Engine& Runtime, GameValue Self);
		static bool CheckHorizontalRange(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static bool CheckTargetRange(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static bool CheckVerticalRange(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static void ChooseAction(Engine& Runtime, GameValue Self);
		static void ClearStatuses(Engine& Runtime, GameValue Self);
		static GameValue CollisionExtent(Engine& Runtime, GameValue Self);
		static GameValue CreateStatusEntry(Engine& Runtime, GameValue Self);
		static GameValue DefensePower(Engine& Runtime, GameValue Self);
		static GameValue FindReplacementTarget(Engine& Runtime, GameValue Self);
		static GameValue FindTarget(Engine& Runtime, GameValue Self);
		static GameValue GetHealth(Engine& Runtime, GameValue Self);
		static GameValue GetMana(Engine& Runtime, GameValue Self);
		static GameValue GetTarget(Engine& Runtime, GameValue Self);
		static GameValue HitReactionTicks(Engine& Runtime, GameValue Self);
		static GameValue HorizontalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue HorizontalRangeStart(Engine& Runtime, GameValue Self);
		static void InitializeActorOwner(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue Text,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY);
		static GameValue MaxHealth(Engine& Runtime, GameValue Self);
		static void OnDamage(Engine& Runtime, GameValue Self, GameValue Damage);
		static void OnStateChange(Engine& Runtime, GameValue Self, GameValue IntA);
		static void OnTick(Engine& Runtime, GameValue Self);
		static GameValue PhysicalResistance(Engine& Runtime, GameValue Self);
		static GameValue PrimaryActionChance(Engine& Runtime, GameValue Self);
		static void RefreshTarget(Engine& Runtime, GameValue Self);
		static GameValue SecondaryActionChance(Engine& Runtime, GameValue Self);
		static void SetAttackPower(Engine& Runtime, GameValue Self, GameValue IntE);
		static void SetDefensePower(Engine& Runtime, GameValue Self, GameValue IntF);
		static void SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints);
		static void SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints);
		static void SetPhaseFlag(Engine& Runtime, GameValue Self, GameValue Enabled);
		static void SetStateModifier(Engine& Runtime, GameValue Self, GameValue IntD);
		static GameValue TargetRangeX(Engine& Runtime, GameValue Self);
		static GameValue TargetRangeY(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeEnd(Engine& Runtime, GameValue Self);
		static GameValue VerticalRangeStart(Engine& Runtime, GameValue Self);
};

class SlotActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeSlotAction(
			Engine& Runtime, GameValue Self, GameValue CreateSlotPanel, GameValue Text, GameValue);
};

class TileResourceLogic
{
	public:
		static void InitializeTileResource(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue LoadTileResource(Engine& Runtime, GameValue Path);
		static GameValue ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream);
};

class LogoSceneLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeLogoScene(Engine& Runtime, GameValue Self);
		static void LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex);
		static void OnSceneEvent(Engine& Runtime, GameValue Self);
		static void Tick(Engine& Runtime, GameValue Self);
};

class HeroPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static void Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeCenteredHeroPanel(Engine& Runtime, GameValue Self);
		static void InitializeHeroPanel(
			Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue SpawnX, GameValue Elevation);
		static GameValue PanelImage(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class StoryGroupLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeStoryGroup(Engine& Runtime, GameValue Self, GameValue Combat);
};

class TimedStatusLogic
{
	public:
		static void InitializeTimedStatus(
			Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue RemainingTicks);
		static void InitializeTimedStatusDefaults(Engine& Runtime, GameValue Self);
};

class ObjectListLogic
{
	public:
		static GameValue CreateObjectList(Engine& Runtime, GameValue Index);
		static GameValue DescribeItem(Engine& Runtime, GameValue Self, GameValue Item);
		static void InitializeObjectList(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue ModifierValue);
		static void InitializeObjectListFromDataInputStream(Engine& Runtime, GameValue Self, GameValue DataInputStream);
		static GameValue ModifierValue(Engine& Runtime, GameValue Self, GameValue ModifierIndex);
		static GameValue RollExtraModifiers(Engine& Runtime, GameValue Index, GameValue Quality, GameValue Level);
		static GameValue RollModifiers(Engine& Runtime, GameValue Index, GameValue Quality, GameValue Level);
		static void SetEntries(Engine& Runtime, GameValue Self, GameValue SetEntriesData);
		static void WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream);
};

class GroupEffectLogic
{
	public:
		static void InitializeGroupEffect(Engine& Runtime,
			GameValue Self,
			GameValue CurseHero,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue FrameStep);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
};

class TransitionActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeTransitionAction(Engine& Runtime,
			GameValue Self,
			GameValue IncomingGameMenu,
			GameValue Text,
			GameValue,
			GameValue,
			GameValue TransitionActionIndex,
			GameValue Data);
};

class ShadowCurseLogic
{
	public:
		static void InitializeShadowCurse(
			Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue SpawnY);
		static void InitializeShadowCurseFromText(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
};

class ImagePanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeImagePanel(Engine& Runtime, GameValue Self, GameValue Index);
};

class GameTextLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeGameText(Engine& Runtime, GameValue Self);
		static void InitializeTables(Engine& Runtime, GameValue Self);
		static GameValue LookupText(Engine& Runtime, GameValue Index);
		static void ReadClasses(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEnemies(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEnemyBehavior(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEnemyBonuses(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEnemyDrops(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEnemyLimits(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEquipment(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEquipmentBonuses(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadEvents(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadItems(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadMaps(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadModifierRolls(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadModifiers(Engine& Runtime, GameValue Self, GameValue Source);
		static GameValue ReadNumberList(Engine& Runtime, GameValue Count);
		static void ReadQuestRewards(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadResource(Engine& Runtime, GameValue Self, GameValue Text);
		static void ReadRewards(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadRoomNames(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadRooms(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadSkillEffects(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadSkills(Engine& Runtime, GameValue Self, GameValue Source);
		static void ReadStages(Engine& Runtime, GameValue Self, GameValue Source);
};

class CombatAuraLogic
{
	public:
		static void InitializeCombatAura(
			Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue SpawnY);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
		static void Tick(Engine& Runtime, GameValue Self);
};

class StoryActionLogic
{
	public:
		static void Confirm(Engine& Runtime, GameValue Self);
		static void InitializeStoryAction(
			Engine& Runtime, GameValue Self, GameValue IncomingCreateSlotPanel, GameValue Text, GameValue);
		static void OnDetach(Engine& Runtime, GameValue Self);
};

class MissionSceneLogic
{
	public:
		static void InitializeMissionScene(
			Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue MissionSceneIndex, GameValue);
		static void PrepareStory(Engine& Runtime, GameValue Self);
};

class MapImagesLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static GameValue GetMapHeight(Engine& Runtime, GameValue Self);
		static GameValue GetMapWidth(Engine& Runtime, GameValue Self);
		static void InitializeEmptyMapImages(Engine& Runtime, GameValue Self);
		static void InitializeMapImages(
			Engine& Runtime, GameValue Self, GameValue WorldMapScene, GameValue MapWidth, GameValue MapHeight);
		static void SelectStage(Engine& Runtime, GameValue Self, GameValue MapIndex, GameValue StageIndex);
};

class ItemPickupLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static void InitializeItemPickup(Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatEntry);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static void SetPosition(
			Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY);
		static void Tick(Engine& Runtime, GameValue Self);
		static void TryCollect(Engine& Runtime, GameValue Self);
};

class OffsetEffectLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath);
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static void InitializeOffsetEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue,
			GameValue Direction);
		static void OnTick(Engine& Runtime, GameValue Self);
		static void SetFacing(Engine& Runtime, GameValue Self, GameValue Facing);
		static void UpdatePosition(Engine& Runtime, GameValue Self);
};

class FractionRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeFractionRow(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
};

class NineSliceLogic
{
	public:
		static void Advance(Engine& Runtime, GameValue Self);
		static GameValue GetFrame(Engine& Runtime, GameValue NineSlice);
		static void InitializeNineSlice(Engine& Runtime,
			GameValue Self,
			GameValue SpriteImage,
			GameValue ImageList,
			GameValue InSpriteImage,
			GameValue FrameTicks,
			GameValue FirstFrame);
		static void Render(Engine& Runtime, GameValue Self, GameValue Canvas, GameValue Left, GameValue Top);
};

class ValueRowLogic
{
	public:
		static void Draw(
			Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode);
		static void InitializeValueRow(Engine& Runtime, GameValue Self, GameValue Item);
		static GameValue MeasureHeight(Engine& Runtime, GameValue Self);
		static GameValue MeasureWidth(Engine& Runtime, GameValue Self);
};

class CombatLabelLogic
{
	public:
		static void InitializeCombatLabel(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue OffsetY,
			GameValue ElapsedTicks,
			GameValue Duration,
			GameValue OffsetX,
			GameValue DurationTicks);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical);
		static void OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit);
		static void OnTick(Engine& Runtime, GameValue Self);
};

class CurseStatusLogic
{
	public:
		static bool AdvanceDuration(Engine& Runtime, GameValue Self);
		static void InitializeCurseStatus(
			Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue CurseStatusIndex);
		static void OnExpire(Engine& Runtime, GameValue Self);
		static GameValue StatusCode(Engine& Runtime, GameValue Self);
};

class FastTravelPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeFastTravelPanel(Engine& Runtime, GameValue Self, GameValue Combat);
};

class EquipmentPreviewLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void Initialize(Engine& Runtime);
		static void InitializeEquipmentPreview(Engine& Runtime, GameValue Self);
		static void OnDetach(Engine& Runtime, GameValue Self);
		static GameValue PanelImage(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class ResourceMapLogic
{
	public:
		static void InitializeResourceMap(Engine& Runtime, GameValue Self);
};

class HexCodecLogic
{
	public:
		static GameValue FirstRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue FormatDigest(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue FormatWord(Engine& Runtime, GameValue Self, GameValue Word);
		static GameValue FourthRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static void InitializeHexCodec(Engine& Runtime, GameValue Self);
		static GameValue MixWord(Engine& Runtime,
			GameValue Self,
			GameValue Combined,
			GameValue InputWord,
			GameValue RoundWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue RotateWord(Engine& Runtime, GameValue Word, GameValue Shift);
		static GameValue SecondRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue ThirdRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
};

class MapSpriteLogic
{
	public:
		static void InitializeMapSprite(Engine& Runtime,
			GameValue Self,
			GameValue IncomingHeroPicker,
			GameValue Text,
			GameValue,
			GameValue,
			GameValue);
		static void OnActionFinished(Engine& Runtime, GameValue Self, GameValue);
};

class ShakeEffectLogic
{
	public:
		static void InitializeShakeEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue SpawnX,
			GameValue,
			GameValue Elevation,
			GameValue SpawnY);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
};

class AboutPanelLogic
{
	public:
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeAboutPanel(Engine& Runtime, GameValue Self);
		static bool PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY);
};

class ActorEffectLogic
{
	public:
		static GameValue AttackPower(Engine& Runtime, GameValue Self);
		static GameValue CalculateHitValue(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower);
		static void CollectUnits(Engine& Runtime, GameValue Self);
		static GameValue CollisionExtent(Engine& Runtime, GameValue Self);
		static GameValue CollisionTop(Engine& Runtime, GameValue Self);
		static GameValue CriticalMultiplier(Engine& Runtime, GameValue Self);
		static GameValue FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds);
		static GameValue GetOwner(Engine& Runtime, GameValue Self);
		static bool HasExpired(Engine& Runtime, GameValue Self);
		static GameValue HitChance(Engine& Runtime, GameValue Self);
		static void InitializeActorEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleUnit,
			GameValue Code,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Damage);
		static GameValue ModifyOutgoingDamage(
			Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit);
};

class ActorFollowerLogic
{
	public:
		static void FollowTarget(Engine& Runtime, GameValue Self);
		static void InitializeActorFollower(Engine& Runtime,
			GameValue Self,
			GameValue Combat,
			GameValue SpawnX,
			GameValue Elevation,
			GameValue SpawnY,
			GameValue Direction);
		static void OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex);
		static void OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue);
		static void StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self);
};

class InterfaceSkinLogic
{
	public:
		static void Draw10(Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue);
		static void Draw11(Engine& Runtime, GameValue Context, GameValue X, GameValue Y);
		static void Draw12(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw13(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw14(Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode, GameValue);
		static void Draw2(Engine& Runtime, GameValue Context, GameValue X, GameValue Y);
		static void Draw3(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw4(Engine& Runtime,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Width);
		static void Draw5(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw6(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw7(
			Engine& Runtime, GameValue Context, GameValue, GameValue Y, GameValue OriginX, GameValue OriginY);
		static void Draw8(Engine& Runtime,
			GameValue Context,
			GameValue X,
			GameValue Y,
			GameValue OriginX,
			GameValue OriginY,
			GameValue Width);
		static void Draw9(
			Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY);
		static GameValue GetInstance(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeInterfaceSkin(Engine& Runtime, GameValue Self);
		static void LoadImages(Engine& Runtime);
};

class FrameTimingLogic
{
	public:
		static GameValue FrameDuration(Engine& Runtime, GameValue Index, GameValue Index2);
		static void Initialize(Engine& Runtime);
		static void InitializeFrameTiming(Engine& Runtime, GameValue Self);
		static bool IsLongFrame(Engine& Runtime, GameValue FrameIndex);
};

class DialoguePanelLogic
{
	public:
		static void Cancel(Engine& Runtime, GameValue Self);
		static void Confirm(Engine& Runtime, GameValue Self);
		static void Draw(Engine& Runtime, GameValue Self, GameValue Context);
		static bool HandleKey(Engine& Runtime, GameValue Self, GameValue Button);
		static void InitializeDialoguePanel(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue Text2,
			GameValue Code,
			GameValue DialoguePanelIndex);
		static void SetDialogue(Engine& Runtime, GameValue Self, GameValue Text);
		static void SetMessage(Engine& Runtime, GameValue Self, GameValue StringG);
		static void SetPortrait(Engine& Runtime, GameValue Self, GameValue Index);
		static void SetResponse(Engine& Runtime, GameValue Self, GameValue SetResponseCode);
		static void Tick(Engine& Runtime, GameValue Self);
};

class ShortcutPickerLogic
{
	public:
		static void HandleAction(Engine& Runtime, GameValue Self);
		static void InitializeShortcutPicker(
			Engine& Runtime, GameValue Self, GameValue SkillPanel, GameValue, GameValue SkillDefinition);
};

class UpgradeOptionsLogic
{
	public:
		static GameValue GetItem(Engine& Runtime, GameValue UpgradeOptions);
		static void HandleUpgradeAction(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeUpgradeOptions(Engine& Runtime, GameValue Self, GameValue Index, GameValue Item);
};

class UpgradeRatesLogic
{
	public:
		static GameValue BreakableMultiplier(Engine& Runtime);
		static GameValue DropMultiplier(Engine& Runtime);
		static void EnableService(Engine& Runtime);
		static bool GetServiceFlag(Engine& Runtime);
		static void Initialize(Engine& Runtime);
		static void InitializeUpgradeRates(Engine& Runtime, GameValue Self);
		static void ReadRecord(Engine& Runtime, GameValue DataInputStream);
		static void RecordReward(Engine& Runtime, GameValue RecordRewardCode);
		static void WriteRecord(Engine& Runtime, GameValue DataOutputStream);
};
