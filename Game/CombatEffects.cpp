#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue ActorEffectLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorEffectDamage);
}

GameValue ActorEffectLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCalculateHitValue(
		Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit), BattleObject, AttackPower);
}

void ActorEffectLogic::CollectUnits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::ActorEffectTargets,
		Behavior::BattleUnitCollectTargets(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit)));
}

GameValue ActorEffectLogic::CollisionExtent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCombatLevel(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit));
}

GameValue ActorEffectLogic::CollisionTop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectAccuracy(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit));
}

GameValue ActorEffectLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCriticalMultiplier(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit));
}

GameValue ActorEffectLogic::FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 10);

	if (Runtime.Field(Self, FieldId::ActorEffectTargets) != 0)
	{
		GameValue VectorSize = Runtime.Length(Runtime.Field(Self, FieldId::ActorEffectTargets));

		while (true)
		{
			VectorSize = IntMath::Add(VectorSize, -1);

			if (VectorSize >= 0)
			{
				const GameValue TargetEntry = Runtime.At(Runtime.Field(Self, FieldId::ActorEffectTargets), VectorSize);
				Runtime.Check(TargetEntry, Kind::BattleObject);

				if (Behavior::BattleObjectIntersectsHitBounds(Runtime, TargetEntry, HitBounds) != 0)
				{
					Runtime.AppendElement(Collection, TargetEntry);
					continue;
				}
			}
			else
			{
				break;
			}
		}
	}

	return Collection;
}

GameValue ActorEffectLogic::GetOwner(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorEffectBattleUnit);
}

bool ActorEffectLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

GameValue ActorEffectLogic::HitChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCriticalChance(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit));
}

void ActorEffectLogic::InitializeActorEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue Code,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleEffectLogic::InitializeBattleEffect(
		Runtime, Self, BattleObjectLogic::GetCombat(Runtime, BattleUnit), Code, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::ActorEffectBattleUnit, BattleUnit);
	Runtime.SetField(Self, FieldId::ActorEffectDamage, Damage);
}

GameValue ActorEffectLogic::ModifyOutgoingDamage(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectModifyOutgoingDamage(
		Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit), BattleObject, Damage, DamageType);
}

void ActorEffectLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ActorEffectBattleUnit) != 0)
	{
		Behavior::BattleObjectOnEffectHit(Runtime, Runtime.Field(Self, FieldId::ActorEffectBattleUnit), Self, Target);
	}

	if (Behavior::ActorEffectHasExpired(Runtime, Self) == 0)
	{
		return;
	}

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::ActorEffectTargets), Target));
}

void ActorEffectLogic::OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::ActorEffectHasExpired(Runtime, Self) == 0)
	{
		return;
	}

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::ActorEffectTargets), BattleUnit));
}

GameValue ActorTextEffectLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HitValue = ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	return IntMath::Add(HitValue,
		Behavior::BattleUnitAdditionalDamage(Runtime, ActorEffectLogic::GetOwner(Runtime, Self), BattleObject));
}

bool ActorTextEffectLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void ActorTextEffectLogic::InitializeActorTextEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue Code,
	GameValue OriginX,
	GameValue Elevation,
	GameValue OriginY,
	GameValue Direction,
	GameValue PositionOffset)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, Code, OriginX, Elevation, OriginY, Direction);
	Runtime.SetField(Self, FieldId::ActorTextEffectOriginX, OriginX);
	Runtime.SetField(Self, FieldId::ActorTextEffectOriginY, OriginY);
	Runtime.SetField(Self, FieldId::ActorTextEffectDuration, 0);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	ActorTextEffectLogic::SetFacing(Runtime, Self, AnimatedObjectLogic::GetFacing(Runtime, BattleUnit));
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	Runtime.SetField(Self, FieldId::ActorTextEffectRoomWidth, Behavior::CombatMapWidth(Runtime, Combat));
	Runtime.SetField(Self, FieldId::ActorTextEffectPositionOffset, PositionOffset);
	ActorEffectLogic::CollectUnits(Runtime, Self);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 12, 8);
	ActorTextEffectLogic::UpdatePosition(Runtime, Self);

	if (Code != 10)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, TextLayoutLogic::RandomBelow(Runtime, 3));
}

void ActorTextEffectLogic::OnHit(
	Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);

	if (Runtime.Field(Self, FieldId::ActorTextEffectHitActive) == 0)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
	}

	ActorTextEffectLogic::UpdatePosition(Runtime, Self);
}

void ActorTextEffectLogic::OnImpact(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ActorTextEffectHitActive) == 0)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
	}

	ActorTextEffectLogic::UpdatePosition(Runtime, Self);
}

void ActorTextEffectLogic::OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);

	if (Runtime.Field(Self, FieldId::ActorTextEffectHitActive) == 0)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
	}

	ActorTextEffectLogic::UpdatePosition(Runtime, Self);
}

void ActorTextEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Step = Runtime.Field(Self, FieldId::ActorTextEffectCurrentStep);
	const GameValue RoomWidth = Runtime.Field(Self, FieldId::ActorTextEffectRoomWidth);
	const GameValue Distance = Runtime.Field(Self, FieldId::ActorTextEffectDuration) + Step;

	if (Step <= 0 || RoomWidth <= 0 || Distance > RoomWidth * 2 + Step)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
		return;
	}

	const GameValue Angle = Runtime.Field(Self, FieldId::ActorTextEffectElapsedTicks);
	const GameValue PreviousX = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue PreviousY = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue X = Runtime.Field(Self, FieldId::ActorTextEffectOriginX) +
		IntMath::ShiftRight(IntMath::Multiply(Distance, TextLayoutLogic::Cosine(Runtime, Angle)), 10);
	const GameValue Y = Runtime.Field(Self, FieldId::ActorTextEffectOriginY) +
		IntMath::ShiftRight(IntMath::Multiply(Distance, TextLayoutLogic::Sine(Runtime, Angle)), 10);
	const GameValue Elevation = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
	Runtime.SetField(Self, FieldId::ActorTextEffectDuration, Distance);
	Behavior::BattleObjectSetPosition(Runtime, Self, X, Elevation, Y);

	// Include the last step up to the room edge, even if the new center has already crossed it.
	const GameValue Width = CombatRules::ActorTextEffectOnTickHitWidth;
	const GameValue Height = CombatRules::ActorTextEffectOnTickHitHeight;
	const GameValue Depth = CombatRules::ActorTextEffectOnTickHitDepth;
	const GameValue HitBounds = Runtime.New(Kind::HitBounds);
	HitBoundsLogic::InitializeHitBounds(Runtime,
		HitBounds,
		std::min(PreviousX, X) - Width / 2,
		Elevation - Height / 2,
		std::min(PreviousY, Y) - Depth / 2,
		Width + std::abs(X - PreviousX),
		Height,
		Depth + std::abs(Y - PreviousY));
	BattleObjectLogic::ResolveAreaHits(Runtime,
		Self,
		HitBounds,
		0,
		0,
		ActorEffectLogic::AttackPower(Runtime, Self),
		0,
		CombatRules::ActorTextEffectOnTickAttackPower,
		1);

	if (X < 0 || X >= RoomWidth)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
	}
}

void ActorTextEffectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::SetFacing(Runtime, Self, Facing);
	Runtime.SetField(Self, FieldId::ActorTextEffectCurrentStep, 24);

	if (Facing == 0)
	{
		Runtime.SetField(Self, FieldId::ActorTextEffectElapsedTicks, 0);
	}
	else
	{
		Runtime.SetField(Self, FieldId::ActorTextEffectElapsedTicks, CombatRules::ActorTextEffectSetFacingElapsedTicks);
	}

	if (BattleEffectLogic::GetHitMode(Runtime, Self) != 10)
	{
		return;
	}

	const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::ActorTextEffectElapsedTicks);
	Runtime.SetField(Self,
		FieldId::ActorTextEffectElapsedTicks,
		IntMath::Add(ElapsedTicks,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::ActorTextEffectSetFacingMinimum, RandomRules::ActorTextEffectSetFacingMaximum)));
}

void ActorTextEffectLogic::UpdatePosition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);
	const GameValue PositionOffset = RandomBelow < Runtime.Field(Self, FieldId::ActorTextEffectPositionOffset);
	Runtime.SetField(Self, FieldId::ActorTextEffectHitActive, PositionOffset);
}

void CaptionEffectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue X2 = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedSelf =
		IntMath::Add(X2, IntMath::Subtract(X, Runtime.Field(Self, FieldId::CaptionEffectElapsedTicks)));
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb202020);
	const GameValue AdjustedAdjustedSelf = IntMath::Subtract(IntMath::Subtract(0, AdjustedSelf), 12);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedAdjustedSelf,
		IntMath::Subtract(IntMath::Subtract(0, Y), 6),
		LayoutRules::CaptionEffectDrawFillArcWidth,
		LayoutRules::CaptionEffectDrawFillArcHeight,
		0,
		360);
}

void CaptionEffectLogic::InitializeCaptionEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue ElapsedTicks,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 7, ElapsedTicks, 0, Elevation, SpawnY);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	Runtime.SetField(Self,
		FieldId::CaptionEffectOffsetX,
		TextLayoutLogic::RandomInRange(Runtime, RandomRules::CaptionEffectMinimum, RandomRules::CaptionEffectMaximum));
	Runtime.SetField(Self, FieldId::CaptionEffectElapsedTicks, ElapsedTicks);
	Runtime.SetField(Self, FieldId::CaptionEffectDuration, 0);
	Runtime.SetField(Self, FieldId::CaptionEffectOffsetY, LayoutRules::CaptionEffectOffsetY);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 10, 12);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void CaptionEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::CaptionEffectOffsetX) > 0)
			{
				const GameValue OffsetX = Runtime.Field(Self, FieldId::CaptionEffectOffsetX);
				Runtime.SetField(Self,
					FieldId::CaptionEffectOffsetX,
					TextLayoutLogic::Maximum(
						Runtime, 0, IntMath::Subtract(OffsetX, Runtime.Field(Self, FieldId::CaptionEffectOffsetY))));
				const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::CaptionEffectElapsedTicks);
				const GameValue OffsetX2 = Runtime.Field(Self, FieldId::CaptionEffectOffsetX);
				const GameValue AdjustedElapsedTicks = IntMath::Add(ElapsedTicks,
					IntMath::ShiftRight(
						IntMath::Multiply(OffsetX2,
							TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::CaptionEffectCaptionOffset))),
						10));
				const GameValue Duration = Runtime.Field(Self, FieldId::CaptionEffectDuration);
				const GameValue OffsetX3 = Runtime.Field(Self, FieldId::CaptionEffectOffsetX);
				const GameValue AdjustedDuration = IntMath::Add(Duration,
					IntMath::ShiftRight(
						IntMath::Multiply(OffsetX3,
							TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::CaptionEffectCaptionOffset))),
						10));
				Behavior::BattleObjectSetPosition(
					Runtime, Self, AdjustedElapsedTicks, AdjustedDuration, WorldObjectLogic::GetY2(Runtime, Self));
				Runtime.SetField(Self,
					FieldId::CaptionEffectOffsetY,
					IntMath::Add(Runtime.Field(Self, FieldId::CaptionEffectOffsetY), 1));
				return;
			}

			BattleEffectLogic::SetEffectValue(Runtime, Self, 0);
			AnimatedObjectLogic::StartAction(Runtime, Self, 1);

			if (ActorEffectLogic::AttackPower(Runtime, Self) <= 0)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-24,
				-40,
				-12,
				CombatRules::CaptionEffectOnTickHitWidth,
				CombatRules::CaptionEffectOnTickHitHeight,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				1,
				ActorEffectLogic::AttackPower(Runtime, Self),
				0,
				CombatRules::CaptionEffectOnTickHitHeightStep2);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CaptionEffectOnTickAmplitude,
				CombatRules::CaptionEffectOnTickDurationTicks);

			if (TextLayoutLogic::RandomBelow(Runtime, 2) != 0)
			{
				return;
			}

			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			BattleEffectLogic::InitializeBattleEffectByType(
				Runtime, BattleEffect, Combat2, 4, X, 0, Y, 0, AnimatedObjectLogic::GetFacing(Runtime, Self));
			CombatLogic::AddActor(Runtime, Combat, BattleEffect);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CaptionEffectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::SetFacing(Runtime, Self, Facing);

	if (Facing == 0)
	{
		Runtime.SetField(Self, FieldId::CaptionEffectCaptionOffset, 292);
	}
	else
	{
		Runtime.SetField(Self, FieldId::CaptionEffectCaptionOffset, 248);
	}

	const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::CaptionEffectElapsedTicks);
	const GameValue OffsetX = Runtime.Field(Self, FieldId::CaptionEffectOffsetX);
	const GameValue AdjustedElapsedTicks = IntMath::Add(ElapsedTicks,
		IntMath::ShiftRight(
			IntMath::Multiply(
				OffsetX, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::CaptionEffectCaptionOffset))),
			10));
	const GameValue Duration = Runtime.Field(Self, FieldId::CaptionEffectDuration);
	const GameValue OffsetX2 = Runtime.Field(Self, FieldId::CaptionEffectOffsetX);
	const GameValue AdjustedDuration = IntMath::Add(Duration,
		IntMath::ShiftRight(
			IntMath::Multiply(
				OffsetX2, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::CaptionEffectCaptionOffset))),
			10));
	Behavior::BattleObjectSetPosition(
		Runtime, Self, AdjustedElapsedTicks, AdjustedDuration, WorldObjectLogic::GetY2(Runtime, Self));
}

void CombatAuraLogic::InitializeCombatAura(
	Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, Self, Runtime.Intern(GameMessages::CombatAuraSetupLabel), SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self,
		FieldId::CombatAuraFrameIndex,
		TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::CombatAuraMaximum));
}

void CombatAuraLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void CombatAuraLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::Translate(
		Runtime, Self, 0, 0, IntMath::Subtract(0, Runtime.Field(Self, FieldId::CombatAuraFrameIndex)));
	AnimatedObjectLogic::Tick(Runtime, Self);
}

void CombatSceneEffectLogic::InitializeCombatSceneEffect(
	Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, CombatActor);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, CombatActor);
	BattleEffectLogic::InitializeBattleEffect(
		Runtime, Self, MovementTarget, 18, X, VerticalOffset, WorldObjectLogic::GetY2(Runtime, CombatActor));
	Runtime.SetField(Self, FieldId::CombatSceneEffectCombatActor, CombatActor);
}

void CombatSceneEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 1)
	{
		return;
	}

	if (Behavior::CombatCanAwardDrops(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)) != 0)
	{
		return;
	}

	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	Behavior::CombatAddEnemy(Runtime, Combat, Runtime.Field(Self, FieldId::CombatSceneEffectCombatActor));
}

void CompanionEffectLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::CompanionEffectAttackPercent)
	{
		ActorOwnerLogic::Attack(Runtime, Self);
		return;
	}

	CompanionEffectLogic::ClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	if (BattleUnitLogic::CheckEffectTimers(Runtime, Self) == 0)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 4);
}

void CompanionEffectLogic::ClearStatuses(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);

	if (X < 32)
	{
		Behavior::BattleObjectSetFacing(Runtime, Self, 0);
		return;
	}

	if (X > IntMath::Subtract(Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), 32))
	{
		Behavior::BattleObjectSetFacing(Runtime, Self, 2);
		return;
	}

	ActorOwnerLogic::ClearStatuses(Runtime, Self);
}

void CompanionEffectLogic::InitializeCompanionEffect(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CompanionLogic::InitializeCompanion(Runtime, Self, BattleUnit, 2, SpawnX, Elevation, SpawnY);
}

void CompanionEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 32 : -32;
			WorldObjectLogic::Translate(Runtime, Self, FacingOffset, 0, 0);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::CompanionEffectOnFrameChangedSpeedX,
				BattleObjectLogic::FacingAngle(Runtime, Self));
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-48,
				-48,
				-8,
				CombatRules::CompanionEffectOnFrameChangedHitWidth,
				CombatRules::CompanionEffectOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CompanionEffectOnFrameChangedAttackPower),
				CombatRules::CompanionEffectOnFrameChangedHitWidthStep2,
				CombatRules::CompanionEffectOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex < 2)
			{
				return;
			}

			if (FrameIndex > 4)
			{
				return;
			}

			const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 24 : -24;
			WorldObjectLogic::Translate(Runtime, Self, FacingOffset, 0, 0);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::CompanionEffectOnFrameChangedSpeedXStep2,
				BattleObjectLogic::FacingAngle(Runtime, Self));
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-48,
				-48,
				-8,
				CombatRules::CompanionEffectOnFrameChangedHitWidth,
				CombatRules::CompanionEffectOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CompanionEffectOnFrameChangedAttackPower),
				CombatRules::CompanionEffectOnFrameChangedHitWidthStep2,
				CombatRules::CompanionEffectOnFrameChangedHitHeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CompanionEffectLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			BattleUnitLogic::StartMovement(Runtime, Target, 4, BattleObjectLogic::FacingAngle(Runtime, Self));
			return;
		}
		case 4:
		{
			BattleUnitLogic::StartMovement(Runtime, Target, 4, BattleObjectLogic::FacingAngle(Runtime, Self));
			BattleUnitLogic::Launch(Runtime, Target, 4);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CompanionEffectLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::OnStateChange(Runtime, Self, StateIndex);
	const GameValue TotalStateIndex = IntMath::Add(StateIndex, -1);
	const GameValue StateModifier =
		Behavior::BattleObjectStateModifier(Runtime, CompanionLogic::GetOwner(Runtime, Self));
	GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		2);
	GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		0);
	GameValue InstanceEntry3 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		1);

	if (StateModifier > 0)
	{
		InstanceEntry = IntMath::Add(InstanceEntry,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectMaxHealth(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry2 = IntMath::Add(InstanceEntry2,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectAttackPower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry3 = IntMath::Add(InstanceEntry3,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectDefensePower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
	}

	ActorOwnerLogic::SetStateModifier(Runtime, Self, InstanceEntry);
	ActorOwnerLogic::SetAttackPower(Runtime, Self, InstanceEntry2);
	ActorOwnerLogic::SetDefensePower(Runtime, Self, InstanceEntry3);
	ActorOwnerLogic::AdvanceTimers(Runtime, Self);
	BattleUnitLogic::RestoreHealth(Runtime, Self);
}

GameValue CompanionEffectLogic::VerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 16;
}

GameValue CompanionEffectLogic::VerticalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 160;
}

void CompanionGlowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::Draw4(Runtime, Self, Context, RangeMath);

	if (Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject) == 0)
	{
		const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
		AnimatedObjectLogic::InitializeAnimatedObject(
			Runtime, AnimatedObject, Runtime.Intern(GameMessages::CombatActorDrawLabel), 0, 0, 0);
		Runtime.SetField(Self, FieldId::CompanionGlowAnimatedObject, AnimatedObject);
		Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject));
		Behavior::WorldObjectSetActive(Runtime, Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject), 1);
		Runtime.SetField(Self, FieldId::CompanionGlowAnimationTicks, CombatRules::CompanionGlowDrawAnimationTicks);
	}

	if (Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject) == 0)
	{
		return;
	}

	const GameValue AnimatedObjectA = Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	Behavior::WorldObjectSetPosition(Runtime, AnimatedObjectA, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
	Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject));
	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject), Context, RangeMath);
}

void CompanionGlowLogic::InitializeCompanionGlow(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CompanionLogic::InitializeCompanion(Runtime, Self, BattleUnit, 1, SpawnX, Elevation, SpawnY);
	BattleUnitLogic::SetHorizontalValue(Runtime, Self, 4);
	BattleUnitLogic::SetVerticalValue(Runtime, Self, 2);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 32, 64, 12);
}

void CompanionGlowLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnDetach(Runtime, Self);

	if (Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject) == 0)
	{
		return;
	}

	Behavior::AnimatedObjectOnDetach(Runtime, Runtime.Field(Self, FieldId::CompanionGlowAnimatedObject));
	Runtime.SetField(Self, FieldId::CompanionGlowAnimatedObject, 0);
}

void CompanionGlowLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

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
				CombatRules::CompanionGlowOnFrameChangedHitWidth,
				CombatRules::CompanionGlowOnFrameChangedHitHeight,
				12);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CompanionGlowOnFrameChangedAttackPower),
				CombatRules::CompanionGlowOnFrameChangedHitWidthStep2,
				CombatRules::CompanionGlowOnFrameChangedHitHeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CompanionGlowLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::StartMovement(
		Runtime, Target, 4, BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
}

void CompanionGlowLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::OnStateChange(Runtime, Self, StateIndex);
	const GameValue TotalStateIndex = IntMath::Add(StateIndex, -1);
	const GameValue StateModifier =
		Behavior::BattleObjectStateModifier(Runtime, CompanionLogic::GetOwner(Runtime, Self));
	GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		2);
	GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		0);
	GameValue InstanceEntry3 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateLimits),
			TotalStateIndex),
		1);

	if (StateModifier > 0)
	{
		InstanceEntry = IntMath::Add(InstanceEntry,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectMaxHealth(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry2 = IntMath::Add(InstanceEntry2,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectAttackPower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry3 = IntMath::Add(InstanceEntry3,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectDefensePower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
	}

	ActorOwnerLogic::SetStateModifier(Runtime, Self, InstanceEntry);
	ActorOwnerLogic::SetAttackPower(Runtime, Self, InstanceEntry2);
	ActorOwnerLogic::SetDefensePower(Runtime, Self, InstanceEntry3);
	ActorOwnerLogic::AdvanceTimers(Runtime, Self);
	BattleUnitLogic::RestoreHealth(Runtime, Self);
}

void CompanionGlowLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::OnTick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::CompanionGlowAnimationTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::CompanionGlowAnimationTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::CompanionGlowAnimationTicks), 1));
		return;
	}

	Runtime.SetField(Self, FieldId::CompanionGlowAnimationTicks, CombatRules::CompanionGlowOnTickAnimationTicks);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-64,
		-128,
		-24,
		CombatRules::CompanionGlowOnTickHitWidth,
		CombatRules::CompanionGlowOnTickHitHeight,
		48);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		4,
		BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::CompanionGlowOnTickAttackPower),
		0,
		0);
}

void DisplacementEffectLogic::InitializeDisplacementEffect(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleEffectLogic::InitializeBattleEffect(Runtime, Self, Combat, 25, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self,
		FieldId::DisplacementEffectElapsedTicks,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::DisplacementEffectMinimum, RandomRules::DisplacementEffectMaximum));
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
}

void DisplacementEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::Translate(Runtime, Self, 0, -1, 0);

	if (Runtime.Field(Self, FieldId::DisplacementEffectElapsedTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::DisplacementEffectElapsedTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::DisplacementEffectElapsedTicks), 1));
		return;
	}

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void EffectPulseLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EffectPulsePulseIndex) > 0)
	{
		return;
	}

	BattleObjectLogic::DrawContent(Runtime, Self, Context, RangeMath);
}

void EffectPulseLogic::InitializeEffectPulse(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 32, SpawnX, 0, Elevation, SpawnY);
	ActorEffectLogic::CollectUnits(Runtime, Self);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 10, 16);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	Runtime.SetField(Self, FieldId::EffectPulsePulseIndex, 8);
}

void EffectPulseLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 2)
	{
		return;
	}

	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::EffectPulseOnFrameChangedAmplitude,
		CombatRules::EffectPulseOnFrameChangedDurationTicks);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-24,
		-128,
		-8,
		CombatRules::EffectPulseOnFrameChangedHitWidth,
		CombatRules::EffectPulseOnFrameChangedHitHeight,
		16);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		3,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::EffectPulseOnFrameChangedHitWidthStep2,
		CombatRules::EffectPulseOnFrameChangedHitHeightStep2);
}

void EffectPulseLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EffectPulsePulseIndex) > 0)
	{
		Runtime.SetField(Self,
			FieldId::EffectPulsePulseIndex,
			IntMath::Subtract(Runtime.Field(Self, FieldId::EffectPulsePulseIndex), 1));
		return;
	}

	BattleObjectLogic::Tick(Runtime, Self);
}

void EffectTargetLogic::InitializeEffectTarget(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue EndX,
	GameValue,
	GameValue EndY,
	GameValue StartY,
	GameValue Direction,
	GameValue FrameStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(
		Runtime, Self, BattleUnit, 8, EndX, SpawnRules::EffectTargetElevation, EndY, Direction);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	Runtime.SetField(Self, FieldId::EffectTargetEndX, EndX);
	Runtime.SetField(Self, FieldId::EffectTargetEndY, EndY);
	Runtime.SetField(Self, FieldId::EffectTargetStartX, LayoutRules::EffectTargetStartX);
	Runtime.SetField(Self, FieldId::EffectTargetStartY, StartY);
	Runtime.SetField(Self, FieldId::EffectTargetElapsedTicks, CombatRules::EffectTargetElapsedTicks);
	Runtime.SetField(Self, FieldId::EffectTargetFrameStep, FrameStep);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void EffectTargetLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-12,
				-12,
				-12,
				CombatRules::EffectTargetOnFrameChangedHitWidth,
				CombatRules::EffectTargetOnFrameChangedHitHeight,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				3,
				ActorEffectLogic::AttackPower(Runtime, Self),
				0,
				CombatRules::EffectTargetOnFrameChangedHitHeightStep2);
			return;
		}
		case 1:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-16,
				-16,
				-16,
				CombatRules::EffectTargetOnFrameChangedHitWidthStep2,
				CombatRules::EffectTargetOnFrameChangedHitHeightStep3,
				32);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				3,
				Runtime.Field(Self, FieldId::EffectTargetFrameStep),
				0,
				CombatRules::EffectTargetOnFrameChangedHitHeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void EffectTargetLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			Runtime.SetField(Self,
				FieldId::EffectTargetEndX,
				WorldObjectLogic::GetX2(Runtime, ActorEffectLogic::GetOwner(Runtime, Self)));
			Runtime.SetField(Self,
				FieldId::EffectTargetEndY,
				WorldObjectLogic::GetY2(Runtime, ActorEffectLogic::GetOwner(Runtime, Self)));
			const GameValue EndX = Runtime.Field(Self, FieldId::EffectTargetEndX);
			const GameValue StartX = Runtime.Field(Self, FieldId::EffectTargetStartX);
			const GameValue AdjustedEndX = IntMath::Add(EndX,
				IntMath::ShiftRight(
					IntMath::Multiply(
						StartX, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::EffectTargetStartY))),
					10));
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			const GameValue EndY = Runtime.Field(Self, FieldId::EffectTargetEndY);
			const GameValue StartX2 = Runtime.Field(Self, FieldId::EffectTargetStartX);
			Behavior::BattleObjectSetPosition(Runtime,
				Self,
				AdjustedEndX,
				VerticalOffset,
				IntMath::Add(EndY,
					IntMath::ShiftRight(
						IntMath::Multiply(
							StartX2, TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::EffectTargetStartY))),
						11)));

			if (Runtime.Field(Self, FieldId::EffectTargetElapsedTicks) > 0)
			{
				const GameValue StartX3 = Runtime.Field(Self, FieldId::EffectTargetStartX);
				Runtime.SetField(Self,
					FieldId::EffectTargetStartX,
					IntMath::Add(
						StartX3, IntMath::ShiftRight(Runtime.Field(Self, FieldId::EffectTargetElapsedTicks), 3)));
				const GameValue StartY = Runtime.Field(Self, FieldId::EffectTargetStartY);
				Runtime.SetField(Self,
					FieldId::EffectTargetStartY,
					IntMath::Add(StartY, Runtime.Field(Self, FieldId::EffectTargetElapsedTicks)));
				Runtime.SetField(Self,
					FieldId::EffectTargetElapsedTicks,
					IntMath::Subtract(Runtime.Field(Self, FieldId::EffectTargetElapsedTicks), 1));
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 1);
			BattleEffectLogic::SetEffectValue(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void FollowEffectLogic::InitializeFollowEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 15, SpawnX, Elevation, SpawnY, Direction);
	BattleEffectLogic::SetEffectValue(Runtime, Self, 9);
	Runtime.SetField(Self,
		FieldId::FollowEffectHitBounds,
		BattleObjectLogic::CreateHitBounds2(
			Runtime, Self, -60, -10, -32, CombatRules::FollowEffectHitWidth, CombatRules::FollowEffectHitHeight, 64));
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void FollowEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 2)
	{
		return;
	}

	const GameValue Targets =
		ActorEffectLogic::FindTargets(Runtime, Self, Runtime.Field(Self, FieldId::FollowEffectHitBounds));

	for (GameValue Index = 0; Index < Runtime.Length(Targets); Index = IntMath::Add(Index, 1))
	{
		const GameValue TargetEntry = Runtime.At(Targets, Index);
		Runtime.Check(TargetEntry, Kind::BattleObject);
		const GameValue Owner = ActorEffectLogic::GetOwner(Runtime, Self);
		Behavior::BattleObjectResolveContact(Runtime,
			TargetEntry,
			Owner,
			-1,
			BattleObjectLogic::ReduceFirstChannel(Runtime, TargetEntry, ActorEffectLogic::AttackPower(Runtime, Self)),
			0);

		if (Runtime.Is(TargetEntry, Kind::BattleUnit) != 0)
		{
			Runtime.Check(TargetEntry, Kind::BattleUnit);
			BattleUnitLogic::SetAttribute(Runtime, TargetEntry, 1, GameLoopLogic::TicksPerSecond(Runtime));
		}
	}
}

void FollowEffectLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::SetAttribute(Runtime, Target, 1, GameLoopLogic::TicksPerSecond(Runtime));
}

void GroupEffectLogic::InitializeGroupEffect(Engine& Runtime,
	GameValue Self,
	GameValue CurseHero,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue FrameStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, CurseHero, 1, SpawnX, 0, Elevation, 0);
	Runtime.SetField(Self, FieldId::GroupEffectFrameStep, FrameStep);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void GroupEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 1)
	{
		return;
	}

	const GameValue Targets = ActorEffectLogic::FindTargets(Runtime,
		Self,
		BattleObjectLogic::CreateHitBounds2(Runtime,
			Self,
			-24,
			-48,
			-12,
			CombatRules::GroupEffectOnFrameChangedHitWidth,
			CombatRules::GroupEffectOnFrameChangedHitHeight,
			24));

	for (GameValue Index = 0; Index < Runtime.Length(Targets); Index = IntMath::Add(Index, 1))
	{
		if (Runtime.Is(Runtime.At(Targets, Index), Kind::BattleUnit) != 0)
		{
			const GameValue TargetEntry = Runtime.At(Targets, Index);
			Runtime.Check(TargetEntry, Kind::BattleUnit);
			BattleUnitLogic::BeginAttack(Runtime, TargetEntry);
			BattleUnitLogic::SetDelay(Runtime, TargetEntry, CombatRules::GroupEffectOnFrameChangedDelayTicks);
			BattleUnitLogic::StartMovement(
				Runtime, TargetEntry, 6, IntMath::Add(Runtime.Field(Self, FieldId::GroupEffectFrameStep), 180));
		}
	}
}

void HitTextLogic::InitializeHitText(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CompanionLogic::InitializeCompanion(Runtime, Self, BattleUnit, 0, SpawnX, Elevation, SpawnY);
	BattleUnitLogic::SetHorizontalValue(Runtime, Self, 4);
	BattleUnitLogic::SetVerticalValue(Runtime, Self, 2);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 32, 64, 12);
}

void HitTextLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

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
				24,
				-48,
				-8,
				CombatRules::HitTextOnFrameChangedHitWidth,
				CombatRules::HitTextOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				Behavior::ActorOwnerAttackPower(Runtime, Self),
				CombatRules::HitTextOnFrameChangedHitWidthStep2,
				CombatRules::HitTextOnFrameChangedHitHeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void HitTextLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::StartMovement(
		Runtime, Target, 4, BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
}

void HitTextLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue StateIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorOwnerLogic::OnStateChange(Runtime, Self, StateIndex);
	const GameValue TotalStateIndex = IntMath::Add(StateIndex, -1);
	const GameValue StateModifier =
		Behavior::BattleObjectStateModifier(Runtime, CompanionLogic::GetOwner(Runtime, Self));
	GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateBonuses),
			TotalStateIndex),
		2);
	GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateBonuses),
			TotalStateIndex),
		0);
	GameValue InstanceEntry3 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorStateBonuses),
			TotalStateIndex),
		1);

	if (StateModifier > 0)
	{
		InstanceEntry = IntMath::Add(InstanceEntry,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectMaxHealth(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry2 = IntMath::Add(InstanceEntry2,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectAttackPower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
		InstanceEntry3 = IntMath::Add(InstanceEntry3,
			TextLayoutLogic::ScaleRatio(Runtime,
				StateModifier,
				100,
				Behavior::BattleObjectDefensePower(Runtime, CompanionLogic::GetOwner(Runtime, Self))));
	}

	ActorOwnerLogic::SetStateModifier(Runtime, Self, InstanceEntry);
	ActorOwnerLogic::SetAttackPower(Runtime, Self, InstanceEntry2);
	ActorOwnerLogic::SetDefensePower(Runtime, Self, InstanceEntry3);
	ActorOwnerLogic::AdvanceTimers(Runtime, Self);
	BattleUnitLogic::RestoreHealth(Runtime, Self);
}

void MotionEffectLogic::InitializeMotionEffect(Engine& Runtime, GameValue Self, GameValue Combat, GameValue Companion)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Companion);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Companion);
	BattleEffectLogic::InitializeBattleEffect(
		Runtime, Self, Combat, 9, X, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Companion));
	Runtime.SetField(Self, FieldId::MotionEffectCompanion, Companion);
}

void MotionEffectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
	const GameValue CompanionB = Runtime.Field(Self, FieldId::MotionEffectCompanion);
	Behavior::BattleObjectSetFacing(Runtime, CompanionB, AnimatedObjectLogic::GetFacing(Runtime, Self));
	BattleUnitLogic::CapturePosition(Runtime, Runtime.Field(Self, FieldId::MotionEffectCompanion));
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	CombatLogic::AddCompanion(Runtime, Combat, Runtime.Field(Self, FieldId::MotionEffectCompanion));
}

void OffsetEffectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::OffsetEffectMoving) != 0)
	{
		return;
	}

	BattleObjectLogic::DrawContent(Runtime, Self, Context, RangeMath);
}

bool OffsetEffectLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void OffsetEffectLogic::InitializeOffsetEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 16, SpawnX, Elevation, SpawnY, Direction);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	OffsetEffectLogic::SetFacing(Runtime, Self, AnimatedObjectLogic::GetFacing(Runtime, BattleUnit));
	Runtime.SetField(Self, FieldId::OffsetEffectOffsetY, LayoutRules::OffsetEffectOffsetY);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 16, 6);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void OffsetEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::OffsetEffectMoving) == 0)
	{
		if (Runtime.Field(Self, FieldId::OffsetEffectOffsetY) <= 0)
		{
			OffsetEffectLogic::UpdatePosition(Runtime, Self);
			return;
		}

		if (Runtime.Field(Self, FieldId::OffsetEffectOffsetX) > 0)
		{
			Runtime.SetField(Self,
				FieldId::OffsetEffectOffsetX,
				IntMath::Subtract(Runtime.Field(Self, FieldId::OffsetEffectOffsetX), 4));
		}
		else
		{
			Runtime.SetField(
				Self, FieldId::OffsetEffectOffsetX, IntMath::Add(Runtime.Field(Self, FieldId::OffsetEffectOffsetX), 4));
		}

		WorldObjectLogic::Translate(Runtime, Self, Runtime.Field(Self, FieldId::OffsetEffectOffsetX), 0, 0);
		Runtime.SetField(Self,
			FieldId::OffsetEffectOffsetY,
			IntMath::Subtract(Runtime.Field(Self, FieldId::OffsetEffectOffsetY), 1));

		if (WorldObjectLogic::GetX2(Runtime, Self) > 0)
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);

			if (X < Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)))
			{
				return;
			}
		}

		OffsetEffectLogic::UpdatePosition(Runtime, Self);
		return;
	}

	if (Runtime.Field(Self, FieldId::OffsetEffectOffsetY) > 0)
	{
		Runtime.SetField(Self,
			FieldId::OffsetEffectOffsetY,
			IntMath::Subtract(Runtime.Field(Self, FieldId::OffsetEffectOffsetY), 1));
		const GameValue Targets = ActorEffectLogic::FindTargets(Runtime,
			Self,
			BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-40,
				-32,
				-16,
				CombatRules::OffsetEffectOnTickHitWidth,
				CombatRules::OffsetEffectOnTickHitHeight,
				32));

		if (Runtime.Length(Targets) <= 0)
		{
			return;
		}

		GameValue Index = 0;

		while (Index < Runtime.Length(Targets))
		{
			if (Runtime.Is(Runtime.At(Targets, Index), Kind::BattleUnit) != 0)
			{
				const GameValue Targets2Entry = Runtime.At(Targets, Index);
				Runtime.Check(Targets2Entry, Kind::BattleUnit);

				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue ScaledX =
					IntMath::ShiftRight(IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, Targets2Entry)), 3);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				const GameValue Index2 =
					IntMath::ShiftRight(IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, Targets2Entry)), 3);
				BattleUnitLogic::BeginAttack(Runtime, Targets2Entry);
				WorldObjectLogic::Translate(Runtime, Targets2Entry, ScaledX, 0, Index2);
			}

			Index = IntMath::Add(Index, 1);
		}

		return;
	}

	GameValue Index3 = -16;

	for (GameValue Index4 = 0; Index4 < 8; Index4 = IntMath::Add(Index4, 1))
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue Index = IntMath::Add(X,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::OffsetEffectOnTickMinimum, RandomRules::OffsetEffectOnTickMaximum));
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
		const GameValue AdjustedY = IntMath::Add(Y,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::OffsetEffectOnTickMinimumStep2, RandomRules::OffsetEffectOnTickMaximumStep2));
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		BattleEffectLogic::InitializeDefaultBattleEffect(
			Runtime, BattleEffect, BattleObjectLogic::GetCombat(Runtime, Self), 7, Index, Index3, AdjustedY, 1);
		BattleObjectLogic::SetHeading(Runtime, BattleEffect, Index4);
		BattleObjectLogic::SetDelayTicks(Runtime, BattleEffect, Index4);
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
		Index3 = IntMath::Add(Index3, -12);
	}

	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-32,
		-32,
		-24,
		CombatRules::OffsetEffectOnTickHitWidthStep2,
		CombatRules::OffsetEffectOnTickHitHeight,
		48);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		1,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::OffsetEffectOnTickHitWidthStep3,
		CombatRules::OffsetEffectOnTickHitHeightStep2);
	Behavior::WorldObjectSetActive(Runtime, Self, 0);
	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::OffsetEffectOnTickAmplitude,
		CombatRules::OffsetEffectOnTickDurationTicks);
}

void OffsetEffectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::SetFacing(Runtime, Self, Facing);

	if (Facing == 0)
	{
		Runtime.SetField(Self, FieldId::OffsetEffectOffsetX, LayoutRules::OffsetEffectSetFacingOffsetX);
		return;
	}

	Runtime.SetField(Self, FieldId::OffsetEffectOffsetX, LayoutRules::OffsetEffectSetFacingOffsetXStep2);
}

void OffsetEffectLogic::UpdatePosition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::OffsetEffectMoving, 1);
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
	BattleEffectLogic::InitializeBattleEffect(
		Runtime, BattleEffect, Combat2, 24, X, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Self));
	CombatLogic::AddMapEffect(Runtime, Combat, BattleEffect);
	Runtime.SetField(Self, FieldId::OffsetEffectOffsetY, LayoutRules::OffsetEffectUpdatePositionOffsetY);
}

void PositionEffectLogic::InitializePositionEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue OffsetX,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 7, OffsetX, 0, Elevation, SpawnY);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	Runtime.SetField(Self,
		FieldId::PositionEffectStartX,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::PositionEffectMinimum, RandomRules::PositionEffectMaximum));
	Runtime.SetField(Self, FieldId::PositionEffectOffsetX, OffsetX);
	Runtime.SetField(Self, FieldId::PositionEffectOffsetY, 0);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 10, 12);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void PositionEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Amount = 0;

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::PositionEffectStartX) <= 0)
			{
				BattleEffectLogic::SetEffectValue(Runtime, Self, 0);
				AnimatedObjectLogic::StartAction(Runtime, Self, 1);

				if (ActorEffectLogic::AttackPower(Runtime, Self) <= 0)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-120,
					-40,
					-40,
					CombatRules::PositionEffectOnTickHitWidth,
					CombatRules::PositionEffectOnTickHitHeight,
					80);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					1,
					ActorEffectLogic::AttackPower(Runtime, Self),
					0,
					CombatRules::PositionEffectOnTickHitHeightStep2);
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::PositionEffectOnTickAmplitude,
					CombatRules::PositionEffectOnTickDurationTicks);

				if (TextLayoutLogic::RandomBelow(Runtime, 2) != 0)
				{
					return;
				}

				const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
				const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffectByType(
					Runtime, BattleEffect, Combat2, 4, X, 0, Y, 0, AnimatedObjectLogic::GetFacing(Runtime, Self));
				CombatLogic::AddActor(Runtime, Combat, BattleEffect);
				return;
			}

			if (Runtime.Field(Self, FieldId::PositionEffectStartX) > 32)
			{
				const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
				const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 17;
				const GameValue OnTickStep2 = Matches == 0 ? -8 : 8;
				const GameValue AdjustedX = IntMath::Add(X, OnTickStep2);
				const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffect(Runtime,
					BattleEffect,
					Combat,
					BranchCode,
					AdjustedX,
					VerticalOffset,
					WorldObjectLogic::GetY2(Runtime, Self));
				BattleObjectLogic::SetDelayTicks(Runtime, BattleEffect, CombatRules::PositionEffectOnTickDelayTicks);
				BattleObjectLogic::SetHeading(Runtime, BattleEffect, 1);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
			}

			const GameValue StartX = Runtime.Field(Self, FieldId::PositionEffectStartX);
			Runtime.SetField(Self,
				FieldId::PositionEffectStartX,
				TextLayoutLogic::Maximum(
					Runtime, 0, IntMath::Subtract(StartX, Runtime.Field(Self, FieldId::PositionEffectStartY))));
			const GameValue OffsetX = Runtime.Field(Self, FieldId::PositionEffectOffsetX);

			if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 2)
			{
				Amount = IntMath::Subtract(0, Runtime.Field(Self, FieldId::PositionEffectStartX));
			}
			else
			{
				Amount = Runtime.Field(Self, FieldId::PositionEffectStartX);
			}

			const GameValue AdjustedOffsetX = IntMath::Add(OffsetX, Amount);
			const GameValue OffsetY = Runtime.Field(Self, FieldId::PositionEffectOffsetY);
			const GameValue AdjustedOffsetY =
				IntMath::Subtract(OffsetY, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::PositionEffectStartX), 2));
			Behavior::BattleObjectSetPosition(
				Runtime, Self, AdjustedOffsetX, AdjustedOffsetY, WorldObjectLogic::GetY2(Runtime, Self));
			Runtime.SetField(Self,
				FieldId::PositionEffectStartY,
				IntMath::Add(Runtime.Field(Self, FieldId::PositionEffectStartY), 1));
			return;
		}
		default:
		{
			return;
		}
	}
}

void PositionEffectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::SetFacing(Runtime, Self, Facing);
	const GameValue OffsetX = Runtime.Field(Self, FieldId::PositionEffectOffsetX);

	GameValue Amount = 0;

	if (Facing == 2)
	{
		Amount = IntMath::Subtract(0, Runtime.Field(Self, FieldId::PositionEffectStartX));
	}
	else
	{
		Amount = Runtime.Field(Self, FieldId::PositionEffectStartX);
	}

	const GameValue AdjustedOffsetX = IntMath::Add(OffsetX, Amount);
	const GameValue OffsetY = Runtime.Field(Self, FieldId::PositionEffectOffsetY);
	const GameValue AdjustedOffsetY =
		IntMath::Subtract(OffsetY, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::PositionEffectStartX), 2));
	Behavior::BattleObjectSetPosition(
		Runtime, Self, AdjustedOffsetX, AdjustedOffsetY, WorldObjectLogic::GetY2(Runtime, Self));
}

void SceneEffectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb202020);
	const GameValue AdjustedIntA = IntMath::Subtract(IntMath::Subtract(0, X), 32);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedIntA,
		IntMath::Subtract(IntMath::Subtract(0, Y), 4),
		LayoutRules::SceneEffectDrawFillArcWidth,
		LayoutRules::SceneEffectDrawFillArcHeight,
		0,
		360);
}

bool SceneEffectLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void SceneEffectLogic::InitializeSceneEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 20, SpawnX, 0, Elevation, SpawnY);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	Behavior::BattleObjectSetFacing(Runtime, Self, AnimatedObjectLogic::GetFacing(Runtime, BattleUnit));
	Runtime.SetField(Self, FieldId::SceneEffectElapsedTicks, CombatRules::SceneEffectElapsedTicks);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void SceneEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::SceneEffectElapsedTicks) <= 0)
	{
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
		return;
	}

	Runtime.SetField(Self,
		FieldId::SceneEffectElapsedTicks,
		IntMath::Subtract(Runtime.Field(Self, FieldId::SceneEffectElapsedTicks), 1));

	if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 0)
	{
		WorldObjectLogic::Translate(Runtime, Self, 16, 0, 0);
	}
	else
	{
		WorldObjectLogic::Translate(Runtime, Self, -16, 0, 0);
	}

	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-32,
		-80,
		-8,
		CombatRules::SceneEffectOnTickHitWidth,
		CombatRules::SceneEffectOnTickHitHeight,
		16);
	BattleObjectLogic::ResolveAreaHits(Runtime,
		Self,
		HitBounds,
		0,
		0,
		ActorEffectLogic::AttackPower(Runtime, Self),
		0,
		CombatRules::SceneEffectOnTickAttackPower,
		1);

	if (Runtime.Remainder(Runtime.Field(Self, FieldId::SceneEffectElapsedTicks), 4) != 0)
	{
		return;
	}

	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	BattleEffectLogic::InitializeBattleEffectByType(
		Runtime, BattleEffect, Combat2, 4, X, 0, Y, 0, AnimatedObjectLogic::GetFacing(Runtime, Self));
	CombatLogic::AddActor(Runtime, Combat, BattleEffect);
}

void ScreenPulseLogic::InitializeScreenPulse(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 33, SpawnX, 0, Elevation, SpawnY);
}

void ScreenPulseLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 3)
	{
		return;
	}

	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::ScreenPulseOnFrameChangedAmplitude,
		CombatRules::ScreenPulseOnFrameChangedDurationTicks);
	ActorEffectLogic::CollectUnits(Runtime, Self);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-20,
		-80,
		-10,
		CombatRules::ScreenPulseOnFrameChangedHitWidth,
		CombatRules::ScreenPulseOnFrameChangedHitHeight,
		20);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		0,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::ScreenPulseOnFrameChangedHitWidthStep2,
		CombatRules::ScreenPulseOnFrameChangedHitHeightStep2);
}

void ShakeEffectLogic::InitializeShakeEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 5, SpawnX, 0, Elevation, SpawnY);
}

void ShakeEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 5)
	{
		return;
	}

	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::ShakeEffectOnFrameChangedAmplitude,
		CombatRules::ShakeEffectOnFrameChangedDurationTicks);
	ActorEffectLogic::CollectUnits(Runtime, Self);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-12,
		-64,
		-6,
		CombatRules::ShakeEffectOnFrameChangedHitWidth,
		CombatRules::ShakeEffectOnFrameChangedHitHeight,
		12);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		0,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::ShakeEffectOnFrameChangedHitWidthStep2,
		CombatRules::ShakeEffectOnFrameChangedHitHeightStep2);
}

bool TimedEffectLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void TimedEffectLogic::InitializeTimedEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 14, SpawnX, Elevation, SpawnY, Direction);
	BattleEffectLogic::SetEffectValue(Runtime, Self, -1);
	Runtime.SetField(Self, FieldId::TimedEffectRemainingTicks, CombatRules::TimedEffectRemainingTicks);
	Runtime.SetField(Self,
		FieldId::TimedEffectHitBounds,
		BattleObjectLogic::CreateHitBounds2(
			Runtime, Self, -24, -8, -10, CombatRules::TimedEffectHitWidth, CombatRules::TimedEffectHitHeight, 20));
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void TimedEffectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 1)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::TimedEffectEffectActive) == 0)
	{
		return;
	}

	const GameValue Difference = IntMath::Subtract(3, BattleEffectLogic::GetEffectValue(Runtime, Self));
	const GameValue AdjustedDifference = IntMath::Add(6, IntMath::ShiftLeft(Difference, 1));
	const GameValue ScaledDifference = IntMath::Multiply(Difference, 24);
	GameValue Total = 0;
	const GameValue ScaledAdjustedDifference = Runtime.Divide(360, AdjustedDifference);

	for (GameValue Index = 0; Index < AdjustedDifference; Index = IntMath::Add(Index, 1))
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue AdjustedX = IntMath::Add(
			X, IntMath::ShiftRight(IntMath::Multiply(ScaledDifference, TextLayoutLogic::Cosine(Runtime, Total)), 10));
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
		const GameValue AdjustedY = IntMath::Add(
			Y, IntMath::ShiftRight(IntMath::Multiply(ScaledDifference, TextLayoutLogic::Sine(Runtime, Total)), 11));
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		BattleEffectLogic::InitializeDefaultBattleEffect(
			Runtime, BattleEffect, BattleObjectLogic::GetCombat(Runtime, Self), 7, AdjustedX, 0, AdjustedY, 1);
		BattleObjectLogic::SetHeading(Runtime, BattleEffect, FrameIndex);
		BattleObjectLogic::SetDelayTicks(Runtime, BattleEffect, FrameIndex);
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
		Total = IntMath::Add(Total, ScaledAdjustedDifference);
	}

	const GameValue AdjustedScaledDifference = IntMath::Subtract(0, ScaledDifference);
	const GameValue ScaledDifference2 = IntMath::ShiftRight(IntMath::Subtract(0, ScaledDifference), 1);
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		AdjustedScaledDifference,
		ScaledDifference2,
		-20,
		IntMath::ShiftLeft(ScaledDifference, 1),
		CombatRules::TimedEffectOnFrameChangedHitHeight,
		ScaledDifference);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		1,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::TimedEffectOnFrameChangedHitWidth,
		CombatRules::TimedEffectOnFrameChangedHitHeightStep2);
}

void TimedEffectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TimedEffectEffectActive) != 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::TimedEffectRemainingTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::TimedEffectRemainingTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::TimedEffectRemainingTicks), 1));
		return;
	}

	if (Runtime.Length(
			ActorEffectLogic::FindTargets(Runtime, Self, Runtime.Field(Self, FieldId::TimedEffectHitBounds))) <= 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::TimedEffectEffectActive, 1);
	AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
	BattleEffectLogic::SetEffectValue(Runtime, Self, 2);
	Behavior::BattleUnitOnContact(Runtime, ActorEffectLogic::GetOwner(Runtime, Self), Self);
}
