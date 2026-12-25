#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue CombatLogic::ActorAt(Engine& Runtime, GameValue Self, GameValue ActorIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorEntry = Runtime.At(Runtime.Field(Self, FieldId::CombatActors), ActorIndex);
	Runtime.Check(ActorEntry, Kind::Companion);
	return ActorEntry;
}

GameValue CombatLogic::ActorCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::CombatActors));
}

GameValue CombatLogic::ActorsOfType(Engine& Runtime, GameValue Self, GameValue ActorsOfTypeCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);
	const GameValue Actors = Runtime.Field(Self, FieldId::CombatActors);

	GameValue VectorSize = Runtime.Length(Actors);

	while (true)
	{
		VectorSize = IntMath::Add(VectorSize, -1);

		if (VectorSize >= 0)
		{
			const GameValue VectorE2Entry = Runtime.At(Actors, VectorSize);
			Runtime.Check(VectorE2Entry, Kind::Companion);

			if (CompanionLogic::GetCompanionType(Runtime, VectorE2Entry) == ActorsOfTypeCode)
			{
				Runtime.AppendElement(Collection, VectorE2Entry);
				continue;
			}
		}
		else
		{
			break;
		}
	}

	return Collection;
}

void CombatLogic::AddActor(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(
		ActorGroupLogic::SelectWorldObject(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self), WorldObject));
}

void CombatLogic::AddBreakable(Engine& Runtime, GameValue Self, GameValue BreakableObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::AddActor(Runtime, Self, BreakableObject);
	Runtime.AppendElement(Runtime.Field(Self, FieldId::CombatBreakables), BreakableObject);
}

void CombatLogic::AddCompanion(Engine& Runtime, GameValue Self, GameValue Companion)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::AddActor(Runtime, Self, Companion);
}

void CombatLogic::AddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::AddActor(Runtime, Self, CombatActor);
	Runtime.AppendElement(Runtime.Field(Self, FieldId::CombatEnemies), CombatActor);
}

void CombatLogic::AddMapDecoration(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
		InteractiveObjectLogic::GetActorGroupAt(Runtime, Runtime.Field(Self, FieldId::CombatMapObject), 0),
		WorldObject));
}

void CombatLogic::AddMapEffect(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
		InteractiveObjectLogic::GetActorGroupAt(Runtime, Runtime.Field(Self, FieldId::CombatMapObject), 2),
		WorldObject));
}

void CombatLogic::AddSceneEffect(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
		InteractiveObjectLogic::GetActors(Runtime, Runtime.Field(Self, FieldId::CombatMapObject)),
		WorldObject));
}

void CombatLogic::AwardDrops(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::CombatAwardDropsPercent)
	{
		const GameValue RandomInRange = TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::CombatAwardDropsMinimum, RandomRules::CombatAwardDropsMaximum);
		const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(
			Runtime, RandomInRange, 100, ActorOwnerLogic::CollisionExtent(Runtime, CombatActor));
		GameValue Total = ScaleRatio;

		if (UpgradeRatesLogic::BreakableMultiplier(Runtime) > 0)
		{
			Total = IntMath::Add(ScaleRatio,
				TextLayoutLogic::ScaleRatio(Runtime, UpgradeRatesLogic::BreakableMultiplier(Runtime), 100, ScaleRatio));
		}

		if (HeroStatsLogic::GetRewardModifier(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
		{
			Total = IntMath::Add(Total,
				TextLayoutLogic::ScaleRatio(Runtime,
					HeroStatsLogic::GetRewardModifier(Runtime, SaveGameLogic::CurrentHero(Runtime)),
					100,
					ScaleRatio));
		}

		const GameValue CombatState = Runtime.New(Kind::CombatState);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatActor);
		CombatStateLogic::InitializeCombatState(
			Runtime, CombatState, Self, Total, X, WorldObjectLogic::GetY2(Runtime, CombatActor));
		Behavior::CombatOnCombatState(Runtime, Self, CombatState);
		const GameValue GoldPickup = Runtime.New(Kind::GoldPickup);
		GoldPickupLogic::InitializeGoldPickup(Runtime, GoldPickup, Self, CombatState);
		CombatLogic::AddActor(Runtime, Self, GoldPickup);
	}

	const GameValue CollisionExtent = ActorOwnerLogic::CollisionExtent(Runtime, CombatActor);
	const GameValue Collection = ItemLogic::RollEquipment(
		Runtime, CollisionExtent, CombatActorLogic::ActorDefinitionIndex(Runtime, CombatActor));

	if (Runtime.Length(Collection) > 0)
	{
		const GameValue RandomBelow =
			Runtime.At(Collection, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection)));
		Runtime.Check(RandomBelow, Kind::Item);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatActor);
		const GameValue CombatEntry =
			CombatLogic::CreateCombatEntry(Runtime, RandomBelow, X, WorldObjectLogic::GetY2(Runtime, CombatActor));

		if (CombatEntry != 0)
		{
			const GameValue ItemPickup = Runtime.New(Kind::ItemPickup);
			ItemPickupLogic::InitializeItemPickup(Runtime, ItemPickup, Self, CombatEntry);
			CombatLogic::AddActor(Runtime, Self, ItemPickup);
			Behavior::CombatOnCombatEntry(Runtime, Self, CombatEntry);
		}
	}

	for (GameValue Index = 0; Index < CombatActorLogic::ActorHeight(Runtime, CombatActor);
		Index = IntMath::Add(Index, 1))
	{
		const GameValue RandomInRange = TextLayoutLogic::RandomBelow(Runtime, 100);

		if (RandomInRange < std::min<GameValue>(100, 2 * CombatActorLogic::ActorWidth(Runtime, CombatActor)))
		{
			const GameValue CollisionExtent2 = ActorOwnerLogic::CollisionExtent(Runtime, CombatActor);
			const GameValue Collection2 = ItemLogic::RollHeroDrops(
				Runtime, CollisionExtent2, CombatActorLogic::ActorDefinitionIndex(Runtime, CombatActor));

			if (Runtime.Length(Collection2) > 0)
			{
				const GameValue RandomBelow =
					Runtime.At(Collection2, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection2)));
				Runtime.Check(RandomBelow, Kind::Item);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatActor);
				const GameValue CombatEntry = CombatLogic::CreateCombatEntry(
					Runtime, RandomBelow, X, WorldObjectLogic::GetY2(Runtime, CombatActor));

				if (CombatEntry != 0)
				{
					const GameValue ItemPickup = Runtime.New(Kind::ItemPickup);
					ItemPickupLogic::InitializeItemPickup(Runtime, ItemPickup, Self, CombatEntry);
					CombatLogic::AddActor(Runtime, Self, ItemPickup);
					Behavior::CombatOnCombatEntry(Runtime, Self, CombatEntry);
				}
			}
		}
	}

	const GameValue Sum = IntMath::Add(100, UpgradeRatesLogic::DropMultiplier(Runtime));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorDrops);
	const GameValue ScaleRatio2 = TextLayoutLogic::ScaleRatio(
		Runtime, Sum, 100, Runtime.At(Instance, ActorOwnerLogic::CollisionExtent(Runtime, CombatActor)));
	HeroActorLogic::AwardExperience(Runtime, Runtime.Field(Self, FieldId::CombatPlayer), ScaleRatio2);
}

bool CombatLogic::CanAct(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatLogic::CanAwardDrops(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatLogic::CanTravelToRoom(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void CombatLogic::ClearActors(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatEnemies));
	Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatBreakables));
}

void CombatLogic::ClearBreakables(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatBreakables));
}

GameValue CombatLogic::CollectAllies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	const GameValue VectorSize = Runtime.Length(Runtime.Field(Self, FieldId::CombatEnemies));
	Runtime.InitializeList(
		Collection, IntMath::Add(VectorSize, Runtime.Length(Runtime.Field(Self, FieldId::CombatBreakables))));
	GameValue VectorSize2 = Runtime.Length(Runtime.Field(Self, FieldId::CombatEnemies));

	while (true)
	{
		VectorSize2 = IntMath::Add(VectorSize2, -1);

		if (VectorSize2 >= 0)
		{
			Runtime.AppendElement(Collection, CombatLogic::EnemyAt(Runtime, Self, VectorSize2));
		}
		else
		{
			break;
		}
	}

	GameValue VectorSize3 = Runtime.Length(Runtime.Field(Self, FieldId::CombatBreakables));

	while (true)
	{
		VectorSize3 = IntMath::Add(VectorSize3, -1);

		if (VectorSize3 >= 0)
		{
			const GameValue BreakableEntry = Runtime.At(Runtime.Field(Self, FieldId::CombatBreakables), VectorSize3);
			Runtime.Check(BreakableEntry, Kind::BreakableObject);
			Runtime.AppendElement(Collection, BreakableEntry);
		}
		else
		{
			break;
		}
	}

	return Collection;
}

GameValue CombatLogic::CollectOpponents(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	Runtime.AppendElement(Collection, Runtime.Field(Self, FieldId::CombatPlayer));

	for (GameValue VectorEIndex = 0; VectorEIndex < Runtime.Length(Runtime.Field(Self, FieldId::CombatActors));
		VectorEIndex = IntMath::Add(VectorEIndex, 1))
	{
		Runtime.AppendElement(Collection, Runtime.At(Runtime.Field(Self, FieldId::CombatActors), VectorEIndex));
	}

	return Collection;
}

GameValue CombatLogic::CreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue WorldX,
	GameValue WorldY,
	GameValue ActionIndex,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BattleObject = Runtime.New(Kind::BattleObject);
	BattleObjectLogic::InitializeBattleObject(Runtime, BattleObject, Self, Text, WorldX, 0, WorldY);
	AnimatedObjectLogic::StartAction(Runtime, BattleObject, ActionIndex);
	Behavior::BattleObjectSetFacing(Runtime, BattleObject, Facing);
	AnimatedObjectLogic::SetRoomIndex(Runtime, BattleObject, AnimatedObjectCode);
	return BattleObject;
}

void CombatLogic::CreateBattleEffect(Engine& Runtime, GameValue Self, GameValue HeroActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::RestoreHealth(Runtime, HeroActor);
	BattleUnitLogic::RestoreMana(Runtime, HeroActor);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	BattleEffectLogic::InitializeBattleEffect(Runtime, BattleEffect, Self, 29, 0, 0, 0);
	BattleObjectLogic::AddEffect(Runtime, HeroActor, BattleEffect);
}

GameValue CombatLogic::CreateCollisionBounds(
	Engine& Runtime, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue CollisionBounds = Runtime.New(Kind::CollisionBounds);
	CollisionBoundsLogic::InitializeCollisionBounds(
		Runtime, CollisionBounds, Radius, Text, Enabled, CollisionBoundsData);
	return CollisionBounds;
}

GameValue CombatLogic::CreateCombatActor(Engine& Runtime,
	GameValue Self,
	GameValue EnemyIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatActorLogic::CreateCombatActor(Runtime, Self, EnemyIndex, SpawnX, Elevation, SpawnY, Facing);
}

GameValue CombatLogic::CreateCombatEntry(Engine& Runtime, GameValue Item, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	const GameValue CombatEntry = Runtime.New(Kind::CombatEntry);
	CombatEntryLogic::InitializeCombatEntry(Runtime, CombatEntry, Item, SpawnX, Elevation);
	return CombatEntry;
}

GameValue CombatLogic::CreateInterfaceImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InterfaceImages = Runtime.New(Kind::InterfaceImages);
	InterfaceImagesLogic::InitializeInterfaceImages(Runtime, InterfaceImages, Self);
	return InterfaceImages;
}

GameValue CombatLogic::CreateMapObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::CurrentActorGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return InteractiveObjectLogic::GetActorGroupAt(Runtime, Runtime.Field(Self, FieldId::CombatMapObject), 1);
}

GameValue CombatLogic::CurrentEnemy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::CurrentRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatPlayer) != 0)
	{
		const GameValue Player = Runtime.Field(Self, FieldId::CombatPlayer);
		Behavior::HeroActorDraw2(Runtime,
			Player,
			Context,
			InteractiveObjectLogic::GetRange(Runtime, Runtime.Field(Self, FieldId::CombatMapObject)));
	}

	if (Runtime.Field(Self, FieldId::CombatInterfaceImages) != 0)
	{
		Behavior::InterfaceImagesDraw3(Runtime, Runtime.Field(Self, FieldId::CombatInterfaceImages), Context);
	}

	if (PanelStackLogic::SizeChildren(Runtime, SceneLogic::GetPanels(Runtime, Self)) > 0)
	{
		return;
	}

	const GameValue SystemIcon =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSystemIcon);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::DrawImage(Runtime, Context, SystemIcon, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime), 40);
}

void CombatLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::Draw(Runtime, Runtime.Field(Self, FieldId::CombatMapObject), Context);
}

GameValue CombatLogic::EnemyAt(Engine& Runtime, GameValue Self, GameValue EnemyIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EnemieEntry = Runtime.At(Runtime.Field(Self, FieldId::CombatEnemies), EnemyIndex);
	Runtime.Check(EnemieEntry, Kind::CombatActor);
	return EnemieEntry;
}

void CombatLogic::EnterRoom(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue CombatLogic::ExitRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::FindAlliesInBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollectAllies = CombatLogic::CollectAllies(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, Runtime.Length(CollectAllies));
	GameValue VectorSize = Runtime.Length(CollectAllies);

	while (true)
	{
		VectorSize = IntMath::Add(VectorSize, -1);

		if (VectorSize >= 0)
		{
			const GameValue CollectAllieEntry = Runtime.At(CollectAllies, VectorSize);
			Runtime.Check(CollectAllieEntry, Kind::BattleObject);

			if (Behavior::BattleObjectIntersectsHitBounds(Runtime, CollectAllieEntry, HitBounds) != 0)
			{
				Runtime.AppendElement(Collection, CollectAllieEntry);
				continue;
			}
		}
		else
		{
			break;
		}
	}

	return Collection;
}

GameValue CombatLogic::FindOpponentsInBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollectOpponents = CombatLogic::CollectOpponents(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	GameValue VectorSize = Runtime.Length(CollectOpponents);

	while (true)
	{
		VectorSize = IntMath::Add(VectorSize, -1);

		if (VectorSize >= 0)
		{
			const GameValue CollectOpponentEntry = Runtime.At(CollectOpponents, VectorSize);
			Runtime.Check(CollectOpponentEntry, Kind::BattleObject);

			if (Behavior::BattleObjectIntersectsHitBounds(Runtime, CollectOpponentEntry, HitBounds) != 0)
			{
				Runtime.AppendElement(Collection, CollectOpponentEntry);
				continue;
			}
		}
		else
		{
			break;
		}
	}

	return Collection;
}

GameValue CombatLogic::GetActors(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatActors);
}

GameValue CombatLogic::GetEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatEnemies);
}

GameValue CombatLogic::GetInterfaceImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatInterfaceImages);
}

GameValue CombatLogic::GetMapObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatMapObject);
}

GameValue CombatLogic::GetMenu(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue GameMenu = Runtime.New(Kind::GameMenu);
	GameMenuLogic::InitializeGameMenu(Runtime, GameMenu, 0);
	return GameMenu;
}

GameValue CombatLogic::GetPlayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatPlayer);
}

GameValue CombatLogic::GetRoomLabel(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	return Runtime.Static(Kind::Combat, Shared::CombatObjectLabel);
}

bool CombatLogic::HandleHeldKey(Engine& Runtime, GameValue Scene, GameValue Key)
{
	Frame Scope(Runtime, Scene, __FUNCTION__);
	GameValue Player = Runtime.Field(Scene, FieldId::CombatPlayer);
	int Direction = -1;

	if (Key == 1 || Key == 1024)
	{
		Direction = 3;
	}
	else if (Key == 2 || Key == 65536)
	{
		Direction = 1;
	}
	else if (Key == 4 || Key == 4096)
	{
		Direction = 2;
	}
	else if (Key == 8 || Key == 16384)
	{
		Direction = 0;
	}
	else if (Key == 16 || Key == 8192)
	{
		if (Behavior::CombatCanAct(Runtime, Scene))
		{
			Behavior::BattleUnitAttack(Runtime, Player);
		}

		return true;
	}
	else
	{
		return true;
	}

	Behavior::BattleUnitMove(Runtime, Player, Direction);
	return true;
}

bool CombatLogic::HandleKey(Engine& Runtime, GameValue Scene, GameValue Key)
{
	Frame Scope(Runtime, Scene, __FUNCTION__);
	int Slot = -1;

	switch (Key)
	{
		case 64:
		{
			GameValue Menu = Behavior::CombatGetMenu(Runtime, Scene);
			SceneLogic::OpenPanel(Runtime, Scene, Menu);
			return true;
		}
		case 262144:
		{
			Slot = 0;
			break;
		}
		case 524288:
		{
			Slot = 1;
			break;
		}
		case 131072:
		{
			Slot = 2;
			break;
		}
		case 2048:
		{
			Slot = 3;
			break;
		}
		default:
		{
			return true;
		}
	}

	if (Behavior::CombatCanAct(Runtime, Scene))
	{
		GameValue Skill = SaveGameLogic::Shortcut(Runtime, Slot);
		HeroActorLogic::UseSkill(Runtime, Runtime.Field(Scene, FieldId::CombatPlayer), Skill);
	}

	return true;
}

bool CombatLogic::HasRoomEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void CombatLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	Runtime.SetStatic(Kind::Combat, Shared::CombatLevelFactors, Runtime.LoadTable(GameTables::CombatLevelFactors));
}

void CombatLogic::InitializeCombat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);
	Runtime.SetField(Self, FieldId::CombatActors, Collection);
	const GameValue Collection2 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection2, 10);
	Runtime.SetField(Self, FieldId::CombatEnemies, Collection2);
	const GameValue Collection3 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection3, 4);
	Runtime.SetField(Self, FieldId::CombatBreakables, Collection3);
}

bool CombatLogic::IsRoomActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CombatLogic::IsRoomAvailable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatLogic::IsRoomCleared(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CombatLogic::IsRoomKnown(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void CombatLogic::LoadMap(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatMapObject) != 0)
	{
		MapObjectLogic::OnDetach(Runtime, Runtime.Field(Self, FieldId::CombatMapObject));
		Behavior::CombatOnMapContact(Runtime, Self, Runtime.Field(Self, FieldId::CombatMapObject));
		Runtime.SetField(Self, FieldId::CombatMapObject, 0);
	}

	if (MapObject != 0)
	{
		Behavior::WorldObjectSetPosition(Runtime, MapObject, 0, 0, 0);
		MapObjectLogic::OnAttach(Runtime, MapObject);
	}

	Runtime.SetField(Self, FieldId::CombatMapObject, MapObject);
	Behavior::CombatSetMap(Runtime, Self, MapObject);
}

void CombatLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 1:
		{
			CombatLogic::LoadMap(Runtime, Self, Behavior::CombatCreateMapObject(Runtime, Self));
			Runtime.SetField(
				Self, FieldId::CombatInterfaceImages, Behavior::CombatCreateInterfaceImages(Runtime, Self));
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue CombatLogic::MapWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return MapLayerLogic::PixelWidth(
		Runtime, InteractiveObjectLogic::GetMapLayer(Runtime, Runtime.Field(Self, FieldId::CombatMapObject)));
}

GameValue CombatLogic::NextEnemyType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return -1;
}

GameValue CombatLogic::NextRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatLogic::OnActorChanged(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnActorRemoved(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnAreaResolved(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnCombatEntry(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnCombatState(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnEntryComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnMapContact(Engine& Runtime, GameValue Self, GameValue IncomingMapObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnSceneEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::OnSceneEvent(Runtime, Self);

	if (Runtime.Field(Self, FieldId::CombatPlayer) != 0)
	{
		Behavior::HeroActorOnDetach(Runtime, Runtime.Field(Self, FieldId::CombatPlayer));
		Runtime.SetField(Self, FieldId::CombatPlayer, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatMapObject) != 0)
	{
		MapObjectLogic::OnDetach(Runtime, Runtime.Field(Self, FieldId::CombatMapObject));
		Runtime.SetField(Self, FieldId::CombatMapObject, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatInterfaceImages) != 0)
	{
		Behavior::InterfaceImagesReleaseImages(Runtime, Runtime.Field(Self, FieldId::CombatInterfaceImages));
		Runtime.SetField(Self, FieldId::CombatInterfaceImages, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatActors) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatActors));
		Runtime.SetField(Self, FieldId::CombatActors, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatBreakables) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatBreakables));
		Runtime.SetField(Self, FieldId::CombatBreakables, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatEnemies) == 0)
	{
		return;
	}

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::CombatEnemies));
	Runtime.SetField(Self, FieldId::CombatEnemies, 0);
}

void CombatLogic::OnStateComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::Tick(Runtime, Runtime.Field(Self, FieldId::CombatMapObject));

	if (Runtime.Field(Self, FieldId::CombatInterfaceImages) == 0)
	{
		return;
	}

	Behavior::InterfaceImagesRefresh(Runtime, Runtime.Field(Self, FieldId::CombatInterfaceImages));
}

bool CombatLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapObject = IntMath::Add(PointerX,
		RangeMathLogic::GetX(
			Runtime, InteractiveObjectLogic::GetRange(Runtime, Runtime.Field(Self, FieldId::CombatMapObject))));
	const GameValue MapObject2 = IntMath::Add(PointerY,
		RangeMathLogic::GetY(
			Runtime, InteractiveObjectLogic::GetRange(Runtime, Runtime.Field(Self, FieldId::CombatMapObject))));
	BattleUnitLogic::SetOrigin(Runtime, Runtime.Field(Self, FieldId::CombatPlayer), MapObject, MapObject2);
	return true;
}

bool CombatLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
}

void CombatLogic::PositionObject(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue WorldX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WorldX == 0)
	{
		return;
	}

	ActorGroupLogic::Enable(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self));
}

GameValue CombatLogic::QueryMap(Engine& Runtime,
	GameValue Self,
	GameValue QueryMapInput,
	GameValue QueryMapInput2,
	GameValue,
	GameValue,
	GameValue QueryMapInput3,
	GameValue QueryMapInput4)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return InteractiveObjectLogic::QueryTile(Runtime,
		Runtime.Field(Self, FieldId::CombatMapObject),
		QueryMapInput,
		QueryMapInput2,
		32,
		16,
		QueryMapInput3,
		QueryMapInput4);
}

void CombatLogic::ReleaseRoomData(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	if (Runtime.Static(Kind::Combat, Shared::CombatObjectLabel) == 0)
	{
		return;
	}

	const GameValue ObjectLabelA = Runtime.Static(Kind::Combat, Shared::CombatObjectLabel);
	Runtime.SetField(ObjectLabelA, FieldId::ObjectLabelRoomLayouts, 0);
	Runtime.SetStatic(Kind::Combat, Shared::CombatObjectLabel, 0);
}

void CombatLogic::RemoveActor(Engine& Runtime, GameValue Self, GameValue Companion)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::CombatActors), Companion));
}

void CombatLogic::RemoveBreakableReference(Engine& Runtime, GameValue Self, GameValue BreakableObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::CombatBreakables), BreakableObject));
}

void CombatLogic::RemoveEnemyReference(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::CombatEnemies), CombatActor));
}

GameValue CombatLogic::RoomAt(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::RoomCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::RoomDisplayValue(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::RoomObjectCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CombatLogic::SelectRoom(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void CombatLogic::SetMap(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatPlayer) == 0)
	{
		const GameValue CurrentClass = SaveGameLogic::CurrentClass(Runtime);
		Runtime.SetField(Self,
			FieldId::CombatPlayer,
			HeroActorLogic::CreateHero(
				Runtime, Self, CurrentClass, IntMath::ShiftRight(Behavior::CombatMapWidth(Runtime, Self), 1), 0, 236));
	}

	const GameValue ActorGroupAo = CombatLogic::CurrentActorGroup(Runtime, Self);
	static_cast<void>(
		ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupAo, Runtime.Field(Self, FieldId::CombatPlayer)));
	const GameValue RangeMathF = InteractiveObjectLogic::GetRange(Runtime, MapObject);
	RangeMathLogic::SetOwner(Runtime, RangeMathF, Runtime.Field(Self, FieldId::CombatPlayer));
	RangeMathLogic::UpdateFromTarget(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject));
	RangeMathLogic::SetEnabled(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject), 1);
}

void CombatLogic::SetRoomLabel(Engine& Runtime, GameValue ObjectLabel)
{
	Frame Scope(Runtime, Kind::Combat, __FUNCTION__);

	Runtime.SetStatic(Kind::Combat, Shared::CombatObjectLabel, ObjectLabel);
}

GameValue CombatLogic::StageMaximumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::StageMinimumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue CombatLogic::StageName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
}

GameValue CombatLogic::StageVariant(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return -1;
}

GameValue CombatLogic::StartRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void SceneLogic::AdvanceIntro(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue SceneLogic::Backdrop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::SceneBackground);
}

void SceneLogic::ClosePanels(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue PanelIndex = 0;
		PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
		PanelIndex = IntMath::Add(PanelIndex, 1))
	{
		Behavior::PanelClose(Runtime,
			PanelStackLogic::ElementAtChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels), PanelIndex));
	}
}

void SceneLogic::DispatchHeld(Engine& Runtime, GameValue Self, GameValue DispatchHeldInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			static_cast<void>(Behavior::PanelHandleHeldKey(Runtime, Self, DispatchHeldInput));
			return;
		}

		if (Behavior::PanelHandleHeldKey(
				Runtime, PanelStackLogic::LastElementChildren(Runtime, Self), DispatchHeldInput) == 0)
		{
			return;
		}

		return;
	}

	GameValue PanelIndex = 0;

	while (PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)))
	{
		if (Behavior::PanelHandleHeldKey(Runtime,
				PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)),
				DispatchHeldInput) != 0)
		{
			return;
		}
		else
		{
			PanelIndex = IntMath::Add(PanelIndex, 1);
		}
	}
}

void SceneLogic::DispatchPress(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			static_cast<void>(Behavior::PanelHandleKey(Runtime, Self, KeyCode));
			return;
		}

		if (Behavior::PanelHandleKey(Runtime, PanelStackLogic::LastElementChildren(Runtime, Self), KeyCode) == 0)
		{
			return;
		}

		return;
	}

	GameValue PanelIndex = 0;

	while (PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)))
	{
		if (Behavior::PanelHandleKey(Runtime,
				PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)),
				KeyCode) != 0)
		{
			return;
		}
		else
		{
			PanelIndex = IntMath::Add(PanelIndex, 1);
		}
	}
}

void SceneLogic::DispatchRelease(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			return;
		}

		static_cast<void>(PanelStackLogic::LastElementChildren(Runtime, Self));
		return;
	}

	for (GameValue PanelIndex = 0;
		PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
		PanelIndex = IntMath::Add(PanelIndex, 1))
	{
		static_cast<void>(PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)));
	}
}

void SceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::Draw3(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue ImageWidth = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::SceneBackground));
	DrawingContextLogic::FillRectangle(
		Runtime, Context, 0, 0, ImageWidth, Runtime.BitmapHeight(Runtime.Field(Self, FieldId::SceneBackground)));

	if (Runtime.Field(Self, FieldId::SceneBackground) != 0)
	{
		DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Self, FieldId::SceneBackground), 0, 0, 0);
	}

	Behavior::SceneDraw2(Runtime, Self, Context);
	PanelStackLogic::DrawChildren(Runtime, Self, Context);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		return;
	}

	PanelStackLogic::Draw(Runtime, Runtime.Field(Self, FieldId::ScenePanels), Context);
}

void SceneLogic::DrawInitialFrame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::SceneDraw(Runtime, Self, Runtime.Field(Self, FieldId::SceneDrawingContext));
}

void SceneLogic::DrawIntro(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue SceneLogic::GetPanels(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ScenePanels);
}

bool SceneLogic::HasIntro(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void SceneLogic::InitializeScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelStackLogic::InitializePanelStack(Runtime, Self);
	Runtime.SetField(Self, FieldId::SceneInitialOffset, 0);
	const GameValue PanelStack = Runtime.New(Kind::PanelStack);
	PanelStackLogic::InitializePanelStack(Runtime, PanelStack);
	Runtime.SetField(Self, FieldId::ScenePanels, PanelStack);
	PanelLogic::OnAttach(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
}

void SceneLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnSceneEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SceneLogic::OpenPanel(Engine& Runtime, GameValue Self, GameValue Panel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(PanelStackLogic::AddPanel(Runtime, Runtime.Field(Self, FieldId::ScenePanels), Panel));
}

void SceneLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			static_cast<void>(Behavior::PanelPointerDown(Runtime, Self, PointerX, PointerY));
			return;
		}

		if (Behavior::PanelPointerDown(
				Runtime, PanelStackLogic::LastElementChildren(Runtime, Self), PointerX, PointerY) == 0)
		{
			return;
		}

		return;
	}

	GameValue PanelIndex = 0;

	while (PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)))
	{
		if (Behavior::PanelPointerDown(Runtime,
				PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)),
				PointerX,
				PointerY) != 0)
		{
			return;
		}
		else
		{
			PanelIndex = IntMath::Add(PanelIndex, 1);
		}
	}
}

void SceneLogic::PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			static_cast<void>(Behavior::PanelPointerUp(Runtime, Self, PointerX, PointerY));
			return;
		}

		if (Behavior::PanelPointerUp(
				Runtime, PanelStackLogic::LastElementChildren(Runtime, Self), PointerX, PointerY) == 0)
		{
			return;
		}

		return;
	}

	GameValue PanelIndex = 0;

	while (PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)))
	{
		if (Behavior::PanelPointerUp(Runtime,
				PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)),
				PointerX,
				PointerY) != 0)
		{
			return;
		}
		else
		{
			PanelIndex = IntMath::Add(PanelIndex, 1);
		}
	}
}

void SceneLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) != 0)
	{
		if (PanelStackLogic::SizeChildren(Runtime, Self) <= 0)
		{
			return;
		}

		static_cast<void>(PanelStackLogic::LastElementChildren(Runtime, Self));
		return;
	}

	for (GameValue PanelIndex = 0;
		PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
		PanelIndex = IntMath::Add(PanelIndex, 1))
	{
		static_cast<void>(PanelStackLogic::LastElementChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)));
	}
}

void SceneLogic::ReleaseBuffers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SceneDrawingContext, 0);
	Runtime.SetField(Self, FieldId::SceneBackground, 0);
	PanelStackLogic::DetachChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
}

void SceneLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);

	if ((Runtime.Field(Self, FieldId::SceneBackground) != 0) &&
		(Runtime.BitmapWidth(Runtime.Field(Self, FieldId::SceneBackground)) == Width) &&
		(Runtime.BitmapHeight(Runtime.Field(Self, FieldId::SceneBackground)) == Height))
	{
		return;
	}

	Runtime.SetField(Self, FieldId::SceneBackground, Runtime.CreateBitmap(Width, Height));
	const GameValue DrawingContext = Runtime.New(Kind::DrawingContext);
	DrawingContextLogic::InitializeDrawingContext(
		Runtime, DrawingContext, Runtime.BitmapContext(Runtime.Field(Self, FieldId::SceneBackground)));
	Runtime.SetField(Self, FieldId::SceneDrawingContext, DrawingContext);
}

void SceneLogic::StartShake(Engine& Runtime, GameValue Self, GameValue Amplitude, GameValue DurationTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SceneShakeOffset, Amplitude);
	Runtime.SetField(Self, FieldId::SceneShakeTicks, DurationTicks);
	Runtime.SetField(Self, FieldId::SceneShaking, 0);
}

void SceneLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) == 0)
	{
		for (GameValue PanelIndex = 0;
			PanelIndex < PanelStackLogic::SizeChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels));
			PanelIndex = IntMath::Add(PanelIndex, 1))
		{
			Behavior::PanelTick(Runtime,
				PanelStackLogic::ElementAtChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels), PanelIndex));
		}

		return;
	}

	Behavior::SceneOnTick(Runtime, Self);
	PanelStackLogic::TickChildren(Runtime, Self);

	if (Runtime.Field(Self, FieldId::SceneShakeOffset) <= 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::SceneShakeTicks) > 0)
	{
		Runtime.SetField(
			Self, FieldId::SceneShakeTicks, IntMath::Subtract(Runtime.Field(Self, FieldId::SceneShakeTicks), 1));
	}
	else
	{
		Runtime.SetField(
			Self, FieldId::SceneShakeOffset, IntMath::Subtract(Runtime.Field(Self, FieldId::SceneShakeOffset), 1));
	}

	const GameValue Shaking = Runtime.Field(Self, FieldId::SceneShaking) == 0;
	Runtime.SetField(Self, FieldId::SceneShaking, Shaking);
}

void SceneLogic::UpdatePanels(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelStackLogic::IsEmptyChildren(Runtime, Runtime.Field(Self, FieldId::ScenePanels)) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::SceneDrawingContext) == 0)
	{
		return;
	}

	// The world is painted into this offscreen image before the panel stack is composited.
	Runtime.CaptureBackdrop(Runtime.Field(Self, FieldId::SceneBackground));
	GameValue UpdatePanelsSelection = 0;

	if (Runtime.Field(Self, FieldId::SceneShakeOffset) > 0)
	{
		UpdatePanelsSelection = Runtime.Field(Self, FieldId::SceneShaking) != 0
			? Runtime.Field(Self, FieldId::SceneShakeOffset)
			: IntMath::Subtract(0, Runtime.Field(Self, FieldId::SceneShakeOffset));
	}

	DrawingContextLogic::Translate(
		Runtime, Runtime.Field(Self, FieldId::SceneDrawingContext), 0, UpdatePanelsSelection);
	SceneLogic::DrawInitialFrame(Runtime, Self);
	const GameValue DrawingContext = Runtime.Field(Self, FieldId::SceneDrawingContext);
	DrawingContextLogic::Translate(Runtime, DrawingContext, 0, IntMath::Subtract(0, UpdatePanelsSelection));
}

void SoundPromptLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, -16777216);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));

	switch (int(Runtime.Field(Self, FieldId::SoundPromptStartTicks)))
	{
		case 0:
		{
			const GameValue Index = IntMath::Multiply(Runtime.Length(DynastyAppLogic::GetStartupMessages(Runtime)), 24);
			GameValue Index2 = IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), Index), 1);

			for (GameValue DrawPart = 0; DrawPart < Runtime.Length(DynastyAppLogic::GetStartupMessages(Runtime));
				DrawPart = IntMath::Add(DrawPart, 1))
			{
				if (DrawPart == Runtime.Field(Self, FieldId::SoundPromptSelection))
				{
					DrawingContextLogic::SetColor(Runtime, Context, -1);
				}
				else
				{
					DrawingContextLogic::SetColor(Runtime, Context, -10197916);
				}

				const GameValue StartupMessages = Runtime.At(DynastyAppLogic::GetStartupMessages(Runtime), DrawPart);
				DrawingContextLogic::DrawString(Runtime,
					Context,
					StartupMessages,
					IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
					Index2,
					3);
				Index2 = IntMath::Add(Index2, 24);
			}

			break;
		}
		case 1:
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
			const GameValue Text = Runtime.Intern(GameMessages::SoundPromptDrawLabel);
			const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Text,
				ScaledValue,
				IntMath::ShiftRight(IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 4), 1),
				33);
			break;
		}
		default:
		{
			break;
		}
	}

	DrawingContextLogic::SetColor(Runtime, Context, -1);
	const GameValue Text2 = Runtime.Intern(GameMessages::SoundPromptConfirm);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text2,
		LayoutRules::SoundPromptDrawStringX,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 2),
		36);
	const GameValue Text3 = Runtime.Intern(GameMessages::SoundPromptDrawLabel2);
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 2);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text3, Difference, IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 2), 40);
}

bool SoundPromptLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 16);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 8192);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 4);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 8);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 1);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 2);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 1024);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 4096);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 16384);
	GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), 65536);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::SoundPromptStartTicks) != 0)
		{
			return true;
		}

		if (Runtime.Field(Self, FieldId::SoundPromptSelection) <= 0)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::SoundPromptSelection,
			IntMath::Subtract(Runtime.Field(Self, FieldId::SoundPromptSelection), 1));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		if (Runtime.Field(Self, FieldId::SoundPromptStartTicks) != 0)
		{
			return true;
		}

		const GameValue Selection = Runtime.Field(Self, FieldId::SoundPromptSelection);

		if (Selection >= IntMath::Subtract(Runtime.Length(DynastyAppLogic::GetStartupMessages(Runtime)), 1))
		{
			return true;
		}

		Runtime.SetField(
			Self, FieldId::SoundPromptSelection, IntMath::Add(Runtime.Field(Self, FieldId::SoundPromptSelection), 1));
		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		if (Runtime.Field(Self, FieldId::SoundPromptStartTicks) == 0)
		{
			switch (int(Runtime.Field(Self, FieldId::SoundPromptSelection)))
			{
				case 0:
				{
					GameLoopLogic::ClosePauseOverlay(Runtime, GameLoopLogic::Instance(Runtime));
					return true;
				}
				case 1:
				{
					Runtime.SetField(Self, FieldId::SoundPromptStartTicks, 1);
					return true;
				}
				default:
				{
					return true;
				}
			}
		}

		const GameValue TitleScene = Runtime.New(Kind::TitleScene);
		TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
		GameLoopLogic::RequestScene(Runtime, TitleScene);
		GameLoopLogic::ClosePauseOverlay(Runtime, GameLoopLogic::Instance(Runtime));
		return true;
	}
	else if (ButtonCode == 64)
	{
		if (Runtime.Field(Self, FieldId::SoundPromptStartTicks) == 0)
		{
			GameLoopLogic::ClosePauseOverlay(Runtime, GameLoopLogic::Instance(Runtime));
		}
		else
		{
			Runtime.SetField(Self, FieldId::SoundPromptStartTicks, 0);
		}

		return true;
	}
	else
	{
		return true;
	}
}

void SoundPromptLogic::InitializeSoundPrompt(Engine& Runtime,
	GameValue Self,
	GameValue IncomingDynastyApp,
	GameValue,
	GameValue,
	GameValue SpawnX,
	GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, SpawnX, Elevation);
}

bool SoundPromptLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointerY >= IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 36) &&
		PointerY <= GameLoopLogic::ScreenHeight(Runtime))
	{
		if (PointerX >= IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 36) &&
			PointerX <= GameLoopLogic::ScreenWidth(Runtime))
		{
			static_cast<void>(SoundPromptLogic::HandleKey(Runtime, Self, 64));
			return true;
		}

		if (PointerX >= 0 && PointerX <= 36)
		{
			static_cast<void>(SoundPromptLogic::HandleKey(Runtime, Self, 32));
			return true;
		}
	}

	const GameValue Count = Runtime.Length(DynastyAppLogic::GetStartupMessages(Runtime));
	const GameValue FirstY = (GameLoopLogic::ScreenHeight(Runtime) - Count * 24) / 2;

	if (PointerX >= 0 && PointerX < GameLoopLogic::ScreenWidth(Runtime) && PointerY >= FirstY - 12 &&
		PointerY < FirstY - 12 + Count * 24)
	{
		const GameValue Index = (PointerY - FirstY + 12) / 24;

		if (Runtime.Field(Self, FieldId::SoundPromptSelection) == Index)
		{
			return SoundPromptLogic::HandleKey(Runtime, Self, 32);
		}

		Runtime.SetField(Self, FieldId::SoundPromptSelection, Index);
	}

	static_cast<void>(PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY));
	return true;
}

void StorySceneLogic::AddObject(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
		InteractiveObjectLogic::GetActorGroupAt(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), 1),
		WorldObject));
}

void StorySceneLogic::AdvanceIntro(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::StorySceneIntroOffset)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::StorySceneIntroTicks) < 16777215)
			{
				Runtime.SetField(Self,
					FieldId::StorySceneIntroTicks,
					std::min<GameValue>(
						16777215, IntMath::Add(Runtime.Field(Self, FieldId::StorySceneIntroTicks), 1052688)));
				return;
			}

			Runtime.SetField(Self, FieldId::StorySceneIntroOffset, 1);
			return;
		}
		case 1:
		{
			const GameValue IntegerOperand = Runtime.Field(Self, FieldId::StorySceneIntroStep);

			if (IntegerOperand < GameLoopLogic::TicksPerSecond(Runtime))
			{
				Runtime.SetField(Self,
					FieldId::StorySceneIntroStep,
					IntMath::Add(Runtime.Field(Self, FieldId::StorySceneIntroStep), 1));
				return;
			}

			if (Runtime.Field(Self, FieldId::StorySceneIntroTicks) > 0)
			{
				Runtime.SetField(Self,
					FieldId::StorySceneIntroTicks,
					std::max<GameValue>(
						0, IntMath::Subtract(Runtime.Field(Self, FieldId::StorySceneIntroTicks), 1052688)));
				return;
			}

			Runtime.SetField(Self, FieldId::StorySceneIntroOffset, 2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StorySceneLogic::AdvanceStoryEvent(Engine& Runtime, GameValue StoryScene)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	StorySceneLogic::FinishEvent(Runtime, StoryScene);
}

GameValue StorySceneLogic::ClearDialogueMode(Engine& Runtime, GameValue StoryScene, GameValue)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	Runtime.SetField(StoryScene, FieldId::StorySceneDialogueMode, 0);
	return 0;
}

void StorySceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, Runtime.Field(Self, FieldId::StorySceneIntroTicks));
	const GameValue ScreenHeight = GameLoopLogic::ScreenHeight(Runtime);
	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::StorySceneIntroLines));
	GameValue Amount =
		IntMath::ShiftRight(IntMath::Subtract(ScreenHeight,
								IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))),
			1);

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneIntroLines));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		const GameValue IntroLineEntry = Runtime.At(Runtime.Field(Self, FieldId::StorySceneIntroLines), DrawPart);
		DrawingContextLogic::DrawString(
			Runtime, Context, IntroLineEntry, IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1), Amount, 3);
		Amount = IntMath::Add(Amount, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}
}

void StorySceneLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = Runtime.Hint(GameMessages::StorySceneDraw2Label);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text,
		0,
		RenderColors::White,
		IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 2),
		LayoutRules::StorySceneDraw2StyledTextY,
		24);
}

void StorySceneLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::Draw(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), Context);
}

void StorySceneLogic::FinishEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::StorySceneEventIndex) == 30)
	{
		Runtime.SetField(Self, FieldId::StorySceneDialogueMode, 2);
		Runtime.SetField(Self, FieldId::StorySceneNextEvent, 30);
		return;
	}

	if (Runtime.Field(Self, FieldId::StorySceneEventFinished) != 0)
	{
		ItemRewardsLogic::GrantRewards(Runtime, SaveGameLogic::ReadItemRewards(Runtime));
	}

	Behavior::StoryScenePrepareStory(Runtime, Self);
}

GameValue StorySceneLogic::GetDialogueIndex(Engine& Runtime, GameValue StoryScene)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	return Runtime.Field(StoryScene, FieldId::StorySceneDialogueIndex);
}

GameValue StorySceneLogic::GetDialogueStep(Engine& Runtime, GameValue StoryScene)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	return Runtime.Field(StoryScene, FieldId::StorySceneDialogueStep);
}

GameValue StorySceneLogic::GetStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::StorySceneStoryData);
}

bool StorySceneLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Button))
	{
		case 64:
		{
			StorySceneLogic::FinishEvent(Runtime, Self);
			Runtime.SetField(Self, FieldId::StorySceneNextEvent, 0);
			return true;
		}
		default:
		{
			static_cast<void>(PanelLogic::HandleKey(Runtime, Self, Button));
			return true;
		}
	}
}

bool StorySceneLogic::HasIntro(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::StorySceneIntroOffset) != 2;
}

void StorySceneLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	Runtime.SetStatic(
		Kind::StoryScene, Shared::StorySceneLoadingOrder, Runtime.LoadTable(GameTables::StorySceneLoadingOrder));
}

void StorySceneLogic::InitializeStoryScene(Engine& Runtime, GameValue Self, GameValue EventIndex, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
	Runtime.SetField(Self, FieldId::StorySceneNextEvent, -1);
	Runtime.SetField(Self, FieldId::StorySceneEventIndex, EventIndex);
	Runtime.SetField(Self, FieldId::StorySceneStoryData, ResourceCacheLogic::FindStoryById(Runtime, EventIndex));
	Runtime.SetField(Self, FieldId::StorySceneDialogueIndex, 0);

	if (Runtime.Field(Runtime.Field(Self, FieldId::StorySceneStoryData), FieldId::StoryDataScriptName) != 0)
	{
		const GameValue StoryData =
			Runtime.Field(Runtime.Field(Self, FieldId::StorySceneStoryData), FieldId::StoryDataScriptName);

		if (Runtime.TextEquals(StoryData, Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel)) == 0)
		{
			const GameValue StoryData2 =
				Runtime.Field(Runtime.Field(Self, FieldId::StorySceneStoryData), FieldId::StoryDataScriptName);
			Runtime.SetField(Self,
				FieldId::StorySceneIntroLines,
				TextLayoutLogic::WrapText(
					Runtime, StoryData2, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 16)));
			Runtime.SetField(Self, FieldId::StorySceneIntroTicks, 0);
			Runtime.SetField(Self, FieldId::StorySceneIntroOffset, 0);
			Runtime.SetField(Self, FieldId::StorySceneIntroStep, 0);
		}
		else
		{
			Runtime.SetField(Self, FieldId::StorySceneIntroOffset, 2);
		}
	}
	else
	{
		Runtime.SetField(Self, FieldId::StorySceneIntroOffset, 2);
	}

	Runtime.SetField(Self, FieldId::StorySceneEventFinished, Enabled);
	const GameValue StoryScript = Runtime.Field(Self, FieldId::StorySceneStoryData);
	Runtime.SetField(Self,
		FieldId::StorySceneDialogueStep,
		IntMath::Subtract(Runtime.Field(StoryScript, FieldId::StoryDataEntryCount), 1));
}

bool StorySceneLogic::IsDoorArrow(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Is(WorldObject, Kind::AnimatedObject) == 0)
	{
		return false;
	}

	Runtime.Check(WorldObject, Kind::AnimatedObject);
	const GameValue Name = NamedResourceLogic::GetName(Runtime, AnimatedObjectLogic::GetSprite(Runtime, WorldObject));
	return Runtime.TextEquals(Name, Runtime.Intern(GameMessages::MovementTargetSetupAnimatedObjectLabel2));
}

void StorySceneLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 1:
		{
			const GameValue InteractiveObject = Runtime.New(Kind::InteractiveObject);
			const GameValue StoryScript = Runtime.Field(Self, FieldId::StorySceneStoryData);
			InteractiveObjectLogic::InitializeInteractiveObjectFromScriptResource(Runtime,
				InteractiveObject,
				ResourceCacheLogic::LoadScriptResource(
					Runtime, Runtime.Field(StoryScript, FieldId::StoryDataResourceName)));
			Runtime.SetField(Self, FieldId::StorySceneInteractiveObject, InteractiveObject);
			Behavior::InteractiveObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
			const GameValue RangeMathF =
				InteractiveObjectLogic::GetRange(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
			const GameValue StoryDataEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::StorySceneStoryData), FieldId::StoryDataSpeakerIds), 0);
			const GameValue Index = 0;
			const GameValue StoryScript2 = Runtime.Field(Self, FieldId::StorySceneStoryData);
			RangeMathLogic::ClampPosition(Runtime,
				RangeMathF,
				StoryDataEntry,
				Runtime.At(Runtime.Field(StoryScript2, FieldId::StoryDataPortraitIds), Index));
			const GameValue ActorGroup = InteractiveObjectLogic::CreateActorGroup2(
				Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), Self);

			for (GameValue SizeVectorAIndex = 0; SizeVectorAIndex < ActorGroupLogic::ObjectCount(Runtime, ActorGroup);
				SizeVectorAIndex = IntMath::Add(SizeVectorAIndex, 1))
			{
				Behavior::WorldObjectSetActive(
					Runtime, ActorGroupLogic::ObjectAt(Runtime, ActorGroup, SizeVectorAIndex), 0);
			}

			return;
		}
		case 5:
		{
			const GameValue Count = Runtime.Length(
				Runtime.Field(Runtime.Field(Self, FieldId::StorySceneStoryData), FieldId::StoryDataLines));
			Runtime.SetField(Self, FieldId::StorySceneStoryObjects, Runtime.Array(Kind::ArrayOfObject, Count));

			for (GameValue Index = 0; Index < Count; Index = IntMath::Add(Index, 1))
			{
				const GameValue StoryObjects = Runtime.Field(Self, FieldId::StorySceneStoryObjects);
				const GameValue StoryObject = Runtime.New(Kind::StoryObject);
				StoryObjectLogic::InitializeStoryObject(Runtime, StoryObject, Self, Index);
				Runtime.SetAt(StoryObjects, Index, StoryObject);
				Behavior::AnimatedObjectOnAttach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), Index));
			}

			return;
		}
		case 7:
		{
			for (GameValue RowIndex = 0;
				RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneStoryObjects));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				const GameValue ActorGroupListCAt = InteractiveObjectLogic::GetActorGroupAt(
					Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), 1);
				static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
					ActorGroupListCAt,
					Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex)));
			}

			return;
		}
		case 9:
		{
			const GameValue Instance = GameLoopLogic::Instance(Runtime);
			const GameValue LoadingOrder = Runtime.Static(Kind::StoryScene, Shared::StorySceneLoadingOrder);
			GameLoopLogic::SelectMusic(
				Runtime, Instance, Runtime.At(LoadingOrder, Runtime.Field(Self, FieldId::StorySceneEventIndex)));
			return;
		}
		default:
		{
			return;
		}
	}
}

void StorySceneLogic::OnSceneEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::InteractiveObjectOnDetach(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
	Runtime.SetField(Self, FieldId::StorySceneInteractiveObject, 0);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneStoryObjects));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		Behavior::AnimatedObjectOnDetach(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex));
		Runtime.SetAt(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex, 0);
	}

	Runtime.SetField(Self, FieldId::StorySceneStoryObjects, 0);
	Runtime.SetField(Self, FieldId::StorySceneStoryData, 0);
}

void StorySceneLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::StorySceneDialogueMode)))
	{
		case 0:
		{
			InteractiveObjectLogic::Tick(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
			GameValue Index = 0;
			GameValue Matches = 0;

			for (GameValue RowIndex = 0;
				RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneStoryObjects));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				if (StoryObjectLogic::IsActive(
						Runtime, Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex)) != 0)
				{
					Index = IntMath::Add(Index, 1);
				}
				else
				{
					const GameValue StoryObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex);
					StoryObjectLogic::LoadEvent(
						Runtime, StoryObjectEntry, Runtime.Field(Self, FieldId::StorySceneDialogueIndex));
				}
			}

			ActorGroupLogic::Enable(Runtime,
				InteractiveObjectLogic::GetActorGroupAt(
					Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), 1));
			const GameValue RangeMathF =
				InteractiveObjectLogic::GetRange(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
			const GameValue StoryScript = Runtime.Field(Self, FieldId::StorySceneStoryData);
			const GameValue DialogueIndex = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);
			const GameValue SpeakerIdEntry =
				Runtime.At(Runtime.Field(StoryScript, FieldId::StoryDataSpeakerIds), DialogueIndex);
			const GameValue StoryScript2 = Runtime.Field(Self, FieldId::StorySceneStoryData);
			const GameValue DialogueIndex2 = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);
			const GameValue PortraitIdEntry =
				Runtime.At(Runtime.Field(StoryScript2, FieldId::StoryDataPortraitIds), DialogueIndex2);

			if (RangeMathLogic::GetX(Runtime, RangeMathF) == SpeakerIdEntry &&
				RangeMathLogic::GetY(Runtime, RangeMathF) == PortraitIdEntry)
			{
				Matches = 1;
			}
			else
			{
				GameValue X = RangeMathLogic::GetX(Runtime, RangeMathF);
				GameValue Y = RangeMathLogic::GetY(Runtime, RangeMathF);

				if (RangeMathLogic::GetX(Runtime, RangeMathF) != SpeakerIdEntry)
				{
					if (RangeMathLogic::GetX(Runtime, RangeMathF) > SpeakerIdEntry)
					{
						X = std::max<GameValue>(SpeakerIdEntry, IntMath::Subtract(X, 4));
					}
					else
					{
						X = std::min<GameValue>(SpeakerIdEntry, IntMath::Add(X, 4));
					}
				}

				if (RangeMathLogic::GetY(Runtime, RangeMathF) != PortraitIdEntry)
				{
					if (RangeMathLogic::GetY(Runtime, RangeMathF) > PortraitIdEntry)
					{
						Y = std::max<GameValue>(PortraitIdEntry, IntMath::Subtract(Y, 4));
					}
					else
					{
						Y = std::min<GameValue>(PortraitIdEntry, IntMath::Add(Y, 4));
					}
				}

				RangeMathLogic::ClampPosition(Runtime, RangeMathF, X, Y);
			}

			if (Index < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneStoryObjects)))
			{
				return;
			}

			if (Matches == 0)
			{
				return;
			}

			const GameValue StoryScript3 = Runtime.Field(Self, FieldId::StorySceneStoryData);
			const GameValue DialogueIndex3 = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);

			if (Runtime.At(Runtime.Field(StoryScript3, FieldId::StoryDataEventTimes), DialogueIndex3) < 0)
			{
				const GameValue DialogueIndex4 = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);

				if (DialogueIndex4 >= Runtime.Field(Self, FieldId::StorySceneDialogueStep))
				{
					StorySceneLogic::FinishEvent(Runtime, Self);
					return;
				}

				Runtime.SetField(Self, FieldId::StorySceneDialogueMode, 0);
				StorySceneLogic::StartEvent(Runtime, Self);
				return;
			}

			Runtime.SetField(Self, FieldId::StorySceneDialogueMode, 1);
			const GameValue StoryScript4 = Runtime.Field(Self, FieldId::StorySceneStoryData);
			const GameValue DialogueIndex5 = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);
			const GameValue EventTimeEntry =
				Runtime.At(Runtime.Field(StoryScript4, FieldId::StoryDataEventTimes), DialogueIndex5);
			const GameValue StoryDialogue = Runtime.New(Kind::StoryDialogue);
			StoryDialogueLogic::InitializeStoryDialogue(Runtime,
				StoryDialogue,
				Self,
				EventTimeEntry,
				Runtime.At(Runtime.Field(
							   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventTimers),
					EventTimeEntry));
			static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, StoryDialogue));
			return;
		}
		case 1:
		{
			InteractiveObjectLogic::Tick(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));
			return;
		}
		case 2:
		{
			InteractiveObjectLogic::Tick(Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject));

			if (Runtime.Field(Self, FieldId::StorySceneNextEvent) <= 0)
			{
				Behavior::StoryScenePrepareStory(Runtime, Self);

				if (Runtime.Field(Self, FieldId::StorySceneEventIndex) != 30)
				{
					return;
				}

				ItemRewardsLogic::UpdateProgress(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 47);
				return;
			}

			Runtime.SetField(Self,
				FieldId::StorySceneNextEvent,
				IntMath::Subtract(Runtime.Field(Self, FieldId::StorySceneNextEvent), 1));
			const GameValue Sum = IntMath::Add(416,
				TextLayoutLogic::RandomInRange(
					Runtime, RandomRules::StorySceneOnTickMinimum, RandomRules::StorySceneOnTickMaximum));
			const GameValue Difference = IntMath::Subtract(
				243, TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::StorySceneOnTickMaximumStep2));
			const GameValue ActorGroupListCAt = InteractiveObjectLogic::GetActorGroupAt(
				Runtime, Runtime.Field(Self, FieldId::StorySceneInteractiveObject), 2);
			const GameValue ShadowCurse = Runtime.New(Kind::ShadowCurse);
			ShadowCurseLogic::InitializeShadowCurseFromText(Runtime,
				ShadowCurse,
				Runtime.At(Runtime.Static(Kind::BattleEffect, Shared::BattleEffectFrameTexts), 7),
				Sum,
				Difference,
				0,
				1);
			static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupListCAt, ShadowCurse));
			return;
		}
		default:
		{
			return;
		}
	}
}

void StorySceneLogic::PrepareStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int EventIndex = int(Runtime.Field(Self, FieldId::StorySceneEventIndex));

	if (EventIndex == 2 || EventIndex == 28)
	{
		const GameValue CombatTutorial = Runtime.New(Kind::CombatTutorial);
		CombatTutorialLogic::InitializeCombatTutorial(Runtime, CombatTutorial);
		GameLoopLogic::RequestScene(Runtime, CombatTutorial);
		return;
	}
	else if (EventIndex == 3 || EventIndex == 29)
	{
		const GameValue StoryScene = Runtime.New(Kind::StoryScene);
		StorySceneLogic::InitializeStoryScene(Runtime, StoryScene, 4, 0);
		GameLoopLogic::RequestScene(Runtime, StoryScene);
		return;
	}

	switch (EventIndex)
	{
		case 1:
		{
			if (SaveGameLogic::CurrentClass(Runtime) < 2)
			{
				const GameValue StoryScene = Runtime.New(Kind::StoryScene);
				StorySceneLogic::InitializeStoryScene(Runtime, StoryScene, 2, 0);
				GameLoopLogic::RequestScene(Runtime, StoryScene);
				return;
			}

			const GameValue StoryScene2 = Runtime.New(Kind::StoryScene);
			StorySceneLogic::InitializeStoryScene(Runtime, StoryScene2, 28, 0);
			GameLoopLogic::RequestScene(Runtime, StoryScene2);
			return;
		}
		case 4:
		{
			SaveGameLogic::ClearSlot(Runtime);
			GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement3(Runtime));
			return;
		}
		default:
		{
			return;
		}
	}
}

void StorySceneLogic::StartEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DialogueIndex = Runtime.Field(Self, FieldId::StorySceneDialogueIndex);

	if (DialogueIndex >= Runtime.Field(Self, FieldId::StorySceneDialogueStep))
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::StorySceneDialogueIndex, IntMath::Add(Runtime.Field(Self, FieldId::StorySceneDialogueIndex), 1));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::StorySceneStoryObjects));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		StoryObjectLogic::Activate(Runtime, Runtime.At(Runtime.Field(Self, FieldId::StorySceneStoryObjects), RowIndex));
	}
}

void StorySceneLogic::StartStoryEvent(Engine& Runtime, GameValue StoryScene)
{
	Frame Scope(Runtime, Kind::StoryScene, __FUNCTION__);

	StorySceneLogic::StartEvent(Runtime, StoryScene);
}

void StorySlidesLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue Text = Runtime.Intern(GameMessages::StorySlidesDrawLabel);
	const GameValue DeltaScreenWidth = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 2);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, DeltaScreenWidth, IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 2), 40);
	const GameValue ScaledScreenWidth = IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1);

	switch (int(Runtime.Field(Self, FieldId::StorySlidesPhase)))
	{
		case 0:
		{
			const GameValue SlideOrder4 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry =
				IntMath::ShiftRight(Runtime.At(SlideOrder4, Runtime.Field(Self, FieldId::StorySlidesFade)), 1);
			const GameValue SlideOrder5 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry2 =
				IntMath::ShiftRight(Runtime.At(SlideOrder5, Runtime.Field(Self, FieldId::StorySlidesFade)), 2);
			const GameValue SlideOrder6 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry,
				FadeEntry2,
				IntMath::ShiftRight(Runtime.At(SlideOrder6, Runtime.Field(Self, FieldId::StorySlidesFade)), 2));
			const GameValue CurrentCaption = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue = IntMath::Subtract(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption,
				AdjustedScaledValue,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption2 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue2 = IntMath::Add(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption2,
				AdjustedScaledValue2,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption3 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption3,
				ScaledScreenWidth,
				IntMath::Subtract(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			const GameValue CurrentCaption4 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption4,
				ScaledScreenWidth,
				IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			const GameValue SlideOrder7 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry3 = Runtime.At(SlideOrder7, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder8 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry4 =
				IntMath::ShiftRight(Runtime.At(SlideOrder8, Runtime.Field(Self, FieldId::StorySlidesFade)), 1);
			const GameValue SlideOrder9 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry3,
				FadeEntry4,
				IntMath::ShiftRight(Runtime.At(SlideOrder9, Runtime.Field(Self, FieldId::StorySlidesFade)), 1));
			const GameValue CurrentCaption5 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption5,
				ScaledScreenWidth,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			return;
		}
		case 1:
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb804040);
			const GameValue CurrentCaption = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue = IntMath::Subtract(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption,
				AdjustedScaledValue,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption2 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue2 = IntMath::Add(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption2,
				AdjustedScaledValue2,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption3 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption3,
				ScaledScreenWidth,
				IntMath::Subtract(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			const GameValue CurrentCaption4 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption4,
				ScaledScreenWidth,
				IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbFF8080);
			const GameValue CurrentCaption5 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption5,
				ScaledScreenWidth,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue SlideOrder4 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry3 = Runtime.At(SlideOrder4, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder5 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry5 = Runtime.At(SlideOrder5, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder6 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry3,
				FadeEntry5,
				Runtime.At(SlideOrder6, Runtime.Field(Self, FieldId::StorySlidesFade)));
			GameValue DrawPart = 0;

			while (DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::StorySlidesImages)))
			{
				const GameValue DrawEntry = Runtime.At(Runtime.Field(Self, FieldId::StorySlidesImages), DrawPart);
				const GameValue TextOffset = IntMath::Add(
					Runtime.Field(Self, FieldId::StorySlidesTextOffset), LayoutRules::StorySlidesDrawTextOffsetOffset);
				DrawingContextLogic::DrawString(Runtime,
					Context,
					DrawEntry,
					ScaledScreenWidth,
					IntMath::Add(TextOffset,
						IntMath::Multiply(DrawPart, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))),
					3);
				DrawPart = IntMath::Add(DrawPart, 1);
			}

			return;
		}
		case 2:
		{
			const GameValue SlideOrder4 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry =
				IntMath::ShiftRight(Runtime.At(SlideOrder4, Runtime.Field(Self, FieldId::StorySlidesFade)), 1);
			const GameValue SlideOrder5 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry2 =
				IntMath::ShiftRight(Runtime.At(SlideOrder5, Runtime.Field(Self, FieldId::StorySlidesFade)), 2);
			const GameValue SlideOrder6 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry,
				FadeEntry2,
				IntMath::ShiftRight(Runtime.At(SlideOrder6, Runtime.Field(Self, FieldId::StorySlidesFade)), 2));
			const GameValue CurrentCaption = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue = IntMath::Subtract(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption,
				AdjustedScaledValue,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption2 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			const GameValue AdjustedScaledValue2 = IntMath::Add(ScaledScreenWidth, 1);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption2,
				AdjustedScaledValue2,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue CurrentCaption3 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption3,
				ScaledScreenWidth,
				IntMath::Subtract(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			const GameValue CurrentCaption4 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption4,
				ScaledScreenWidth,
				IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesTextOffset), 1),
				3);
			const GameValue SlideOrder7 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry3 = Runtime.At(SlideOrder7, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder8 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry4 =
				IntMath::ShiftRight(Runtime.At(SlideOrder8, Runtime.Field(Self, FieldId::StorySlidesFade)), 1);
			const GameValue SlideOrder9 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry3,
				FadeEntry4,
				IntMath::ShiftRight(Runtime.At(SlideOrder9, Runtime.Field(Self, FieldId::StorySlidesFade)), 1));
			const GameValue CurrentCaption5 = Runtime.Field(Self, FieldId::StorySlidesCurrentCaption);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				CurrentCaption5,
				ScaledScreenWidth,
				Runtime.Field(Self, FieldId::StorySlidesTextOffset),
				3);
			const GameValue SlideOrder = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry5 = Runtime.At(SlideOrder, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder2 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			const GameValue FadeEntry6 = Runtime.At(SlideOrder2, Runtime.Field(Self, FieldId::StorySlidesFade));
			const GameValue SlideOrder3 = Runtime.Field(Self, FieldId::StorySlidesSlideOrder);
			DrawingContextLogic::SetRgb(Runtime,
				Context,
				FadeEntry5,
				FadeEntry6,
				Runtime.At(SlideOrder3, Runtime.Field(Self, FieldId::StorySlidesFade)));

			for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::StorySlidesImages));
				DrawPart = IntMath::Add(DrawPart, 1))
			{
				const GameValue DrawEntry = Runtime.At(Runtime.Field(Self, FieldId::StorySlidesImages), DrawPart);
				const GameValue TextOffset = IntMath::Add(
					Runtime.Field(Self, FieldId::StorySlidesTextOffset), LayoutRules::StorySlidesDrawTextOffsetOffset);
				DrawingContextLogic::DrawString(Runtime,
					Context,
					DrawEntry,
					ScaledScreenWidth,
					IntMath::Add(TextOffset,
						IntMath::Multiply(DrawPart, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))),
					3);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void StorySlidesLogic::FinishStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::StorySlidesSlideIndex)))
	{
		case 0:
		{
			const GameValue StoryScene = Runtime.New(Kind::StoryScene);
			StorySceneLogic::InitializeStoryScene(Runtime, StoryScene, 1, 0);
			GameLoopLogic::RequestScene(Runtime, StoryScene);
			return;
		}
		case 1:
		{
			if (SaveGameLogic::GetDifficulty(Runtime) <= 1)
			{
				const GameValue Sum = IntMath::Add(SaveGameLogic::GetDifficulty(Runtime), 1);

				if (SaveGameLogic::CurrentProgress(Runtime) >= Sum)
				{
					return;
				}

				SaveGameLogic::SetProgress(Runtime, Sum);
				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue Notification = Runtime.New(Kind::Notification);
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder = Runtime.AppendText(TextBuffer,
					Runtime.At(Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDifficultyNames), Sum));
				const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
					Runtime.At(Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDescriptions), Sum));
				NotificationLogic::InitializeNotification(Runtime,
					Notification,
					Self,
					Runtime.FinishText(
						Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::StorySlidesFinishStoryLabel))),
					0);
				SceneLogic::OpenPanel(Runtime, CurrentScene, Notification);
				return;
			}

			const GameValue TitleScene = Runtime.New(Kind::TitleScene);
			TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
			GameLoopLogic::RequestScene(Runtime, TitleScene);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool StorySlidesLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Button != 64)
	{
		return false;
	}

	StorySlidesLogic::FinishStory(Runtime, Self);
	return false;
}

void StorySlidesLogic::InitializeStorySlides(Engine& Runtime, GameValue Self, GameValue SlideIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
	Runtime.SetField(Self, FieldId::StorySlidesCaptions, Runtime.LoadTable(GameTables::StorySlidesCaptions));
	const GameValue CreateStep = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.SetAt(CreateRows, 0, Runtime.Intern(GameMessages::StorySlidesSetupLabel));
	Runtime.SetAt(CreateRows, 1, Runtime.Intern(GameMessages::StorySlidesSetupLabel2));
	Runtime.SetAt(CreateRows, 2, Runtime.Intern(GameMessages::StorySlidesSetupLabel3));
	Runtime.SetAt(CreateStep, 0, CreateRows);
	const GameValue CreateRows2 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(CreateRows2,
		0,
		{Runtime.Intern(GameMessages::StorySlidesSetupLabel4),
			Runtime.Intern(GameMessages::StorySlidesSetupLabel5),
			Runtime.Intern(GameMessages::StorySlidesSetupLabel6)});
	Runtime.SetAt(CreateRows2, 3, Runtime.Intern(GameMessages::StorySlidesSetupLabel7));
	Runtime.SetAt(CreateStep, 1, CreateRows2);
	Runtime.SetField(Self, FieldId::StorySlidesPages, CreateStep);
	Runtime.SetField(Self, FieldId::StorySlidesSlideOrder, Runtime.LoadTable(GameTables::StorySlidesSlideOrder));
	Runtime.SetField(Self, FieldId::StorySlidesSlideIndex, SlideIndex);
	StorySlidesLogic::SetSlide(Runtime, Self, 0);
}

void StorySlidesLogic::SetSlide(Engine& Runtime, GameValue Self, GameValue Offset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::StorySlidesSlide, Offset);
	const GameValue Captions = Runtime.Field(Self, FieldId::StorySlidesCaptions);
	const GameValue SlideIndexEntry = Runtime.At(Captions, Runtime.Field(Self, FieldId::StorySlidesSlideIndex));
	Runtime.SetField(Self,
		FieldId::StorySlidesCurrentCaption,
		Runtime.At(SlideIndexEntry, Runtime.Field(Self, FieldId::StorySlidesSlide)));
	const GameValue Pages = Runtime.Field(Self, FieldId::StorySlidesPages);
	const GameValue SlideIndexEntry2 = Runtime.At(Pages, Runtime.Field(Self, FieldId::StorySlidesSlideIndex));
	const GameValue SlideEntry = Runtime.At(SlideIndexEntry2, Runtime.Field(Self, FieldId::StorySlidesSlide));
	Runtime.SetField(Self,
		FieldId::StorySlidesImages,
		TextLayoutLogic::WrapText(Runtime, SlideEntry, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32)));
	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::StorySlidesImages));
	const GameValue AdjustedCount =
		IntMath::Add(32, IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime))));
	Runtime.SetField(Self,
		FieldId::StorySlidesTextOffset,
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), AdjustedCount), 1));
}

void StorySlidesLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::StorySlidesPhase)))
	{
		case 0:
		{
			const GameValue Fade = Runtime.Field(Self, FieldId::StorySlidesFade);

			if (Fade < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::StorySlidesSlideOrder)), 1))
			{
				Runtime.SetField(
					Self, FieldId::StorySlidesFade, IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesFade), 1));
				return;
			}

			Runtime.SetField(Self, FieldId::StorySlidesPhase, 1);
			Runtime.SetField(Self, FieldId::StorySlidesFade, 0);
			return;
		}
		case 1:
		{
			const GameValue Fade = Runtime.Field(Self, FieldId::StorySlidesFade);

			if (Fade < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::StorySlidesSlideOrder)), 1))
			{
				Runtime.SetField(
					Self, FieldId::StorySlidesFade, IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesFade), 1));
				return;
			}

			Runtime.SetField(Self, FieldId::StorySlidesPhase, 2);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::StorySlidesWaitTime) < 64)
			{
				Runtime.SetField(Self,
					FieldId::StorySlidesWaitTime,
					IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesWaitTime), 1));
				return;
			}

			if (Runtime.Field(Self, FieldId::StorySlidesFade) > 0)
			{
				Runtime.SetField(Self,
					FieldId::StorySlidesFade,
					IntMath::Subtract(Runtime.Field(Self, FieldId::StorySlidesFade), 1));
				return;
			}

			const GameValue Slide = Runtime.Field(Self, FieldId::StorySlidesSlide);
			const GameValue Captions = Runtime.Field(Self, FieldId::StorySlidesCaptions);

			if (Slide <
				IntMath::Subtract(
					Runtime.Length(Runtime.At(Captions, Runtime.Field(Self, FieldId::StorySlidesSlideIndex))), 1))
			{
				StorySlidesLogic::SetSlide(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::StorySlidesSlide), 1));
				Runtime.SetField(Self, FieldId::StorySlidesPhase, 0);
				Runtime.SetField(Self, FieldId::StorySlidesWaitTime, 0);
				Runtime.SetField(Self, FieldId::StorySlidesFade, 0);
				return;
			}

			StorySlidesLogic::FinishStory(Runtime, Self);
			return;
		}
		case 9:
		{
			GameLoopLogic::SelectMusic(Runtime, GameLoopLogic::Instance(Runtime), 0);
			return;
		}
		default:
		{
			return;
		}
	}
}
