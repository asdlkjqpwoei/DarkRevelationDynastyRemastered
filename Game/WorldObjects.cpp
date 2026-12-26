#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BreakableObjectLogic::BreakApart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::BreakableObjectBreakStep,
		IntMath::Subtract(Runtime.Field(Self, FieldId::BreakableObjectBreakStep), 1));
	AnimatedObjectLogic::StartAction(Runtime, Self, 1);
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	BattleEffectLogic::InitializeBattleEffect(
		Runtime, BattleEffect, Combat2, 0, X, -24, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
	CombatLogic::AddActor(Runtime, Combat, BattleEffect);
}

GameValue BreakableObjectLogic::DropParameter(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DropValues = Runtime.Static(Kind::BreakableObject, Shared::BreakableObjectDropValues);
	return Runtime.At(
		Runtime.At(DropValues,
			Runtime.Field(Runtime.Field(Self, FieldId::BreakableObjectDropEntry), FieldId::DropEntryRewardIndex)),
		Index);
}

GameValue BreakableObjectLogic::DropValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Runtime.Field(Self, FieldId::BreakableObjectDropEntry), FieldId::DropEntryGranted) == 0)
	{
		return 0;
	}

	const GameValue DropValues = Runtime.Static(Kind::BreakableObject, Shared::BreakableObjectDropValues);
	return Runtime.Length(Runtime.At(DropValues,
		Runtime.Field(Runtime.Field(Self, FieldId::BreakableObjectDropEntry), FieldId::DropEntryRewardIndex)));
}

GameValue BreakableObjectLogic::Health(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BreakableObjectBreakStep);
}

void BreakableObjectLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BreakableObject, __FUNCTION__);

	Runtime.SetStatic(Kind::BreakableObject,
		Shared::BreakableObjectObjectNames,
		Runtime.LoadTable(GameTables::BreakableObjectObjectNames));
	Runtime.SetStatic(Kind::BreakableObject,
		Shared::BreakableObjectDropValues,
		Runtime.LoadTable(GameTables::BreakableObjectDropValues));
	Runtime.SetStatic(Kind::BreakableObject,
		Shared::BreakableObjectRewardValues,
		Runtime.LoadTable(GameTables::BreakableObjectRewardValues));
	Runtime.SetStatic(Kind::BreakableObject,
		Shared::BreakableObjectRewardTypes,
		Runtime.LoadTable(GameTables::BreakableObjectRewardTypes));
}

void BreakableObjectLogic::InitializeBreakableObject(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue DropEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ObjectNames = Runtime.Static(Kind::BreakableObject, Shared::BreakableObjectObjectNames);
	const GameValue RewardIndexEntry = Runtime.At(ObjectNames, Runtime.Field(DropEntry, FieldId::DropEntryRewardIndex));
	const GameValue PositionX = Runtime.Field(DropEntry, FieldId::DropEntryPositionX);
	BattleObjectLogic::InitializeBattleObject(
		Runtime, Self, Combat, RewardIndexEntry, PositionX, 0, Runtime.Field(DropEntry, FieldId::DropEntryPositionY));
	Runtime.SetField(Self, FieldId::BreakableObjectDropEntry, DropEntry);
	Runtime.SetField(Self, FieldId::BreakableObjectBreakStep, 3);
}

bool BreakableObjectLogic::IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BreakableObjectBreakStep) <= 0)
	{
		return false;
	}

	const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), 16);
	return HitBoundsLogic::ContainsPoint(
		Runtime, HitBounds, Difference, -40, IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), 8), 32, 40, 16);
}

GameValue BreakableObjectLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 3;
}

void BreakableObjectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Action))
	{
		case 0:
		{
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::BreakableObjectBreakStep) > 0)
			{
				AnimatedObjectLogic::StartAction(Runtime, Self, 0);
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 2);
			return;
		}
		case 2:
		{
			Behavior::WorldObjectSetActive(Runtime, Self, 0);
			Behavior::CombatRemoveBreakableReference(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue BreakableObjectLogic::RewardParameter(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardValues = Runtime.Static(Kind::BreakableObject, Shared::BreakableObjectRewardValues);
	return Runtime.At(
		Runtime.At(RewardValues,
			Runtime.Field(Runtime.Field(Self, FieldId::BreakableObjectDropEntry), FieldId::DropEntryRewardIndex)),
		Index);
}

GameValue BreakableObjectLogic::RewardType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardTypes = Runtime.Static(Kind::BreakableObject, Shared::BreakableObjectRewardTypes);
	return Runtime.At(RewardTypes,
		Runtime.Field(Runtime.Field(Self, FieldId::BreakableObjectDropEntry), FieldId::DropEntryRewardIndex));
}

void GoldPickupLogic::InitializeGoldPickup(Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = Runtime.Intern(GameMessages::GoldPickupSetupLabel);
	const GameValue StageIndex = Runtime.Field(CombatState, FieldId::CombatStateStageIndex);
	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, Self, Text, StageIndex, 0, Runtime.Field(CombatState, FieldId::CombatStateRoomIndex));
	Runtime.SetField(Self, FieldId::GoldPickupCombat, Combat);
	Runtime.SetField(Self, FieldId::GoldPickupCombatState, CombatState);
}

void GoldPickupLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Action == 0)
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 1);
		return;
	}

	AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
}

void GoldPickupLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnDetach(Runtime, Self);
	Runtime.SetField(Self, FieldId::GoldPickupCombat, 0);
}

void GoldPickupLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::Tick(Runtime, Self);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) != 1)
	{
		return;
	}

	GoldPickupLogic::TryCollect(Runtime, Self);
}

void GoldPickupLogic::TryCollect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!WorldObjectLogic::IsActive(Runtime, Self))
	{
		return;
	}

	const GameValue Combat = Runtime.Field(Self, FieldId::GoldPickupCombat);
	const GameValue Player = CombatLogic::GetPlayer(Runtime, Combat);
	const GameValue State = Runtime.Field(Self, FieldId::GoldPickupCombatState);
	const GameValue Balance = SaveGameLogic::Gold(Runtime);
	SaveGameLogic::AddGold(Runtime, Runtime.Field(State, FieldId::CombatStateStateIndex));
	const GameValue Amount = SaveGameLogic::Gold(Runtime) - Balance;
	Behavior::WorldObjectSetActive(Runtime, Self, 0);
	Behavior::CombatOnStateComplete(Runtime, Combat, State);

	if (Amount > 0)
	{
		const GameValue Caption = Runtime.New(Kind::StringBuffer);
		Runtime.AppendText(Caption, Runtime.Intern(GameMessages::GoldPickupTickLabel));
		Runtime.AppendNumber(Caption, Amount);
		Runtime.AppendText(Caption, Runtime.Intern(GameMessages::GoldPickupTickLabel2));
		HeroActorLogic::QueueCaption(Runtime, Player, Runtime.FinishText(Caption), RenderColors::RgbD2AC13);
	}
}

GameValue InteractiveObjectLogic::CreateActorGroup(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
	return ActorGroup;
}

GameValue InteractiveObjectLogic::CreateActorGroup2(Engine& Runtime, GameValue Self, GameValue ActorFilter)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		static_cast<void>(ActorGroupLogic::FilterActors(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), RowIndex),
			ActorGroup,
			ActorFilter));
	}

	return ActorGroup;
}

GameValue InteractiveObjectLogic::CreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue SpriteIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
	AnimatedObjectLogic::InitializeAnimatedObjectFromSpriteResource(
		Runtime, AnimatedObject, ResourceCacheLogic::LoadSpriteResource(Runtime, Text), SpawnX, 0, Elevation);
	AnimatedObjectLogic::StartAction(Runtime, AnimatedObject, SpawnY);
	Behavior::AnimatedObjectSetFacing(Runtime, AnimatedObject, SpriteIndex);
	AnimatedObjectLogic::SetRoomIndex(Runtime, AnimatedObject, AnimatedObjectCode);
	return AnimatedObject;
}

GameValue InteractiveObjectLogic::CreateCollisionBounds(
	Engine& Runtime, GameValue Self, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollisionBounds = Runtime.New(Kind::CollisionBounds);
	CollisionBoundsLogic::InitializeCollisionBounds(
		Runtime, CollisionBounds, Radius, Text, Enabled, CollisionBoundsData);
	return CollisionBounds;
}

void InteractiveObjectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::WorldObjectDraw(Runtime, Self, Context, Runtime.Field(Self, FieldId::InteractiveObjectRangeMath));
}

void InteractiveObjectLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::InteractiveObjectScriptResource) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::InteractiveObjectMapLayer) == 0)
	{
		return;
	}

	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	const GameValue Width = RangeMathLogic::GetWidth(Runtime, RangeMath);
	DrawingContextLogic::SetClip(Runtime, Context, 0, 0, Width, RangeMathLogic::GetHeight(Runtime, RangeMath));
	const GameValue Layer = Runtime.Field(Self, FieldId::InteractiveObjectMapLayer);
	Behavior::WorldObjectDraw(Runtime, Layer, Context, RangeMath);

	// World-space prompts, bubbles and text share the map track unless a sprite supplies its own.
	Scope.SetAnchor(
		{Layer,
			0,
			0,
			Runtime.Field(Context, FieldId::DrawingContextOffsetX) - RangeMathLogic::GetX(Runtime, RangeMath),
			Runtime.Field(Context, FieldId::DrawingContextOffsetY) - RangeMathLogic::GetY(Runtime, RangeMath),
			true},
		SpriteMotion::Rigid);

	for (GameValue DrawContentPart = 0;
		DrawContentPart < Runtime.Length(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups));
		DrawContentPart = IntMath::Add(DrawContentPart, 1))
	{
		Behavior::WorldObjectDraw(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), DrawContentPart),
			Context,
			RangeMath);
	}

	MapLayerLogic::Draw2(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer), Context, RangeMath);
	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectActorGroup), Context, RangeMath);
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

GameValue InteractiveObjectLogic::GetActorGroupAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), Index);
}

GameValue InteractiveObjectLogic::GetActors(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InteractiveObjectActorGroup);
}

GameValue InteractiveObjectLogic::GetMapLayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InteractiveObjectMapLayer);
}

GameValue InteractiveObjectLogic::GetRange(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InteractiveObjectRangeMath);
}

void InteractiveObjectLogic::InitializeInteractiveObject(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::InitializeInteractiveObjectFromScriptResource(
		Runtime, Self, ResourceCacheLogic::LoadScriptResource(Runtime, Text));
}

void InteractiveObjectLogic::InitializeInteractiveObjectFromScriptResource(
	Engine& Runtime, GameValue Self, GameValue ScriptResource)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::InitializeWorldObject(Runtime, Self);
	Runtime.SetField(Self, FieldId::InteractiveObjectScriptResource, ScriptResource);
}

void InteractiveObjectLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection,
		Runtime.Length(Runtime.Field(
			Runtime.Field(Self, FieldId::InteractiveObjectScriptResource), FieldId::ScriptResourceEventNames)));
	Runtime.SetField(Self, FieldId::InteractiveObjectAttachedObjects, Collection);

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
					   FieldId::ScriptResourceEventNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue AttachedObjects = Runtime.Field(Self, FieldId::InteractiveObjectAttachedObjects);
		const GameValue ScriptResourceEntry =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
						   FieldId::ScriptResourceEventNames),
				RowIndex);
		const GameValue ScriptResourceEntry2 =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
						   FieldId::ScriptResourceEnabledEvents),
				RowIndex);
		Runtime.AppendElement(AttachedObjects,
			Behavior::InteractiveObjectCreateCollisionBounds(Runtime,
				Self,
				RowIndex,
				ScriptResourceEntry,
				ScriptResourceEntry2,
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
							   FieldId::ScriptResourceEventRanges),
					RowIndex)));
	}

	Runtime.SetField(Self,
		FieldId::InteractiveObjectMapLayer,
		ResourceCacheLogic::GetMapLayer(Runtime,
			Runtime.Field(
				Runtime.Field(Self, FieldId::InteractiveObjectScriptResource), FieldId::ScriptResourceResourceName)));
	MapLayerLogic::OnAttach(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer));
	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	BoundsLogic::InitializeBounds(Runtime, Bounds, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));

	const GameValue Bounds3 = Runtime.New(Kind::Bounds);
	const GameValue PixelWidth =
		MapLayerLogic::PixelWidth(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer));
	BoundsLogic::InitializeBounds(Runtime,
		Bounds3,
		0,
		0,
		PixelWidth,
		MapLayerLogic::PixelHeight(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer)));
	const GameValue RangeMath = Runtime.New(Kind::RangeMath);
	RangeMathLogic::InitializeRangeMath(Runtime, RangeMath, Bounds, Bounds3);
	Runtime.SetField(Self, FieldId::InteractiveObjectRangeMath, RangeMath);
	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
	Runtime.SetField(Self, FieldId::InteractiveObjectActorGroup, ActorGroup);
	Runtime.SetField(Self,
		FieldId::InteractiveObjectActorGroups,
		Runtime.Array(Kind::ArrayOfObject,
			Runtime.Length(Runtime.Field(
				Runtime.Field(Self, FieldId::InteractiveObjectScriptResource), FieldId::ScriptResourceLabels))));

	for (GameValue RowIndex2 = 0;
		RowIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups));
		RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		const GameValue ActorGroups = Runtime.Field(Self, FieldId::InteractiveObjectActorGroups);
		Runtime.SetAt(ActorGroups, RowIndex2, Behavior::InteractiveObjectCreateActorGroup(Runtime, Self, RowIndex2));

		for (GameValue RowIndex3 = 0; RowIndex3 <
			Runtime.Length(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceTextRows),
				RowIndex2));
			RowIndex3 = IntMath::Add(RowIndex3, 1))
		{
			const GameValue ScriptResourceEntry =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceTextRows),
							   RowIndex2),
					RowIndex3);
			const GameValue ScriptResourceEntry2 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceEventTypes),
							   RowIndex2),
					RowIndex3);
			const GameValue ScriptResourceEntry3 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceEventPositions),
							   RowIndex2),
					RowIndex3);
			const GameValue ScriptResourceEntry4 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceEventValues),
							   RowIndex2),
					RowIndex3);
			const GameValue ScriptResourceEntry5 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceEventModes),
							   RowIndex2),
					RowIndex3);
			const GameValue AnimatedObject = Behavior::InteractiveObjectCreateAnimatedObject(Runtime,
				Self,
				ScriptResourceEntry,
				ScriptResourceEntry2,
				ScriptResourceEntry3,
				ScriptResourceEntry4,
				ScriptResourceEntry5,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::InteractiveObjectScriptResource),
										  FieldId::ScriptResourceEventFlags),
							   RowIndex2),
					RowIndex3));

			if (AnimatedObject != 0)
			{
				static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime,
					Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), RowIndex2),
					AnimatedObject));
			}
		}
	}
}

void InteractiveObjectLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::InteractiveObjectScriptResource, 0);
	MapLayerLogic::OnDetach(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer));
	Runtime.SetField(Self, FieldId::InteractiveObjectMapLayer, 0);
	ActorGroupLogic::OnDetach(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectActorGroup));
	Runtime.SetField(Self, FieldId::InteractiveObjectActorGroup, 0);
	Runtime.ClearCollection(Runtime.Field(Self, FieldId::InteractiveObjectAttachedObjects));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		ActorGroupLogic::ClearObjects(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), RowIndex));
	}
}

GameValue InteractiveObjectLogic::QueryTile(Engine& Runtime,
	GameValue Self,
	GameValue TileX,
	GameValue TileY,
	GameValue Index,
	GameValue Index2,
	GameValue Width,
	GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScriptResourceA = Runtime.Field(Self, FieldId::InteractiveObjectScriptResource);
	const GameValue Bounds = Runtime.New(Kind::Bounds);
	BoundsLogic::InitializeBounds(Runtime, Bounds, TileX, TileY, Index, Index2);
	GameValue QueryTileResult = 0;

	switch (int(Height))
	{
		case 0:
		{
			QueryTileResult = IntMath::Add(TileX, Width);
			Runtime.SetField(Bounds, FieldId::BoundsX, IntMath::Add(Runtime.Field(Bounds, FieldId::BoundsX), Width));
			break;
		}
		case 1:
		{
			QueryTileResult = IntMath::Add(TileY, Width);
			Runtime.SetField(Bounds, FieldId::BoundsY, IntMath::Add(Runtime.Field(Bounds, FieldId::BoundsY), Width));
			break;
		}
		case 2:
		{
			QueryTileResult = IntMath::Subtract(TileX, Width);
			Runtime.SetField(
				Bounds, FieldId::BoundsX, IntMath::Subtract(Runtime.Field(Bounds, FieldId::BoundsX), Width));
			break;
		}
		case 3:
		{
			QueryTileResult = IntMath::Subtract(TileY, Width);
			Runtime.SetField(
				Bounds, FieldId::BoundsY, IntMath::Subtract(Runtime.Field(Bounds, FieldId::BoundsY), Width));
			break;
		}
		default:
		{
			break;
		}
	}

	for (GameValue Index3 = 0;
		Index3 < Runtime.Length(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEnabledEvents));
		Index3 = IntMath::Add(Index3, 1))
	{
		if (Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEnabledEvents), Index3) != 0)
		{
			const GameValue EventRangeEntry =
				Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3), 0);
			const GameValue EventRangeEntry2 =
				Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3), 1);
			const GameValue EventRangeEntry3 =
				Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3), 2);

			if (BoundsLogic::ContainsPoint(Runtime,
					Bounds,
					EventRangeEntry,
					EventRangeEntry2,
					EventRangeEntry3,
					Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3),
						3)) != 0)
			{
				switch (int(Height))
				{
					case 0:
					{
						QueryTileResult = std::min<GameValue>(QueryTileResult,
							IntMath::Subtract(Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA,
																		FieldId::ScriptResourceEventRanges),
															 Index3),
												  0),
								Index));
						break;
					}
					case 1:
					{
						QueryTileResult = std::min<GameValue>(QueryTileResult,
							IntMath::Subtract(Runtime.At(Runtime.At(Runtime.Field(ScriptResourceA,
																		FieldId::ScriptResourceEventRanges),
															 Index3),
												  1),
								Index2));
						break;
					}
					case 2:
					{
						const GameValue EventRangeEntry4 = Runtime.At(
							Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3), 0);
						QueryTileResult = std::max<GameValue>(QueryTileResult,
							IntMath::Add(EventRangeEntry4,
								Runtime.At(
									Runtime.At(
										Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3),
									2)));
						break;
					}
					case 3:
					{
						const GameValue EventRangeEntry4 = Runtime.At(
							Runtime.At(Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3), 1);
						QueryTileResult = std::max<GameValue>(QueryTileResult,
							IntMath::Add(EventRangeEntry4,
								Runtime.At(
									Runtime.At(
										Runtime.Field(ScriptResourceA, FieldId::ScriptResourceEventRanges), Index3),
									3)));
						break;
					}
					default:
					{
						break;
					}
				}
			}
		}
	}

	if (Runtime.Field(Self, FieldId::InteractiveObjectMapLayer) != 0)
	{
		switch (int(Height))
		{
			case 0:
			{
				return TextLayoutLogic::Minimum(Runtime,
					QueryTileResult,
					MapLayerLogic::QueryTile(Runtime,
						Runtime.Field(Self, FieldId::InteractiveObjectMapLayer),
						TileX,
						TileY,
						Index,
						Index2,
						Width,
						Height));
			}
			case 1:
			{
				return TextLayoutLogic::Minimum(Runtime,
					QueryTileResult,
					MapLayerLogic::QueryTile(Runtime,
						Runtime.Field(Self, FieldId::InteractiveObjectMapLayer),
						TileX,
						TileY,
						Index,
						Index2,
						Width,
						Height));
			}
			case 2:
			{
				return TextLayoutLogic::Maximum(Runtime,
					QueryTileResult,
					MapLayerLogic::QueryTile(Runtime,
						Runtime.Field(Self, FieldId::InteractiveObjectMapLayer),
						TileX,
						TileY,
						Index,
						Index2,
						Width,
						Height));
			}
			case 3:
			{
				return TextLayoutLogic::Maximum(Runtime,
					QueryTileResult,
					MapLayerLogic::QueryTile(Runtime,
						Runtime.Field(Self, FieldId::InteractiveObjectMapLayer),
						TileX,
						TileY,
						Index,
						Index2,
						Width,
						Height));
			}
			default:
			{
				break;
			}
		}
	}

	return QueryTileResult;
}

void InteractiveObjectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::InteractiveObjectMapLayer) != 0)
	{
		Behavior::WorldObjectTick(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectMapLayer));
	}

	if (Runtime.Field(Self, FieldId::InteractiveObjectActorGroups) != 0)
	{
		for (GameValue RowIndex = 0;
			RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			ActorGroupLogic::Tick(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::InteractiveObjectActorGroups), RowIndex));
		}
	}

	if (Runtime.Field(Self, FieldId::InteractiveObjectActorGroup) != 0)
	{
		ActorGroupLogic::Tick(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectActorGroup));
	}

	if (Runtime.Field(Self, FieldId::InteractiveObjectRangeMath) == 0)
	{
		return;
	}

	RangeMathLogic::UpdateFromTarget(Runtime, Runtime.Field(Self, FieldId::InteractiveObjectRangeMath));
}

void ItemPickupLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryItem) == 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);

	if (Behavior::ItemQualityRank(
			Runtime, Runtime.Field(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryItem)) > 0)
	{
		AnimatedObjectLogic::Draw(Runtime, Self, Context, RangeMath);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
		const GameValue AdjustedIntA = IntMath::Subtract(IntMath::Subtract(0, X), 8);
		const GameValue AdjustedIntB = IntMath::Subtract(IntMath::Subtract(0, Y), 4);
		DrawingContextLogic::FillArc(Runtime,
			Context,
			AdjustedIntA,
			IntMath::Subtract(AdjustedIntB, WorldObjectLogic::GetVerticalOffset(Runtime, Self)),
			LayoutRules::ItemPickupDrawFillArcWidth,
			LayoutRules::ItemPickupDrawFillArcHeight,
			0,
			360);
	}

	const GameValue CombatEntry =
		Runtime.Field(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryItem);
	const GameValue AdjustedIntA2 = IntMath::Subtract(IntMath::Subtract(0, X), 8);
	Behavior::ItemDraw2(
		Runtime, CombatEntry, Context, AdjustedIntA2, IntMath::Subtract(IntMath::Subtract(0, Y), 12), 20);
}

void ItemPickupLogic::InitializeItemPickup(Engine& Runtime, GameValue Self, GameValue Combat, GameValue CombatEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, Self, Runtime.Intern(GameMessages::ItemPickupSetupLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::ItemPickupCombat, Combat);
	Runtime.SetField(Self, FieldId::ItemPickupCombatEntry, CombatEntry);
	GameValue Combat2 = 0;

	if (Runtime.Field(CombatEntry, FieldId::CombatEntryEntryFlag) == 0)
	{
		Combat2 = -1;
		Runtime.SetField(Self, FieldId::ItemPickupItemIndex, 16);
		Runtime.SetField(
			Self, FieldId::ItemPickupStartTick, TextLayoutLogic::RandomBelow(Runtime, RandomRules::ItemPickupChoices));
	}

	if (Behavior::ItemQualityRank(Runtime, Runtime.Field(CombatEntry, FieldId::CombatEntryItem)) > 0)
	{
		AnimatedObjectLogic::StartAction(Runtime,
			Self,
			IntMath::Subtract(
				Behavior::ItemQualityRank(Runtime, Runtime.Field(CombatEntry, FieldId::CombatEntryItem)), 1));
	}

	const GameValue StageIndex = Runtime.Field(CombatEntry, FieldId::CombatEntryStageIndex);
	ItemPickupLogic::SetPosition(
		Runtime, Self, StageIndex, Combat2, Runtime.Field(CombatEntry, FieldId::CombatEntryRoomIndex));
}

void ItemPickupLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnDetach(Runtime, Self);
	Runtime.SetField(Self, FieldId::ItemPickupCombat, 0);
}

void ItemPickupLogic::SetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Position < 8)
	{
		Position = 8;
	}

	if (WorldY < 188)
	{
		WorldY = 188;
	}

	if (Position >
		IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Runtime.Field(Self, FieldId::ItemPickupCombat)), 8))
	{
		Position =
			IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Runtime.Field(Self, FieldId::ItemPickupCombat)), 8);
	}

	if (WorldY > 284)
	{
		WorldY = 284;
	}

	WorldObjectLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
}

void ItemPickupLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::Tick(Runtime, Self);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);

	if (VerticalOffset < 0)
	{
		const GameValue CombatEntry =
			Runtime.Field(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryStageIndex);
		const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::ItemPickupElapsedTicks);
		const GameValue AdjustedCombatEntry = IntMath::Add(CombatEntry,
			IntMath::ShiftRight(
				IntMath::Multiply(
					ElapsedTicks, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::ItemPickupStartTick))),
				10));
		const GameValue CombatEntry2 =
			Runtime.Field(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryRoomIndex);
		const GameValue ElapsedTicks2 = Runtime.Field(Self, FieldId::ItemPickupElapsedTicks);
		const GameValue AdjustedCombatEntry2 = IntMath::Add(CombatEntry2,
			IntMath::ShiftRight(IntMath::Multiply(ElapsedTicks2,
									TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::ItemPickupStartTick))),
				10));
		const GameValue AdjustedVerticalOffset =
			IntMath::Subtract(VerticalOffset, Runtime.Field(Self, FieldId::ItemPickupItemIndex));
		GameValue AdjustedVerticalOffset2 = AdjustedVerticalOffset;

		if (AdjustedVerticalOffset > 0)
		{
			AdjustedVerticalOffset2 = 0;
		}

		ItemPickupLogic::SetPosition(Runtime, Self, AdjustedCombatEntry, AdjustedVerticalOffset2, AdjustedCombatEntry2);
		Runtime.SetField(Self,
			FieldId::ItemPickupElapsedTicks,
			IntMath::Add(Runtime.Field(Self, FieldId::ItemPickupElapsedTicks), 2));
		Runtime.SetField(Self,
			FieldId::ItemPickupItemIndex,
			IntMath::Subtract(Runtime.Field(Self, FieldId::ItemPickupItemIndex), 4));

		if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) < 0)
		{
			return;
		}

		Runtime.SetField(Runtime.Field(Self, FieldId::ItemPickupCombatEntry), FieldId::CombatEntryEntryFlag, 1);
		const GameValue CombatEntryF = Runtime.Field(Self, FieldId::ItemPickupCombatEntry);
		Runtime.SetField(CombatEntryF, FieldId::CombatEntryStageIndex, WorldObjectLogic::GetX2(Runtime, Self));
		const GameValue CombatEntryF2 = Runtime.Field(Self, FieldId::ItemPickupCombatEntry);
		Runtime.SetField(CombatEntryF2, FieldId::CombatEntryRoomIndex, WorldObjectLogic::GetY2(Runtime, Self));
		return;
	}

	ItemPickupLogic::TryCollect(Runtime, Self);
}

void ItemPickupLogic::TryCollect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (!WorldObjectLogic::IsActive(Runtime, Self))
	{
		return;
	}

	const GameValue Combat = Runtime.Field(Self, FieldId::ItemPickupCombat);
	const GameValue Player = CombatLogic::GetPlayer(Runtime, Combat);
	const GameValue Entry = Runtime.Field(Self, FieldId::ItemPickupCombatEntry);
	const GameValue Item = Runtime.Field(Entry, FieldId::CombatEntryItem);
	const bool Warned = Runtime.Field(Self, FieldId::ItemPickupCollected) != 0;

	if (Runtime.Is(Item, Kind::Equipment))
	{
		if (InventoryLogic::InsertItem(Runtime, SaveGameLogic::ActiveInventory(Runtime), Item) < 0)
		{
			if (!Warned)
			{
				Runtime.SetField(Self, FieldId::ItemPickupCollected, 1);
				HeroActorLogic::ShowCaption(
					Runtime, Player, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel8));
			}

			return;
		}
	}
	else
	{
		const GameValue Index = ItemLogic::GetDefinitionIndex(Runtime, Item);
		const GameValue Limits = Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);
		const GameValue Space = Runtime.At(Limits, Index) - SaveGameLogic::ItemCount(Runtime, Index);
		const GameValue Quantity = ItemLogic::GetQuantity(Runtime, Item);

		if (Space <= 0)
		{
			if (!Warned)
			{
				Runtime.SetField(Self, FieldId::ItemPickupCollected, 1);
				const GameValue Warning = Runtime.New(Kind::StringBuffer);
				const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
				Runtime.AppendText(Warning, Runtime.At(Choices, Index));
				Runtime.AppendText(Warning, Runtime.Intern(GameMessages::ItemPickupTickLabel2));
				HeroActorLogic::ShowCaption(Runtime, Player, Runtime.FinishText(Warning));
			}

			return;
		}

		SaveGameLogic::AddItemCount(Runtime, Index, std::min(Space, Quantity));

		if (Quantity > Space)
		{
			ItemLogic::SetQuantity(Runtime, Item, Quantity - Space);
			return;
		}
	}

	const GameValue Caption = Runtime.New(Kind::StringBuffer);
	Runtime.AppendText(Caption, Runtime.Intern(GameMessages::ItemPickupTickLabel));
	Runtime.AppendText(Caption, Behavior::ItemDisplayName(Runtime, Item));
	HeroActorLogic::QueueCaption(Runtime, Player, Runtime.FinishText(Caption), Behavior::ItemNameColor(Runtime, Item));
	Behavior::WorldObjectSetActive(Runtime, Self, 0);
	Behavior::CombatOnEntryComplete(Runtime, Combat, Entry);
}

GameValue MapObjectLogic::CreateActorGroup(Engine& Runtime, GameValue Self, GameValue Capacity)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Capacity == 0)
	{
		const GameValue StoryGroup = Runtime.New(Kind::StoryGroup);
		StoryGroupLogic::InitializeStoryGroup(Runtime, StoryGroup, Runtime.Field(Self, FieldId::MapObjectCombat));
		return StoryGroup;
	}

	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
	return ActorGroup;
}

GameValue MapObjectLogic::CreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue SpriteIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::CombatCreateAnimatedObject(Runtime,
		Runtime.Field(Self, FieldId::MapObjectCombat),
		Text,
		AnimatedObjectCode,
		SpawnX,
		Elevation,
		SpawnY,
		SpriteIndex);
}

GameValue MapObjectLogic::CreateCollisionBounds(
	Engine& Runtime, GameValue Self, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::CreateCollisionBounds(Runtime, Radius, Text, Enabled, CollisionBoundsData);
}

void MapObjectLogic::InitializeMapObject(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::InitializeInteractiveObject(Runtime, Self, Text);
	Runtime.SetField(Self, FieldId::MapObjectCombat, Combat);
}

void MapObjectLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::OnAttach(Runtime, Self);
}

void MapObjectLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InteractiveObjectLogic::OnDetach(Runtime, Self);
}

void MapSpriteLogic::InitializeMapSprite(
	Engine& Runtime, GameValue Self, GameValue IncomingHeroPicker, GameValue Text, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(Runtime, Self, Text, 0, 0, 0);
}

void MapSpriteLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::StartAction(Runtime, Self, 0);
}

void PortalSpriteLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ObjectLabelA = CombatLogic::GetRoomLabel(Runtime);

	if (ObjectLabelA == 0)
	{
		return;
	}

	if (Runtime.Field(ObjectLabelA, FieldId::ObjectLabelVisible) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::PortalSpriteActive) == 0)
	{
		const GameValue StartRoom =
			Behavior::CombatStartRoom(Runtime, Runtime.Field(Self, FieldId::PortalSpriteCombat));

		if (StartRoom != Runtime.Field(ObjectLabelA, FieldId::ObjectLabelEntryIndex))
		{
			return;
		}
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	GameValue MapX = Runtime.Field(ObjectLabelA, FieldId::ObjectLabelMapX);
	GameValue MapY = Runtime.Field(ObjectLabelA, FieldId::ObjectLabelMapY);

	if (Runtime.Field(Self, FieldId::PortalSpriteActive) != 0)
	{
		MapX = 131;
		MapY = 216;
	}

	Behavior::WorldObjectSetPosition(Runtime, Self, MapX, 0, MapY);
	const GameValue AdjustedRangeMath = IntMath::Subtract(-20, RangeMathLogic::GetX(Runtime, RangeMath));
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedRangeMath,
		IntMath::Subtract(-6, RangeMathLogic::GetY(Runtime, RangeMath)),
		LayoutRules::PortalSpriteDrawFillArcWidth,
		LayoutRules::PortalSpriteDrawFillArcHeight,
		0,
		360);
	AnimatedObjectLogic::Draw(Runtime, Self, Context, RangeMath);
}

void PortalSpriteLogic::InitializePortalAnimation(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, Self, Runtime.Intern(GameMessages::PortalSpriteSetupLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::PortalSpriteCombat, Combat);
}

void PortalSpriteLogic::InitializePortalSprite(Engine& Runtime, GameValue Self, GameValue Combat, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, Self, Runtime.Intern(GameMessages::PortalSpriteSetupLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::PortalSpriteCombat, Combat);
	Runtime.SetField(Self, FieldId::PortalSpriteActive, 1);
}

bool QuestMarkerLogic::CheckTrigger(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (QuestMarkerLogic::IntersectsHitBounds(Runtime, Self, HitBounds) != 0)
	{
		if (Runtime.Field(Self, FieldId::QuestMarkerTriggered) != 0)
		{
			return true;
		}

		Runtime.SetField(Self, FieldId::QuestMarkerTriggered, 1);

		const int RoomIndex = int(AnimatedObjectLogic::GetRoomIndex(Runtime, Self));

		if (RoomIndex == 99 || RoomIndex == 100 || RoomIndex == 101)
		{
			HeroActorLogic::EnableActionFlag(
				Runtime, CombatLogic::GetPlayer(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)));
			return true;
		}
		else
		{
			return true;
		}
	}

	if (Runtime.Field(Self, FieldId::QuestMarkerTriggered) == 0)
	{
		return false;
	}

	Runtime.SetField(Self, FieldId::QuestMarkerTriggered, 0);

	const int RoomIndex = int(AnimatedObjectLogic::GetRoomIndex(Runtime, Self));

	if (RoomIndex == 99 || RoomIndex == 100 || RoomIndex == 101)
	{
		HeroActorLogic::ClearActionFlag(
			Runtime, CombatLogic::GetPlayer(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)));
		return false;
	}
	else
	{
		return false;
	}
}

void QuestMarkerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LifeState = BattleObjectLogic::GetLifeState(Runtime, Self);
	const GameValue Timer = BattleObjectLogic::GetTimer(Runtime, Self);

	if (LifeState <= 0)
	{
		return;
	}

	if (Timer <= 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb202020);
	const GameValue AdjustedIntA = IntMath::Subtract(0, X);
	const GameValue AdjustedAdjustedIntA = IntMath::Subtract(AdjustedIntA, IntMath::ShiftRight(LifeState, 1));
	const GameValue AdjustedIntB = IntMath::Subtract(0, Y);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedAdjustedIntA,
		IntMath::Subtract(AdjustedIntB, IntMath::ShiftRight(Timer, 1)),
		LifeState,
		Timer,
		0,
		360);
}

void QuestMarkerLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::DrawContent(Runtime, Self, Context, RangeMath);

	if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == -1)
	{
		return;
	}

	const GameValue RoomIndex = AnimatedObjectLogic::GetRoomIndex(Runtime, Self);

	switch (int(RoomIndex))
	{
		case -1:
		{
			return;
		}
		case 99:
		{
			if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 0)
			{
				if (ItemRewardsLogic::RewardValue(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) < 2)
				{
					return;
				}

				Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
				Behavior::WorldObjectDraw(
					Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
				return;
			}

			if (ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0) >= 26)
			{
				return;
			}

			Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
			Behavior::WorldObjectDraw(
				Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
			return;
		}
		case 100:
		{
			if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 0)
			{
				if (ItemRewardsLogic::RewardValue(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) < 0)
				{
					return;
				}

				if (ItemRewardsLogic::RewardValue(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) > 1)
				{
					return;
				}

				Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
				Behavior::WorldObjectDraw(
					Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
				return;
			}

			if (ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0) != 26)
			{
				return;
			}

			Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
			Behavior::WorldObjectDraw(
				Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
			return;
		}
		case 101:
		{
			if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 0)
			{
				if (ItemRewardsLogic::RewardValue(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) != -1)
				{
					return;
				}

				Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
				Behavior::WorldObjectDraw(
					Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
				return;
			}

			if (ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0) >= 26)
			{
				return;
			}

			Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
			Behavior::WorldObjectDraw(
				Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);
			return;
		}
		default:
		{
			if (ItemRewardsLogic::MeetsCondition(Runtime, SaveGameLogic::ReadItemRewards(Runtime), RoomIndex) != 0)
			{
				const GameValue AnimatedObjectB = Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject);
				Behavior::WorldObjectSetPosition(Runtime,
					AnimatedObjectB,
					0,
					IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Self)),
					0);
				Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
				Behavior::WorldObjectDraw(
					Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), Context, RangeMath);

				if (Runtime.Field(Self, FieldId::QuestMarkerTriggered) == 0)
				{
					return;
				}

				const GameValue AdjustedRangeMath =
					IntMath::Add(IntMath::Subtract(0, RangeMathLogic::GetX(Runtime, RangeMath)), 12);
				InterfaceSkinLogic::Draw2(Runtime,
					Context,
					AdjustedRangeMath,
					IntMath::Subtract(IntMath::Subtract(0, RangeMathLogic::GetY(Runtime, RangeMath)), 56));
				return;
			}

			if (Runtime.Field(Self, FieldId::QuestMarkerTriggered) == 0)
			{
				return;
			}

			const GameValue AdjustedRangeMath2 = IntMath::Subtract(0, RangeMathLogic::GetX(Runtime, RangeMath));
			InterfaceSkinLogic::Draw2(Runtime,
				Context,
				AdjustedRangeMath2,
				IntMath::Subtract(IntMath::Subtract(0, RangeMathLogic::GetY(Runtime, RangeMath)), 56));
			return;
		}
	}
}

void QuestMarkerLogic::InitializeQuestMarker(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text, GameValue SpawnX, GameValue, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::InitializeBattleObject(Runtime, Self, Combat, Text, SpawnX, 0, Elevation);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 20, 56, 10);
	const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, AnimatedObject, Runtime.Intern(GameMessages::StagePickerSetupLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::QuestMarkerAnimatedObject, AnimatedObject);
	Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject));
	AnimatedObjectLogic::StartAction(Runtime, Runtime.Field(Self, FieldId::QuestMarkerAnimatedObject), 1);
}

bool QuestMarkerLogic::IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetRoomIndex(Runtime, Self) == 7)
	{
		return false;
	}

	const GameValue HitBounds2 = BattleObjectLogic::CreateHitBounds(Runtime, Self);
	Runtime.SetField(HitBounds2, FieldId::BoundsX, IntMath::Subtract(Runtime.Field(HitBounds2, FieldId::BoundsX), 8));
	Runtime.SetField(
		HitBounds2, FieldId::BoundsWidth, IntMath::Add(Runtime.Field(HitBounds2, FieldId::BoundsWidth), 16));
	return HitBoundsLogic::Intersects(Runtime, HitBounds, HitBounds2);
}

void SceneObjectLogic::InitializeSceneObject(
	Engine& Runtime, GameValue Self, GameValue IncomingAimingHero, GameValue Text, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(Runtime, Self, Text, 0, 0, 0);
}

void SceneObjectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Action == 1)
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 0);
		return;
	}

	AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
}

GameValue SelectionIconLogic::CreateSelectionIcon(
	Engine& Runtime, GameValue PositionX, GameValue PositionY, GameValue IconIndex)
{
	Frame Scope(Runtime, Kind::SelectionIcon, __FUNCTION__);

	const GameValue SelectionIcon = Runtime.New(Kind::SelectionIcon);
	SelectionIconLogic::InitializeSelectionIcon(Runtime, SelectionIcon, 2, 0, PositionX, PositionY, IconIndex);
	return SelectionIcon;
}

GameValue SelectionIconLogic::CreateSelectionIcon2(
	Engine& Runtime, GameValue Text, GameValue PositionX, GameValue PositionY, GameValue IconIndex)
{
	Frame Scope(Runtime, Kind::SelectionIcon, __FUNCTION__);

	const GameValue SelectionIcon = Runtime.New(Kind::SelectionIcon);
	SelectionIconLogic::InitializeSelectionIcon(Runtime, SelectionIcon, 0, Text, PositionX, PositionY, IconIndex);
	return SelectionIcon;
}

GameValue SelectionIconLogic::CreateSelectionIcon3(
	Engine& Runtime, GameValue Text, GameValue PositionX, GameValue PositionY, GameValue IconIndex)
{
	Frame Scope(Runtime, Kind::SelectionIcon, __FUNCTION__);

	const GameValue SelectionIcon = Runtime.New(Kind::SelectionIcon);
	SelectionIconLogic::InitializeSelectionIcon(Runtime, SelectionIcon, 1, Text, PositionX, PositionY, IconIndex);
	return SelectionIcon;
}

void SelectionIconLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedRangeMath = IntMath::Subtract(0, RangeMathLogic::GetX(Runtime, RangeMath));
	const GameValue AdjustedRangeMath2 = IntMath::Subtract(0, RangeMathLogic::GetY(Runtime, RangeMath));
	const GameValue FrameOrder = Runtime.Static(Kind::SelectionIcon, Shared::SelectionIconFrameOrder);
	const GameValue AdjustedRangeMath3 = IntMath::Subtract(
		AdjustedRangeMath2, Runtime.At(FrameOrder, Runtime.Field(Self, FieldId::SelectionIconSelectedIndex)));

	if (Runtime.Field(Self, FieldId::SelectionIconIconIndex) == 2)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMissText),
			AdjustedRangeMath,
			AdjustedRangeMath3,
			3);
		return;
	}

	if ((Runtime.Field(Self, FieldId::SelectionIconIconIndex) == 1) &&
		(Runtime.Field(Self, FieldId::SelectionIconSelectedIndex) < 3))
	{
		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::SelectionIconDraw4X,
			Runtime.Field(Self, FieldId::SelectionIconLabel),
			AdjustedRangeMath,
			AdjustedRangeMath3,
			LayoutRules::SelectionIconDraw4Width);
		return;
	}

	const GameValue IconOrder = Runtime.Static(Kind::SelectionIcon, Shared::SelectionIconIconOrder);
	const GameValue IconIndexEntry = Runtime.At(IconOrder, Runtime.Field(Self, FieldId::SelectionIconIconIndex));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		IconIndexEntry,
		Runtime.Field(Self, FieldId::SelectionIconLabel),
		AdjustedRangeMath,
		AdjustedRangeMath3,
		LayoutRules::SelectionIconDraw4Width);
}

void SelectionIconLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SelectionIcon, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SelectionIcon, Shared::SelectionIconIconOrder, Runtime.LoadTable(GameTables::SelectionIconIconOrder));
	Runtime.SetStatic(
		Kind::SelectionIcon, Shared::SelectionIconFrameOrder, Runtime.LoadTable(GameTables::SelectionIconFrameOrder));
}

void SelectionIconLogic::InitializeSelectionIcon(Engine& Runtime,
	GameValue Self,
	GameValue Code,
	GameValue Text,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::InitializeWorldPosition(Runtime, Self, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::SelectionIconLabel, Text);
	Runtime.SetField(Self, FieldId::SelectionIconIconIndex, Code);
	Runtime.SetField(Self, FieldId::SelectionIconSelectedIndex, 0);

	if (Code == 1)
	{
		Runtime.SetField(Self, FieldId::SelectionIconSelectedIndex, 0);
		return;
	}

	Runtime.SetField(Self, FieldId::SelectionIconSelectedIndex, 3);
}

void SelectionIconLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::SelectionIconSelectedIndex,
		IntMath::Add(Runtime.Field(Self, FieldId::SelectionIconSelectedIndex), 1));
	const GameValue SelectedIndex = Runtime.Field(Self, FieldId::SelectionIconSelectedIndex);

	if (SelectedIndex < Runtime.Length(Runtime.Static(Kind::SelectionIcon, Shared::SelectionIconFrameOrder)))
	{
		return;
	}

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void WorldObjectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::WorldObjectActive) == 0)
	{
		return;
	}

	const GameValue X = Runtime.Field(Self, FieldId::WorldObjectX);
	const GameValue VerticalOffset = Runtime.Field(Self, FieldId::WorldObjectVerticalOffset);
	const GameValue AdjustedVerticalOffset = IntMath::Add(VerticalOffset, Runtime.Field(Self, FieldId::WorldObjectY));
	DrawingContextLogic::Translate(Runtime, Context, X, AdjustedVerticalOffset);
	Behavior::WorldObjectDrawContent(Runtime, Self, Context, RangeMath);
	const GameValue AdjustedX = IntMath::Subtract(0, X);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedX, IntMath::Subtract(0, AdjustedVerticalOffset));
}

void WorldObjectLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue IncomingRangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue WorldObjectLogic::GetVerticalOffset(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectVerticalOffset);
}

GameValue WorldObjectLogic::GetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectX);
}

GameValue WorldObjectLogic::GetX2(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectX);
}

GameValue WorldObjectLogic::GetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectY);
}

GameValue WorldObjectLogic::GetY2(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectY);
}

void WorldObjectLogic::InitializeWorldObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::WorldObjectActive, 1);
}

void WorldObjectLogic::InitializeWorldPosition(
	Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::WorldObjectActive, 1);
	Runtime.SetField(Self, FieldId::WorldObjectX, WorldX);
	Runtime.SetField(Self, FieldId::WorldObjectVerticalOffset, Elevation);
	Runtime.SetField(Self, FieldId::WorldObjectY, WorldY);
}

bool WorldObjectLogic::IsActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldObjectActive);
}

void WorldObjectLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void WorldObjectLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void WorldObjectLogic::SetActive(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::WorldObjectActive, Enabled);

	if (Enabled != 0)
	{
		return;
	}

	Behavior::WorldObjectOnDetach(Runtime, Self);
}

void WorldObjectLogic::SetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue Elevation, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::WorldObjectX, Position);
	Runtime.SetField(Self, FieldId::WorldObjectVerticalOffset, Elevation);
	Runtime.SetField(Self, FieldId::WorldObjectY, WorldY);
}

void WorldObjectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void WorldObjectLogic::Translate(
	Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue Elevation, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue WorldObjectX = IntMath::Add(Runtime.Field(Self, FieldId::WorldObjectX), OffsetX);
	const GameValue VerticalOffset = IntMath::Add(Runtime.Field(Self, FieldId::WorldObjectVerticalOffset), Elevation);
	Behavior::WorldObjectSetPosition(
		Runtime, Self, WorldObjectX, VerticalOffset, IntMath::Add(Runtime.Field(Self, FieldId::WorldObjectY), OffsetY));
}
