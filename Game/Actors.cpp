#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ActorGroupLogic::ClearObjects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::ActorGroupObjects));
}

void ActorGroupLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue VectorSize = Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects));

	if (Runtime.Field(Self, FieldId::ActorGroupEnabled) != 0)
	{
		Runtime.SetField(Self, FieldId::ActorGroupEnabled, 0);

		if (VectorSize >= 2)
		{
			for (GameValue Index = 0; Index < VectorSize; Index = IntMath::Add(Index, 1))
			{
				for (GameValue Index2 = IntMath::Add(Index, 1); Index2 < VectorSize; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue ElementAtVectorA = ActorGroupLogic::ObjectAt(Runtime, Self, Index);
					const GameValue ElementAtVectorA2 = ActorGroupLogic::ObjectAt(Runtime, Self, Index2);
					const GameValue Y = WorldObjectLogic::GetY2(Runtime, ElementAtVectorA);

					if (Y > WorldObjectLogic::GetY2(Runtime, ElementAtVectorA2))
					{
						Runtime.SetElement(Runtime.Field(Self, FieldId::ActorGroupObjects), ElementAtVectorA2, Index);
						Runtime.SetElement(Runtime.Field(Self, FieldId::ActorGroupObjects), ElementAtVectorA, Index2);
					}
				}
			}
		}
	}

	for (GameValue Index3 = 0; Index3 < VectorSize; Index3 = IntMath::Add(Index3, 1))
	{
		Behavior::WorldObjectDraw(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, Index3), Context, RangeMath);
	}
}

void ActorGroupLogic::Enable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorGroupEnabled, 1);
}

GameValue ActorGroupLogic::FilterActors(Engine& Runtime, GameValue Self, GameValue ActorGroup, GameValue ActorFilter)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;

	while (true)
	{
		if (Index < Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects)))
		{
			const GameValue ElementAtVectorA = ActorGroupLogic::ObjectAt(Runtime, Self, Index);

			if (Behavior::ActorFilterMatches(Runtime, ActorFilter, ElementAtVectorA) != 0)
			{
				static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroup, ElementAtVectorA));
			}

			Index = IntMath::Add(Index, 1);
		}
		else
		{
			break;
		}
	}

	return ActorGroup;
}

void ActorGroupLogic::InitializeActorGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::InitializeWorldObject(Runtime, Self);
	Runtime.SetField(Self, FieldId::ActorGroupEnabled, 0);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 16);
	Runtime.SetField(Self, FieldId::ActorGroupObjects, Collection);
}

GameValue ActorGroupLogic::ObjectAt(Engine& Runtime, GameValue Self, GameValue ObjectIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollectionItem = Runtime.At(Runtime.Field(Self, FieldId::ActorGroupObjects), ObjectIndex);
	Runtime.Check(CollectionItem, Kind::WorldObject);
	return CollectionItem;
}

GameValue ActorGroupLogic::ObjectCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects));
}

void ActorGroupLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue VectorAIndex = 0; VectorAIndex < Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects));
		VectorAIndex = IntMath::Add(VectorAIndex, 1))
	{
		Behavior::WorldObjectOnAttach(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, VectorAIndex));
	}
}

void ActorGroupLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue VectorAIndex = 0; VectorAIndex < Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects));
		VectorAIndex = IntMath::Add(VectorAIndex, 1))
	{
		if (WorldObjectLogic::IsActive(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, VectorAIndex)) != 0)
		{
			Behavior::WorldObjectOnDetach(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, VectorAIndex));
		}
	}

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::ActorGroupObjects));
}

GameValue ActorGroupLogic::SelectWorldObject(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(Runtime.Field(Self, FieldId::ActorGroupObjects), WorldObject);
	Behavior::WorldObjectOnAttach(Runtime, WorldObject);
	Runtime.SetField(Self, FieldId::ActorGroupEnabled, 1);
	return WorldObject;
}

void ActorGroupLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue VectorAIndex = 0; VectorAIndex < Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects));
		VectorAIndex = IntMath::Add(VectorAIndex, 1))
	{
		if (WorldObjectLogic::IsActive(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, VectorAIndex)) == 0)
		{
			Behavior::WorldObjectOnDetach(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, VectorAIndex));
			Runtime.RemoveElementAt(Runtime.Field(Self, FieldId::ActorGroupObjects), VectorAIndex);
			VectorAIndex = IntMath::Add(VectorAIndex, -1);
		}
	}

	GameValue Index = 0;

	while (true)
	{
		if (Index >= Runtime.Length(Runtime.Field(Self, FieldId::ActorGroupObjects)))
		{
			break;
		}
		else
		{
			Behavior::WorldObjectTick(Runtime, ActorGroupLogic::ObjectAt(Runtime, Self, Index));
			Index = IntMath::Add(Index, 1);
		}
	}
}

GameValue BattleEffectLogic::GetEffectValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleEffectEffectValue);
}

GameValue BattleEffectLogic::GetFrameTextAt(Engine& Runtime, GameValue GetFrameTextAtCode)
{
	Frame Scope(Runtime, Kind::BattleEffect, __FUNCTION__);

	return Runtime.At(Runtime.Static(Kind::BattleEffect, Shared::BattleEffectFrameTexts), GetFrameTextAtCode);
}

GameValue BattleEffectLogic::GetHitMode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleEffectHitMode);
}

void BattleEffectLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleEffect, __FUNCTION__);

	Runtime.SetStatic(
		Kind::BattleEffect, Shared::BattleEffectFrameTexts, Runtime.LoadTable(GameTables::BattleEffectFrameTexts));
}

void BattleEffectLogic::InitializeBattleEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue EffectType,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleEffectLogic::InitializeBattleEffectByType(Runtime, Self, Combat, EffectType, SpawnX, Elevation, SpawnY, 0, 0);
}

void BattleEffectLogic::InitializeBattleEffectByType(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue BattleEffectType,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction,
	GameValue DurationTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::InitializeBattleObject(Runtime,
		Self,
		Combat,
		Runtime.At(Runtime.Static(Kind::BattleEffect, Shared::BattleEffectFrameTexts), BattleEffectType),
		SpawnX,
		Elevation,
		SpawnY);
	Runtime.SetField(Self, FieldId::BattleEffectEffectValue, 0);
	Runtime.SetField(Self, FieldId::BattleEffectHitMode, BattleEffectType);
	AnimatedObjectLogic::StartAction(Runtime, Self, Direction);
	Behavior::BattleObjectSetFacing(Runtime, Self, DurationTicks);
}

void BattleEffectLogic::InitializeDefaultBattleEffect(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleEffectLogic::InitializeBattleEffectByType(Runtime, Self, Combat, 7, SpawnX, Elevation, SpawnY, 1, 0);
}

void BattleEffectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleEffectEffectValue) == -1)
	{
		AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
		return;
	}

	if (Runtime.Field(Self, FieldId::BattleEffectEffectValue) > 0)
	{
		Runtime.SetField(Self,
			FieldId::BattleEffectEffectValue,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleEffectEffectValue), 1));
		AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
		return;
	}

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void BattleEffectLogic::SetEffectValue(Engine& Runtime, GameValue Self, GameValue IntB)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleEffectEffectValue, IntB);
}

GameValue CombatActorLogic::ActorDefinitionIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorDefinitions);
		return Runtime.At(Instance, Runtime.Field(Self, FieldId::CombatActorActorIndex));
	}

	return Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) != 0;
}

GameValue CombatActorLogic::ActorHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorHeights);
	return Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self));
}

GameValue CombatActorLogic::ActorWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorWidths);
	return Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self));
}

void CombatActorLogic::AimAtPosition(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX = IntMath::Add(X,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::CombatActorAimAtPositionMinimum, RandomRules::CombatActorAimAtPositionMaximum));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue SceneEffect = Runtime.New(Kind::SceneEffect);
	SceneEffectLogic::InitializeSceneEffect(
		Runtime, SceneEffect, Self, AdjustedX, 0, Y, 20, BattleObjectLogic::ScaleAttack(Runtime, Self, TargetX));
	BattleObjectLogic::SetDelayTicks(Runtime, SceneEffect, TargetY);
	BattleObjectLogic::SetHeading(Runtime, SceneEffect, TargetY);
	CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), SceneEffect);
}

void CombatActorLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	if (BattleUnitLogic::CheckEffectTimers(Runtime, Self) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0 &&
		CombatActorLogic::HasSpecialName(Runtime, Self) == 0)
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 3);
		return;
	}

	if (TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::CombatActorAttackPercent)
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 4);
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 3);
}

GameValue CombatActorLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ActorOwnerLogic::AttackPower(Runtime, Self);
}

bool CombatActorLogic::CanReceiveEffects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool CombatActorLogic::CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 3:
		{
			if ((CombatActorLogic::HasSpecialName(Runtime, Self) == 0) &&
				(Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0))
			{
				return AnimatedObjectLogic::GetAction(Runtime, Self) != 3;
			}

			if (AnimatedObjectLogic::GetAction(Runtime, Self) == 2)
			{
				return false;
			}

			return AnimatedObjectLogic::GetAction(Runtime, Self) != 3;
		}
		default:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
	}
}

GameValue CombatActorLogic::CollectTargets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::CollectOpponents(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
}

GameValue CombatActorLogic::CreateCombatActor(Engine& Runtime,
	GameValue Combat,
	GameValue Index,
	GameValue EnemyIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Kind::CombatActor, __FUNCTION__);

	switch (int(Index))
	{
		case 39:
		{
			const GameValue StatusActor = Runtime.New(Kind::StatusActor);
			StatusActorLogic::InitializeStatusActor(
				Runtime, StatusActor, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return StatusActor;
		}
		case 40:
		{
			const GameValue TrackingActor = Runtime.New(Kind::TrackingActor);
			TrackingActorLogic::InitializeTrackingActor(
				Runtime, TrackingActor, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return TrackingActor;
		}
		case 41:
		{
			const GameValue AttachedEnemy = Runtime.New(Kind::AttachedEnemy);
			AttachedEnemyLogic::InitializeAttachedEnemy(
				Runtime, AttachedEnemy, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return AttachedEnemy;
		}
		case 42:
		{
			const GameValue HitActor = Runtime.New(Kind::HitActor);
			HitActorLogic::InitializeHitActor(Runtime, HitActor, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return HitActor;
		}
		case 43:
		{
			const GameValue ActorFollower = Runtime.New(Kind::ActorFollower);
			ActorFollowerLogic::InitializeActorFollower(
				Runtime, ActorFollower, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return ActorFollower;
		}
		case 44:
		{
			const GameValue MovingActor = Runtime.New(Kind::MovingActor);
			MovingActorLogic::InitializeMovingActor(
				Runtime, MovingActor, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return MovingActor;
		}
		case 45:
		{
			const GameValue DamageActor = Runtime.New(Kind::DamageActor);
			DamageActorLogic::InitializeDamageActor(
				Runtime, DamageActor, Combat, EnemyIndex, SpawnX, Elevation, SpawnY);
			return DamageActor;
		}
		default:
		{
			if (Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
							   FieldId::GameTextActorDefinitions),
					Index) == 2)
			{
				const GameValue EnemyActor = Runtime.New(Kind::EnemyActor);
				EnemyActorLogic::InitializeEnemyActor(
					Runtime, EnemyActor, Combat, Index, EnemyIndex, SpawnX, Elevation, SpawnY);
				return EnemyActor;
			}

			const GameValue CombatActor = Runtime.New(Kind::CombatActor);
			CombatActorLogic::InitializeCombatActor(
				Runtime, CombatActor, Combat, Index, EnemyIndex, SpawnX, Elevation, SpawnY);
			return CombatActor;
		}
	}
}

GameValue CombatActorLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ActorOwnerLogic::DefensePower(Runtime, Self);
}

GameValue CombatActorLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorNames);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::CombatActorActorIndex));
}

void CombatActorLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::Draw4(Runtime, Self, Context, RangeMath);

	if ((CombatActorLogic::HasSpecialName(Runtime, Self) == 0) &&
		(Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0))
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::CombatActorAnimatedObject) == 0)
	{
		const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
		AnimatedObjectLogic::InitializeAnimatedObject(
			Runtime, AnimatedObject, Runtime.Intern(GameMessages::CombatActorDrawLabel), 0, 0, 0);
		Runtime.SetField(Self, FieldId::CombatActorAnimatedObject, AnimatedObject);
		Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject));
		Behavior::WorldObjectSetActive(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject), 1);
	}

	if (Runtime.Field(Self, FieldId::CombatActorAnimatedObject) == 0)
	{
		return;
	}

	const GameValue AnimatedObjectB = Runtime.Field(Self, FieldId::CombatActorAnimatedObject);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	Behavior::WorldObjectSetPosition(Runtime, AnimatedObjectB, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
	Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject));
	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject), Context, RangeMath);
}

void CombatActorLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);

	if (Runtime.Field(Self, FieldId::CombatActorTextPainter) == 0)
	{
		return;
	}

	TextPainterLogic::Draw(Runtime, Runtime.Field(Self, FieldId::CombatActorTextPainter), Context, RangeMath);
}

GameValue CombatActorLogic::FindReplacementTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollectOpponents =
		CombatLogic::CollectOpponents(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
	const GameValue RandomBelow =
		Runtime.At(CollectOpponents, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(CollectOpponents)));
	Runtime.Check(RandomBelow, Kind::BattleUnit);
	return RandomBelow;
}

GameValue CombatActorLogic::FindTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CollectOpponents =
		CombatLogic::CollectOpponents(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
	GameValue FindTargetResult = 0;

	if (Runtime.Length(CollectOpponents) > 0)
	{
		const GameValue VectorFirstElement = Runtime.FirstElement(CollectOpponents);
		Runtime.Check(VectorFirstElement, Kind::BattleUnit);
		FindTargetResult = VectorFirstElement;

		for (GameValue Index = 1; Index < Runtime.Length(CollectOpponents); Index = IntMath::Add(Index, 1))
		{
			const GameValue CollectOpponentEntry = Runtime.At(CollectOpponents, Index);
			Runtime.Check(CollectOpponentEntry, Kind::BattleUnit);

			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue AbsoluteValue = TextLayoutLogic::AbsoluteValue(
				Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, FindTargetResult)));
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);

			if (AbsoluteValue > TextLayoutLogic::AbsoluteValue(Runtime,
									IntMath::Subtract(X2, WorldObjectLogic::GetX2(Runtime, CollectOpponentEntry))))
			{
				FindTargetResult = CollectOpponentEntry;
			}
		}
	}

	return FindTargetResult;
}

GameValue CombatActorLogic::FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::FindOpponentsInBounds(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), HitBounds);
}

GameValue CombatActorLogic::GetActorIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatActorActorIndex);
}

GameValue CombatActorLogic::GetPortraitIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatActorPortraitIndex);
}

GameValue CombatActorLogic::GetSpawnData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatActorSpawnData);
}

bool CombatActorLogic::HasSpecialName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorDefinitions);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::CombatActorActorIndex)) >= 2;
}

GameValue CombatActorLogic::HitReactionTicks(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextHitReactionRanges);
	const GameValue ActorDefinitionIndex =
		Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 0);
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextHitReactionRanges);
	return TextLayoutLogic::RandomInRange(Runtime,
		ActorDefinitionIndex,
		Runtime.At(Runtime.At(Instance2, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 1));
}

void CombatActorLogic::InitializeCombatActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Index,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::InitializeActorOwner(Runtime,
		Self,
		Combat,
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorLabels),
			Index),
		Elevation,
		SpawnY,
		Facing);
	Runtime.SetField(Self, FieldId::CombatActorActorIndex, int8_t(Index));
	BattleUnitLogic::SetHorizontalValue(Runtime, Self, 2);
	BattleUnitLogic::SetVerticalValue(Runtime, Self, 1);
	const GameValue ScaledIndex = IntMath::ShiftLeft(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorGrowthValues),
			Index),
		1);
	BattleObjectLogic::SetHitExtents(Runtime,
		Self,
		ScaledIndex,
		64,
		IntMath::ShiftLeft(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextActorLimits),
							   Index),
			1));
	ActorOwnerLogic::OnDamage(Runtime, Self, 0);

	if (Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorDefinitions),
			Index) >= 2)
	{
		BattleObjectLogic::SetDamageType(Runtime, Self, 1);
	}
	else
	{
		BattleObjectLogic::SetDamageType(Runtime, Self, 0);
	}

	CombatActorLogic::OnStateChange(Runtime, Self, SpawnX);
}

bool CombatActorLogic::IsAlternateDefinition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CombatActorAlternateDefinition);
}

bool CombatActorLogic::IsBasicAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0)
	{
		return true;
	}

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			return true;
		}
		case 1:
		{
			return true;
		}
		case 2:
		{
			return true;
		}
		default:
		{
			return false;
		}
	}
}

bool CombatActorLogic::IsStandardActor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0;
}

GameValue CombatActorLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) != 0)
	{
		return IntMath::Multiply(ActorOwnerLogic::MaxHealth(Runtime, Self), 3);
	}

	return ActorOwnerLogic::MaxHealth(Runtime, Self);
}

void CombatActorLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnAttach(Runtime, Self);
	const GameValue TextPainter = Runtime.New(Kind::TextPainter);
	TextPainterLogic::InitializeTextPainter(Runtime, TextPainter);
	Runtime.SetField(Self, FieldId::CombatActorTextPainter, TextPainter);
}

void CombatActorLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnDetach(Runtime, Self);

	if (Runtime.Field(Self, FieldId::CombatActorAnimatedObject) != 0)
	{
		Behavior::WorldObjectSetActive(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject), 0);
		Behavior::AnimatedObjectOnDetach(Runtime, Runtime.Field(Self, FieldId::CombatActorAnimatedObject));
		Runtime.SetField(Self, FieldId::CombatActorAnimatedObject, 0);
	}

	if (Runtime.Field(Self, FieldId::CombatActorTextPainter) == 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::CombatActorTextPainter, 0);
}

void CombatActorLogic::OnEffectHit(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleEffect, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::StartMovement(Runtime,
		BattleUnit,
		4,
		BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
}

void CombatActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActorIndex = int(Runtime.Field(Self, FieldId::CombatActorActorIndex));

	if (ActorIndex == 3 || ActorIndex == 4 || ActorIndex == 5 || ActorIndex == 23 || ActorIndex == 26)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex == 2)
				{
					BattleUnitLogic::SetVelocity(Runtime,
						Self,
						CombatRules::CombatActorOnFrameChangedSpeedX,
						BattleObjectLogic::FacingAngle(Runtime, Self));
					return;
				}

				if (FrameIndex != 3)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-15,
					-66,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidth,
					CombatRules::CombatActorOnFrameChangedHitHeight,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -11, -68);
					Runtime.SetField(Self, FieldId::CombatActorAnimationStep, 3);
					return;
				}

				if (FrameIndex == 2)
				{
					BattleUnitLogic::SetVelocity(Runtime,
						Self,
						CombatRules::CombatActorOnFrameChangedSpeedX,
						BattleObjectLogic::FacingAngle(Runtime, Self));
					return;
				}

				if (FrameIndex != 3)
				{
					if (FrameIndex != 7)
					{
						return;
					}

					if (Runtime.Field(Self, FieldId::CombatActorAnimationStep) <= 0)
					{
						return;
					}

					AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
					return;
				}

				Runtime.SetField(Self,
					FieldId::CombatActorAnimationStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatActorAnimationStep), 1));
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-15,
					-66,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidth,
					CombatRules::CombatActorOnFrameChangedHitHeight,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			default:
			{
				return;
			}
		}
	}
	else if (ActorIndex == 6 || ActorIndex == 7 || ActorIndex == 8 || ActorIndex == 21 || ActorIndex == 25 ||
		ActorIndex == 33)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 2)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					17,
					-36,
					-4,
					CombatRules::CombatActorOnFrameChangedHitWidthStep3,
					CombatRules::CombatActorOnFrameChangedHitHeightStep3,
					8);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 2 ? -58 : 58;
				const GameValue AdjustedX = IntMath::Add(X, FacingOffset);
				const GameValue AdjustedX2 = IntMath::Add(AdjustedX,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimum,
						RandomRules::CombatActorOnFrameChangedMaximum));
				const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), 25);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				const GameValue Index = IntMath::Add(Y,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimumStep2,
						RandomRules::CombatActorOnFrameChangedMaximumStep2));
				const GameValue LinkedModifier = Runtime.New(Kind::LinkedModifier);
				LinkedModifierLogic::InitializeLinkedModifier(Runtime,
					LinkedModifier,
					Self,
					AdjustedX2,
					Difference,
					Index,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower));
				LinkedModifierLogic::StartEffect(Runtime, LinkedModifier, 8);
				Behavior::BattleObjectSetFacing(Runtime, LinkedModifier, AnimatedObjectLogic::GetFacing(Runtime, Self));
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), LinkedModifier);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -34, -63);
					Runtime.SetField(Self, FieldId::CombatActorAnimationStep, 3);
					return;
				}

				if (FrameIndex != 3)
				{
					if (FrameIndex != 5)
					{
						return;
					}

					if (Runtime.Field(Self, FieldId::CombatActorAnimationStep) <= 0)
					{
						return;
					}

					AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
					return;
				}

				Runtime.SetField(Self,
					FieldId::CombatActorAnimationStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatActorAnimationStep), 1));

				if (ActorOwnerLogic::GetTarget(Runtime, Self) != 0 &&
					Behavior::BattleObjectHealth(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) > 0)
				{
					const GameValue X = WorldObjectLogic::GetX2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));

					if (WorldObjectLogic::GetX2(Runtime, Self) != X)
					{
						if (WorldObjectLogic::GetX2(Runtime, Self) > X)
						{
							BattleObjectLogic::ChangeFacing(Runtime, Self, 2);
						}
						else
						{
							BattleObjectLogic::ChangeFacing(Runtime, Self, 0);
						}
					}
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					17,
					-36,
					-4,
					CombatRules::CombatActorOnFrameChangedHitWidthStep3,
					CombatRules::CombatActorOnFrameChangedHitHeightStep3,
					8);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 2 ? -58 : 58;
				const GameValue AdjustedX = IntMath::Add(X2, FacingOffset);
				const GameValue AdjustedX2 = IntMath::Add(AdjustedX,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimum,
						RandomRules::CombatActorOnFrameChangedMaximum));
				const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), 25);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				const GameValue Index = IntMath::Add(Y,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimumStep2,
						RandomRules::CombatActorOnFrameChangedMaximumStep2));
				const GameValue LinkedModifier = Runtime.New(Kind::LinkedModifier);
				LinkedModifierLogic::InitializeLinkedModifier(Runtime,
					LinkedModifier,
					Self,
					AdjustedX2,
					Difference,
					Index,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower));
				LinkedModifierLogic::StartEffect(Runtime, LinkedModifier, 8);
				Behavior::BattleObjectSetFacing(Runtime, LinkedModifier, AnimatedObjectLogic::GetFacing(Runtime, Self));
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), LinkedModifier);
				return;
			}
			default:
			{
				return;
			}
		}
	}
	else if (ActorIndex == 9 || ActorIndex == 10 || ActorIndex == 11 || ActorIndex == 27 || ActorIndex == 30 ||
		ActorIndex == 35)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 4)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					11,
					-47,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidthStep4,
					CombatRules::CombatActorOnFrameChangedHitHeightStep4,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -16, -42);
					Runtime.SetField(Self, FieldId::CombatActorAnimationStep, 3);
					return;
				}

				if (FrameIndex != 8)
				{
					if (FrameIndex != 9)
					{
						return;
					}

					if (Runtime.Field(Self, FieldId::CombatActorAnimationStep) <= 0)
					{
						return;
					}

					AnimatedObjectLogic::SetFrame(Runtime, Self, 4);
					return;
				}

				Runtime.SetField(Self,
					FieldId::CombatActorAnimationStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatActorAnimationStep), 1));
				const GameValue Target = CombatActorLogic::FindTarget(Runtime, Self);

				const GameValue X = WorldObjectLogic::GetX2(Runtime, Target);
				const GameValue AdjustedX = IntMath::Add(X,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimum,
						RandomRules::CombatActorOnFrameChangedMaximum));
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Target);
				const GameValue Index = IntMath::Add(Y,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CombatActorOnFrameChangedMinimumStep2,
						RandomRules::CombatActorOnFrameChangedMaximumStep2));
				const GameValue EffectPulse = Runtime.New(Kind::EffectPulse);
				EffectPulseLogic::InitializeEffectPulse(Runtime,
					EffectPulse,
					Self,
					AdjustedX,
					0,
					Index,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower));
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), EffectPulse);
				return;
			}
			default:
			{
				return;
			}
		}
	}
	else if (ActorIndex == 12 || ActorIndex == 13 || ActorIndex == 14 || ActorIndex == 31 || ActorIndex == 36 ||
		ActorIndex == 38)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 2)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					23,
					-64,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidthStep5,
					CombatRules::CombatActorOnFrameChangedHitHeightStep5,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -4, -70);
					return;
				}

				if (FrameIndex != 2)
				{
					return;
				}

				GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

				for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
				{
					const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 32 : -32;
					X = IntMath::Add(X, FacingOffset);
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index, 2);
					const GameValue ScreenPulse = Runtime.New(Kind::ScreenPulse);
					const GameValue AdjustedY = IntMath::Subtract(Y, 16);
					ScreenPulseLogic::InitializeScreenPulse(
						Runtime, ScreenPulse, Self, X, 0, AdjustedY, ActorOwnerLogic::AttackPower(Runtime, Self));
					BattleObjectLogic::SetHeading(Runtime, ScreenPulse, ScaledIndex);
					BattleObjectLogic::SetDelayTicks(Runtime, ScreenPulse, ScaledIndex);
					CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ScreenPulse);
					const GameValue ScreenPulse2 = Runtime.New(Kind::ScreenPulse);
					const GameValue AdjustedY2 = IntMath::Add(Y, 16);
					ScreenPulseLogic::InitializeScreenPulse(
						Runtime, ScreenPulse2, Self, X, 0, AdjustedY2, ActorOwnerLogic::AttackPower(Runtime, Self));
					BattleObjectLogic::SetHeading(Runtime, ScreenPulse2, ScaledIndex);
					BattleObjectLogic::SetDelayTicks(Runtime, ScreenPulse2, ScaledIndex);
					CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ScreenPulse2);
				}

				return;
			}
			default:
			{
				return;
			}
		}
	}
	else if (ActorIndex == 15 || ActorIndex == 16 || ActorIndex == 17 || ActorIndex == 29 || ActorIndex == 34 ||
		ActorIndex == 37)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 3)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-11,
					-124,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidthStep6,
					CombatRules::CombatActorOnFrameChangedHitHeightStep6,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -10, -86);
					return;
				}

				if (FrameIndex != 3)
				{
					return;
				}

				const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
				const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffect(
					Runtime, BattleEffect, Combat2, 31, X, 0, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
				CombatLogic::AddActor(Runtime, Combat, BattleEffect);
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::CombatActorOnFrameChangedAmplitude,
					CombatRules::CombatActorOnFrameChangedDurationTicks);
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-44,
					-70,
					-24,
					CombatRules::CombatActorOnFrameChangedHitWidthStep7,
					CombatRules::CombatActorOnFrameChangedHitHeightStep7,
					48);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(
						Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPowerStep2),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep8);
				return;
			}
			default:
			{
				return;
			}
		}
	}
	else if (ActorIndex == 18 || ActorIndex == 19 || ActorIndex == 20 || ActorIndex == 28 || ActorIndex == 32)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 2)
				{
					return;
				}

				const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 40 : -40;
				WorldObjectLogic::Translate(Runtime, Self, FacingOffset, 0, 0);
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::CombatActorOnFrameChangedSpeedXStep2,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-32,
					-47,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidthStep8,
					CombatRules::CombatActorOnFrameChangedHitHeightStep9,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, 5, -16);
					Runtime.SetField(Self, FieldId::CombatActorAnimationStep, 2);
					return;
				}

				if (FrameIndex != 2)
				{
					if (FrameIndex != 7)
					{
						return;
					}

					if (Runtime.Field(Self, FieldId::CombatActorAnimationStep) <= 0)
					{
						return;
					}

					const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 2 : 0;
					Behavior::BattleObjectSetFacing(Runtime, Self, FacingOffset);
					AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
					return;
				}

				BattleUnitLogic::ClearHitState(Runtime, Self);
				Runtime.SetField(Self,
					FieldId::CombatActorAnimationStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::CombatActorAnimationStep), 1));
				const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 64 : -64;
				WorldObjectLogic::Translate(Runtime, Self, Facing, 0, 0);
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::CombatActorOnFrameChangedSpeedXStep3,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-32,
					-48,
					-8,
					CombatRules::CombatActorOnFrameChangedHitWidthStep9,
					CombatRules::CombatActorOnFrameChangedHitHeightStep10,
					16);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			default:
			{
				return;
			}
		}
	}
	else
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 3:
			{
				if (FrameIndex != 4)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					2,
					-46,
					-6,
					CombatRules::CombatActorOnFrameChangedHitWidthStep10,
					CombatRules::CombatActorOnFrameChangedHitHeightStep11,
					12);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CombatActorOnFrameChangedAttackPower),
					CombatRules::CombatActorOnFrameChangedHitWidthStep2,
					CombatRules::CombatActorOnFrameChangedHitHeightStep2);
				return;
			}
			case 4:
			{
				if (FrameIndex == 1)
				{
					CombatActorLogic::SetTargetOffset(Runtime, Self, -16, -41);
					return;
				}

				if (FrameIndex != 4)
				{
					return;
				}

				CombatActorLogic::AimAtPosition(Runtime, Self, 100, 0);
				return;
			}
			default:
			{
				return;
			}
		}
	}
}

void CombatActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActorIndex = int(Runtime.Field(Self, FieldId::CombatActorActorIndex));

	if (ActorIndex == 3 || ActorIndex == 4 || ActorIndex == 5 || ActorIndex == 23 || ActorIndex == 26)
	{
		if (AnimatedObjectLogic::GetAction(Runtime, Self) == 4)
		{
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				8,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			return;
		}

		BattleUnitLogic::StartMovement(Runtime,
			Target,
			4,
			BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
		return;
	}
	else
	{
		BattleUnitLogic::StartMovement(Runtime,
			Target,
			4,
			BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
		return;
	}
}

void CombatActorLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::OnStateChange(Runtime, Self, StateIndex);
	GameValue StateIndex2 = StateIndex;
	const GameValue ActorIndex = Runtime.Field(Self, FieldId::CombatActorActorIndex);

	if (StateIndex <= 0)
	{
		StateIndex2 = 1;
	}

	if (StateIndex2 > 180)
	{
		StateIndex2 = 180;
	}

	const GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStates),
			ActorIndex),
		0);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateValues);
	ActorOwnerLogic::SetStateModifier(Runtime,
		Self,
		TextLayoutLogic::ScaleRatio(
			Runtime, InstanceEntry, 100, Runtime.At(Runtime.At(Instance, IntMath::Subtract(StateIndex2, 1)), 0)));
	GameValue StateIndex3 = StateIndex;
	const GameValue ActorIndex2 = Runtime.Field(Self, FieldId::CombatActorActorIndex);

	if (StateIndex <= 0)
	{
		StateIndex3 = 1;
	}

	if (StateIndex3 > 180)
	{
		StateIndex3 = 180;
	}

	const GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStates),
			ActorIndex2),
		1);
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateValues);
	ActorOwnerLogic::SetAttackPower(Runtime,
		Self,
		TextLayoutLogic::ScaleRatio(
			Runtime, InstanceEntry2, 100, Runtime.At(Runtime.At(Instance2, IntMath::Subtract(StateIndex3, 1)), 1)));
	GameValue StateIndex4 = StateIndex;
	const GameValue ActorIndex3 = Runtime.Field(Self, FieldId::CombatActorActorIndex);

	if (StateIndex <= 0)
	{
		StateIndex4 = 1;
	}

	if (StateIndex4 > 180)
	{
		StateIndex4 = 180;
	}

	const GameValue InstanceEntry3 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStates),
			ActorIndex3),
		2);
	const GameValue Instance3 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateValues);
	ActorOwnerLogic::SetDefensePower(Runtime,
		Self,
		TextLayoutLogic::ScaleRatio(
			Runtime, InstanceEntry3, 100, Runtime.At(Runtime.At(Instance3, IntMath::Subtract(StateIndex4, 1)), 2)));
	ActorOwnerLogic::AdvanceTimers(Runtime, Self);
	BattleUnitLogic::RestoreHealth(Runtime, Self);
}

bool CombatActorLogic::Overlaps(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Evasion = Behavior::BattleObjectEvasion(Runtime, BattleObject);
	const GameValue AdjustedSelf =
		IntMath::Subtract(IntMath::Add(Behavior::BattleObjectAccuracy(Runtime, Self), 100), Evasion);
	return TextLayoutLogic::RandomBelow(Runtime, 100) < AdjustedSelf;
}

GameValue CombatActorLogic::PrimaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorActionChances);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 0);
}

void CombatActorLogic::RefreshStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::CombatActorPortraitIndex, ActorOwnerLogic::GetHealth(Runtime, Self));
}

void CombatActorLogic::ResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	Behavior::CombatOnActorChanged(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
}

GameValue CombatActorLogic::SecondaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorActionChances);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 1);
}

void CombatActorLogic::SetActive(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::SetActive(Runtime, Self, Enabled);

	if (Enabled != 0)
	{
		return;
	}

	Behavior::CombatOnActorRemoved(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
}

void CombatActorLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::CombatActorPortraitIndex, ActorOwnerLogic::GetHealth(Runtime, Self));
	ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
}

void CombatActorLogic::SetSpawnData(Engine& Runtime, GameValue Self, GameValue SetSpawnDataData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::CombatActorSpawnData, SetSpawnDataData);
}

void CombatActorLogic::SetTargetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatActorTextPainter) == 0)
	{
		return;
	}

	const GameValue TextPainterG = Runtime.Field(Self, FieldId::CombatActorTextPainter);
	const GameValue Facing =
		AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? OffsetX : IntMath::Subtract(0, OffsetX);
	TextPainterLogic::SetPosition(Runtime, TextPainterG, Facing, OffsetY);
}

void CombatActorLogic::StartDefeat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnitLogic::HasStateFlag(Runtime, Self) != 0)
	{
		return;
	}

	BattleUnitLogic::StartDefeat(Runtime, Self);
	Behavior::CombatRemoveEnemyReference(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
	Behavior::CombatAwardDrops(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
}

GameValue CombatActorLogic::TargetRangeX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorTargetRanges);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 0);
}

GameValue CombatActorLogic::TargetRangeY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorTargetRanges);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 1);
}

void CombatActorLogic::UpdateHitReaction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) != 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::CombatActorAlternateDefinition, 1);
	BattleUnitLogic::RestoreHealth(Runtime, Self);
}

bool CombatActorLogic::UsesStandardDefinition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0;
}

bool CombatActorLogic::UsesStandardRules(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, Self) != 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::CombatActorAlternateDefinition) == 0;
}

GameValue CombatActorLogic::VerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorRanges);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 1);
}

GameValue CombatActorLogic::VerticalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorRanges);
	return Runtime.At(Runtime.At(Instance, CombatActorLogic::ActorDefinitionIndex(Runtime, Self)), 0);
}

void HeroActorLogic::AddEffect(
	Engine& Runtime, GameValue Self, GameValue EffectIndex, GameValue Strength, GameValue DurationTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActiveEffects = Runtime.Field(Self, FieldId::HeroActorActiveEffects);
	const GameValue AddEffectCells = Runtime.Array(Kind::ArrayOfInt, 4);
	Runtime.SetAt(AddEffectCells, 0, EffectIndex);
	Runtime.SetAt(AddEffectCells, 1, Strength);
	Runtime.SetAt(AddEffectCells, 2, 0);
	Runtime.SetAt(AddEffectCells, 3, DurationTicks);
	Runtime.AppendElement(ActiveEffects, AddEffectCells);
}

GameValue HeroActorLogic::AdditionalDamage(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;
	const GameValue FirstDamage = HeroStatsLogic::GetFirstDamage(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue SecondDamage = HeroStatsLogic::GetSecondDamage(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue ThirdDamage = HeroStatsLogic::GetThirdDamage(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (FirstDamage > 0)
	{
		Total = IntMath::Add(0,
			TextLayoutLogic::ScaleRatio(Runtime,
				IntMath::Subtract(100, Behavior::BattleObjectFirstResistance(Runtime, BattleObject)),
				100,
				FirstDamage));
	}

	if (SecondDamage > 0)
	{
		Total = IntMath::Add(Total,
			TextLayoutLogic::ScaleRatio(Runtime,
				IntMath::Subtract(100, Behavior::BattleObjectSecondResistance(Runtime, BattleObject)),
				100,
				SecondDamage));
	}

	if (ThirdDamage > 0)
	{
		Total = IntMath::Add(Total,
			TextLayoutLogic::ScaleRatio(Runtime,
				IntMath::Subtract(100, Behavior::BattleObjectThirdResistance(Runtime, BattleObject)),
				100,
				ThirdDamage));
	}

	return Total;
}

void HeroActorLogic::AimAtPosition(Engine& Runtime, GameValue Self, GameValue TargetX, GameValue TargetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < 6; Index = IntMath::Add(Index, 1))
	{
		const GameValue EffectTarget = Runtime.New(Kind::EffectTarget);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
		EffectTargetLogic::InitializeEffectTarget(
			Runtime, EffectTarget, Self, X, -32, Y, IntMath::Multiply(Index, 60), TargetX, TargetY);
		Behavior::BattleObjectSetFacing(Runtime, EffectTarget, AnimatedObjectLogic::GetFacing(Runtime, Self));
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), EffectTarget);
	}
}

GameValue HeroActorLogic::ApplyDamageResistance(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ApplyDamageResistanceSelection = 100;
	const GameValue IncomingModifier =
		HeroStatsLogic::GetIncomingModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue IncomingBonus = HeroStatsLogic::GetIncomingBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));

	switch (int(BattleObjectLogic::GetDamageType(Runtime, BattleObject)))
	{
		case 0:
		{
			if (IncomingBonus > 0)
			{
				ApplyDamageResistanceSelection = IntMath::Subtract(100, IncomingBonus);
			}

			break;
		}
		case 1:
		{
			if (IncomingModifier > 0)
			{
				ApplyDamageResistanceSelection = IntMath::Subtract(100, IncomingModifier);
			}

			break;
		}
		default:
		{
			break;
		}
	}

	if (ApplyDamageResistanceSelection != 100)
	{
		DamageType = TextLayoutLogic::ScaleRatio(Runtime, ApplyDamageResistanceSelection, 100, DamageType);
	}

	return BattleObjectLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
}

GameValue HeroActorLogic::AttackMode(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	return HeroStatsLogic::AttackMode(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetAttackPower(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::AwardExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroStatsLogic::GainExperience(Runtime, SaveGameLogic::CurrentHero(Runtime), ExperienceGain) == 0)
	{
		return;
	}

	CombatLogic::CreateBattleEffect(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
}

GameValue HeroActorLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue HitValueResult = 0;
	const GameValue AttackModifier = HeroStatsLogic::GetAttackModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if ((AttackModifier > 0) &&
		(TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::HeroActorCalculateHitValuePercent))
	{
		HitValueResult = IntMath::Add(0,
			std::max<GameValue>(0,
				TextLayoutLogic::ScaleRatio(Runtime,
					AttackModifier,
					100,
					IntMath::Subtract(Behavior::BattleObjectHealth(Runtime, BattleObject), AttackPower))));
	}

	return HitValueResult;
}

bool HeroActorLogic::CanLaunch(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleUnitCanAttack(Runtime, Self);
}

bool HeroActorLogic::CanMove(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleUnitCanAttack(Runtime, Self);
}

void HeroActorLogic::CheckRevival(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Revive(Self))
	{
		return;
	}

	BattleUnitLogic::StartDefeat(Runtime, Self);
	Behavior::CombatOnAreaResolved(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
	const GameValue Actors = CombatLogic::GetActors(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));

	for (GameValue Index = 0; Index < Runtime.Length(Actors); Index = IntMath::Add(Index, 1))
	{
		const GameValue ActorEntry = Runtime.At(Actors, Index);
		Runtime.Check(ActorEntry, Kind::Companion);
		CombatLogic::RemoveActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ActorEntry);
		Behavior::WorldObjectSetActive(Runtime, ActorEntry, 0);
	}
}

bool HeroActorLogic::CheckSkillActivation(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillModifier = HeroStatsLogic::GetSkillModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (SkillModifier <= 0)
	{
		return false;
	}

	return TextLayoutLogic::RandomBelow(Runtime, 100) < SkillModifier;
}

void HeroActorLogic::ClearActionFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroActorActionFlag, 0);
}

GameValue HeroActorLogic::CollectTargets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::CollectAllies(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
}

GameValue HeroActorLogic::CollisionExtent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::CurrentLevelByte(Runtime);
}

GameValue HeroActorLogic::CollisionLeft(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::CombinedStatFive(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::CollisionTop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetAttackModeBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::CreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(SpawnX))
	{
		case 2:
		{
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			AnimatedObjectLogic::InitializeAnimatedObject(
				Runtime, AnimatedObject, BattleEffectLogic::GetFrameTextAt(Runtime, 27), 0, 0, 0);
			return AnimatedObject;
		}
		default:
		{
			return BattleUnitLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
	}
}

GameValue HeroActorLogic::CreateHero(
	Engine& Runtime, GameValue Combat, GameValue ClassIndex, GameValue SpawnX, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	switch (int(ClassIndex))
	{
		case 0:
		{
			const GameValue CurseHero = Runtime.New(Kind::CurseHero);
			CurseHeroLogic::InitializeCurseHero(
				Runtime, CurseHero, Combat, ClassIndex, SpawnX, 0, SpawnRules::HeroActorCreateHeroSpawnY);
			return CurseHero;
		}
		case 1:
		{
			const GameValue AimingHero = Runtime.New(Kind::AimingHero);
			AimingHeroLogic::InitializeAimingHero(
				Runtime, AimingHero, Combat, ClassIndex, SpawnX, 0, SpawnRules::HeroActorCreateHeroSpawnY);
			return AimingHero;
		}
		case 2:
		{
			const GameValue CurseCaster = Runtime.New(Kind::CurseCaster);
			CurseCasterLogic::InitializeCurseCaster(Runtime, CurseCaster, Combat, ClassIndex, SpawnX, 0, 236);
			return CurseCaster;
		}
		case 3:
		{
			const GameValue SkillHero = Runtime.New(Kind::SkillHero);
			SkillHeroLogic::InitializeSkillHero(
				Runtime, SkillHero, Combat, ClassIndex, SpawnX, 0, SpawnRules::HeroActorCreateHeroSpawnY);
			return SkillHero;
		}
		default:
		{
			const GameValue HeroActor = Runtime.New(Kind::HeroActor);
			HeroActorLogic::InitializeHeroActor(
				Runtime, HeroActor, Combat, 0, SpawnX, 0, SpawnRules::HeroActorCreateHeroSpawnY);
			return HeroActor;
		}
	}
}

GameValue HeroActorLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Add(HeroStatsLogic::CombinedStatSix(Runtime, SaveGameLogic::CurrentHero(Runtime)), 150);
}

GameValue HeroActorLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetDefensePower(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::Draw(Engine& Runtime,
	GameValue Self,
	GameValue Context,
	GameValue X,
	GameValue Y,
	GameValue OriginX,
	GameValue OriginY,
	GameValue Width,
	GameValue Height,
	GameValue Color,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		AnimatedObjectLogic::GetImagesAt(
			Runtime, HeroStatsLogic::GetHeroAnimation(Runtime, SaveGameLogic::CurrentHero(Runtime)), X),
		Y,
		OriginX,
		OriginY,
		Width,
		Height,
		Color,
		Anchor,
		0);
}

void HeroActorLogic::Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue IncomingRangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void HeroActorLogic::Draw3(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::Draw4(Runtime, Self, Context, RangeMath);
	const GameValue AttackMode = HeroStatsLogic::AttackMode(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (AttackMode == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::HeroActorAnimatedObjects) == 0)
	{
		Runtime.SetField(Self,
			FieldId::HeroActorAnimatedObjects,
			Runtime.Array(
				Kind::ArrayOfObject, Runtime.Length(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabels))));

		for (GameValue Draw3Part = 0;
			Draw3Part < Runtime.Length(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabels));
			Draw3Part = IntMath::Add(Draw3Part, 1))
		{
			const GameValue AnimatedObjects = Runtime.Field(Self, FieldId::HeroActorAnimatedObjects);
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
				AnimatedObject,
				Runtime.At(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabels), Draw3Part),
				0,
				0,
				0);
			Runtime.SetAt(AnimatedObjects, Draw3Part, AnimatedObject);
			Behavior::AnimatedObjectOnAttach(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), Draw3Part));
			Behavior::WorldObjectSetActive(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), Draw3Part), 1);
		}
	}

	if (Runtime.Field(Self, FieldId::HeroActorAnimatedObjects) == 0)
	{
		return;
	}

	for (GameValue Draw3Part2 = 0;
		Draw3Part2 < Runtime.Length(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabels));
		Draw3Part2 = IntMath::Add(Draw3Part2, 1))
	{
		if (IntMath::And(
				AttackMode, Runtime.At(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabelOrder), Draw3Part2)) != 0)
		{
			const GameValue AnimatedObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), Draw3Part2);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			Behavior::WorldObjectSetPosition(
				Runtime, AnimatedObjectEntry, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
			Behavior::AnimatedObjectTick(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), Draw3Part2));
			Behavior::WorldObjectDraw(Runtime,
				Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), Draw3Part2),
				Context,
				RangeMath);
		}
	}
}

void HeroActorLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::HeroActorAttachedEffects) != 0) &&
		(Runtime.IsEmpty(Runtime.Field(Self, FieldId::HeroActorAttachedEffects)) == 0))
	{
		const GameValue FontGetHeight = Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime));
		const GameValue Index =
			IntMath::Multiply(Runtime.Length(Runtime.Field(Self, FieldId::HeroActorAttachedEffects)), FontGetHeight);
		const GameValue Sum = IntMath::Add(BattleObjectLogic::GetDrawState(Runtime, Self), 8);
		DrawingContextLogic::Translate(Runtime, Context, 0, IntMath::Subtract(0, Sum));
		DrawingContextLogic::Translate(Runtime, Context, 0, IntMath::Subtract(0, Index));

		for (GameValue VectorCIndex = 0;
			VectorCIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroActorAttachedEffects));
			VectorCIndex = IntMath::Add(VectorCIndex, 1))
		{
			const GameValue AttachedEffectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::HeroActorAttachedEffects), VectorCIndex);
			Runtime.Check(AttachedEffectEntry, Kind::ProgressPainter);

			if (ProgressPainterLogic::Draw(Runtime, AttachedEffectEntry, Context, RangeMath) != 0)
			{
				const GameValue AttachedEffects = Runtime.Field(Self, FieldId::HeroActorAttachedEffects);
				const GameValue VectorCIndex2 = VectorCIndex;
				VectorCIndex = IntMath::Subtract(VectorCIndex, 1);
				Runtime.RemoveElementAt(AttachedEffects, VectorCIndex2);
			}

			DrawingContextLogic::Translate(Runtime, Context, 0, FontGetHeight);
		}

		DrawingContextLogic::Translate(Runtime, Context, 0, Sum);
	}

	if ((Runtime.Field(Self, FieldId::HeroActorActionCooldown) > 0) &&
		(Runtime.Remainder(Runtime.Field(Self, FieldId::HeroActorActionCooldown), 2) == 1))
	{
		return;
	}

	BattleObjectLogic::DrawContent(Runtime, Self, Context, RangeMath);

	if (Runtime.Field(Self, FieldId::HeroActorActionFlag) == 0)
	{
		return;
	}

	Runtime.DrawKey(Context,
		Runtime.Hint(GameMessages::HeroActorDrawContentLabel),
		-RangeMathLogic::GetX(Runtime, RangeMath),
		LayoutRules::HeroActorDrawContent4OriginY);
}

GameValue HeroActorLogic::EffectiveHorizontalValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EffectiveHorizontalValue = BattleUnitLogic::EffectiveHorizontalValue(Runtime, Self);
	return IntMath::Add(
		EffectiveHorizontalValue, HeroStatsLogic::GetCombatLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
}

void HeroActorLogic::EnableActionFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroActorActionFlag, 1);
}

void HeroActorLogic::EnableMapEntry(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroActorMapEntryState, 1);
}

GameValue HeroActorLogic::EnergyInterval(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return GameLoopLogic::TicksPerSecond(Runtime);
}

GameValue HeroActorLogic::FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatLogic::FindAlliesInBounds(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), HitBounds);
}

GameValue HeroActorLogic::FirstResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetFirstResistance(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::Health(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::HitChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::CombinedStatFour(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::HitModifier(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	return HeroStatsLogic::GetHitModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::ImageAtIndex(Engine& Runtime, GameValue Self, GameValue ImageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetImagesAt(
		Runtime, HeroStatsLogic::GetHeroAnimation(Runtime, SaveGameLogic::CurrentHero(Runtime)), ImageIndex);
}

void HeroActorLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroActor, __FUNCTION__);

	Runtime.SetStatic(Kind::HeroActor, Shared::HeroActorLabels, Runtime.LoadTable(GameTables::HeroActorLabels));
	Runtime.SetStatic(Kind::HeroActor, Shared::HeroActorLabelOrder, Runtime.LoadTable(GameTables::HeroActorLabelOrder));
}

void HeroActorLogic::InitializeHeroActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Index,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::InitializeBattleUnit(Runtime,
		Self,
		Combat,
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages), Index),
		SpawnX,
		Elevation,
		SpawnY);
	Runtime.SetField(Self, FieldId::HeroActorHitState, 0);
	const GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassGrowth),
			Index),
		0);
	const GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassGrowth),
			Index),
		1);
	BattleObjectLogic::SetHitExtents(Runtime,
		Self,
		InstanceEntry,
		InstanceEntry2,
		Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								  FieldId::GameTextClassGrowth),
					   Index),
			2));
	Runtime.SetField(Self, FieldId::HeroActorHitState, GameLoopLogic::TicksPerSecond(Runtime));
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);
	Runtime.SetField(Self, FieldId::HeroActorAttachedEffects, Collection);
	const GameValue Collection2 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection2, 8);
	Runtime.SetField(Self, FieldId::HeroActorActiveEffects, Collection2);
	Runtime.SetField(Self, FieldId::HeroActorStatFlags, Runtime.Array(Kind::ArrayOfBool, 3));
}

bool HeroActorLogic::IsActionReady(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnitLogic::CheckUnitState(Runtime, Self) == 0)
	{
		return false;
	}

	return Runtime.Field(Self, FieldId::HeroActorActionCooldown) <= 0;
}

GameValue HeroActorLogic::Mana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetMana(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::MaxMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetMaxMana(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

GameValue HeroActorLogic::ModifyOutgoingDamage(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ModifyOutgoingDamageSelection = 100;
	const GameValue OutgoingModifier =
		HeroStatsLogic::GetOutgoingModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue OutgoingBonus = HeroStatsLogic::GetOutgoingBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));

	switch (int(BattleObjectLogic::GetDamageType(Runtime, BattleObject)))
	{
		case 0:
		{
			if (OutgoingBonus > 0)
			{
				ModifyOutgoingDamageSelection =
					IntMath::Add(OutgoingBonus, CombatRules::HeroActorModifyOutgoingDamageOutgoingBonusScale);
			}

			break;
		}
		case 1:
		{
			if (OutgoingModifier > 0)
			{
				ModifyOutgoingDamageSelection = IntMath::Add(OutgoingModifier, 100);
			}

			break;
		}
		default:
		{
			break;
		}
	}

	if (ModifyOutgoingDamageSelection != 100)
	{
		DamageType = TextLayoutLogic::ScaleRatio(Runtime, ModifyOutgoingDamageSelection, 100, DamageType);
	}

	return BattleObjectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, Damage, DamageType);
}

void HeroActorLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnDetach(Runtime, Self);

	if (Runtime.Field(Self, FieldId::HeroActorAttachedEffects) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::HeroActorAttachedEffects));
		Runtime.SetField(Self, FieldId::HeroActorAttachedEffects, 0);
	}

	if (Runtime.Field(Self, FieldId::HeroActorActiveEffects) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::HeroActorActiveEffects));
		Runtime.SetField(Self, FieldId::HeroActorActiveEffects, 0);
	}

	if (Runtime.Field(Self, FieldId::HeroActorAnimatedObjects) == 0)
	{
		return;
	}

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Static(Kind::HeroActor, Shared::HeroActorLabels));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		Behavior::AnimatedObjectOnDetach(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), RowIndex));
		Runtime.SetAt(Runtime.Field(Self, FieldId::HeroActorAnimatedObjects), RowIndex, 0);
	}

	Runtime.SetField(Self, FieldId::HeroActorAnimatedObjects, 0);
}

void HeroActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::UpdateSkillState(Runtime, Self);
	const GameValue HitModifier = HeroStatsLogic::GetHitModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if ((HitModifier > 0) && (TextLayoutLogic::RandomBelow(Runtime, 100) < HitModifier))
	{
		BattleUnitLogic::SetAttribute(
			Runtime, Target, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
	}

	HeroActorLogic::RefreshStats(Runtime, Self);
}

void HeroActorLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnTick(Runtime, Self);

	if (IntMath::And(HeroStatsLogic::AttackMode(Runtime, SaveGameLogic::CurrentHero(Runtime)), 1) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::HeroActorRecoveryTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::HeroActorRecoveryTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::HeroActorRecoveryTicks), 1));
		return;
	}

	Runtime.SetField(Self, FieldId::HeroActorRecoveryTicks, CombatRules::HeroActorOnTickRecoveryTicks);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(
		Runtime, Self, -64, -128, -24, CombatRules::HeroActorOnTickHitWidth, CombatRules::HeroActorOnTickHitHeight, 48);
	BattleObjectLogic::AttackBounds(
		Runtime, Self, HitBounds, 4, Behavior::HeroActorRecoveryInterval(Runtime, Self), 0, 0);
}

GameValue HeroActorLogic::PhysicalResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetPhysicalResistance(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::QueueCaption(Engine& Runtime, GameValue Self, GameValue Text, GameValue Color)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorAttachedEffects) == 0)
	{
		const GameValue Collection = Runtime.New(Kind::Vector);
		Runtime.ClearCollection(Collection);
		Runtime.SetField(Self, FieldId::HeroActorAttachedEffects, Collection);
	}

	const GameValue AttachedEffects = Runtime.Field(Self, FieldId::HeroActorAttachedEffects);
	const GameValue ProgressPainter = Runtime.New(Kind::ProgressPainter);
	ProgressPainterLogic::InitializeProgressPainter(Runtime, ProgressPainter, Text, Color);
	Runtime.AppendElement(AttachedEffects, ProgressPainter);
}

GameValue HeroActorLogic::RecoveryInterval(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HeroActorRecoveryIntervalAttackPower);
}

void HeroActorLogic::RefreshStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::HeroActorStatFlags), Index) != 0)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::HeroActorStatFlags), Index, int8_t(0));

			switch (int(Index))
			{
				case 0:
				{
					const GameValue ScaleAttack =
						BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HeroActorRefreshStatsAttackPower);
					HeroActorLogic::AimAtPosition(Runtime,
						Self,
						ScaleAttack,
						BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HeroActorRefreshStatsAttackPower));
					break;
				}
				case 1:
				{
					HeroActorLogic::SetTargetOffset(Runtime,
						Self,
						0,
						BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HeroActorRefreshStatsAttackPower));
					break;
				}
				case 2:
				{
					HeroActorLogic::SetTargetPosition(Runtime,
						Self,
						BattleObjectLogic::ScaleAttack(
							Runtime, Self, CombatRules::HeroActorRefreshStatsAttackPowerStep2));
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

void HeroActorLogic::ResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	SceneLogic::StartShake(Runtime,
		BattleObjectLogic::GetCombat(Runtime, Self),
		CombatRules::HeroActorResolveContactAmplitude,
		CombatRules::HeroActorResolveContactDurationTicks);
	InterfaceImagesLogic::StartHitFlash(
		Runtime, CombatLogic::GetInterfaceImages(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)));
}

void HeroActorLogic::RollSkillEffect(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroActorSkillEffectActive, 1);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::HeroActorStatFlags), Index) == 0)
		{
			const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow < HeroStatsLogic::StatusTier(Runtime, SaveGameLogic::CurrentHero(Runtime), Index))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::HeroActorStatFlags), Index, int8_t(1));
			}
		}
	}
}

GameValue HeroActorLogic::RollSkillValue(Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue EffectIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return BattleObjectLogic::ScaleAttack(Runtime,
		Self,
		SkillDefinitionLogic::CurrentEffect(Runtime,
			HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), SkillIndex),
			EffectIndex));
}

GameValue HeroActorLogic::SecondResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetSecondResistance(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::SelectAction(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void HeroActorLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::SetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime), HealthPoints);
}

void HeroActorLogic::SetHitState(Engine& Runtime, GameValue Self, GameValue IntE)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroActorHitState, IntE);
}

void HeroActorLogic::SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::SetMana(Runtime, SaveGameLogic::CurrentHero(Runtime), ManaPoints);
}

void HeroActorLogic::SetTargetOffset(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self);
	GameValue OffsetY2 = OffsetY;
	GameValue Index = 0;

	GameValue X = 0;
	GameValue Y = 0;

	while (Index < 10)
	{
		if (Index == 0)
		{
			X = WorldObjectLogic::GetX2(Runtime, Self);
			Y = WorldObjectLogic::GetY2(Runtime, Self);
		}
		else
		{
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
			X = IntMath::Add(X2,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::HeroActorSetTargetOffsetMinimum,
					RandomRules::HeroActorSetTargetOffsetMaximum));
			const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);
			Y = IntMath::Add(Y2,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::HeroActorSetTargetOffsetMinimumStep2,
					RandomRules::HeroActorSetTargetOffsetMaximumStep2));
			OffsetY2 = 0;
		}

		const GameValue PositionEffect = Runtime.New(Kind::PositionEffect);
		PositionEffectLogic::InitializePositionEffect(Runtime, PositionEffect, Self, X, 0, Y, OffsetY2);
		const GameValue FacingOffset = Facing == 0 ? 2 : 0;
		PositionEffectLogic::SetFacing(Runtime, PositionEffect, FacingOffset);
		BattleObjectLogic::SetDelayTicks(Runtime, PositionEffect, IntMath::ShiftLeft(OffsetX, 3));
		BattleObjectLogic::SetHeading(Runtime, PositionEffect, IntMath::ShiftLeft(OffsetX, 3));
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), PositionEffect);
		Index = IntMath::Add(Index, 1);
	}
}

void HeroActorLogic::SetTargetPosition(Engine& Runtime, GameValue Self, GameValue TargetX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

	for (GameValue Index = 0; Index < 12; Index = IntMath::Add(Index, 1))
	{
		const GameValue Index2 = IntMath::ShiftRight(Index, 1);
		const GameValue AdjustedIndex = IntMath::Add(32, IntMath::ShiftLeft(Index2, 5));
		const GameValue AdjustedY = IntMath::Add(Y,
			TextLayoutLogic::RandomInRange(Runtime,
				RandomRules::HeroActorSetTargetPositionMinimum,
				RandomRules::HeroActorSetTargetPositionMaximum));
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
		const GameValue BranchCode = 5;
		const GameValue SetTargetPositionStep2 = Matches == 0 ? AdjustedIndex : IntMath::Subtract(0, AdjustedIndex);
		const GameValue AdjustedX = IntMath::Add(X, SetTargetPositionStep2);
		BattleEffectLogic::InitializeBattleEffectByType(Runtime,
			BattleEffect,
			Combat,
			BranchCode,
			AdjustedX,
			0,
			AdjustedY,
			0,
			AnimatedObjectLogic::GetFacing(Runtime, Self));
		BattleObjectLogic::SetDelayTicks(Runtime, BattleEffect, Index2);
		BattleObjectLogic::SetHeading(Runtime, BattleEffect, Index2);
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
	}

	const GameValue Targets = HeroActorLogic::FindTargets(Runtime,
		Self,
		BattleObjectLogic::CreateHitBounds2(Runtime,
			Self,
			-8,
			-64,
			-32,
			CombatRules::HeroActorSetTargetPositionHitWidth,
			CombatRules::HeroActorSetTargetPositionHitHeight,
			64));

	GameValue VectorSize = Runtime.Length(Targets);

	while (true)
	{
		VectorSize = IntMath::Add(VectorSize, -1);

		if (VectorSize >= 0)
		{
			if (Runtime.Is(Runtime.At(Targets, VectorSize), Kind::BattleUnit) != 0)
			{
				const GameValue Targets2Entry = Runtime.At(Targets, VectorSize);
				Runtime.Check(Targets2Entry, Kind::BattleUnit);

				if (Behavior::BattleObjectRollHit(Runtime, Self, Targets2Entry) == 0)
				{
					continue;
				}

				const GameValue CurseStatus = Runtime.New(Kind::CurseStatus);
				CurseStatusLogic::InitializeCurseStatus(Runtime, CurseStatus, Self, Targets2Entry, TargetX);
				BattleUnitLogic::AddStatus(Runtime, Targets2Entry, CurseStatus);
				continue;
			}
		}
		else
		{
			break;
		}
	}

	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::HeroActorSetTargetPositionAmplitude,
		CombatRules::HeroActorSetTargetPositionDurationTicks);
}

void HeroActorLogic::ShowCaption(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::QueueCaption(Runtime, Self, Text, RenderColors::White);
}

GameValue HeroActorLogic::SkillCooldown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue HeroActorLogic::StateModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetStateModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapEntryState = Runtime.Field(Self, FieldId::HeroActorMapEntryState);
	const GameValue Maximum = TextLayoutLogic::Maximum(Runtime,
		MapEntryState,
		IntMath::Subtract(HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)), Damage));
	HeroStatsLogic::SetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime), Maximum);

	if (SaveGameLogic::ItemCount(Runtime, 0) <= 0)
	{
		return;
	}

	const GameValue Health = HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (TextLayoutLogic::ScaleRatio(
			Runtime, Health, HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)), 100) > 60)
	{
		return;
	}

	const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(
		Runtime, 30, 100, HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	BattleUnitLogic::Heal(Runtime, Self, ScaleRatio);
	HeroActorLogic::QueueCaption(
		Runtime, Self, Runtime.Intern(GameMessages::HeroActorTakeDamageLabel), RenderColors::Rgb69E471);
	SaveGameLogic::AddItemCount(Runtime, 0, -1);
}

GameValue HeroActorLogic::ThirdResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroStatsLogic::GetThirdResistance(Runtime, SaveGameLogic::CurrentHero(Runtime));
}

void HeroActorLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorActionCooldown) > 0)
	{
		Runtime.SetField(Self,
			FieldId::HeroActorActionCooldown,
			IntMath::Subtract(Runtime.Field(Self, FieldId::HeroActorActionCooldown), 1));
	}

	BattleUnitLogic::Tick(Runtime, Self);
	Behavior::HeroActorUpdateSkillCost(Runtime, Self);
}

void HeroActorLogic::UpdateEnergy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EnergyInterval = Behavior::HeroActorEnergyInterval(Runtime, Self);
	Runtime.SetField(Self, FieldId::HeroActorHitState, EnergyInterval);
}

void HeroActorLogic::UpdateSkillCost(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorHitState) <= 0)
	{
		BattleUnitLogic::AddMana(Runtime, Self, Behavior::HeroActorSkillCooldown(Runtime, Self));
		HeroActorLogic::UpdateEnergy(Runtime, Self);
		return;
	}

	Runtime.SetField(
		Self, FieldId::HeroActorHitState, IntMath::Subtract(Runtime.Field(Self, FieldId::HeroActorHitState), 1));
}

void HeroActorLogic::UpdateSkillState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroActorSkillEffectActive) == 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::HeroActorSkillEffectActive, 0);
	const GameValue SkillStateBonus = HeroStatsLogic::GetSkillStateBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (SkillStateBonus <= 0)
	{
		return;
	}

	const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(
		Runtime, SkillStateBonus, 100, HeroStatsLogic::GetAttackPower(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	const GameValue LargerOperand = std::max<GameValue>(1, ScaleRatio);
	BattleUnitLogic::Heal(Runtime, Self, LargerOperand);
}

void HeroActorLogic::UseHealthPotion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ItemCount(Runtime, 0) <= 0)
	{
		return;
	}

	const GameValue Health = HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (Health >= HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)))
	{
		return;
	}

	const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(
		Runtime, 30, 100, HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	BattleUnitLogic::Heal(Runtime, Self, ScaleRatio);
	HeroActorLogic::QueueCaption(
		Runtime, Self, Runtime.Intern(GameMessages::HeroActorTakeDamageLabel), RenderColors::Rgb69E471);
	SaveGameLogic::AddItemCount(Runtime, 0, -1);
}

void HeroActorLogic::UseSkill(Engine& Runtime, GameValue Self, GameValue SkillIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) < 0)
	{
		return;
	}

	for (GameValue VectorDIndex = 0;
		VectorDIndex < Runtime.Length(Runtime.Field(Self, FieldId::HeroActorActiveEffects));
		VectorDIndex = IntMath::Add(VectorDIndex, 1))
	{
		const GameValue ActiveEffectEntry =
			Runtime.At(Runtime.Field(Self, FieldId::HeroActorActiveEffects), VectorDIndex);
		Runtime.Check(ActiveEffectEntry, Kind::ArrayOfInt);

		if (SkillIndex == Runtime.At(ActiveEffectEntry, 0))
		{
			const GameValue Action = AnimatedObjectLogic::GetAction(Runtime, Self);

			if (Action == Runtime.At(ActiveEffectEntry, 1))
			{
				Behavior::HeroActorSelectAction(Runtime, Self, Runtime.At(ActiveEffectEntry, 0));
				return;
			}

			const GameValue ManaCost = SkillDefinitionLogic::ManaCost(
				Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), SkillIndex));
			const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);
			const GameValue AdjustedFrameNumber = IntMath::Subtract(FrameNumber, Runtime.At(ActiveEffectEntry, 2));

			if (AdjustedFrameNumber < Runtime.At(ActiveEffectEntry, 3))
			{
				return;
			}

			if (HeroStatsLogic::GetMana(Runtime, SaveGameLogic::CurrentHero(Runtime)) < ManaCost)
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, Runtime.At(ActiveEffectEntry, 1));
			Runtime.SetAt(ActiveEffectEntry, 2, Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber));
			return;
		}
	}
}

bool MovementLogic::CanAct(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

GameValue MovementLogic::CreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue SpriteIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::MovementAnimationIndex) == 1) && (AnimatedObjectCode == 1))
	{
		if (ItemRewardsLogic::RewardIndex(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) <= 8)
		{
			return 0;
		}

		if (ItemRewardsLogic::RewardIndex(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) > 31)
		{
			return 0;
		}
	}

	if (AnimatedObjectCode != -1)
	{
		const GameValue QuestMarker = Runtime.New(Kind::QuestMarker);
		QuestMarkerLogic::InitializeQuestMarker(Runtime, QuestMarker, Self, Text, SpawnX, 0, Elevation);
		AnimatedObjectLogic::StartAction(Runtime, QuestMarker, SpawnY);
		Behavior::AnimatedObjectSetFacing(Runtime, QuestMarker, SpriteIndex);
		AnimatedObjectLogic::SetRoomIndex(Runtime, QuestMarker, AnimatedObjectCode);
		Runtime.AppendElement(Runtime.Field(Self, FieldId::MovementObjects), QuestMarker);
		return QuestMarker;
	}

	return CombatLogic::CreateAnimatedObject(
		Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, SpawnY, SpriteIndex);
}

GameValue MovementLogic::CreateMapObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapObject = Runtime.New(Kind::MapObject);
	const GameValue MapNames = Runtime.Static(Kind::Movement, Shared::MovementMapNames);
	MapObjectLogic::InitializeMapObject(
		Runtime, MapObject, Self, Runtime.At(MapNames, Runtime.Field(Self, FieldId::MovementAnimationIndex)));
	return MapObject;
}

GameValue MovementLogic::CreateMovement(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Movement, __FUNCTION__);

	const GameValue Movement = Runtime.New(Kind::Movement);
	MovementLogic::InitializeMovement(Runtime, Movement, 0);
	Runtime.SetField(Movement, FieldId::MovementOffsetX, LayoutRules::MovementCreateMovementOffsetX);
	Runtime.SetField(Movement, FieldId::MovementOffsetY, LayoutRules::MovementCreateMovementOffsetY);
	return Movement;
}

GameValue MovementLogic::CreateMovement2(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Movement, __FUNCTION__);

	const GameValue Movement = Runtime.New(Kind::Movement);
	MovementLogic::InitializeMovement(Runtime, Movement, 0);
	Runtime.SetField(Movement, FieldId::MovementOffsetX, LayoutRules::MovementCreateMovement2OffsetX);
	Runtime.SetField(Movement, FieldId::MovementOffsetY, LayoutRules::MovementCreateMovement2OffsetY);
	return Movement;
}

GameValue MovementLogic::CreateMovement3(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Movement, __FUNCTION__);

	const GameValue Movement = Runtime.New(Kind::Movement);
	MovementLogic::InitializeMovement(Runtime, Movement, 0);
	Runtime.SetField(Movement, FieldId::MovementOffsetX, LayoutRules::MovementCreateMovement3OffsetX);
	Runtime.SetField(Movement, FieldId::MovementOffsetY, LayoutRules::MovementCreateMovement3OffsetY);
	return Movement;
}

GameValue MovementLogic::GetMenu(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue GameMenu = Runtime.New(Kind::GameMenu);
	GameMenuLogic::InitializeGameMenu(Runtime, GameMenu, 0);
	return GameMenu;
}

bool MovementLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 8192)
	{
		if (Behavior::CombatIsRoomAvailable(Runtime, Self) == 0)
		{
			return true;
		}

		if (MovementLogic::IsRoomActive(Runtime, Self) == 0)
		{
			return true;
		}

		GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), Button);
		return true;
	}
	else
	{
		static_cast<void>(CombatLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void MovementLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Movement, __FUNCTION__);

	Runtime.SetStatic(Kind::Movement, Shared::MovementLoadOrder, Runtime.LoadTable(GameTables::MovementLoadOrder));
	Runtime.SetStatic(Kind::Movement, Shared::MovementMapNames, Runtime.LoadTable(GameTables::MovementMapNames));
}

void MovementLogic::InitializeMovement(Engine& Runtime, GameValue Self, GameValue AnimationIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::InitializeCombat(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);
	Runtime.SetField(Self, FieldId::MovementObjects, Collection);
	Runtime.SetField(Self, FieldId::MovementAnimationIndex, AnimationIndex);

	if (AnimationIndex != 1)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::MovementOffsetX, LayoutRules::MovementOffsetX);
	Runtime.SetField(Self, FieldId::MovementOffsetY, LayoutRules::MovementOffsetY);
}

bool MovementLogic::IsRoomActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue VectorCIndex = 0; VectorCIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementObjects));
		VectorCIndex = IntMath::Add(VectorCIndex, 1))
	{
		const GameValue CollectionItem = Runtime.At(Runtime.Field(Self, FieldId::MovementObjects), VectorCIndex);
		Runtime.Check(CollectionItem, Kind::QuestMarker);

		if (QuestMarkerLogic::IntersectsHitBounds(Runtime,
				CollectionItem,
				BattleObjectLogic::CreateHitBounds(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
		{
			const GameValue RoomIndex = AnimatedObjectLogic::GetRoomIndex(Runtime, CollectionItem);

			if (ItemRewardsLogic::MeetsCondition(Runtime, SaveGameLogic::ReadItemRewards(Runtime), RoomIndex) != 0)
			{
				const GameValue PortraitDialogue = Runtime.New(Kind::PortraitDialogue);
				PortraitDialogueLogic::InitializePortraitDialogue(
					Runtime, PortraitDialogue, ItemRewardsLogic::RewardQuantity(Runtime), 1);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, PortraitDialogue));
				return true;
			}

			const int RoomId = int(RoomIndex);

			if (RoomId == 0 || RoomId == 1 || RoomId == 6)
			{
				const GameValue SceneDialogue = Runtime.New(Kind::SceneDialogue);
				SceneDialogueLogic::InitializeSceneDialogue(Runtime, SceneDialogue, -1, RoomIndex);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, SceneDialogue));
				return true;
			}

			switch (RoomId)
			{
				case 2:
				{
					const GameValue SceneDialogue = Runtime.New(Kind::SceneDialogue);
					SceneDialogueLogic::InitializeSceneDialogue(Runtime, SceneDialogue, 2, RoomIndex);
					static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, SceneDialogue));
					return true;
				}
				case 3:
				{
					const GameValue SceneDialogue = Runtime.New(Kind::SceneDialogue);
					SceneDialogueLogic::InitializeSceneDialogue(Runtime, SceneDialogue, 0, RoomIndex);
					static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, SceneDialogue));
					return true;
				}
				case 4:
				{
					const GameValue SceneDialogue = Runtime.New(Kind::SceneDialogue);
					SceneDialogueLogic::InitializeSceneDialogue(Runtime, SceneDialogue, 1, RoomIndex);
					static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, SceneDialogue));
					return true;
				}
				case 5:
				{
					const GameValue SceneDialogue = Runtime.New(Kind::SceneDialogue);
					SceneDialogueLogic::InitializeSceneDialogue(Runtime, SceneDialogue, 3, RoomIndex);
					static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, SceneDialogue));
					return true;
				}
				case 99:
				{
					GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement3(Runtime));
					return true;
				}
				case 100:
				{
					if ((ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 1) &&
						(ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0) == 26))
					{
						const GameValue TravelScene = Runtime.New(Kind::TravelScene);
						TravelSceneLogic::InitializeTravelScene(Runtime,
							TravelScene,
							Self,
							ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 1),
							1);
						GameLoopLogic::RequestScene(Runtime, TravelScene);
						return true;
					}

					const GameValue Movement = Runtime.New(Kind::Movement);
					MovementLogic::InitializeMovement(Runtime, Movement, 1);
					GameLoopLogic::RequestScene(Runtime, Movement);
					return true;
				}
				case 101:
				{
					const GameValue WorldMapScene = Runtime.New(Kind::WorldMapScene);
					WorldMapSceneLogic::InitializeWorldMapScene(Runtime, WorldMapScene);
					GameLoopLogic::RequestScene(Runtime, WorldMapScene);
					return true;
				}
				default:
				{
					return true;
				}
			}
		}
	}

	if (CombatLogic::GetRoomLabel(Runtime) == 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::MovementAnimationIndex) != 0)
	{
		return false;
	}

	const GameValue MathAbs = Runtime.AbsoluteInt(
		IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self)), 131));
	const GameValue MathAbs2 = Runtime.AbsoluteInt(
		IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self)), 216));

	if (MathAbs > 48)
	{
		return false;
	}

	if (MathAbs2 > 24)
	{
		return false;
	}

	GameLoopLogic::RequestScene(Runtime, MovementTargetLogic::CreateMovementTarget3(Runtime));
	return true;
}

void MovementLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 6:
		{
			HeroStatsLogic::Recalculate(Runtime, SaveGameLogic::CurrentHero(Runtime));
			const GameValue Player = CombatLogic::GetPlayer(Runtime, Self);
			const GameValue OffsetX = Runtime.Field(Self, FieldId::MovementOffsetX);
			BattleUnitLogic::SetWorldPosition(
				Runtime, Player, OffsetX, 0, Runtime.Field(Self, FieldId::MovementOffsetY));
			const GameValue RangeMathF =
				InteractiveObjectLogic::GetRange(Runtime, CombatLogic::GetMapObject(Runtime, Self));
			const GameValue BattleObjectGetX =
				Behavior::BattleObjectGetX(Runtime, CombatLogic::GetPlayer(Runtime, Self));
			RangeMathLogic::CenterOn(Runtime,
				RangeMathF,
				BattleObjectGetX,
				WorldObjectLogic::GetY(Runtime, CombatLogic::GetPlayer(Runtime, Self)));
			RangeMathLogic::UpdateFromTarget(
				Runtime, InteractiveObjectLogic::GetRange(Runtime, CombatLogic::GetMapObject(Runtime, Self)));
			HeroStatsLogic::RestoreHealthAndMana(Runtime, SaveGameLogic::CurrentHero(Runtime));

			if (Runtime.Field(Self, FieldId::MovementAnimationIndex) != 0)
			{
				return;
			}

			const GameValue PortalSprite = Runtime.New(Kind::PortalSprite);
			PortalSpriteLogic::InitializePortalSprite(Runtime, PortalSprite, Self, 1);
			CombatLogic::AddActor(Runtime, Self, PortalSprite);
			return;
		}
		case 9:
		{
			const GameValue Instance = GameLoopLogic::Instance(Runtime);
			const GameValue LoadOrder = Runtime.Static(Kind::Movement, Shared::MovementLoadOrder);
			GameLoopLogic::SelectMusic(
				Runtime, Instance, Runtime.At(LoadOrder, Runtime.Field(Self, FieldId::MovementAnimationIndex)));
			return;
		}
		default:
		{
			CombatLogic::LoadStep(Runtime, Self, StepIndex);
			return;
		}
	}
}

void MovementLogic::PositionObject(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::PositionObject(Runtime, Self, BattleObject, WorldX, WorldY);

	if (BattleObject != CombatLogic::GetPlayer(Runtime, Self))
	{
		return;
	}

	for (GameValue VectorCIndex = 0; VectorCIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementObjects));
		VectorCIndex = IntMath::Add(VectorCIndex, 1))
	{
		const GameValue CollectionItem = Runtime.At(Runtime.Field(Self, FieldId::MovementObjects), VectorCIndex);
		Runtime.Check(CollectionItem, Kind::QuestMarker);

		if (QuestMarkerLogic::CheckTrigger(Runtime,
				CollectionItem,
				BattleObjectLogic::CreateHitBounds(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
		{
			return;
		}
	}

	if ((CombatLogic::GetRoomLabel(Runtime) != 0) && (Runtime.Field(Self, FieldId::MovementAnimationIndex) == 0))
	{
		const GameValue MathAbs = Runtime.AbsoluteInt(
			IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self)), 131));
		const GameValue MathAbs2 = Runtime.AbsoluteInt(
			IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self)), 216));

		if ((MathAbs <= 48) && (MathAbs2 <= 24))
		{
			HeroActorLogic::EnableActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
			return;
		}
	}

	HeroActorLogic::ClearActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
}

GameValue MovementTargetLogic::ActorChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 75;
}

void MovementTargetLogic::AddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::AddEnemy(Runtime, Self, CombatActor);
}

bool MovementTargetLogic::CanAwardDrops(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return MovementTargetLogic::CanTravel(Runtime, Self);
}

bool MovementTargetLogic::CanGrantRewards(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool MovementTargetLogic::CanTravel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return MovementTargetLogic::CanTravelToRoom(Runtime, Self, Runtime.Field(Self, FieldId::MovementTargetRoomIndex));
}

bool MovementTargetLogic::CanTravelToRoom(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.IsEmpty(
		Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index), FieldId::RoomLayoutExits));
}

bool MovementTargetLogic::CanUseSkill(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void MovementTargetLogic::CheckRoomExit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(Behavior::CombatMapWidth(Runtime, Self), 1);

	GameValue Index = ScaledValue;

	if (Runtime.Field(Self, FieldId::MovementTargetEnemyActor) != 0)
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Runtime.Field(Self, FieldId::MovementTargetEnemyActor));
		Index = X;

		if (X != ScaledValue)
		{
			Index = X < ScaledValue ? IntMath::Add(X, 40) : IntMath::Add(X, -40);
		}
	}

	const GameValue ObjectLabel = Runtime.New(Kind::ObjectLabel);
	const GameValue StageIndex = Runtime.Field(Self, FieldId::MovementTargetStageIndex);
	ObjectLabelLogic::InitializeObjectLabel(
		Runtime, ObjectLabel, StageIndex, Runtime.Field(Self, FieldId::MovementTargetRoomIndex), Index, 236, 1);
	CombatLogic::SetRoomLabel(Runtime, ObjectLabel);
	ActorGroupLogic::Enable(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self));
}

void MovementTargetLogic::CopyLocation(
	Engine& Runtime, GameValue MovementTarget, GameValue MapIndex, GameValue RoomIndex, GameValue EntryIndex)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	MovementTargetLogic::SelectLocation(Runtime, MovementTarget, MapIndex, RoomIndex, EntryIndex);
}

GameValue MovementTargetLogic::CreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue Index,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.TextEquals(Text, Runtime.Intern(GameMessages::MovementTargetSetupAnimatedObjectLabel)) != 0)
	{
		const GameValue TargetActor = Runtime.New(Kind::TargetActor);
		TargetActorLogic::InitializeTargetActor(Runtime, TargetActor, Self, Text, SpawnX, Elevation);
		AnimatedObjectLogic::SetRoomIndex(Runtime, TargetActor, AnimatedObjectCode);
		AnimatedObjectLogic::StartAction(Runtime, TargetActor, Index);
		Behavior::BattleObjectSetFacing(Runtime, TargetActor, SpawnY);
		return TargetActor;
	}

	if (Runtime.TextEquals(Text, Runtime.Intern(GameMessages::MovementTargetSetupAnimatedObjectLabel2)) != 0)
	{
		if ((MovementTargetLogic::CanTravel(Runtime, Self) == 0) &&
			(MovementTargetLogic::CurrentRoomFlag(Runtime, Self) == 2) &&
			(MovementTargetLogic::RoomObjectCount(Runtime, Self) <= 1))
		{
			return 0;
		}

		const GameValue PursuitActor = Runtime.New(Kind::PursuitActor);
		PursuitActorLogic::InitializePursuitActor(Runtime, PursuitActor, Self, Text, SpawnX, Elevation);

		if (MovementTargetLogic::IsRoomCleared(Runtime,
				Self,
				Runtime.At(Runtime.Static(Kind::PursuitActor, Shared::PursuitActorAnimationOrder), Index)) == 0)
		{
			return 0;
		}

		AnimatedObjectLogic::SetRoomIndex(Runtime, PursuitActor, AnimatedObjectCode);
		AnimatedObjectLogic::StartAction(Runtime, PursuitActor, Index);
		Behavior::BattleObjectSetFacing(Runtime, PursuitActor, SpawnY);
		Runtime.AppendElement(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), PursuitActor);
		return PursuitActor;
	}

	return CombatLogic::CreateAnimatedObject(Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, Index, SpawnY);
}

GameValue MovementTargetLogic::CreateCombatActor(Engine& Runtime,
	GameValue Self,
	GameValue EnemyIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CombatActor =
		CombatLogic::CreateCombatActor(Runtime, Self, EnemyIndex, SpawnX, Elevation, SpawnY, Facing);
	BattleUnitLogic::CapturePosition(Runtime, CombatActor);
	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 2) == 0 ? 0 : 2;
	Behavior::BattleObjectSetFacing(Runtime, CombatActor, RandomBelow);
	return CombatActor;
}

GameValue MovementTargetLogic::CreateInterfaceImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InventoryImages = Runtime.New(Kind::InventoryImages);
	InventoryImagesLogic::InitializeInventoryImages(Runtime, InventoryImages, Self);
	return InventoryImages;
}

GameValue MovementTargetLogic::CreateMapObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapObject = Runtime.New(Kind::MapObject);
	MapObjectLogic::InitializeMapObject(Runtime, MapObject, Self, MovementTargetLogic::RoomName(Runtime, Self));
	return MapObject;
}

void MovementTargetLogic::CreateMapObject2(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (RoomIndex < 0)
	{
		return;
	}

	if (RoomIndex >= Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms)))
	{
		return;
	}

	Runtime.SetField(Self, FieldId::MovementTargetRoomIndex, RoomIndex);
	const GameValue MapObject = Runtime.New(Kind::MapObject);
	MapObjectLogic::InitializeMapObject(Runtime, MapObject, Self, MovementTargetLogic::RoomName(Runtime, Self));
	CombatLogic::LoadMap(Runtime, Self, MapObject);
}

GameValue MovementTargetLogic::CreateMovementTarget(Engine& Runtime, GameValue MovementTargetIndex)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	const GameValue MovementTarget = Runtime.New(Kind::MovementTarget);
	MovementTargetLogic::InitializeMovementTarget(Runtime, MovementTarget);
	MovementTargetLogic::LoadRoom(Runtime, MovementTarget, MovementTargetIndex);
	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryIndex, -1);
	return MovementTarget;
}

GameValue MovementTargetLogic::CreateMovementTarget2(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	const GameValue MovementTarget = Runtime.New(Kind::MovementTarget);
	MovementTargetLogic::InitializeMovementTarget(Runtime, MovementTarget);
	Runtime.SetField(MovementTarget,
		FieldId::MovementTargetStageIndex,
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomEntries),
			Index));
	const GameValue ReadNumberList =
		GameTextLogic::ReadNumberList(Runtime, Runtime.Field(MovementTarget, FieldId::MovementTargetStageIndex));
	Runtime.SetField(MovementTarget,
		FieldId::MovementTargetRooms,
		Runtime.Array(Kind::ArrayOfObject, Runtime.Length(ReadNumberList)));

	for (GameValue RoomIndex = 0;
		RoomIndex < Runtime.Length(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		const GameValue ReadNumberListEntry = Runtime.At(ReadNumberList, RoomIndex);
		const GameValue EntryY = Runtime.Field(MovementTarget, FieldId::MovementTargetEntryY);
		Runtime.SetField(MovementTarget,
			FieldId::MovementTargetEntryY,
			std::max<GameValue>(EntryY,
				IntMath::Add(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											FieldId::GameTextRoomWidths),
								 ReadNumberListEntry),
					1)));
		const GameValue EntryX = Runtime.Field(MovementTarget, FieldId::MovementTargetEntryX);
		Runtime.SetField(MovementTarget,
			FieldId::MovementTargetEntryX,
			std::max<GameValue>(EntryX,
				IntMath::Add(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											FieldId::GameTextRoomHeights),
								 ReadNumberListEntry),
					1)));
		const GameValue Rooms = Runtime.Field(MovementTarget, FieldId::MovementTargetRooms);
		const GameValue RoomLayout = Runtime.New(Kind::RoomLayout);
		RoomLayoutLogic::InitializeRoomLayout(Runtime, RoomLayout, ReadNumberListEntry);
		Runtime.SetAt(Rooms, RoomIndex, RoomLayout);

		if (Index == ReadNumberListEntry)
		{
			Runtime.SetField(MovementTarget, FieldId::MovementTargetRoomIndex, RoomIndex);
		}

		GameValue CreateMovementTarget2Selection = 10;

		switch (int(Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants),
			ReadNumberListEntry)))
		{
			case 1:
			{
				const GameValue Room =
					Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex);
				Runtime.SetField(Room,
					FieldId::RoomLayoutEntryIndex,
					Behavior::MovementTargetRoomParameter(Runtime, MovementTarget, RoomIndex));

				for (GameValue Index2 = 0; Index2 <
					Runtime.Field(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutEntryIndex);
					Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue CreateMovementTarget2Cells = Runtime.Array(Kind::ArrayOfInt, 3);
					Runtime.SetAt(
						CreateMovementTarget2Cells, 0, Behavior::MovementTargetStageVariant(Runtime, MovementTarget));
					Runtime.SetAt(CreateMovementTarget2Cells,
						1,
						Behavior::MovementTargetStageMinimumLevel(Runtime, MovementTarget));
					Runtime.SetAt(CreateMovementTarget2Cells, 2, 1);
					Runtime.AppendElement(
						Runtime.Field(
							Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
							FieldId::RoomLayoutExits),
						CreateMovementTarget2Cells);
				}

				CreateMovementTarget2Selection = IntMath::Subtract(10,
					Runtime.Field(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutEntryIndex));
				const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

				if (RandomBelow < Behavior::MovementTargetActorChance(Runtime, MovementTarget))
				{
					Runtime.SetField(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutEntryFlag,
						1);
				}

				break;
			}
			case 2:
			{
				CreateMovementTarget2Selection = 6;
				Runtime.SetField(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
					FieldId::RoomLayoutObjectCount,
					1);
				const GameValue CreateMovementTarget2Cells = Runtime.Array(Kind::ArrayOfInt, 3);
				Runtime.SetAt(
					CreateMovementTarget2Cells, 0, Behavior::MovementTargetNextEnemyType(Runtime, MovementTarget));
				Runtime.SetAt(
					CreateMovementTarget2Cells, 1, Behavior::MovementTargetStageMaximumLevel(Runtime, MovementTarget));
				Runtime.SetAt(CreateMovementTarget2Cells, 2, 0);
				Runtime.AppendElement(
					Runtime.Field(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutExits),
					CreateMovementTarget2Cells);
				break;
			}
			default:
			{
				break;
			}
		}

		for (GameValue Index3 = 0; Index3 < CreateMovementTarget2Selection; Index3 = IntMath::Add(Index3, 1))
		{
			const GameValue CreateMovementTarget2Cells = Runtime.Array(Kind::ArrayOfInt, 3);
			Runtime.SetAt(CreateMovementTarget2Cells, 0, Behavior::MovementTargetStageVariant(Runtime, MovementTarget));
			Runtime.SetAt(
				CreateMovementTarget2Cells, 1, Behavior::MovementTargetStageMinimumLevel(Runtime, MovementTarget));
			Runtime.SetAt(CreateMovementTarget2Cells, 2, 0);
			Runtime.AppendElement(
				Runtime.Field(Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
					FieldId::RoomLayoutExits),
				CreateMovementTarget2Cells);
		}
	}

	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryIndex, -1);
	return MovementTarget;
}

GameValue MovementTargetLogic::CreateMovementTarget3(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	const GameValue MovementTarget = Runtime.New(Kind::MovementTarget);
	MovementTargetLogic::InitializeMovementTarget(Runtime, MovementTarget);
	const GameValue ObjectLabelA = CombatLogic::GetRoomLabel(Runtime);
	Runtime.SetField(
		MovementTarget, FieldId::MovementTargetStageIndex, Runtime.Field(ObjectLabelA, FieldId::ObjectLabelRoomIndex));
	Runtime.SetField(
		MovementTarget, FieldId::MovementTargetRoomIndex, Runtime.Field(ObjectLabelA, FieldId::ObjectLabelEntryIndex));
	Runtime.SetField(
		MovementTarget, FieldId::MovementTargetRooms, Runtime.Field(ObjectLabelA, FieldId::ObjectLabelRoomLayouts));

	for (GameValue RoomIndex = 0;
		RoomIndex < Runtime.Length(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		const GameValue EntryY = Runtime.Field(MovementTarget, FieldId::MovementTargetEntryY);
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomWidths);
		Runtime.SetField(MovementTarget,
			FieldId::MovementTargetEntryY,
			std::max<GameValue>(EntryY,
				IntMath::Add(Runtime.At(Instance,
								 Runtime.Field(
									 Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
									 FieldId::RoomLayoutRoomIndex)),
					1)));
		const GameValue EntryX = Runtime.Field(MovementTarget, FieldId::MovementTargetEntryX);
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomHeights);
		Runtime.SetField(MovementTarget,
			FieldId::MovementTargetEntryX,
			std::max<GameValue>(EntryX,
				IntMath::Add(Runtime.At(Instance2,
								 Runtime.Field(
									 Runtime.At(Runtime.Field(MovementTarget, FieldId::MovementTargetRooms), RoomIndex),
									 FieldId::RoomLayoutRoomIndex)),
					1)));
	}

	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryIndex, -1);
	return MovementTarget;
}

GameValue MovementTargetLogic::CreateMovementTarget4(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MovementTarget = Runtime.New(Kind::MovementTarget);
	MovementTargetLogic::InitializeMovementTarget(Runtime, MovementTarget);
	Runtime.SetField(
		MovementTarget, FieldId::MovementTargetStageIndex, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
	Runtime.SetField(MovementTarget, FieldId::MovementTargetRoomIndex, RoomIndex);
	Runtime.SetField(MovementTarget, FieldId::MovementTargetRooms, Runtime.Field(Self, FieldId::MovementTargetRooms));
	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryY, Runtime.Field(Self, FieldId::MovementTargetEntryY));
	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryX, Runtime.Field(Self, FieldId::MovementTargetEntryX));
	Runtime.SetField(
		MovementTarget, FieldId::MovementTargetEnemyActor, Runtime.Field(Self, FieldId::MovementTargetEnemyActor));
	Runtime.SetField(MovementTarget, FieldId::MovementTargetEntryIndex, -1);
	return MovementTarget;
}

GameValue MovementTargetLogic::CurrentEnemy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetEnemyActor);
}

GameValue MovementTargetLogic::CurrentRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Rooms = Runtime.Field(Self, FieldId::MovementTargetRooms);
	return Runtime.At(Rooms, Runtime.Field(Self, FieldId::MovementTargetRoomIndex));
}

GameValue MovementTargetLogic::CurrentRoomFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants);
	return Runtime.At(Instance, MovementTargetLogic::CurrentRoomIndex(Runtime, Self));
}

GameValue MovementTargetLogic::CurrentRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Rooms = Runtime.Field(Self, FieldId::MovementTargetRooms);
	return Runtime.Field(
		Runtime.At(Rooms, Runtime.Field(Self, FieldId::MovementTargetRoomIndex)), FieldId::RoomLayoutRoomIndex);
}

GameValue MovementTargetLogic::CurrentRoomType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentRoomIndex = MovementTargetLogic::CurrentRoomIndex(Runtime, Self);
	GameValue CurrentRoomIndex2 = CurrentRoomIndex;

	if (CurrentRoomIndex < 0)
	{
		CurrentRoomIndex2 = 0;
	}

	return MovementTargetLogic::RoomType(Runtime, CurrentRoomIndex2);
}

void MovementTargetLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::Draw(Runtime, Self, Context);

	if (Runtime.Length(Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutExits)) != 0)
	{
		return;
	}

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) == 2)
	{
		return;
	}

	if (Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 8) >= 4)
	{
		return;
	}

	const GameValue Text = Runtime.Hint(GameMessages::MovementTargetDrawLabel);
	const GameValue ScaledValue = IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text,
		RenderColors::Rgb370801,
		RenderColors::RgbF68517,
		ScaledValue,
		IntMath::Add(GameLoopLogic::ScreenWidth(Runtime), 80),
		33);
}

void MovementTargetLogic::EnterRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MovementTargetEntryIndex, -1);
	SceneLogic::OpenPanel(Runtime, Self, TextPanelLogic::CreateTextPanel(Runtime, Self, RoomIndex));
}

GameValue MovementTargetLogic::ExitRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetEntryY);
}

GameValue MovementTargetLogic::FinalRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageExits);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
}

GameValue MovementTargetLogic::GetRooms(Engine& Runtime, GameValue MovementTarget)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	return Runtime.Field(MovementTarget, FieldId::MovementTargetRooms);
}

GameValue MovementTargetLogic::GetRoomsAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index);
}

GameValue MovementTargetLogic::GetStageIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetStageIndex);
}

bool MovementTargetLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 8192)
	{
		if (MovementTargetLogic::IsRoomAvailable(Runtime, Self) == 0)
		{
			return true;
		}

		if (MovementTargetLogic::IsRoomActive(Runtime, Self) == 0)
		{
			return true;
		}

		GameLoopLogic::ClearHeldKey(Runtime, GameLoopLogic::Instance(Runtime), Button);
		return true;
	}

	switch (ButtonCode)
	{
		case 32768:
		{
			HeroActorLogic::UseHealthPotion(Runtime, CombatLogic::GetPlayer(Runtime, Self));
			return true;
		}
		case 1048576:
		{
			const GameValue MiniMapPanel = Runtime.New(Kind::MiniMapPanel);
			MiniMapPanelLogic::InitializeMiniMapPanel(Runtime, MiniMapPanel, Self);
			SceneLogic::OpenPanel(Runtime, Self, MiniMapPanel);
			return true;
		}
		default:
		{
			static_cast<void>(CombatLogic::HandleKey(Runtime, Self, Button));
			return true;
		}
	}
}

bool MovementTargetLogic::HasRoomEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::MovementTargetCanGrantRewards(Runtime, Self) == 0)
	{
		return false;
	}

	if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) <= 0)
	{
		return false;
	}

	const GameValue StageIndex = Runtime.Field(Self, FieldId::MovementTargetStageIndex);
	return StageIndex == ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);
}

void MovementTargetLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	Runtime.SetStatic(
		Kind::MovementTarget, Shared::MovementTargetRoomLinks, Runtime.LoadTable(GameTables::MovementTargetRoomLinks));
}

void MovementTargetLogic::InitializeMovementTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::InitializeCombat(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);
	Runtime.SetField(Self, FieldId::MovementTargetAnimatedObjects, Collection);
}

void MovementTargetLogic::InitializeRooms(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue RoomIndex = 0; RoomIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		Runtime.SetField(
			Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex), FieldId::RoomLayoutEntryIndex, 0);
	}
}

GameValue MovementTargetLogic::InitialRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageEntrances);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
}

bool MovementTargetLogic::IsCurrentRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetRoomIndex) == RoomIndex;
}

bool MovementTargetLogic::IsRoomActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatLogic::GetRoomLabel(Runtime) != 0)
	{
		const GameValue RoomIndex = Runtime.Field(Self, FieldId::MovementTargetRoomIndex);

		if (RoomIndex == Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelEntryIndex))
		{
			const GameValue ObjectLabelA = CombatLogic::GetRoomLabel(Runtime);

			if (ObjectLabelLogic::IsVisible(Runtime, ObjectLabelA, CombatLogic::GetPlayer(Runtime, Self)) != 0)
			{
				if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) != 4)
				{
					GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement2(Runtime));

					if (Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelActive) == 0)
					{
						return true;
					}

					CombatLogic::ReleaseRoomData(Runtime);
					return true;
				}

				ItemRewardsLogic::GrantRewards(Runtime, SaveGameLogic::ReadItemRewards(Runtime));
				const GameValue StorySlides = Runtime.New(Kind::StorySlides);
				StorySlidesLogic::InitializeStorySlides(Runtime, StorySlides, 1);
				GameLoopLogic::RequestScene(Runtime, StorySlides);
				return true;
			}
		}
	}

	if (Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutActive) != 0)
	{
		return false;
	}

	GameValue IsRoomActiveSelection = 0;

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) != 2)
	{
		GameValue Index = 0;

		while (true)
		{
			if (Index < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
			{
				const GameValue AnimatedObjectEntry =
					Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), Index);
				Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);
				IsRoomActiveSelection = AnimatedObjectEntry;
				const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));

				if (PursuitActorLogic::IsTargetInRange(Runtime,
						AnimatedObjectEntry,
						X,
						WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
				{
					break;
				}
				else
				{
					Index = IntMath::Add(Index, 1);
				}
			}
			else
			{
				return false;
			}
		}

		HeroActorLogic::ClearActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
		MovementTargetLogic::SelectRoom(Runtime, Self, AnimatedObjectLogic::GetAction(Runtime, IsRoomActiveSelection));
		return true;
	}

	if (MovementTargetLogic::RoomObjectCount(Runtime, Self) <= 0)
	{
		return false;
	}

	GameValue Index2 = 0;

	while (true)
	{
		if (Index2 >= Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
		{
			return false;
		}
		else
		{
			const GameValue AnimatedObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), Index2);
			Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);
			IsRoomActiveSelection = AnimatedObjectEntry;
			const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));

			if (PursuitActorLogic::IsTargetInRange(Runtime,
					AnimatedObjectEntry,
					X,
					WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
			{
				break;
			}
			else
			{
				Index2 = IntMath::Add(Index2, 1);
			}
		}
	}

	HeroActorLogic::ClearActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
	MovementTargetLogic::SelectRoom(Runtime, Self, AnimatedObjectLogic::GetAction(Runtime, IsRoomActiveSelection));
	return true;
}

bool MovementTargetLogic::IsRoomAvailable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatLogic::GetRoomLabel(Runtime) != 0)
	{
		return true;
	}

	return MovementTargetLogic::CanTravel(Runtime, Self) != 0;
}

bool MovementTargetLogic::IsRoomCleared(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomGoals);
	return IntMath::And(Runtime.At(Instance, MovementTargetLogic::CurrentRoomIndex(Runtime, Self)), Index) != 0;
}

void MovementTargetLogic::LoadMapObject(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::SetMap(Runtime, Self, MapObject);
	GameValue Index = IntMath::ShiftRight(
		MapLayerLogic::PixelWidth(Runtime, InteractiveObjectLogic::GetMapLayer(Runtime, MapObject)), 1);
	GameValue Index2 = 236;

	if (CombatLogic::GetRoomLabel(Runtime) != 0)
	{
		const GameValue EntryIndex = Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelEntryIndex);

		if (EntryIndex == Runtime.Field(Self, FieldId::MovementTargetRoomIndex))
		{
			Index = Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelMapX);
			Index2 = Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelMapY);
		}
		else
		{
			if (Runtime.Field(Self, FieldId::MovementTargetEntryIndex) >= 0 &&
				Runtime.Field(Self, FieldId::MovementTargetEntryIndex) < 4)
			{
				const GameValue Remainder =
					Runtime.Remainder(IntMath::Add(Runtime.Field(Self, FieldId::MovementTargetEntryIndex), 2), 4);
				GameValue VectorEIndex = 0;

				while (VectorEIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
				{
					const GameValue AnimatedObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), VectorEIndex);
					Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);

					if (AnimatedObjectLogic::GetAction(Runtime, AnimatedObjectEntry) == Remainder)
					{
						Index = PursuitActorLogic::ActionOffsetX(Runtime, AnimatedObjectEntry);
						Index2 = PursuitActorLogic::ActionOffsetY(Runtime, AnimatedObjectEntry);
						break;
					}
					else
					{
						VectorEIndex = IntMath::Add(VectorEIndex, 1);
					}
				}
			}
		}
	}
	else
	{
		if (Runtime.Field(Self, FieldId::MovementTargetEntryIndex) >= 0 &&
			Runtime.Field(Self, FieldId::MovementTargetEntryIndex) < 4)
		{
			const GameValue Remainder =
				Runtime.Remainder(IntMath::Add(Runtime.Field(Self, FieldId::MovementTargetEntryIndex), 2), 4);
			GameValue VectorEIndex = 0;

			while (VectorEIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
			{
				const GameValue AnimatedObjectEntry =
					Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), VectorEIndex);
				Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);

				if (AnimatedObjectLogic::GetAction(Runtime, AnimatedObjectEntry) == Remainder)
				{
					Index = PursuitActorLogic::ActionOffsetX(Runtime, AnimatedObjectEntry);
					Index2 = PursuitActorLogic::ActionOffsetY(Runtime, AnimatedObjectEntry);
					break;
				}
				else
				{
					VectorEIndex = IntMath::Add(VectorEIndex, 1);
				}
			}
		}
	}

	BattleUnitLogic::SetWorldPosition(Runtime, CombatLogic::GetPlayer(Runtime, Self), Index, 0, Index2);
	BattleUnitLogic::CapturePosition(Runtime, CombatLogic::GetPlayer(Runtime, Self));
	RangeMathLogic::SetEnabled(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject), 0);
	RangeMathLogic::CenterOn(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject), Index, Index2);
	RangeMathLogic::UpdateFromTarget(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject));
	RangeMathLogic::SetEnabled(Runtime, InteractiveObjectLogic::GetRange(Runtime, MapObject), 1);
	CombatLogic::ClearActors(Runtime, Self);

	for (GameValue SizeVectorEIndex = 0; SizeVectorEIndex < CombatLogic::ActorCount(Runtime, Self);
		SizeVectorEIndex = IntMath::Add(SizeVectorEIndex, 1))
	{
		const GameValue ElementAtVectorE = CombatLogic::ActorAt(Runtime, Self, SizeVectorEIndex);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));
		BattleUnitLogic::SetWorldPosition(
			Runtime, ElementAtVectorE, X, 0, WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self)));
		CombatLogic::AddActor(Runtime, Self, ElementAtVectorE);
	}

	GameValue Index3 = 4;

	for (GameValue VectorHIndex = 0; VectorHIndex <
		Runtime.Length(Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutExits));
		VectorHIndex = IntMath::Add(VectorHIndex, 1))
	{
		const GameValue RandomInRange2 =
			TextLayoutLogic::RandomInRange(Runtime, 64, IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Self), 64));
		const GameValue RandomInRange3 = TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::MovementTargetLoadMapObjectMinimum, RandomRules::MovementTargetLoadMapObjectMaximum);
		const GameValue AnimatedObjectEntry = Runtime.At(
			Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutExits), VectorHIndex);
		Runtime.Check(AnimatedObjectEntry, Kind::ArrayOfInt);
		const GameValue AnimatedObjectEntry2 = AnimatedObjectEntry;
		const GameValue ElementEntry = Runtime.At(AnimatedObjectEntry, 0);
		const GameValue RandomInRange32 = RandomInRange3;
		const GameValue ElementEntry2 = Runtime.At(AnimatedObjectEntry, 1);
		const GameValue CombatActor = MovementTargetLogic::CreateCombatActor(
			Runtime, Self, ElementEntry, ElementEntry2, RandomInRange2, 0, RandomInRange32);
		CombatActorLogic::SetSpawnData(Runtime, CombatActor, AnimatedObjectEntry2);

		if (Runtime.At(AnimatedObjectEntry2, 2) > 0)
		{
			CombatActorLogic::UpdateHitReaction(Runtime, CombatActor);
		}

		if (CombatActorLogic::HasSpecialName(Runtime, CombatActor) != 0)
		{
			Runtime.Check(CombatActor, Kind::EnemyActor);
			Runtime.SetField(Self, FieldId::MovementTargetEnemyActor, CombatActor);
		}

		const GameValue CombatSceneEffect = Runtime.New(Kind::CombatSceneEffect);
		CombatSceneEffectLogic::InitializeCombatSceneEffect(Runtime, CombatSceneEffect, Self, CombatActor);

		if (CombatActorLogic::ActorDefinitionIndex(Runtime, CombatActor) <= 0)
		{
			BattleObjectLogic::SetDelayTicks(Runtime, CombatSceneEffect, Index3);
			BattleObjectLogic::SetHeading(Runtime, CombatSceneEffect, Index3);
			Index3 = IntMath::Add(Index3, 4);
		}

		static_cast<void>(ActorGroupLogic::SelectWorldObject(
			Runtime, CombatLogic::CurrentActorGroup(Runtime, Self), CombatSceneEffect));
	}

	for (GameValue VectorEIndex2 = 0; VectorEIndex2 <
		Runtime.Length(Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutActors));
		VectorEIndex2 = IntMath::Add(VectorEIndex2, 1))
	{
		const GameValue AnimatedObjectEntry = Runtime.At(
			Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutActors), VectorEIndex2);
		Runtime.Check(AnimatedObjectEntry, Kind::CombatEntry);
		const GameValue AnimatedObjectEntry2 = AnimatedObjectEntry;

		if (AnimatedObjectEntry != 0)
		{
			const GameValue ActorGroupAo = CombatLogic::CurrentActorGroup(Runtime, Self);
			const GameValue ItemPickup = Runtime.New(Kind::ItemPickup);
			ItemPickupLogic::InitializeItemPickup(Runtime, ItemPickup, Self, AnimatedObjectEntry2);
			static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupAo, ItemPickup));
		}
	}

	for (GameValue VectorFIndex = 0; VectorFIndex <
		Runtime.Length(Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutEnemies));
		VectorFIndex = IntMath::Add(VectorFIndex, 1))
	{
		const GameValue AnimatedObjectEntry = Runtime.At(
			Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutEnemies), VectorFIndex);
		Runtime.Check(AnimatedObjectEntry, Kind::CombatState);
		const GameValue AnimatedObjectEntry2 = AnimatedObjectEntry;

		if (AnimatedObjectEntry != 0)
		{
			const GameValue ActorGroupAo = CombatLogic::CurrentActorGroup(Runtime, Self);
			const GameValue GoldPickup = Runtime.New(Kind::GoldPickup);
			GoldPickupLogic::InitializeGoldPickup(Runtime, GoldPickup, Self, AnimatedObjectEntry2);
			static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupAo, GoldPickup));
		}
	}

	CombatLogic::ClearBreakables(Runtime, Self);

	if (Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutObjectsLoaded) == 0)
	{
		Runtime.SetField(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutObjectsLoaded, 1);

		if (TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::MovementTargetLoadMapObjectPercent)
		{
			const GameValue RandomInRange2 = TextLayoutLogic::RandomInRange(
				Runtime, 64, IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Self), 64));
			const GameValue RandomInRange3 = TextLayoutLogic::RandomInRange(Runtime,
				RandomRules::MovementTargetLoadMapObjectMinimumStep2,
				RandomRules::MovementTargetLoadMapObjectMaximumStep2);
			const GameValue Objects =
				Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutObjects);
			const GameValue DropEntry = Runtime.New(Kind::DropEntry);
			DropEntryLogic::InitializeDropEntry(Runtime, DropEntry, 0, RandomInRange2, RandomInRange3, 1);
			Runtime.AppendElement(Objects, DropEntry);
			const GameValue RandomInRange32 =
				TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::MovementTargetLoadMapObjectMaximumStep3);

			for (GameValue Index4 = 0; Index4 < RandomInRange32; Index4 = IntMath::Add(Index4, 1))
			{
				const GameValue RandomBelow =
					TextLayoutLogic::RandomBelow(Runtime, RandomRules::MovementTargetLoadMapObjectChoices);
				const GameValue RandomInRange = TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::MovementTargetLoadMapObjectMinimumStep3,
					RandomRules::MovementTargetLoadMapObjectMaximumStep4);
				const GameValue AdjustedTextLayoutValue = IntMath::Add(RandomInRange2,
					IntMath::ShiftRight(
						IntMath::Multiply(RandomInRange, TextLayoutLogic::Cosine(Runtime, RandomBelow)), 10));
				const GameValue AdjustedTextLayoutValue2 = IntMath::Add(RandomInRange3,
					IntMath::ShiftRight(
						IntMath::Multiply(RandomInRange, TextLayoutLogic::Sine(Runtime, RandomBelow)), 11));
				const GameValue Objects2 =
					Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutObjects);
				const GameValue DropEntry2 = Runtime.New(Kind::DropEntry);
				DropEntryLogic::InitializeDropEntry(
					Runtime, DropEntry2, 0, AdjustedTextLayoutValue, AdjustedTextLayoutValue2, 0);
				Runtime.AppendElement(Objects2, DropEntry2);
			}
		}

		if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) == 1 &&
			Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutEntryFlag) != 0)
		{
			const GameValue RandomInRange2 = TextLayoutLogic::RandomInRange(
				Runtime, 64, IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Self), 64));
			const GameValue RandomInRange3 = TextLayoutLogic::RandomInRange(Runtime,
				RandomRules::MovementTargetLoadMapObjectMinimumStep2,
				RandomRules::MovementTargetLoadMapObjectMaximumStep2);
			const GameValue Objects =
				Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutObjects);
			const GameValue DropEntry = Runtime.New(Kind::DropEntry);
			DropEntryLogic::InitializeDropEntry(Runtime, DropEntry, 1, RandomInRange2, RandomInRange3, 1);
			Runtime.AppendElement(Objects, DropEntry);
		}
	}

	for (GameValue VectorGIndex = 0; VectorGIndex <
		Runtime.Length(Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutObjects));
		VectorGIndex = IntMath::Add(VectorGIndex, 1))
	{
		const GameValue AnimatedObjectEntry = Runtime.At(
			Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutObjects), VectorGIndex);
		Runtime.Check(AnimatedObjectEntry, Kind::DropEntry);
		const GameValue BreakableObject = Runtime.New(Kind::BreakableObject);
		BreakableObjectLogic::InitializeBreakableObject(Runtime, BreakableObject, Self, AnimatedObjectEntry);
		CombatLogic::AddBreakable(Runtime, Self, BreakableObject);
	}

	const GameValue PortalSprite = Runtime.New(Kind::PortalSprite);
	PortalSpriteLogic::InitializePortalAnimation(Runtime, PortalSprite, Self);
	CombatLogic::AddActor(Runtime, Self, PortalSprite);
	const GameValue Instance = GameLoopLogic::Instance(Runtime);
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomObjects);
	GameLoopLogic::SelectMusic(
		Runtime, Instance, Runtime.At(Instance2, MovementTargetLogic::CurrentRoomType(Runtime, Self)));
}

void MovementTargetLogic::LoadRoom(Engine& Runtime, GameValue Self, GameValue InRoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MovementTargetStageIndex, InRoomIndex);
	const GameValue ReadRoomValues = Behavior::MovementTargetReadRoomValues(Runtime, Self, InRoomIndex);
	Runtime.SetField(
		Self, FieldId::MovementTargetRooms, Runtime.Array(Kind::ArrayOfObject, Runtime.Length(ReadRoomValues)));
	const GameValue InitialRoom = Behavior::MovementTargetInitialRoom(Runtime, Self);
	const GameValue FinalRoom = Behavior::MovementTargetFinalRoom(Runtime, Self);

	for (GameValue RoomIndex = 0; RoomIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		const GameValue ReadRoomValueEntry = Runtime.At(ReadRoomValues, RoomIndex);
		const GameValue EntryY = Runtime.Field(Self, FieldId::MovementTargetEntryY);
		Runtime.SetField(Self,
			FieldId::MovementTargetEntryY,
			std::max<GameValue>(EntryY,
				IntMath::Add(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											FieldId::GameTextRoomWidths),
								 ReadRoomValueEntry),
					1)));
		const GameValue EntryX = Runtime.Field(Self, FieldId::MovementTargetEntryX);
		Runtime.SetField(Self,
			FieldId::MovementTargetEntryX,
			std::max<GameValue>(EntryX,
				IntMath::Add(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											FieldId::GameTextRoomHeights),
								 ReadRoomValueEntry),
					1)));
		const GameValue Rooms = Runtime.Field(Self, FieldId::MovementTargetRooms);
		const GameValue RoomLayout = Runtime.New(Kind::RoomLayout);
		RoomLayoutLogic::InitializeRoomLayout(Runtime, RoomLayout, ReadRoomValueEntry);
		Runtime.SetAt(Rooms, RoomIndex, RoomLayout);

		if (InitialRoom ==
				RoomLayoutLogic::Width(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex)) &&
			FinalRoom ==
				RoomLayoutLogic::Height(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex)))
		{
			Runtime.SetField(Self, FieldId::MovementTargetRoomIndex, RoomIndex);
		}

		GameValue LoadRoomSelection = 10;

		switch (int(Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants),
			ReadRoomValueEntry)))
		{
			case 1:
			{
				const GameValue Room = Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex);
				Runtime.SetField(Room,
					FieldId::RoomLayoutEntryIndex,
					Behavior::MovementTargetRoomParameter(Runtime, Self, RoomIndex));

				for (GameValue Index = 0;
					Index < Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
								FieldId::RoomLayoutEntryIndex);
					Index = IntMath::Add(Index, 1))
				{
					const GameValue LoadRoomCells = Runtime.Array(Kind::ArrayOfInt, 3);
					Runtime.SetAt(LoadRoomCells, 0, Behavior::MovementTargetStageVariant(Runtime, Self));
					Runtime.SetAt(LoadRoomCells, 1, Behavior::MovementTargetStageMinimumLevel(Runtime, Self));
					Runtime.SetAt(LoadRoomCells, 2, 1);
					Runtime.AppendElement(
						Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
							FieldId::RoomLayoutExits),
						LoadRoomCells);
				}

				LoadRoomSelection = IntMath::Subtract(10,
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutEntryIndex));
				const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

				if (RandomBelow < Behavior::MovementTargetActorChance(Runtime, Self))
				{
					Runtime.SetField(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutEntryFlag,
						1);
				}

				break;
			}
			case 2:
			{
				LoadRoomSelection = 6;
				Runtime.SetField(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
					FieldId::RoomLayoutObjectCount,
					1);
				const GameValue LoadRoomCells = Runtime.Array(Kind::ArrayOfInt, 3);
				Runtime.SetAt(LoadRoomCells, 0, Behavior::MovementTargetNextEnemyType(Runtime, Self));
				Runtime.SetAt(LoadRoomCells, 1, Behavior::MovementTargetStageMaximumLevel(Runtime, Self));
				Runtime.SetAt(LoadRoomCells, 2, 0);
				Runtime.AppendElement(
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
						FieldId::RoomLayoutExits),
					LoadRoomCells);
				break;
			}
			default:
			{
				break;
			}
		}

		for (GameValue Index2 = 0; Index2 < LoadRoomSelection; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue LoadRoomCells = Runtime.Array(Kind::ArrayOfInt, 3);
			Runtime.SetAt(LoadRoomCells, 0, Behavior::MovementTargetStageVariant(Runtime, Self));
			Runtime.SetAt(LoadRoomCells, 1, Behavior::MovementTargetStageMinimumLevel(Runtime, Self));
			Runtime.SetAt(LoadRoomCells, 2, 0);
			Runtime.AppendElement(
				Runtime.Field(
					Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex), FieldId::RoomLayoutExits),
				LoadRoomCells);
		}
	}
}

void MovementTargetLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 6:
		{
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathEffectHitPng)));
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathEffectRunPng)));
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathEffectCcPng)));
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathFsAnyingzhuzouPng)));
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathFsQilang2Png)));
			static_cast<void>(
				ResourceCacheLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathGjsZhaohuanPng)));

			if (CombatLogic::GetRoomLabel(Runtime) == 0)
			{
				return;
			}

			const GameValue Player = CombatLogic::GetPlayer(Runtime, Self);
			const GameValue MapX = Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelMapX);
			BattleUnitLogic::SetWorldPosition(
				Runtime, Player, MapX, 0, Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelMapY));
			BattleUnitLogic::CapturePosition(Runtime, CombatLogic::GetPlayer(Runtime, Self));
			InteractiveObjectLogic::Tick(Runtime, CombatLogic::GetMapObject(Runtime, Self));
			CombatLogic::ReleaseRoomData(Runtime);
			return;
		}
		case 8:
		{
			if (Runtime.Field(Self, FieldId::MovementTargetLoading) == 0)
			{
				return;
			}

			MovementTargetLogic::CheckRoomExit(Runtime, Self);
			Runtime.SetField(Self, FieldId::MovementTargetLoading, 0);
			return;
		}
		case 9:
		{
			const GameValue Instance = GameLoopLogic::Instance(Runtime);
			const GameValue Instance2 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomObjects);
			GameLoopLogic::SelectMusic(
				Runtime, Instance, Runtime.At(Instance2, MovementTargetLogic::CurrentRoomType(Runtime, Self)));
			return;
		}
		default:
		{
			CombatLogic::LoadStep(Runtime, Self, StepIndex);
			return;
		}
	}
}

GameValue MovementTargetLogic::NextEnemyType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageEnemies);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
}

GameValue MovementTargetLogic::NextRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RoomIndex = Runtime.Field(Self, FieldId::MovementTargetRoomIndex);
	return Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex);
}

GameValue MovementTargetLogic::NextRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetEntryX);
}

void MovementTargetLogic::OnActorChanged(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InterfaceImagesD = CombatLogic::GetInterfaceImages(Runtime, Self);
	Runtime.Check(InterfaceImagesD, Kind::InventoryImages);
	InventoryImagesLogic::ShowActor(Runtime, InterfaceImagesD, CombatActor);
}

void MovementTargetLogic::OnActorRemoved(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::OnActorRemoved(Runtime, Self, CombatActor);

	if (CombatActorLogic::HasSpecialName(Runtime, CombatActor) == 0)
	{
		return;
	}

	if (MovementTargetLogic::RoomObjectCount(Runtime, Self) <= 0)
	{
		Behavior::MovementTargetUpdateRewards(Runtime, Self);
	}

	Runtime.SetField(Self, FieldId::MovementTargetEnemyActor, 0);
}

void MovementTargetLogic::OnAreaResolved(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement(Runtime));
}

void MovementTargetLogic::OnCombatEntry(Engine& Runtime, GameValue Self, GameValue CombatEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(
		Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutActors), CombatEntry);
}

void MovementTargetLogic::OnCombatState(Engine& Runtime, GameValue Self, GameValue CombatState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(
		Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutEnemies), CombatState);
}

void MovementTargetLogic::OnEntryComplete(Engine& Runtime, GameValue Self, GameValue CombatEntry)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(Runtime.RemoveElement(
		Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutActors), CombatEntry));
}

void MovementTargetLogic::OnMapContact(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::OnMapContact(Runtime, Self, MapObject);
	Runtime.ClearCollection(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects));
}

void MovementTargetLogic::OnStateComplete(Engine& Runtime, GameValue Self, GameValue CombatState)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(Runtime.RemoveElement(
		Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutEnemies), CombatState));
}

void MovementTargetLogic::PositionObject(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::PositionObject(Runtime, Self, BattleObject, WorldX, WorldY);

	if (Runtime.Is(BattleObject, Kind::HeroActor) == 0)
	{
		return;
	}

	if (CombatLogic::GetRoomLabel(Runtime) != 0)
	{
		const GameValue RoomIndex = Runtime.Field(Self, FieldId::MovementTargetRoomIndex);

		if (RoomIndex == Runtime.Field(CombatLogic::GetRoomLabel(Runtime), FieldId::ObjectLabelEntryIndex))
		{
			const GameValue ObjectLabelA = CombatLogic::GetRoomLabel(Runtime);

			if (ObjectLabelLogic::IsVisible(Runtime, ObjectLabelA, CombatLogic::GetPlayer(Runtime, Self)) != 0)
			{
				HeroActorLogic::EnableActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
				return;
			}
		}
	}

	GameValue Matches = 0;

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) != 2)
	{
		GameValue VectorEIndex = 0;

		while (VectorEIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
		{
			const GameValue AnimatedObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), VectorEIndex);
			Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));

			if (PursuitActorLogic::IsTargetInRange(Runtime,
					AnimatedObjectEntry,
					X,
					WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
			{
				Matches = 1;
				break;
			}
			else
			{
				VectorEIndex = IntMath::Add(VectorEIndex, 1);
			}
		}
	}
	else
	{
		if (MovementTargetLogic::RoomObjectCount(Runtime, Self) > 0)
		{
			GameValue VectorEIndex = 0;

			while (VectorEIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects)))
			{
				const GameValue AnimatedObjectEntry =
					Runtime.At(Runtime.Field(Self, FieldId::MovementTargetAnimatedObjects), VectorEIndex);
				Runtime.Check(AnimatedObjectEntry, Kind::PursuitActor);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));

				if (PursuitActorLogic::IsTargetInRange(Runtime,
						AnimatedObjectEntry,
						X,
						WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self))) != 0)
				{
					Matches = 1;
					break;
				}
				else
				{
					VectorEIndex = IntMath::Add(VectorEIndex, 1);
				}
			}
		}
	}

	if (Matches != 0)
	{
		HeroActorLogic::EnableActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
		return;
	}

	HeroActorLogic::ClearActionFlag(Runtime, CombatLogic::GetPlayer(Runtime, Self));
}

GameValue MovementTargetLogic::ReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return GameTextLogic::ReadNumberList(Runtime, RoomIndex);
}

void MovementTargetLogic::RemoveBreakable(Engine& Runtime, GameValue Self, GameValue BreakableObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::RemoveBreakableReference(Runtime, Self, BreakableObject);

	if (Runtime.Field(
			Runtime.Field(BreakableObject, FieldId::BreakableObjectDropEntry), FieldId::DropEntryRewardIndex) == 1)
	{
		Runtime.SetField(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutEntryFlag, 0);
	}

	const GameValue Objects = Runtime.Field(MovementTargetLogic::NextRoom(Runtime, Self), FieldId::RoomLayoutObjects);
	static_cast<void>(
		Runtime.RemoveElement(Objects, Runtime.Field(BreakableObject, FieldId::BreakableObjectDropEntry)));

	if (Runtime.Field(Runtime.Field(BreakableObject, FieldId::BreakableObjectDropEntry), FieldId::DropEntryGranted) ==
		0)
	{
		return;
	}

	if (TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::MovementTargetRemoveBreakablePercent)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
		const GameValue StageIndexEntry = IntMath::Multiply(
			Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 1), 10);
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
		const GameValue StageIndexEntry2 = IntMath::Add(StageIndexEntry,
			TextLayoutLogic::RandomInRange(Runtime,
				0,
				Runtime.At(Runtime.At(Instance2, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 1)));
		GameValue Index = StageIndexEntry2;

		if (UpgradeRatesLogic::BreakableMultiplier(Runtime) > 0)
		{
			Index = IntMath::Add(StageIndexEntry2,
				TextLayoutLogic::ScaleRatio(
					Runtime, UpgradeRatesLogic::BreakableMultiplier(Runtime), 100, StageIndexEntry2));
		}

		if (HeroStatsLogic::GetRewardModifier(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
		{
			Index = IntMath::Add(Index,
				TextLayoutLogic::ScaleRatio(Runtime,
					HeroStatsLogic::GetRewardModifier(Runtime, SaveGameLogic::CurrentHero(Runtime)),
					100,
					StageIndexEntry2));
		}

		const GameValue CombatState = Runtime.New(Kind::CombatState);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, BreakableObject);
		CombatStateLogic::InitializeCombatState(
			Runtime, CombatState, Self, Index, X, WorldObjectLogic::GetY2(Runtime, BreakableObject));
		MovementTargetLogic::OnCombatState(Runtime, Self, CombatState);
		const GameValue GoldPickup = Runtime.New(Kind::GoldPickup);
		GoldPickupLogic::InitializeGoldPickup(Runtime, GoldPickup, Self, CombatState);
		CombatLogic::AddActor(Runtime, Self, GoldPickup);
	}

	GameValue RemoveBreakableSelection = 0;

	for (GameValue Index2 = 0; Index2 < BreakableObjectLogic::DropValue(Runtime, BreakableObject);
		Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

		if (RandomBelow < BreakableObjectLogic::DropParameter(Runtime, BreakableObject, Index2))
		{
			switch (int(BreakableObjectLogic::RewardParameter(Runtime, BreakableObject, Index2)))
			{
				case 0:
				{
					const GameValue Instance = Runtime.Field(
						Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
					const GameValue StageIndexEntry3 =
						Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 0);
					const GameValue Collection = ItemLogic::RollHeroDrops(
						Runtime, StageIndexEntry3, BreakableObjectLogic::RewardType(Runtime, BreakableObject));

					if (Runtime.Length(Collection) > 0)
					{
						const GameValue RandomBelow2 =
							Runtime.At(Collection, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection)));
						Runtime.Check(RandomBelow2, Kind::Item);
						const GameValue X = WorldObjectLogic::GetX2(Runtime, BreakableObject);
						RemoveBreakableSelection = CombatLogic::CreateCombatEntry(
							Runtime, RandomBelow2, X, WorldObjectLogic::GetY2(Runtime, BreakableObject));
					}

					break;
				}
				case 1:
				{
					const GameValue Consumable = Runtime.New(Kind::Consumable);
					ConsumableLogic::InitializeConsumable(Runtime, Consumable, 0);
					const GameValue X = WorldObjectLogic::GetX2(Runtime, BreakableObject);
					RemoveBreakableSelection = CombatLogic::CreateCombatEntry(
						Runtime, Consumable, X, WorldObjectLogic::GetY2(Runtime, BreakableObject));
					break;
				}
				case 2:
				{
					const GameValue Consumable = Runtime.New(Kind::Consumable);
					ConsumableLogic::InitializeConsumable(Runtime, Consumable, 1);
					const GameValue X = WorldObjectLogic::GetX2(Runtime, BreakableObject);
					RemoveBreakableSelection = CombatLogic::CreateCombatEntry(
						Runtime, Consumable, X, WorldObjectLogic::GetY2(Runtime, BreakableObject));
					break;
				}
				default:
				{
					break;
				}
			}

			if (RemoveBreakableSelection != 0)
			{
				const GameValue ItemPickup = Runtime.New(Kind::ItemPickup);
				ItemPickupLogic::InitializeItemPickup(Runtime, ItemPickup, Self, RemoveBreakableSelection);
				CombatLogic::AddActor(Runtime, Self, ItemPickup);
				MovementTargetLogic::OnCombatEntry(Runtime, Self, RemoveBreakableSelection);
			}
		}
	}
}

void MovementTargetLogic::RemoveEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::RemoveEnemyReference(Runtime, Self, CombatActor);
	const GameValue Exits = Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutExits);
	static_cast<void>(Runtime.RemoveElement(Exits, CombatActorLogic::GetSpawnData(Runtime, CombatActor)));

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) == 1)
	{
		if (CombatActorLogic::IsAlternateDefinition(Runtime, CombatActor) == 0)
		{
			return;
		}

		const GameValue RoomLayoutAp = MovementTargetLogic::CurrentRoom(Runtime, Self);
		Runtime.SetField(RoomLayoutAp,
			FieldId::RoomLayoutEntryIndex,
			IntMath::Subtract(Runtime.Field(RoomLayoutAp, FieldId::RoomLayoutEntryIndex), 1));
		return;
	}

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) != 2)
	{
		return;
	}

	if (CombatActorLogic::HasSpecialName(Runtime, CombatActor) != 0)
	{
		const GameValue RoomLayoutAp = MovementTargetLogic::CurrentRoom(Runtime, Self);
		Runtime.SetField(RoomLayoutAp,
			FieldId::RoomLayoutObjectCount,
			IntMath::Subtract(Runtime.Field(RoomLayoutAp, FieldId::RoomLayoutObjectCount), 1));
	}

	if (MovementTargetLogic::RoomObjectCount(Runtime, Self) > 0)
	{
		return;
	}

	const GameValue Enemies = CombatLogic::GetEnemies(Runtime, Self);

	for (GameValue Index = 0; Index < Runtime.Length(Enemies); Index = IntMath::Add(Index, 1))
	{
		const GameValue EnemieEntry = Runtime.At(Enemies, Index);
		Runtime.Check(EnemieEntry, Kind::CombatActor);
		CombatActorLogic::SetHealth(Runtime, EnemieEntry, 0);
	}

	Runtime.SetField(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutActive, 1);
}

GameValue MovementTargetLogic::ResolveRoom(Engine& Runtime, GameValue MovementTarget)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	return MovementTargetLogic::CreateMovementTarget4(
		Runtime, MovementTarget, Runtime.Field(MovementTarget, FieldId::MovementTargetRoomIndex));
}

GameValue MovementTargetLogic::RoomCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms));
}

GameValue MovementTargetLogic::RoomDisplayValue(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomDisplayValues);
	return Runtime.At(Instance, MovementTargetLogic::RoomType(Runtime, RoomIndex));
}

GameValue MovementTargetLogic::RoomName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomNames);
	return Runtime.At(Instance, MovementTargetLogic::CurrentRoomType(Runtime, Self));
}

GameValue MovementTargetLogic::RoomObjectCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue RoomIndex = 0; RoomIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		Total = IntMath::Add(Total,
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
				FieldId::RoomLayoutObjectCount));
	}

	return Total;
}

GameValue MovementTargetLogic::RoomParameter(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 1;
}

GameValue MovementTargetLogic::RoomType(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomTypes), Index);
}

void MovementTargetLogic::SelectLocation(
	Engine& Runtime, GameValue Self, GameValue MapIndex, GameValue RoomIndex, GameValue EntryIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MovementTargetEntryIndex, MapIndex);
	GameValue Index = 0;

	while (true)
	{
		if (Index >= Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms)))
		{
			return;
		}
		else
		{
			if ((RoomLayoutLogic::ContainsCell(Runtime,
					 Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index),
					 RoomIndex,
					 EntryIndex) != 0) &&
				(RoomLayoutLogic::ContainsCell(Runtime,
					 Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index),
					 RoomIndex,
					 EntryIndex) != 0))
			{
				break;
			}

			Index = IntMath::Add(Index, 1);
		}
	}

	if (Runtime.Field(
			Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index), FieldId::RoomLayoutObjectCount) > 0 &&
		Behavior::MovementTargetCanGrantRewards(Runtime, Self) != 0 &&
		ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 2)
	{
		const GameValue RewardParameter =
			ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);

		if (RewardParameter == Runtime.Field(Self, FieldId::MovementTargetStageIndex))
		{
			const GameValue RewardParameter2 =
				ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 1);

			if (RewardParameter2 < 0)
			{
				return;
			}

			const GameValue NextScene = Runtime.New(Kind::NextScene);
			NextSceneLogic::InitializeNextScene(Runtime, NextScene, Self, RewardParameter2, 0, Index);
			GameLoopLogic::RequestScene(Runtime, NextScene);
			return;
		}
	}

	SceneLogic::OpenPanel(Runtime, Self, TextPanelLogic::CreateTextPanel(Runtime, Self, Index));
}

void MovementTargetLogic::SelectRoom(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = RoomLayoutLogic::Width(Runtime, MovementTargetLogic::CurrentRoom(Runtime, Self));
	const GameValue AdjustedWidth = IntMath::Add(
		Width, Runtime.At(Runtime.At(Runtime.Static(Kind::MovementTarget, Shared::MovementTargetRoomLinks), Index), 0));
	const GameValue Height = RoomLayoutLogic::Height(Runtime, MovementTargetLogic::CurrentRoom(Runtime, Self));
	const GameValue AdjustedHeight = IntMath::Add(Height,
		Runtime.At(Runtime.At(Runtime.Static(Kind::MovementTarget, Shared::MovementTargetRoomLinks), Index), 1));
	GameValue RoomIndex2 = Runtime.Field(Self, FieldId::MovementTargetRoomIndex);
	GameValue Index2 = 0;

	while (true)
	{
		if (Index2 < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms)))
		{
			if (RoomLayoutLogic::Width(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index2)) == AdjustedWidth &&
				RoomLayoutLogic::Height(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), Index2)) == AdjustedHeight)
			{
				RoomIndex2 = Index2;
			}

			Index2 = IntMath::Add(Index2, 1);
		}
		else
		{
			break;
		}
	}

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants);

	if (Runtime.At(Instance,
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex2),
				FieldId::RoomLayoutRoomIndex)) != 2 ||
		Behavior::MovementTargetCanUseSkill(Runtime, Self) == 0)
	{
		MovementTargetLogic::SelectLocation(Runtime, Self, Index, AdjustedWidth, AdjustedHeight);
		return;
	}

	GameValue Total = 0;

	for (GameValue RoomIndex = 0; RoomIndex < Runtime.Length(Runtime.Field(Self, FieldId::MovementTargetRooms));
		RoomIndex = IntMath::Add(RoomIndex, 1))
	{
		Total = IntMath::Add(Total,
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::MovementTargetRooms), RoomIndex),
				FieldId::RoomLayoutEntryIndex));
	}

	if (Total <= 0)
	{
		MovementTargetLogic::SelectLocation(Runtime, Self, Index, AdjustedWidth, AdjustedHeight);
		return;
	}

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue TravelAction = Runtime.New(Kind::TravelAction);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendNumber(
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::MovementTargetSelectRoomLabel)), Total);
	TravelActionLogic::InitializeTravelAction(Runtime,
		TravelAction,
		Self,
		Runtime.FinishText(
			Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::MovementTargetSelectRoomLabel2))),
		1,
		RoomIndex2,
		Total,
		Index,
		AdjustedWidth,
		AdjustedHeight);
	SceneLogic::OpenPanel(Runtime, CurrentScene, TravelAction);
}

GameValue MovementTargetLogic::SelectRoom2(Engine& Runtime, GameValue MovementTarget, GameValue RoomIndex)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	return MovementTargetLogic::CreateMovementTarget4(Runtime, MovementTarget, RoomIndex);
}

void MovementTargetLogic::SetRoomVisibility(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatLogic::GetPlayer(Runtime, Self));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, CombatLogic::GetPlayer(Runtime, Self));
	const GameValue ObjectLabel = Runtime.New(Kind::ObjectLabel);
	const GameValue StageIndex = Runtime.Field(Self, FieldId::MovementTargetStageIndex);
	ObjectLabelLogic::InitializeObjectLabel(
		Runtime, ObjectLabel, StageIndex, Runtime.Field(Self, FieldId::MovementTargetRoomIndex), X, Y, Enabled);
	Runtime.SetField(ObjectLabel, FieldId::ObjectLabelRoomLayouts, Runtime.Field(Self, FieldId::MovementTargetRooms));
	ActorGroupLogic::Enable(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self));
	CombatLogic::SetRoomLabel(Runtime, ObjectLabel);
	ActorGroupLogic::Enable(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self));
}

bool MovementTargetLogic::SetTravelFlag(Engine& Runtime, GameValue MovementTarget, GameValue)
{
	Frame Scope(Runtime, Kind::MovementTarget, __FUNCTION__);

	Runtime.SetField(MovementTarget, FieldId::MovementTargetLoading, 1);
	return true;
}

GameValue MovementTargetLogic::StageMaximumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LevelFactors = Runtime.Static(Kind::Combat, Shared::CombatLevelFactors);
	const GameValue Difficulty = Runtime.At(LevelFactors, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
	return IntMath::Add(
		Difficulty, Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 1));
}

GameValue MovementTargetLogic::StageMinimumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LevelFactors = Runtime.Static(Kind::Combat, Shared::CombatLevelFactors);
	const GameValue Difficulty = Runtime.At(LevelFactors, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
	const GameValue StageIndexEntry =
		Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 0);
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
	return IntMath::Add(Difficulty,
		TextLayoutLogic::RandomInRange(Runtime,
			StageIndexEntry,
			Runtime.At(Runtime.At(Instance2, Runtime.Field(Self, FieldId::MovementTargetStageIndex)), 1)));
}

GameValue MovementTargetLogic::StageName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageNames);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
}

GameValue MovementTargetLogic::StageVariant(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageVariants);
	const GameValue StageIndexEntry = Runtime.At(Instance, Runtime.Field(Self, FieldId::MovementTargetStageIndex));
	return int8_t(std::max<GameValue>(0, Runtime.At(StageIndexEntry, TextLayoutLogic::RandomBelow(Runtime, 4))));
}

GameValue MovementTargetLogic::StartRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MovementTargetRoomIndex);
}

void MovementTargetLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::Tick(Runtime, Self);

	if (MovementTargetLogic::CurrentRoomFlag(Runtime, Self) != 2)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MovementTargetEnemyActor) == 0)
	{
		return;
	}

	if (ActorOwnerLogic::GetHealth(Runtime, Runtime.Field(Self, FieldId::MovementTargetEnemyActor)) <= 0)
	{
		return;
	}

	if (Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 8) != 0)
	{
		return;
	}

	if (Runtime.Length(Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutExits)) >= 7)
	{
		return;
	}

	const GameValue RandomInRange =
		TextLayoutLogic::RandomInRange(Runtime, 64, IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Self), 64));
	const GameValue RandomInRange2 = TextLayoutLogic::RandomInRange(
		Runtime, RandomRules::MovementTargetTickMinimum, RandomRules::MovementTargetTickMaximum);
	const GameValue TickCells = Runtime.Array(Kind::ArrayOfInt, 3);
	Runtime.SetAt(TickCells, 0, Behavior::MovementTargetStageVariant(Runtime, Self));
	Runtime.SetAt(TickCells, 1, Behavior::MovementTargetStageMinimumLevel(Runtime, Self));
	Runtime.SetAt(TickCells, 2, 0);

	const GameValue TickCellEntry = Runtime.At(TickCells, 0);
	const GameValue CombatActor = MovementTargetLogic::CreateCombatActor(
		Runtime, Self, TickCellEntry, Runtime.At(TickCells, 1), RandomInRange, 0, RandomInRange2);
	CombatActorLogic::SetSpawnData(Runtime, CombatActor, TickCells);
	Runtime.AppendElement(
		Runtime.Field(MovementTargetLogic::CurrentRoom(Runtime, Self), FieldId::RoomLayoutExits), TickCells);
	const GameValue CombatSceneEffect = Runtime.New(Kind::CombatSceneEffect);
	CombatSceneEffectLogic::InitializeCombatSceneEffect(Runtime, CombatSceneEffect, Self, CombatActor);
	static_cast<void>(
		ActorGroupLogic::SelectWorldObject(Runtime, CombatLogic::CurrentActorGroup(Runtime, Self), CombatSceneEffect));
}

void MovementTargetLogic::UpdateRewards(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::MovementTargetCanGrantRewards(Runtime, Self) != 0)
	{
		if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 2)
		{
			const GameValue RewardParameter2 =
				ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);

			if (RewardParameter2 == Runtime.Field(Self, FieldId::MovementTargetStageIndex))
			{
				ItemRewardsLogic::GrantRewards(Runtime, SaveGameLogic::ReadItemRewards(Runtime));
			}
		}

		if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 3)
		{
			const GameValue RewardParameter2 =
				ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);

			if (RewardParameter2 == Runtime.Field(Self, FieldId::MovementTargetStageIndex))
			{
				const GameValue RewardParameter =
					ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 1);

				if (RewardParameter >= 0)
				{
					const GameValue MissionScene = Runtime.New(Kind::MissionScene);
					MissionSceneLogic::InitializeMissionScene(Runtime, MissionScene, Self, RewardParameter, 1);
					GameLoopLogic::RequestScene(Runtime, MissionScene);
					return;
				}

				ItemRewardsLogic::GrantRewards(Runtime, SaveGameLogic::ReadItemRewards(Runtime));
				MovementTargetLogic::CheckRoomExit(Runtime, Self);
				return;
			}
		}
	}

	MovementTargetLogic::CheckRoomExit(Runtime, Self);
}
