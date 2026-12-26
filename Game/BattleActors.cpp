#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ActorFollowerLogic::FollowTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(CombatActorLogic::FindReplacementTarget(Runtime, Self));
	GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

	if (ActorOwnerLogic::GetTarget(Runtime, Self) != 0 &&
		Behavior::BattleObjectHealth(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) > 0)
	{
		X = WorldObjectLogic::GetX2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
		Y = WorldObjectLogic::GetY2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
	}
	else
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 0);
	}

	BattleUnitLogic::SetPosition(Runtime, Self, X, 0, Y);
}

void ActorFollowerLogic::InitializeActorFollower(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::ActorFollowerSpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void ActorFollowerLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 22, -50);
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::ActorFollowerOnFrameChangedSpeedX,
				BattleObjectLogic::FacingAngle(Runtime, Self));
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-22,
				-104,
				-8,
				CombatRules::ActorFollowerOnFrameChangedHitWidth,
				CombatRules::ActorFollowerOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::ActorFollowerOnFrameChangedAttackPower),
				CombatRules::ActorFollowerOnFrameChangedHitWidthStep2,
				CombatRules::ActorFollowerOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -12, -110);
				Runtime.SetField(Self, FieldId::ActorFollowerFrameStep, 10);
				return;
			}

			if (FrameIndex == 4)
			{
				Runtime.SetField(Self,
					FieldId::ActorFollowerFrameStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::ActorFollowerFrameStep), 1));
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue AdjustedX = IntMath::Add(X,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::ActorFollowerOnFrameChangedMinimum,
						RandomRules::ActorFollowerOnFrameChangedMaximum));
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				const GameValue AdjustedY = IntMath::Add(Y,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::ActorFollowerOnFrameChangedMinimumStep2,
						RandomRules::ActorFollowerOnFrameChangedMaximumStep2));
				const GameValue EffectPulse = Runtime.New(Kind::EffectPulse);
				EffectPulseLogic::InitializeEffectPulse(Runtime,
					EffectPulse,
					Self,
					AdjustedX,
					0,
					AdjustedY,
					BattleObjectLogic::ScaleAttack(
						Runtime, Self, CombatRules::ActorFollowerOnFrameChangedAttackPowerStep2));
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), EffectPulse);
				return;
			}

			if (FrameIndex != 5)
			{
				return;
			}

			if (Runtime.Field(Self, FieldId::ActorFollowerFrameStep) <= 0)
			{
				return;
			}

			AnimatedObjectLogic::SetFrame(Runtime, Self, 3);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				Runtime.SetField(Self, FieldId::ActorFollowerFrameOffset, 3);
				return;
			}

			if (FrameIndex != 10)
			{
				return;
			}

			ActorFollowerLogic::FollowTarget(Runtime, Self);
			AnimatedObjectLogic::StartAction(Runtime, Self, 6);
			return;
		}
		case 6:
		{
			if (FrameIndex == 6)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 42, -86);
			}

			if (FrameIndex == 7)
			{
				Runtime.SetField(Self,
					FieldId::ActorFollowerFrameOffset,
					IntMath::Subtract(Runtime.Field(Self, FieldId::ActorFollowerFrameOffset), 1));
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::ActorFollowerOnFrameChangedAmplitude,
					CombatRules::ActorFollowerOnFrameChangedDurationTicks);
				const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
				const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffect(
					Runtime, BattleEffect, Combat2, 31, X, 0, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
				CombatLogic::AddActor(Runtime, Combat, BattleEffect);
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-44,
					-70,
					-24,
					CombatRules::ActorFollowerOnFrameChangedHitWidthStep3,
					CombatRules::ActorFollowerOnFrameChangedHitHeightStep3,
					48);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(
						Runtime, Self, CombatRules::ActorFollowerOnFrameChangedAttackPowerStep3),
					CombatRules::ActorFollowerOnFrameChangedHitWidthStep2,
					CombatRules::ActorFollowerOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 10)
			{
				return;
			}

			if (Runtime.Field(Self, FieldId::ActorFollowerFrameOffset) <= 0)
			{
				return;
			}

			ActorFollowerLogic::FollowTarget(Runtime, Self);
			AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void ActorFollowerLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				8,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			BattleUnitLogic::Launch(Runtime, Target, 8);
			return;
		}
		default:
		{
			return;
		}
	}
}

void ActorFollowerLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void ActorFollowerLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		ActorFollowerLogic::StartActionForTarget(Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 0, 1));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	ActorFollowerLogic::StartActionForTarget(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::ActorFollowerUpdateEnemyActionMaximum));
}

void ActorOwnerLogic::AcquireTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorOwnerFindTarget = Behavior::ActorOwnerFindTarget(Runtime, Self);
	Runtime.SetField(Self, FieldId::ActorOwnerBattleUnit, ActorOwnerFindTarget);
}

void ActorOwnerLogic::AdvanceTimers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DefensePower = IntMath::Multiply(
		Runtime.Field(Self, FieldId::ActorOwnerDefensePower), CombatRules::ActorOwnerAdvanceTimersDefensePowerScale);
	const GameValue ScaledProduct = Runtime.Divide(DefensePower,
		IntMath::Add(Runtime.Field(Self, FieldId::ActorOwnerDefensePower),
			CombatRules::ActorOwnerAdvanceTimersDefensePowerScaleStep2));
	Runtime.SetField(Self, FieldId::ActorOwnerEffectTimer, ScaledProduct);
}

void ActorOwnerLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit)) == 0)
	{
		return;
	}

	BattleUnitLogic::Attack(Runtime, Self);
}

GameValue ActorOwnerLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerAttackPower);
}

bool ActorOwnerLogic::CanActInPhase(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ActorOwnerPhaseFlag) != 0)
	{
		return false;
	}

	return BattleUnitLogic::CheckUnitState(Runtime, Self) != 0;
}

bool ActorOwnerLogic::CheckHorizontalRange(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnit == 0)
	{
		return false;
	}

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AbsoluteValue =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue AbsoluteValue2 =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, BattleUnit)));

	if (AbsoluteValue > Behavior::ActorOwnerHorizontalRangeStart(Runtime, Self))
	{
		return false;
	}

	return AbsoluteValue2 <= Behavior::ActorOwnerHorizontalRangeEnd(Runtime, Self);
}

bool ActorOwnerLogic::CheckTargetRange(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnit == 0)
	{
		return false;
	}

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AbsoluteValue =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue AbsoluteValue2 =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, BattleUnit)));

	if (AbsoluteValue > Behavior::ActorOwnerTargetRangeX(Runtime, Self))
	{
		return false;
	}

	return AbsoluteValue2 <= Behavior::ActorOwnerTargetRangeY(Runtime, Self);
}

bool ActorOwnerLogic::CheckVerticalRange(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnit == 0)
	{
		return false;
	}

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AbsoluteValue =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue AbsoluteValue2 =
		TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, BattleUnit)));

	if (AbsoluteValue > Behavior::ActorOwnerVerticalRangeStart(Runtime, Self))
	{
		return false;
	}

	return AbsoluteValue2 <= Behavior::ActorOwnerVerticalRangeEnd(Runtime, Self);
}

void ActorOwnerLogic::ChooseAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActionTimer = Runtime.Field(Self, FieldId::ActorOwnerActionTimer);

	GameValue ChooseActionSelection = 0;

	switch (int(ActionTimer))
	{
		case 0:
		{
			const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow2 < Behavior::ActorOwnerPrimaryActionChance(Runtime, Self))
			{
				ChooseActionSelection = 1;
			}
			else
			{
				const GameValue RandomBelow3 = TextLayoutLogic::RandomBelow(Runtime, 100);

				if (RandomBelow3 < Behavior::ActorOwnerSecondaryActionChance(Runtime, Self))
				{
					ChooseActionSelection = 2;
				}
				else
				{
					const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);
					ChooseActionSelection = RandomBelow < Behavior::ActorOwnerPrimaryActionChance(Runtime, Self);
				}
			}

			break;
		}
		case 1:
		{
			const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow2 < Behavior::ActorOwnerSecondaryActionChance(Runtime, Self))
			{
				ChooseActionSelection = 2;
			}
			else
			{
				const GameValue RandomBelow3 = TextLayoutLogic::RandomBelow(Runtime, 100);
				ChooseActionSelection = RandomBelow3 < Behavior::ActorOwnerPrimaryActionChance(Runtime, Self);
			}

			break;
		}
		case 2:
		{
			const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);
			ChooseActionSelection = RandomBelow2 < Behavior::ActorOwnerPrimaryActionChance(Runtime, Self);
			break;
		}
		default:
		{
			ChooseActionSelection = ActionTimer;
			break;
		}
	}

	ActorOwnerLogic::OnDamage(Runtime, Self, ChooseActionSelection);
}

void ActorOwnerLogic::ClearStatuses(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ActorOwnerBattleUnit) == 0)
	{
		return;
	}

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit));
	const GameValue AdjustedX = IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, Self));

	if (AdjustedX == 0)
	{
		return;
	}

	if (AdjustedX > 0)
	{
		Behavior::BattleObjectSetFacing(Runtime, Self, 0);
		return;
	}

	Behavior::BattleObjectSetFacing(Runtime, Self, 2);
}

GameValue ActorOwnerLogic::CollisionExtent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerCombatLevel);
}

GameValue ActorOwnerLogic::CreateStatusEntry(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StatusEntry = Runtime.New(Kind::StatusEntry);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	StatusEntryLogic::InitializeStatusEntry(Runtime, StatusEntry, X, WorldObjectLogic::GetY2(Runtime, Self));
	return StatusEntry;
}

GameValue ActorOwnerLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerDefensePower);
}

GameValue ActorOwnerLogic::FindReplacementTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ActorOwnerLogic::FindTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ActorOwnerLogic::GetHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerHealth);
}

GameValue ActorOwnerLogic::GetMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerMana);
}

GameValue ActorOwnerLogic::GetTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerBattleUnit);
}

GameValue ActorOwnerLogic::HitReactionTicks(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return TextLayoutLogic::RandomInRange(
		Runtime, RandomRules::ActorOwnerHitReactionTicksMinimum, RandomRules::ActorOwnerHitReactionTicksMaximum);
}

GameValue ActorOwnerLogic::HorizontalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::ActorOwnerVerticalRangeEnd(Runtime, Self);
}

GameValue ActorOwnerLogic::HorizontalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::ActorOwnerVerticalRangeStart(Runtime, Self);
}

void ActorOwnerLogic::InitializeActorOwner(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Text,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::InitializeBattleUnit(Runtime, Self, Combat, Text, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::ActorOwnerBattleUnit, Self);
}

GameValue ActorOwnerLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerStateModifier);
}

void ActorOwnerLogic::OnDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerActionTimer, Damage);
	Runtime.SetField(Self, FieldId::ActorOwnerDamageFlag, 0);
	Runtime.SetField(Self, FieldId::ActorOwnerDamageTimer, Behavior::ActorOwnerHitReactionTicks(Runtime, Self));

	switch (int(Damage))
	{
		case 1:
		{
			ActorOwnerLogic::AcquireTarget(Runtime, Self);

			if ((Runtime.Field(Self, FieldId::ActorOwnerBattleUnit) != 0) &&
				(Behavior::BattleObjectHealth(Runtime, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit)) > 0))
			{
				const GameValue ScaledValue =
					IntMath::ShiftRight(Behavior::ActorOwnerHorizontalRangeStart(Runtime, Self), 1);
				const GameValue HorizontalRangeEnd = Behavior::ActorOwnerHorizontalRangeEnd(Runtime, Self);
				const GameValue X =
					WorldObjectLogic::GetX2(Runtime, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit));
				const GameValue AdjustedX = IntMath::Add(
					X, TextLayoutLogic::RandomInRange(Runtime, IntMath::Subtract(0, ScaledValue), ScaledValue));
				const GameValue Y =
					WorldObjectLogic::GetY2(Runtime, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit));
				const GameValue AdjustedHorizontalRangeEnd = IntMath::Add(IntMath::Subtract(0, HorizontalRangeEnd), 1);
				BattleUnitLogic::SetOrigin(Runtime,
					Self,
					AdjustedX,
					IntMath::Add(Y,
						TextLayoutLogic::RandomInRange(
							Runtime, AdjustedHorizontalRangeEnd, IntMath::Subtract(HorizontalRangeEnd, 1))));
				return;
			}

			const GameValue StatusEntry = Behavior::ActorOwnerCreateStatusEntry(Runtime, Self);
			const GameValue DamageValue = Runtime.Field(StatusEntry, FieldId::StatusEntryDamageValue);
			BattleUnitLogic::SetOrigin(
				Runtime, Self, DamageValue, Runtime.Field(StatusEntry, FieldId::StatusEntryReactionValue));
			return;
		}
		default:
		{
			return;
		}
	}
}

void ActorOwnerLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue IntA)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerCombatLevel, IntA);
}

void ActorOwnerLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnTick(Runtime, Self);

	if (Runtime.Field(Self, FieldId::ActorOwnerPhaseFlag) != 0)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::ActorOwnerDamageTimer,
		IntMath::Subtract(Runtime.Field(Self, FieldId::ActorOwnerDamageTimer), 1));

	switch (int(Runtime.Field(Self, FieldId::ActorOwnerActionTimer)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::ActorOwnerDamageTimer) >= 0)
			{
				return;
			}

			ActorOwnerLogic::ChooseAction(Runtime, Self);
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::ActorOwnerDamageTimer) > 0)
			{
				if ((Runtime.Field(Self, FieldId::ActorOwnerBattleUnit) != 0) &&
					(Behavior::BattleObjectHealth(Runtime, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit)) > 0))
				{
					if (AnimatedObjectLogic::GetAction(Runtime, Self) != 0)
					{
						return;
					}

					if (ActorOwnerLogic::CheckHorizontalRange(
							Runtime, Self, Runtime.Field(Self, FieldId::ActorOwnerBattleUnit)) == 0)
					{
						return;
					}

					ActorOwnerLogic::ChooseAction(Runtime, Self);
					return;
				}

				ActorOwnerLogic::ChooseAction(Runtime, Self);
				return;
			}
			else
			{
				if (AnimatedObjectLogic::GetAction(Runtime, Self) != 0 &&
					AnimatedObjectLogic::GetAction(Runtime, Self) != 1)
				{
					return;
				}
			}

			ActorOwnerLogic::ChooseAction(Runtime, Self);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::ActorOwnerDamageFlag) == 0)
			{
				const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

				if (RandomBelow < Behavior::ActorOwnerSecondaryActionChance(Runtime, Self))
				{
					Behavior::ActorOwnerAttack(Runtime, Self);
				}

				Runtime.SetField(Self, FieldId::ActorOwnerDamageFlag, 1);
			}

			if (Runtime.Field(Self, FieldId::ActorOwnerDamageTimer) >= 0)
			{
				return;
			}

			if (AnimatedObjectLogic::GetAction(Runtime, Self) != 0 &&
				AnimatedObjectLogic::GetAction(Runtime, Self) != 1)
			{
				return;
			}

			ActorOwnerLogic::ChooseAction(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue ActorOwnerLogic::PhysicalResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorOwnerEffectTimer);
}

GameValue ActorOwnerLogic::PrimaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 100;
}

void ActorOwnerLogic::RefreshTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorOwnerFindReplacementTarget = Behavior::ActorOwnerFindReplacementTarget(Runtime, Self);
	Runtime.SetField(Self, FieldId::ActorOwnerBattleUnit, ActorOwnerFindReplacementTarget);
}

GameValue ActorOwnerLogic::SecondaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 100;
}

void ActorOwnerLogic::SetAttackPower(Engine& Runtime, GameValue Self, GameValue IntE)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerAttackPower, IntE);
}

void ActorOwnerLogic::SetDefensePower(Engine& Runtime, GameValue Self, GameValue IntF)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerDefensePower, IntF);
}

void ActorOwnerLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HealthPoints < 0)
	{
		HealthPoints = 0;
	}

	if (HealthPoints > Behavior::ActorOwnerMaxHealth(Runtime, Self))
	{
		HealthPoints = Behavior::ActorOwnerMaxHealth(Runtime, Self);
	}

	Runtime.SetField(Self, FieldId::ActorOwnerHealth, HealthPoints);
}

void ActorOwnerLogic::SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ManaPoints < 0)
	{
		ManaPoints = 0;
	}

	if (ManaPoints > Behavior::BattleObjectMaxMana(Runtime, Self))
	{
		ManaPoints = Behavior::BattleObjectMaxMana(Runtime, Self);
	}

	Runtime.SetField(Self, FieldId::ActorOwnerMana, ManaPoints);
}

void ActorOwnerLogic::SetPhaseFlag(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerPhaseFlag, Enabled);
}

void ActorOwnerLogic::SetStateModifier(Engine& Runtime, GameValue Self, GameValue IntD)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorOwnerStateModifier, IntD);
}

GameValue ActorOwnerLogic::TargetRangeX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ActorOwnerLogic::TargetRangeY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ActorOwnerLogic::VerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ActorOwnerLogic::VerticalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

bool AnimatedObjectLogic::CanStartAction(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void AnimatedObjectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedObjectSprite) == 0)
	{
		return;
	}

	const GameValue X = RangeMath == 0 ? 0 : RangeMathLogic::GetX(Runtime, RangeMath);

	const GameValue Y = RangeMath == 0 ? 0 : RangeMathLogic::GetY(Runtime, RangeMath);

	try
	{
		const GameValue ActionFrames =
			Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite), FieldId::SpriteResourceActionFrames);
		const GameValue ActionFrame = Runtime.At(ActionFrames, Runtime.Field(Self, FieldId::AnimatedObjectAction));
		const GameValue ActionFrameEntry =
			Runtime.At(ActionFrame, Runtime.Field(Self, FieldId::AnimatedObjectFrameIndex));
		const GameValue Facing = Runtime.Field(Self, FieldId::AnimatedObjectFacing);
		const GameValue AdjustedX2 = IntMath::Subtract(0, X);
		AnimatedObjectLogic::Draw2(
			Runtime, Self, Context, ActionFrameEntry, Facing, AdjustedX2, IntMath::Subtract(0, Y));
		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::AnimatedObjectDrawLabel));
		Runtime.LogGameError(PrintStreamOut,
			Runtime.FinishText(Runtime.AppendText(TextBuilder,
				NamedResourceLogic::GetName(Runtime, Runtime.Field(Self, FieldId::AnimatedObjectSprite)))));
		return;
	}
}

void AnimatedObjectLogic::Draw2(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedObjectTiles) == 0)
	{
		return;
	}

	DrawingContextLogic::Translate(Runtime, Context, OriginX, OriginY);
	const GameValue Action = Runtime.Field(Self, FieldId::AnimatedObjectAction);
	const bool Unit = Runtime.Is(Self, Kind::BattleUnit);
	const SpriteMotion Motion = Unit ? SpriteMotion::Rigid : SpriteMotion::Effect;
	Scope.SetAnchor({Self,
						Action,
						Y,
						Runtime.Field(Context, FieldId::DrawingContextOffsetX),
						Runtime.Field(Context, FieldId::DrawingContextOffsetY)},
		Motion);

	const GameValue Count = Runtime.Length(Runtime.At(
		Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite), FieldId::SpriteResourceFrameParts), X));

	for (GameValue Index = 0; Index < Count; Index = IntMath::Add(Index, 1))
	{
		const GameValue SpriteEntry = Runtime.At(
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite), FieldId::SpriteResourceFrameParts),
				X),
			Index);
		const GameValue SpriteEntry2 = Runtime.At(
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite), FieldId::SpriteResourceSourceRegions),
				X),
			Index);
		GameValue SpriteEntry3 = Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite),
														   FieldId::SpriteResourceSpriteOffsets),
												X),
			Index);
		GameValue SpriteEntry4 = Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite),
														   FieldId::SpriteResourceFrameBounds),
												X),
			Index);
		GameValue SpriteEntry5 = Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite),
														   FieldId::SpriteResourceTransforms),
												X),
			Index);
		const GameValue Tile =
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), SpriteEntry),
						   FieldId::TileResourceSourceX),
				SpriteEntry2);
		const GameValue Tile2 =
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), SpriteEntry),
						   FieldId::TileResourceSourceY),
				SpriteEntry2);
		const GameValue Tile3 =
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), SpriteEntry),
						   FieldId::TileResourceWidths),
				SpriteEntry2);
		const GameValue Tile4 =
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), SpriteEntry),
						   FieldId::TileResourceHeights),
				SpriteEntry2);

		if (IntMath::And(Y, 2) != 0)
		{
			const GameValue FrameDuration = FrameTimingLogic::FrameDuration(Runtime, SpriteEntry5, 2);
			SpriteEntry5 = FrameDuration;
			const GameValue Matches = FrameTimingLogic::IsLongFrame(Runtime, FrameDuration);
			const GameValue AdjustedSpriteEntry = IntMath::Subtract(0, SpriteEntry3);
			const GameValue Draw2Part = Matches != 0 ? Tile4 : Tile3;
			SpriteEntry3 = IntMath::Subtract(AdjustedSpriteEntry, Draw2Part);
		}

		if (IntMath::And(Y, 1) != 0)
		{
			const GameValue FrameDuration = FrameTimingLogic::FrameDuration(Runtime, SpriteEntry5, 1);
			SpriteEntry5 = FrameDuration;
			const GameValue Matches = FrameTimingLogic::IsLongFrame(Runtime, FrameDuration);
			const GameValue AdjustedSpriteEntry = IntMath::Subtract(0, SpriteEntry4);
			const GameValue Draw2Part = Matches != 0 ? Tile3 : Tile4;
			SpriteEntry4 = IntMath::Subtract(AdjustedSpriteEntry, Draw2Part);
		}

		Behavior::AnimatedObjectDraw3(
			Runtime, Self, Context, SpriteEntry, Tile, Tile2, Tile3, Tile4, SpriteEntry5, SpriteEntry3, SpriteEntry4);
	}

	if (Unit && Action == 0)
	{
		Runtime.RecordPose(Self);
	}

	const GameValue DeltaOriginX = IntMath::Subtract(0, OriginX);
	DrawingContextLogic::Translate(Runtime, Context, DeltaOriginX, IntMath::Subtract(0, OriginY));
}

void AnimatedObjectLogic::Draw3(Engine& Runtime,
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
		Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectImages), X),
		Y,
		OriginX,
		OriginY,
		Width,
		Height,
		Color,
		Anchor,
		0);
}

GameValue AnimatedObjectLogic::GetAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedObjectAction);
}

GameValue AnimatedObjectLogic::GetFacing(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedObjectFacing);
}

GameValue AnimatedObjectLogic::GetFrameIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedObjectFrameIndex);
}

GameValue AnimatedObjectLogic::GetImagesAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectImages), Index);
}

GameValue AnimatedObjectLogic::GetRoomIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedObjectRoomIndex);
}

GameValue AnimatedObjectLogic::GetSprite(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::AnimatedObjectSprite);
}

GameValue AnimatedObjectLogic::ImageAtIndex(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ResourceCacheLogic::LoadImageResource(Runtime,
		Runtime.Field(
			Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), Index), FieldId::TileResourceImageName));
}

void AnimatedObjectLogic::InitializeAnimatedObject(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObjectFromSpriteResource(
		Runtime, Self, ResourceCacheLogic::LoadSpriteResource(Runtime, Text), SpawnX, Elevation, SpawnY);
}

void AnimatedObjectLogic::InitializeAnimatedObjectFromSpriteResource(
	Engine& Runtime, GameValue Self, GameValue SpriteResource, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::InitializeWorldPosition(Runtime, Self, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::AnimatedObjectSkipTick, 1);
	Runtime.SetField(Self, FieldId::AnimatedObjectSprite, SpriteResource);
	Runtime.SetField(Self, FieldId::AnimatedObjectRoomIndex, -1);
}

void AnimatedObjectLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void AnimatedObjectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::AnimatedObjectShouldLoop(Runtime, Self) != 0)
	{
		AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 0);
}

void AnimatedObjectLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedObjectTiles) == 0)
	{
		Runtime.SetField(Self,
			FieldId::AnimatedObjectTiles,
			Runtime.Array(Kind::ArrayOfObject,
				Runtime.Length(Runtime.Field(
					Runtime.Field(Self, FieldId::AnimatedObjectSprite), FieldId::SpriteResourceImageNames))));

		for (GameValue TileIndex = 0; TileIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectTiles));
			TileIndex = IntMath::Add(TileIndex, 1))
		{
			const GameValue Tiles = Runtime.Field(Self, FieldId::AnimatedObjectTiles);
			Runtime.SetAt(Tiles,
				TileIndex,
				ResourceCacheLogic::LoadTileResource(Runtime,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::AnimatedObjectSprite),
								   FieldId::SpriteResourceImageNames),
						TileIndex)));
		}
	}

	if (Runtime.Field(Self, FieldId::AnimatedObjectImages) != 0)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::AnimatedObjectImages,
		Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectTiles))));

	for (GameValue ImageIndex = 0; ImageIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectImages));
		ImageIndex = IntMath::Add(ImageIndex, 1))
	{
		const GameValue Images = Runtime.Field(Self, FieldId::AnimatedObjectImages);
		Runtime.SetAt(Images, ImageIndex, Behavior::AnimatedObjectImageAtIndex(Runtime, Self, ImageIndex));
	}
}

void AnimatedObjectLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedObjectTiles) != 0)
	{
		for (GameValue TileIndex = 0; TileIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectTiles));
			TileIndex = IntMath::Add(TileIndex, 1))
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::AnimatedObjectTiles), TileIndex, 0);
		}

		Runtime.SetField(Self, FieldId::AnimatedObjectTiles, 0);
	}

	if (Runtime.Field(Self, FieldId::AnimatedObjectImages) == 0)
	{
		return;
	}

	for (GameValue ImageIndex = 0; ImageIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectImages));
		ImageIndex = IntMath::Add(ImageIndex, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::AnimatedObjectImages), ImageIndex, 0);
	}

	Runtime.SetField(Self, FieldId::AnimatedObjectImages, 0);
}

void AnimatedObjectLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void AnimatedObjectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue IntH)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::AnimatedObjectFacing, IntH);
}

void AnimatedObjectLogic::SetFrame(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FrameIndex2 = Runtime.Field(Self, FieldId::AnimatedObjectFrameIndex);
	Runtime.SetField(Self, FieldId::AnimatedObjectFrameIndex, FrameIndex);
	Runtime.SetField(Self, FieldId::AnimatedObjectElapsedTicks, 0);

	if (FrameIndex2 == FrameIndex)
	{
		return;
	}

	Behavior::AnimatedObjectOnFrameChanged(Runtime, Self, FrameIndex);
}

void AnimatedObjectLogic::SetImage(Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue InSpriteImage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::AnimatedObjectImages), SpriteImage, InSpriteImage);
}

void AnimatedObjectLogic::SetRoomIndex(Engine& Runtime, GameValue Self, GameValue ByteB)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::AnimatedObjectRoomIndex, int8_t(ByteB));
}

bool AnimatedObjectLogic::ShouldLoop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void AnimatedObjectLogic::StartAction(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::AnimatedObjectCanStartAction(Runtime, Self, Action) == 0)
	{
		return;
	}

	const GameValue Action2 = Runtime.Field(Self, FieldId::AnimatedObjectAction);
	Runtime.SetField(Self, FieldId::AnimatedObjectAction, Action);
	AnimatedObjectLogic::SetFrame(Runtime, Self, 0);

	if (Action2 == Action)
	{
		return;
	}

	Behavior::AnimatedObjectOnActionChanged(Runtime, Self, Action2, Action);
}

void AnimatedObjectLogic::Tick(Engine& Runtime, GameValue Actor)
{
	Frame Scope(Runtime, Actor, __FUNCTION__);

	if (Runtime.Field(Actor, FieldId::AnimatedObjectSkipTick) != 0)
	{
		Runtime.SetField(Actor, FieldId::AnimatedObjectSkipTick, 0);
		return;
	}

	const GameValue Elapsed = Runtime.Field(Actor, FieldId::AnimatedObjectElapsedTicks);
	const GameValue Sprite = Runtime.Field(Actor, FieldId::AnimatedObjectSprite);
	const GameValue Durations = Runtime.Field(Sprite, FieldId::SpriteResourceFrameDurations);
	const GameValue Action = Runtime.Field(Actor, FieldId::AnimatedObjectAction);
	const GameValue Timing = Runtime.At(Durations, Action);
	const GameValue Pose = Runtime.Field(Actor, FieldId::AnimatedObjectFrameIndex);
	const GameValue Duration = Runtime.At(Timing, Pose);

	if (Elapsed < IntMath::Subtract(Duration, 1))
	{
		Runtime.SetField(Actor, FieldId::AnimatedObjectElapsedTicks, IntMath::Add(Elapsed, 1));
		return;
	}

	const GameValue Frames = Runtime.At(Runtime.Field(Sprite, FieldId::SpriteResourceActionFrames), Action);

	if (Pose < IntMath::Subtract(Runtime.Length(Frames), 1))
	{
		AnimatedObjectLogic::SetFrame(Runtime, Actor, IntMath::Add(Pose, 1));
	}
	else
	{
		Behavior::AnimatedObjectOnActionFinished(Runtime, Actor, Action);
	}
}

void AnimatedObjectLogic::UpdateTiles(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::AnimatedObjectTiles) == 0)
	{
		return;
	}

	for (GameValue TileIndex = 0; TileIndex < Runtime.Length(Runtime.Field(Self, FieldId::AnimatedObjectTiles));
		TileIndex = IntMath::Add(TileIndex, 1))
	{
		ResourceCacheLogic::Evict(Runtime,
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::AnimatedObjectTiles), TileIndex),
				FieldId::TileResourceImageName));
	}
}

void AttachedEnemyLogic::InitializeAttachedEnemy(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::AttachedEnemySpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void AttachedEnemyLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Action != 6)
	{
		return;
	}

	AttachedEnemyLogic::UpdateAttachment(Runtime, Self);
}

void AttachedEnemyLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -44, -129);
			}

			if (FrameIndex == 5)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					16,
					-111,
					-8,
					CombatRules::AttachedEnemyOnFrameChangedHitWidth,
					CombatRules::AttachedEnemyOnFrameChangedHitHeight,
					16);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AttachedEnemyOnFrameChangedAttackPower),
					CombatRules::AttachedEnemyOnFrameChangedHitWidthStep2,
					CombatRules::AttachedEnemyOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 6)
			{
				return;
			}

			const GameValue HitBounds2 = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-96,
				-116,
				-8,
				CombatRules::AttachedEnemyOnFrameChangedHitWidth,
				CombatRules::AttachedEnemyOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds2,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AttachedEnemyOnFrameChangedAttackPower),
				CombatRules::AttachedEnemyOnFrameChangedHitWidthStep2,
				CombatRules::AttachedEnemyOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -22, -87);
			}

			if (FrameIndex != 3)
			{
				return;
			}

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				CombatActorLogic::AimAtPosition(Runtime, Self, 75, Index);
			}

			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -74);
				Runtime.SetField(
					Self, FieldId::AttachedEnemyRemainingTicks, CombatRules::AttachedEnemyOnFrameChangedRemainingTicks);
				return;
			}

			if (FrameIndex != 6)
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 6);
			return;
		}
		case 6:
		{
			if (FrameIndex == 11)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					16,
					-111,
					-8,
					CombatRules::AttachedEnemyOnFrameChangedHitWidth,
					CombatRules::AttachedEnemyOnFrameChangedHitHeight,
					16);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AttachedEnemyOnFrameChangedAttackPower),
					CombatRules::AttachedEnemyOnFrameChangedHitWidthStep2,
					CombatRules::AttachedEnemyOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 14)
			{
				return;
			}

			if (Runtime.Field(Self, FieldId::AttachedEnemyRemainingTicks) <= 0)
			{
				return;
			}

			AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
			AttachedEnemyLogic::UpdateAttachment(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

void AttachedEnemyLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void AttachedEnemyLogic::UpdateAttachment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::AttachedEnemyRemainingTicks,
		IntMath::Subtract(Runtime.Field(Self, FieldId::AttachedEnemyRemainingTicks), 1));
	ActorOwnerLogic::RefreshTarget(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
	const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0
		? IntMath::Add(X, -64)
		: IntMath::Add(X, 64);
	const GameValue Index = IntMath::Add(Facing,
		TextLayoutLogic::RandomInRange(Runtime,
			RandomRules::AttachedEnemyUpdateAttachmentMinimum,
			RandomRules::AttachedEnemyUpdateAttachmentMaximum));
	BattleUnitLogic::SetPosition(Runtime, Self, Index, 0, Y);
	Behavior::BattleObjectSetFacing(
		Runtime, Self, AnimatedObjectLogic::GetFacing(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)));
}

void AttachedEnemyLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		AttachedEnemyLogic::StartActionForTarget(Runtime,
			Self,
			TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::AttachedEnemyUpdateEnemyActionMaximum));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	AttachedEnemyLogic::StartActionForTarget(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::AttachedEnemyUpdateEnemyActionMaximum));
}

GameValue BattleObjectLogic::Accuracy(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void BattleObjectLogic::AddEffect(Engine& Runtime, GameValue Self, GameValue BattleEffect)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleObjectChildren) == 0)
	{
		const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
		ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
		Runtime.SetField(Self, FieldId::BattleObjectChildren, ActorGroup);
	}

	if (Runtime.Field(Self, FieldId::BattleObjectChildren) == 0)
	{
		return;
	}

	static_cast<void>(
		ActorGroupLogic::SelectWorldObject(Runtime, Runtime.Field(Self, FieldId::BattleObjectChildren), BattleEffect));
}

GameValue BattleObjectLogic::ApplyDamageResistance(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue Damage, GameValue DamageType)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Damage))
	{
		case 0:
		{
			return TextLayoutLogic::ScaleRatio(Runtime,
				IntMath::Subtract(100, Behavior::BattleObjectPhysicalResistance(Runtime, Self)),
				100,
				DamageType);
		}
		case 1:
		{
			return BattleObjectLogic::ReduceFirstChannel(Runtime, Self, DamageType);
		}
		case 2:
		{
			return TextLayoutLogic::ScaleRatio(Runtime,
				IntMath::Subtract(100, Behavior::BattleObjectSecondResistance(Runtime, Self)),
				100,
				DamageType);
		}
		case 3:
		{
			return TextLayoutLogic::ScaleRatio(
				Runtime, IntMath::Subtract(100, Behavior::BattleObjectThirdResistance(Runtime, Self)), 100, DamageType);
		}
		case 4:
		{
			return DamageType;
		}
		default:
		{
			return 0;
		}
	}
}

void BattleObjectLogic::AttackBounds(Engine& Runtime,
	GameValue Self,
	GameValue HitBounds,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::AttackBoundsWithOptions(Runtime, Self, HitBounds, 0, OffsetX, OffsetY, HitWidth, HitHeight);
}

void BattleObjectLogic::AttackBoundsWithOptions(Engine& Runtime,
	GameValue Self,
	GameValue HitBounds,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight,
	GameValue HitMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::ResolveAreaHits(Runtime, Self, HitBounds, OffsetX, OffsetY, HitWidth, HitHeight, HitMode, 1);
}

GameValue BattleObjectLogic::AttackerLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCombatLevel(Runtime, Self);
}

GameValue BattleObjectLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

bool BattleObjectLogic::CanReceiveEffects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void BattleObjectLogic::ChangeFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::SetFacing(Runtime, Self, Facing);
}

GameValue BattleObjectLogic::CombatLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::CreateHitBounds(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue LifeState = Runtime.Field(Self, FieldId::BattleObjectLifeState);
	const GameValue DrawState = Runtime.Field(Self, FieldId::BattleObjectDrawState);
	const GameValue Timer = Runtime.Field(Self, FieldId::BattleObjectTimer);
	const GameValue HitBounds = Runtime.New(Kind::HitBounds);
	const GameValue AdjustedX = IntMath::Subtract(X, IntMath::ShiftRight(LifeState, 1));
	const GameValue AdjustedVerticalOffset = IntMath::Subtract(VerticalOffset, DrawState);
	HitBoundsLogic::InitializeHitBounds(Runtime,
		HitBounds,
		AdjustedX,
		AdjustedVerticalOffset,
		IntMath::Subtract(Y, IntMath::ShiftRight(Timer, 1)),
		LifeState,
		DrawState,
		Timer);
	return HitBounds;
}

GameValue BattleObjectLogic::CreateHitBounds2(Engine& Runtime,
	GameValue Self,
	GameValue OffsetX,
	GameValue Elevation,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight,
	GameValue Depth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HitBounds = Runtime.New(Kind::HitBounds);
	HitBoundsLogic::InitializeHitBounds(Runtime, HitBounds, OffsetX, Elevation, OffsetY, HitWidth, HitHeight, Depth);
	const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self);
	GameValue X = Runtime.Field(HitBounds, FieldId::BoundsX);
	GameValue Y = Runtime.Field(HitBounds, FieldId::BoundsY);
	const GameValue X2 = Runtime.Field(HitBounds, FieldId::BoundsX);
	GameValue Total = IntMath::Add(X2, Runtime.Field(HitBounds, FieldId::BoundsWidth));
	const GameValue Y2 = Runtime.Field(HitBounds, FieldId::BoundsY);
	GameValue Total2 = IntMath::Add(Y2, Runtime.Field(HitBounds, FieldId::BoundsHeight));

	if (IntMath::And(Facing, 2) != 0)
	{
		X = IntMath::Subtract(X, IntMath::ShiftLeft(X, 1));
		Total = IntMath::Subtract(Total, IntMath::ShiftLeft(Total, 1));
	}

	if (IntMath::And(Facing, 1) != 0)
	{
		Y = IntMath::Subtract(Y, IntMath::ShiftLeft(Y, 1));
		Total2 = IntMath::Subtract(Total2, IntMath::ShiftLeft(Total2, 1));
	}

	Runtime.SetField(HitBounds, FieldId::BoundsX, TextLayoutLogic::Minimum(Runtime, X, Total));
	Runtime.SetField(HitBounds, FieldId::BoundsY, TextLayoutLogic::Minimum(Runtime, Y, Total2));
	const GameValue Maximum = TextLayoutLogic::Maximum(Runtime, X, Total);
	Runtime.SetField(
		HitBounds, FieldId::BoundsWidth, IntMath::Subtract(Maximum, Runtime.Field(HitBounds, FieldId::BoundsX)));
	const GameValue Maximum2 = TextLayoutLogic::Maximum(Runtime, Y, Total2);
	Runtime.SetField(
		HitBounds, FieldId::BoundsHeight, IntMath::Subtract(Maximum2, Runtime.Field(HitBounds, FieldId::BoundsY)));
	const GameValue X3 = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
	HitBoundsLogic::SetPosition(
		Runtime, HitBounds, X3, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Self), 0, 0, 0);
	return HitBounds;
}

GameValue BattleObjectLogic::CriticalChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::CriticalMultiplier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 150;
}

GameValue BattleObjectLogic::DefenderLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCombatLevel(Runtime, Self);
}

GameValue BattleObjectLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
}

void BattleObjectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleObjectChildren) == 0)
	{
		return;
	}

	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::BattleObjectChildren), Context, RangeMath);
}

void BattleObjectLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleObjectHeading) > 0)
	{
		Runtime.SetField(Self,
			FieldId::BattleObjectHeading,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleObjectHeading), 1));
		return;
	}

	WorldObjectLogic::Draw(Runtime, Self, Context, RangeMath);
}

void BattleObjectLogic::Draw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleObjectSpecialRendering) == 0)
	{
		return;
	}

	const GameValue LifeState = Runtime.Field(Self, FieldId::BattleObjectLifeState);
	const GameValue Timer = Runtime.Field(Self, FieldId::BattleObjectTimer);

	if (LifeState <= 0)
	{
		return;
	}

	if (Timer <= 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue AdjustedSelf = IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, Self));
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	const GameValue AdjustedSelf2 = IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, Self));
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb202020);
	const GameValue AdjustedAdjustedSelf = IntMath::Subtract(0, AdjustedSelf);
	const GameValue AdjustedAdjustedAdjustedSelf =
		IntMath::Subtract(AdjustedAdjustedSelf, IntMath::ShiftRight(LifeState, 1));
	const GameValue AdjustedAdjustedSelf2 = IntMath::Subtract(0, AdjustedSelf2);
	// Track the ground separately from the elevated body. Use the same motion cuts as Draw2.
	Scope.SetAnchor({Self,
						Runtime.Field(Self, FieldId::AnimatedObjectAction),
						Runtime.Field(Self, FieldId::AnimatedObjectFacing),
						Runtime.Field(Context, FieldId::DrawingContextOffsetX) + AdjustedAdjustedSelf,
						Runtime.Field(Context, FieldId::DrawingContextOffsetY) + AdjustedAdjustedSelf2,
						true},
		Runtime.Is(Self, Kind::BattleUnit) ? SpriteMotion::Rigid : SpriteMotion::Effect);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedAdjustedAdjustedSelf,
		IntMath::Subtract(AdjustedAdjustedSelf2, IntMath::ShiftRight(Timer, 1)),
		LifeState,
		Timer,
		0,
		360);
}

void BattleObjectLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::Draw(Runtime, Self, Context, RangeMath);
	Behavior::BattleObjectDraw(Runtime, Self, Context, RangeMath);
}

void BattleObjectLogic::EnableSpecialRendering(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleObjectSpecialRendering, 1);
}

GameValue BattleObjectLogic::Evasion(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::FacingAngle(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 0)
	{
		return 0;
	}

	return 180;
}

GameValue BattleObjectLogic::FacingToward(Engine& Runtime, GameValue Self, GameValue TargetX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WorldObjectLogic::GetX2(Runtime, Self) < TargetX)
	{
		return 0;
	}

	return 180;
}

GameValue BattleObjectLogic::FindTargets(Engine& Runtime, GameValue Self, GameValue IncomingHitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	return Collection;
}

GameValue BattleObjectLogic::FirstResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::GetCombat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleObjectCombat);
}

GameValue BattleObjectLogic::GetDamageType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleObjectDamageType);
}

GameValue BattleObjectLogic::GetDrawState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleObjectDrawState);
}

GameValue BattleObjectLogic::GetLifeState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleObjectLifeState);
}

GameValue BattleObjectLogic::GetTimer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleObjectTimer);
}

GameValue BattleObjectLogic::GetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 16 : -16;
	return IntMath::Add(X, Facing);
}

GameValue BattleObjectLogic::Health(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void BattleObjectLogic::InitializeBattleObject(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Text,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(Runtime, Self, Text, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::BattleObjectCombat, Combat);
}

bool BattleObjectLogic::IntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleObjectIsHittable(Runtime, Self) == 0)
	{
		return false;
	}

	return HitBoundsLogic::Intersects(Runtime, HitBounds, BattleObjectLogic::CreateHitBounds(Runtime, Self)) != 0;
}

bool BattleObjectLogic::IsHittable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

GameValue BattleObjectLogic::Mana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::MaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::MaxMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::ModifyOutgoingDamage(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Damage;
}

void BattleObjectLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnAttach(Runtime, Self);
}

void BattleObjectLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnDetach(Runtime, Self);

	if (Runtime.Field(Self, FieldId::BattleObjectChildren) == 0)
	{
		return;
	}

	ActorGroupLogic::OnDetach(Runtime, Runtime.Field(Self, FieldId::BattleObjectChildren));
	Runtime.SetField(Self, FieldId::BattleObjectChildren, 0);
}

void BattleObjectLogic::OnEffectHit(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleEffect, GameValue IncomingBattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleObjectLogic::OnHit(Engine& Runtime, GameValue Self, GameValue IncomingBattleUnit, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleObjectLogic::OnImpact(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleObjectLogic::OnTargetHit(Engine& Runtime, GameValue Self, GameValue IncomingBattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleObjectLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue BattleObjectLogic::PhysicalResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::ReduceFirstChannel(Engine& Runtime, GameValue Self, GameValue ReduceFirstChannelInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return TextLayoutLogic::ScaleRatio(Runtime,
		IntMath::Subtract(100, Behavior::BattleObjectFirstResistance(Runtime, Self)),
		100,
		ReduceFirstChannelInput);
}

void BattleObjectLogic::ResolveAreaHits(Engine& Runtime,
	GameValue Self,
	GameValue HitBounds,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight,
	GameValue AttackPower,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ResolveAreaHitsStep = 1;

	const GameValue Targets = Behavior::BattleObjectFindTargets(Runtime, Self, HitBounds);
	GameValue Index = 0;

	while (Index < Runtime.Length(Targets))
	{
		if (WorldObjectLogic::IsActive(Runtime, Self) == 0)
		{
			return;
		}
		else
		{
			const GameValue TargetEntry = Runtime.At(Targets, Index);
			Runtime.Check(TargetEntry, Kind::BattleObject);

			if (Runtime.Is(TargetEntry, Kind::BattleUnit) != 0)
			{
				Runtime.Check(TargetEntry, Kind::BattleUnit);

				if (Behavior::BattleObjectRollHit(Runtime, Self, TargetEntry) != 0)
				{
					Runtime.SetField(Self, FieldId::BattleObjectDelayTicks, HitHeight);

					if (AttackPower > 0)
					{
						BattleUnitLogic::BeginAttack(Runtime, TargetEntry);
					}

					Runtime.SetField(TargetEntry, FieldId::BattleObjectDelayTicks, HitHeight);
					BattleUnitLogic::SetDelay(Runtime, TargetEntry, AttackPower);
					const GameValue Matches = BattleObjectLogic::RollCriticalHit(Runtime, Self);
					GameValue ApplyDamageResistance = Behavior::BattleObjectApplyDamageResistance(Runtime,
						TargetEntry,
						Self,
						OffsetY,
						Behavior::BattleObjectModifyOutgoingDamage(Runtime, Self, TargetEntry, OffsetY, HitWidth));

					if (Matches != 0)
					{
						ApplyDamageResistance =
							BattleObjectLogic::ScaleCriticalDamage(Runtime, Self, ApplyDamageResistance);
					}

					const GameValue AdjustedBattleObjectValue = IntMath::Add(ApplyDamageResistance,
						Behavior::BattleObjectCalculateHitValue(Runtime, Self, TargetEntry, ApplyDamageResistance));
					const GameValue Maximum = TextLayoutLogic::Maximum(Runtime, 1, AdjustedBattleObjectValue);
					Behavior::BattleObjectOnHit(Runtime, Self, TargetEntry, Maximum, Matches);
					Behavior::BattleUnitResolveContact(Runtime, TargetEntry, Self, OffsetX, Maximum, Matches);
				}
				else
				{
					Behavior::BattleObjectOnTargetHit(Runtime, Self, TargetEntry);
					const GameValue TimedStatus = BattleUnitLogic::CreateTimedStatus(Runtime, TargetEntry);
					const GameValue Combat = Runtime.Field(TargetEntry, FieldId::BattleObjectCombat);
					const GameValue DamageValue = Runtime.Field(TimedStatus, FieldId::StatusEntryDamageValue);
					const GameValue AdjustedTimedStatus =
						IntMath::Subtract(Runtime.Field(TimedStatus, FieldId::StatusEntryReactionValue), 32);
					CombatLogic::AddSceneEffect(Runtime,
						Combat,
						SelectionIconLogic::CreateSelectionIcon(Runtime,
							DamageValue,
							AdjustedTimedStatus,
							Runtime.Field(TimedStatus, FieldId::TimedStatusRemainingTicks)));
				}
			}
			else
			{
				if (Runtime.Is(TargetEntry, Kind::BreakableObject) != 0)
				{
					Runtime.Check(TargetEntry, Kind::BreakableObject);
					BreakableObjectLogic::BreakApart(Runtime, TargetEntry);
					Behavior::BattleObjectOnImpact(Runtime, Self);
				}
			}

			Index = IntMath::Add(Index, 1);
		}
	}
}

void BattleObjectLogic::ResolveContact(
	Engine& Runtime, GameValue Self, GameValue IncomingBattleObject, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue BattleObjectLogic::RollAttack(
	Engine& Runtime, GameValue Self, GameValue MinimumAttack, GameValue MaximumAttack)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return BattleObjectLogic::ScaleAttack(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, MinimumAttack, MaximumAttack));
}

bool BattleObjectLogic::RollCriticalHit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);
	return RandomBelow < Behavior::BattleObjectCriticalChance(Runtime, Self);
}

bool BattleObjectLogic::RollHit(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Evasion = Behavior::BattleObjectEvasion(Runtime, BattleObject);
	const GameValue Accuracy = Behavior::BattleObjectAccuracy(Runtime, Self);
	const GameValue MathMin = std::min<GameValue>(Behavior::BattleObjectAttackerLevel(Runtime, Self), 99);
	const GameValue AdjustedEvasion = IntMath::Add(Evasion,
		IntMath::Multiply(
			IntMath::Subtract(
				std::min<GameValue>(Behavior::BattleObjectDefenderLevel(Runtime, BattleObject), 99), MathMin),
			5));
	const GameValue AdjustedAccuracy = IntMath::Subtract(IntMath::Add(Accuracy, 100), AdjustedEvasion);
	return TextLayoutLogic::RandomBelow(Runtime, 100) < AdjustedAccuracy;
}

GameValue BattleObjectLogic::ScaleAttack(Engine& Runtime, GameValue Self, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return TextLayoutLogic::ScaleRatio(Runtime, AttackPower, 100, Behavior::BattleObjectAttackPower(Runtime, Self));
}

GameValue BattleObjectLogic::ScaleCriticalDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return TextLayoutLogic::ScaleRatio(Runtime, Behavior::BattleObjectCriticalMultiplier(Runtime, Self), 100, Damage);
}

GameValue BattleObjectLogic::SecondResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void BattleObjectLogic::SetDamageType(Engine& Runtime, GameValue Self, GameValue SetDamageTypeCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleObjectDamageType, SetDamageTypeCode);
}

void BattleObjectLogic::SetDelayTicks(Engine& Runtime, GameValue Self, GameValue DelayTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleObjectDelayTicks, DelayTicks);
}

void BattleObjectLogic::SetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleObjectCanReceiveEffects(Runtime, Self) == 0)
	{
		return;
	}

	AnimatedObjectLogic::SetFacing(Runtime, Self, Facing);
}

void BattleObjectLogic::SetHeading(Engine& Runtime, GameValue Self, GameValue IntC)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleObjectHeading, IntC);
}

void BattleObjectLogic::SetHitExtents(
	Engine& Runtime, GameValue Self, GameValue HalfWidth, GameValue Height, GameValue Depth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleObjectLifeState, HalfWidth);
	Runtime.SetField(Self, FieldId::BattleObjectDrawState, Height);
	Runtime.SetField(Self, FieldId::BattleObjectTimer, Depth);
}

void BattleObjectLogic::SetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MathAbs = Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), Position));
	const GameValue MathAbs2 = Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), WorldY));
	WorldObjectLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);

	if ((MathAbs == 0) && (MathAbs2 == 0))
	{
		return;
	}

	Behavior::CombatPositionObject(Runtime, Runtime.Field(Self, FieldId::BattleObjectCombat), Self, MathAbs, MathAbs2);
}

void BattleObjectLogic::SetWorldPosition(
	Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::SetPosition(Runtime, Self, WorldX, Elevation, WorldY);
}

GameValue BattleObjectLogic::StateModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue BattleObjectLogic::ThirdResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void BattleObjectLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleObjectDelayTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::BattleObjectDelayTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleObjectDelayTicks), 1));
	}
	else
	{
		Runtime.AdvanceBattleAnimation(Self);
		Behavior::BattleObjectOnTick(Runtime, Self);
	}

	if (Runtime.Field(Self, FieldId::BattleObjectChildren) == 0)
	{
		return;
	}

	ActorGroupLogic::Tick(Runtime, Runtime.Field(Self, FieldId::BattleObjectChildren));
}

GameValue BattleUnitLogic::AdditionalDamage(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void BattleUnitLogic::AddMana(Engine& Runtime, GameValue Self, GameValue ManaGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MaxMana = Behavior::BattleObjectMaxMana(Runtime, Self);
	Behavior::BattleUnitSetMana(Runtime,
		Self,
		TextLayoutLogic::Minimum(Runtime, MaxMana, IntMath::Add(Behavior::BattleObjectMana(Runtime, Self), ManaGain)));
}

void BattleUnitLogic::AddStatus(Engine& Runtime, GameValue Self, GameValue ActorStatus)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleUnitStatuses) == 0)
	{
		return;
	}

	const GameValue HashtableI = Runtime.Field(Self, FieldId::BattleUnitStatuses);
	const GameValue CachedResource =
		Runtime.LookupEntry(HashtableI, ActorStatusLogic::GetStatusName(Runtime, ActorStatus));
	Runtime.Check(CachedResource, Kind::ActorStatus);

	if (CachedResource != 0)
	{
		static_cast<void>(Runtime.RemoveEntry(Runtime.Field(Self, FieldId::BattleUnitStatuses), CachedResource));
		Behavior::ActorStatusOnExpire(Runtime, CachedResource);
	}

	const GameValue HashtableI2 = Runtime.Field(Self, FieldId::BattleUnitStatuses);
	static_cast<void>(
		Runtime.PutEntry(HashtableI2, ActorStatusLogic::GetStatusName(Runtime, ActorStatus), ActorStatus));
}

GameValue BattleUnitLogic::AdjustedX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX = IntMath::Add(X,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::BattleUnitAdjustedXMinimum, RandomRules::BattleUnitAdjustedXMaximum));
	GameValue AdjustedX2 = AdjustedX;

	if (AdjustedX < 32)
	{
		AdjustedX2 = 32;
	}

	if (AdjustedX2 >
		IntMath::Subtract(Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), 32))
	{
		AdjustedX2 =
			IntMath::Subtract(Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), 32);
	}

	return AdjustedX2;
}

GameValue BattleUnitLogic::AdjustedY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	GameValue Y2 = Y;

	if (Y < 196)
	{
		Y2 = 196;
	}

	if (Y2 > 276)
	{
		Y2 = 276;
	}

	return Y2;
}

void BattleUnitLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleUnitLogic::CheckEffectTimers(Runtime, Self) == 0)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 3);
}

void BattleUnitLogic::BeginAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleUnitCanAttack(Runtime, Self) == 0)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 2);
}

bool BattleUnitLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool BattleUnitLogic::CanLaunch(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool BattleUnitLogic::CanMove(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool BattleUnitLogic::CanReceiveEffects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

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
		default:
		{
			return false;
		}
	}
}

bool BattleUnitLogic::CanSetAttribute(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool BattleUnitLogic::CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetAction(Runtime, Self) != ActionIndex;
}

void BattleUnitLogic::CapturePosition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitPreviousX, WorldObjectLogic::GetX2(Runtime, Self));
	Runtime.SetField(Self, FieldId::BattleUnitPreviousY, WorldObjectLogic::GetY2(Runtime, Self));
}

bool BattleUnitLogic::CheckEffectTimers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 0) > 0)
	{
		return false;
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
		default:
		{
			return false;
		}
	}
}

void BattleUnitLogic::CheckOrigin(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

	if (X == Runtime.Field(Self, FieldId::BattleUnitPreviousX) &&
		Y == Runtime.Field(Self, FieldId::BattleUnitPreviousY))
	{
		if (AnimatedObjectLogic::GetAction(Runtime, Self) != 1)
		{
			return;
		}

		AnimatedObjectLogic::StartAction(Runtime, Self, 0);
		return;
	}

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 0)
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 1);
	}

	if (X != Runtime.Field(Self, FieldId::BattleUnitPreviousX))
	{
		if (X > Runtime.Field(Self, FieldId::BattleUnitPreviousX))
		{
			Behavior::BattleObjectSetFacing(Runtime, Self, 2);
			const GameValue PreviousX = Runtime.Field(Self, FieldId::BattleUnitPreviousX);
			const GameValue Maximum = TextLayoutLogic::Maximum(
				Runtime, PreviousX, IntMath::Subtract(X, Behavior::BattleUnitEffectiveHorizontalValue(Runtime, Self)));
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			BattleUnitLogic::SetPosition(
				Runtime, Self, Maximum, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Self));
		}
		else
		{
			Behavior::BattleObjectSetFacing(Runtime, Self, 0);
			const GameValue PreviousX = Runtime.Field(Self, FieldId::BattleUnitPreviousX);
			const GameValue Maximum = TextLayoutLogic::Minimum(
				Runtime, PreviousX, IntMath::Add(X, Behavior::BattleUnitEffectiveHorizontalValue(Runtime, Self)));
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			BattleUnitLogic::SetPosition(
				Runtime, Self, Maximum, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Self));
		}
	}

	if (Y != Runtime.Field(Self, FieldId::BattleUnitPreviousY))
	{
		if (Y > Runtime.Field(Self, FieldId::BattleUnitPreviousY))
		{
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			const GameValue PreviousY = Runtime.Field(Self, FieldId::BattleUnitPreviousY);
			BattleUnitLogic::SetPosition(Runtime,
				Self,
				X2,
				VerticalOffset,
				TextLayoutLogic::Maximum(
					Runtime, PreviousY, IntMath::Subtract(Y, BattleUnitLogic::EffectiveVerticalValue(Runtime, Self))));
		}
		else
		{
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			const GameValue PreviousY = Runtime.Field(Self, FieldId::BattleUnitPreviousY);
			BattleUnitLogic::SetPosition(Runtime,
				Self,
				X2,
				VerticalOffset,
				TextLayoutLogic::Minimum(
					Runtime, PreviousY, IntMath::Add(Y, BattleUnitLogic::EffectiveVerticalValue(Runtime, Self))));
		}
	}

	if (WorldObjectLogic::GetX2(Runtime, Self) != X)
	{
		return;
	}

	if (WorldObjectLogic::GetY2(Runtime, Self) != Y)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::BattleUnitPreviousX, X);
	Runtime.SetField(Self, FieldId::BattleUnitPreviousY, Y);
}

bool BattleUnitLogic::CheckUnitState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleUnitStateFlag) == 0;
}

void BattleUnitLogic::ClearHitState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitHitState, 0);
}

void BattleUnitLogic::ClearStatuses(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleUnitStatuses) == 0)
	{
		return;
	}

	const GameValue HashtableElements = Runtime.EnumerateValues(Runtime.Field(Self, FieldId::BattleUnitStatuses));

	while (Runtime.HasNext(HashtableElements) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements);
		Runtime.Check(EnumerationNextElement, Kind::ActorStatus);
		Behavior::ActorStatusOnExpire(Runtime, EnumerationNextElement);
	}

	Runtime.ClearCollection(Runtime.Field(Self, FieldId::BattleUnitStatuses));
}

GameValue BattleUnitLogic::CollectTargets(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectFindTargets(Runtime, Self, BattleObjectLogic::CreateHitBounds(Runtime, Self));
}

GameValue BattleUnitLogic::CreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(SpawnX))
	{
		case 0:
		{
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			const GameValue FrameCaption = BattleEffectLogic::GetFrameTextAt(Runtime, 22);
			AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
				AnimatedObject,
				FrameCaption,
				0,
				IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Self)),
				0);
			return AnimatedObject;
		}
		case 1:
		{
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			const GameValue FrameCaption = BattleEffectLogic::GetFrameTextAt(Runtime, 22);
			AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
				AnimatedObject,
				FrameCaption,
				0,
				IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Self)),
				0);
			return AnimatedObject;
		}
		case 2:
		{
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			const GameValue FrameCaption = BattleEffectLogic::GetFrameTextAt(Runtime, 22);
			AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
				AnimatedObject,
				FrameCaption,
				0,
				IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Self)),
				0);
			return AnimatedObject;
		}
		default:
		{
			return 0;
		}
	}
}

GameValue BattleUnitLogic::CreateTimedStatus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(BattleObjectLogic::GetDrawState(Runtime, Self), 1);
	const GameValue TimedStatus = Runtime.New(Kind::TimedStatus);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX = IntMath::Add(X,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::BattleUnitCreateTimedStatusMinimum, RandomRules::BattleUnitCreateTimedStatusMaximum));
	const GameValue AdjustedScaledValue =
		IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), ScaledValue);
	const GameValue AdjustedScaledValue2 = IntMath::Add(AdjustedScaledValue,
		TextLayoutLogic::RandomInRange(Runtime,
			RandomRules::BattleUnitCreateTimedStatusMinimumStep2,
			RandomRules::BattleUnitCreateTimedStatusMaximumStep2));
	TimedStatusLogic::InitializeTimedStatus(
		Runtime, TimedStatus, AdjustedX, AdjustedScaledValue2, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
	return TimedStatus;
}

void BattleUnitLogic::Deactivate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleUnitDeactivationTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::BattleUnitDeactivationTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleUnitDeactivationTicks), 1));
		return;
	}

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

GameValue BattleUnitLogic::DeathDelay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 32;
}

void BattleUnitLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::Draw(Runtime, Self, Context, RangeMath);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), Index) > 0)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index) == 0)
			{
				const GameValue AnimatedObjects = Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects);
				Runtime.SetAt(AnimatedObjects, Index, Behavior::BattleUnitCreateAnimatedObject(Runtime, Self, Index));
				Behavior::AnimatedObjectOnAttach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index));
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index) != 0)
			{
				Behavior::AnimatedObjectTick(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index));
				Behavior::WorldObjectDraw(Runtime,
					Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index),
					Context,
					RangeMath);
			}
		}
		else
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index) != 0)
			{
				Behavior::AnimatedObjectOnDetach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index));
				Runtime.SetAt(Runtime.Field(Self, FieldId::BattleUnitAnimatedObjects), Index, 0);
			}
		}
	}
}

void BattleUnitLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::BattleUnitStateFlag) != 0) &&
		(Runtime.Remainder(Runtime.Field(Self, FieldId::BattleUnitDeactivationTicks), 2) != 1))
	{
		return;
	}

	BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
}

GameValue BattleUnitLogic::EffectiveHorizontalValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 1) > 0)
	{
		return std::max<GameValue>(1, IntMath::ShiftRight(Runtime.Field(Self, FieldId::BattleUnitHorizontalValue), 1));
	}

	return Runtime.Field(Self, FieldId::BattleUnitHorizontalValue);
}

GameValue BattleUnitLogic::EffectiveVerticalValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 1) > 0)
	{
		return std::max<GameValue>(1, IntMath::ShiftRight(Runtime.Field(Self, FieldId::BattleUnitVerticalValue), 1));
	}

	return Runtime.Field(Self, FieldId::BattleUnitVerticalValue);
}

GameValue BattleUnitLogic::GetHitState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleUnitHitState);
}

bool BattleUnitLogic::HasStateFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::BattleUnitStateFlag);
}

bool BattleUnitLogic::HasStatus(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleUnitStatuses) == 0)
	{
		return false;
	}

	const GameValue HashtableElements = Runtime.EnumerateValues(Runtime.Field(Self, FieldId::BattleUnitStatuses));

	while (Runtime.HasNext(HashtableElements) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements);
		Runtime.Check(EnumerationNextElement, Kind::ActorStatus);

		if (Runtime.TextEquals(ActorStatusLogic::GetStatusName(Runtime, EnumerationNextElement), Text) != 0)
		{
			return true;
		}
	}

	return false;
}

void BattleUnitLogic::Heal(Engine& Runtime, GameValue Self, GameValue HealthGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MaxHealth = Behavior::BattleObjectMaxHealth(Runtime, Self);
	Behavior::BattleUnitSetHealth(Runtime,
		Self,
		TextLayoutLogic::Minimum(
			Runtime, MaxHealth, IntMath::Add(Behavior::BattleObjectHealth(Runtime, Self), HealthGain)));
}

void BattleUnitLogic::InitializeBattleUnit(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue Text,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::InitializeBattleObject(Runtime, Self, Combat, Text, SpawnX, Elevation, SpawnY);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 16, 48, 6);
	Runtime.SetField(Self, FieldId::BattleUnitPreviousX, SpawnX);
	Runtime.SetField(Self, FieldId::BattleUnitPreviousY, SpawnY);
	Runtime.SetField(Self, FieldId::BattleUnitHorizontalValue, 6);
	Runtime.SetField(Self, FieldId::BattleUnitVerticalValue, 4);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	Runtime.SetField(Self, FieldId::BattleUnitEffectTimers, Runtime.Array(Kind::ArrayOfInt, 3));
	Runtime.SetField(Self, FieldId::BattleUnitAnimatedObjects, Runtime.Array(Kind::ArrayOfObject, 3));
}

void BattleUnitLogic::Launch(Engine& Runtime, GameValue Self, GameValue Speed)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleUnitCanLaunch(Runtime, Self) == 0)
	{
		return;
	}

	BattleUnitLogic::SetHeight(Runtime, Self, Speed);
}

void BattleUnitLogic::Move(Engine& Runtime, GameValue Self, GameValue MoveCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;

	if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 0) <= 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 2) <= 0)
	{
		switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
		{
			case 0:
			{
				Matches = 1;
				break;
			}
			case 1:
			{
				Matches = 1;
				break;
			}
			default:
			{
				Matches = 0;
				break;
			}
		}
	}
	else
	{
		Matches = 0;
	}

	if (Matches == 0)
	{
		return;
	}

	const GameValue BattleUnitEffectiveHorizontalValue = Behavior::BattleUnitEffectiveHorizontalValue(Runtime, Self);
	BattleUnitLogic::TranslateFacing(Runtime,
		Self,
		MoveCode,
		MoveCode % 2 == 0 ? Runtime.MovementDistance(Self, MoveCode, BattleUnitEffectiveHorizontalValue) : 0,
		MoveCode % 2 == 1
			? Runtime.MovementDistance(Self, MoveCode, BattleUnitLogic::EffectiveVerticalValue(Runtime, Self))
			: 0,
		1);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 1)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 1);
}

void BattleUnitLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(Action);

	if (ActionId == 0 || ActionId == 1)
	{
		AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
		return;
	}
	else if (ActionId == 2)
	{
		if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) < 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::BattleUnitHitState) != 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::BattleUnitActionStep) <= 0)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 0) > 0)
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 0);
			return;
		}

		Runtime.SetField(Self,
			FieldId::BattleUnitActionStep,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleUnitActionStep), 1));
		return;
	}
	else
	{
		AnimatedObjectLogic::OnActionFinished(Runtime, Self, Action);
		return;
	}
}

void BattleUnitLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::OnAttach(Runtime, Self);
	const GameValue Hashtable = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable);
	Runtime.SetField(Self, FieldId::BattleUnitStatuses, Hashtable);
}

void BattleUnitLogic::OnContact(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleUnitLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::OnDetach(Runtime, Self);
	BattleUnitLogic::ClearStatuses(Runtime, Self);
	Runtime.SetField(Self, FieldId::BattleUnitStatuses, 0);
}

void BattleUnitLogic::OnStateChange(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleUnitLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::OnTick(Runtime, Self);
	Behavior::BattleUnitUpdateActionState(Runtime, Self);

	if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) < 0)
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
		const GameValue Minimum = TextLayoutLogic::Minimum(
			Runtime, IntMath::Subtract(VerticalOffset, Runtime.Field(Self, FieldId::BattleUnitTickOffsetY)), 0);
		BattleUnitLogic::SetPosition(Runtime, Self, X, Minimum, WorldObjectLogic::GetY2(Runtime, Self));
		Runtime.SetField(Self,
			FieldId::BattleUnitTickOffsetY,
			IntMath::Subtract(Runtime.Field(Self, FieldId::BattleUnitTickOffsetY), 1));
	}

	if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) >= 0 && AnimatedObjectLogic::GetAction(Runtime, Self) == 2 &&
		Runtime.Field(Self, FieldId::BattleUnitTickOffsetY) <= -6)
	{
		const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		BattleEffectLogic::InitializeBattleEffect(
			Runtime, BattleEffect, Combat2, 2, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
		CombatLogic::AddActor(Runtime, Combat, BattleEffect);
		Runtime.SetField(Self, FieldId::BattleUnitTickOffsetY, LayoutRules::BattleUnitOnTickTickOffsetY);
		WorldObjectLogic::Translate(Runtime, Self, 0, -1, 0);

		if (Runtime.Field(Self, FieldId::BattleUnitHitState) != 0)
		{
			if (Runtime.Field(Self, FieldId::BattleUnitHitState) > 0)
			{
				Runtime.SetField(Self,
					FieldId::BattleUnitHitState,
					TextLayoutLogic::Maximum(
						Runtime, 1, IntMath::ShiftRight(Runtime.Field(Self, FieldId::BattleUnitHitState), 1)));
			}
			else
			{
				Runtime.SetField(Self,
					FieldId::BattleUnitHitState,
					TextLayoutLogic::Minimum(
						Runtime, -1, IntMath::ShiftRight(Runtime.Field(Self, FieldId::BattleUnitHitState), 1)));
			}
		}
	}

	if (Runtime.Field(Self, FieldId::BattleUnitHitState) != 0)
	{
		const GameValue HitState = Runtime.Field(Self, FieldId::BattleUnitHitState);
		const GameValue ScaledHitState = IntMath::ShiftRight(
			IntMath::Multiply(
				HitState, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::BattleUnitTickOffsetX))),
			10);
		const GameValue HitState2 = Runtime.Field(Self, FieldId::BattleUnitHitState);
		const GameValue ScaledHitState2 = IntMath::ShiftRight(
			IntMath::Multiply(
				HitState2, TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::BattleUnitTickOffsetX))),
			10);
		WorldObjectLogic::Translate(Runtime, Self, ScaledHitState, 0, ScaledHitState2);
		BattleUnitLogic::CapturePosition(Runtime, Self);

		if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) >= 0)
		{
			if (Runtime.Field(Self, FieldId::BattleUnitHitState) > 0)
			{
				Runtime.SetField(Self,
					FieldId::BattleUnitHitState,
					IntMath::Subtract(Runtime.Field(Self, FieldId::BattleUnitHitState), 1));
			}
			else
			{
				Runtime.SetField(Self,
					FieldId::BattleUnitHitState,
					IntMath::Add(Runtime.Field(Self, FieldId::BattleUnitHitState), 1));
			}
		}
	}

	if (Behavior::BattleObjectHealth(Runtime, Self) > 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::BattleUnitHitState) != 0)
	{
		return;
	}

	if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) < 0)
	{
		return;
	}

	Behavior::BattleUnitStartDefeat(Runtime, Self);
}

void BattleUnitLogic::RemoveStatus(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CachedResource = Runtime.LookupEntry(Runtime.Field(Self, FieldId::BattleUnitStatuses), Text);
	Runtime.Check(CachedResource, Kind::ActorStatus);
	Behavior::ActorStatusOnExpire(Runtime, CachedResource);
	static_cast<void>(Runtime.RemoveEntry(Runtime.Field(Self, FieldId::BattleUnitStatuses), Text));
}

void BattleUnitLogic::ResetHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitTickOffsetY, 0);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	BattleUnitLogic::SetPosition(Runtime, Self, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
}

void BattleUnitLogic::ResolveContact(Engine& Runtime,
	GameValue Self,
	GameValue IncomingBattleObject,
	GameValue ContactX,
	GameValue ContactY,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::BattleUnitTakeDamage(Runtime, Self, ContactY);
	const GameValue TimedStatus = BattleUnitLogic::CreateTimedStatus(Runtime, Self);

	if (ContactY > 0)
	{
		if (Enabled != 0)
		{
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue Text = Runtime.NumberText(ContactY);
			const GameValue DamageValue2 = Runtime.Field(TimedStatus, FieldId::StatusEntryDamageValue);
			const GameValue AdjustedTimedStatus =
				IntMath::Subtract(Runtime.Field(TimedStatus, FieldId::StatusEntryReactionValue), 32);
			CombatLogic::AddSceneEffect(Runtime,
				Combat,
				SelectionIconLogic::CreateSelectionIcon3(Runtime,
					Text,
					DamageValue2,
					AdjustedTimedStatus,
					Runtime.Field(TimedStatus, FieldId::TimedStatusRemainingTicks)));
		}
		else
		{
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue Text = Runtime.NumberText(ContactY);
			const GameValue DamageValue2 = Runtime.Field(TimedStatus, FieldId::StatusEntryDamageValue);
			const GameValue AdjustedTimedStatus =
				IntMath::Subtract(Runtime.Field(TimedStatus, FieldId::StatusEntryReactionValue), 32);
			CombatLogic::AddSceneEffect(Runtime,
				Combat,
				SelectionIconLogic::CreateSelectionIcon2(Runtime,
					Text,
					DamageValue2,
					AdjustedTimedStatus,
					Runtime.Field(TimedStatus, FieldId::TimedStatusRemainingTicks)));
		}
	}

	if (ContactX < 0)
	{
		return;
	}

	const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat3 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue ByteValue = int8_t(ContactX);
	const GameValue DamageValue = Runtime.Field(TimedStatus, FieldId::StatusEntryDamageValue);
	const GameValue ReactionValue = Runtime.Field(TimedStatus, FieldId::StatusEntryReactionValue);
	BattleEffectLogic::InitializeBattleEffect(Runtime,
		BattleEffect,
		Combat3,
		ByteValue,
		DamageValue,
		ReactionValue,
		Runtime.Field(TimedStatus, FieldId::TimedStatusRemainingTicks));
	CombatLogic::AddMapEffect(Runtime, Combat2, BattleEffect);
}

void BattleUnitLogic::RestoreHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::BattleUnitSetHealth(Runtime, Self, Behavior::BattleObjectMaxHealth(Runtime, Self));
}

void BattleUnitLogic::RestoreMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::BattleUnitSetMana(Runtime, Self, Behavior::BattleObjectMaxMana(Runtime, Self));
}

void BattleUnitLogic::SetAttribute(Engine& Runtime, GameValue Self, GameValue Index, GameValue AttributeIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleUnitCanSetAttribute(Runtime, Self) == 0)
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), Index, AttributeIndex);
}

void BattleUnitLogic::SetDelay(Engine& Runtime, GameValue Self, GameValue DelayTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (DelayTicks <= 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::BattleUnitActionStep, DelayTicks);
}

void BattleUnitLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleUnitLogic::SetHeight(Engine& Runtime, GameValue Self, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Height == 0)
	{
		return;
	}

	if (WorldObjectLogic::GetVerticalOffset(Runtime, Self) >= 0)
	{
		const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		BattleEffectLogic::InitializeBattleEffect(
			Runtime, BattleEffect, Combat2, 2, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
		CombatLogic::AddActor(Runtime, Combat, BattleEffect);
	}

	if (Height > 0)
	{
		WorldObjectLogic::Translate(Runtime, Self, 0, -1, 0);
	}

	Runtime.SetField(Self, FieldId::BattleUnitTickOffsetY, Height);
}

void BattleUnitLogic::SetHorizontalValue(Engine& Runtime, GameValue Self, GameValue IntF)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitHorizontalValue, IntF);
}

void BattleUnitLogic::SetMana(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void BattleUnitLogic::SetOrigin(Engine& Runtime, GameValue Self, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitPreviousX, OriginX);
	Runtime.SetField(Self, FieldId::BattleUnitPreviousY, OriginY);
}

void BattleUnitLogic::SetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), 2) > 0)
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		BattleObjectLogic::SetPosition(Runtime, Self, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
		return;
	}

	const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

	if (BattleObjectLogic::GetCombat(Runtime, Self) != 0)
	{
		const GameValue AdjustedX = IntMath::Subtract(X2, 16);
		const GameValue AdjustedY = IntMath::Subtract(Y, 8);
		const GameValue AbsoluteValue = TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X2, Position));
		const GameValue AbsoluteValue2 = TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Y, WorldY));

		if (AbsoluteValue2 != 0)
		{
			if (WorldY < Y)
			{
				WorldY = IntMath::Add(CombatLogic::QueryMap(Runtime,
										  BattleObjectLogic::GetCombat(Runtime, Self),
										  AdjustedX,
										  AdjustedY,
										  32,
										  16,
										  AbsoluteValue2,
										  3),
					8);
			}
			else
			{
				WorldY = IntMath::Add(CombatLogic::QueryMap(Runtime,
										  BattleObjectLogic::GetCombat(Runtime, Self),
										  AdjustedX,
										  AdjustedY,
										  32,
										  16,
										  AbsoluteValue2,
										  1),
					8);
			}
		}

		if (AbsoluteValue != 0)
		{
			if (Position < X2)
			{
				Position = IntMath::Add(CombatLogic::QueryMap(Runtime,
											BattleObjectLogic::GetCombat(Runtime, Self),
											AdjustedX,
											AdjustedY,
											32,
											16,
											AbsoluteValue,
											2),
					16);
			}
			else
			{
				Position = IntMath::Add(CombatLogic::QueryMap(Runtime,
											BattleObjectLogic::GetCombat(Runtime, Self),
											AdjustedX,
											AdjustedY,
											32,
											16,
											AbsoluteValue,
											0),
					16);
			}
		}

		if (Position < 16)
		{
			Position = 16;
		}

		if (Position >
			IntMath::Subtract(Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), 16))
		{
			Position =
				IntMath::Subtract(Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), 16);
		}
	}

	BattleObjectLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
}

void BattleUnitLogic::SetVelocity(Engine& Runtime, GameValue Self, GameValue SpeedX, GameValue SpeedY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitHitState, SpeedX);
	Runtime.SetField(Self, FieldId::BattleUnitTickOffsetX, SpeedY);
}

void BattleUnitLogic::SetVerticalValue(Engine& Runtime, GameValue Self, GameValue IntG)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleUnitVerticalValue, IntG);
}

void BattleUnitLogic::SetWorldPosition(
	Engine& Runtime, GameValue Self, GameValue WorldX, GameValue Elevation, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::SetWorldPosition(Runtime, Self, WorldX, Elevation, WorldY);
	BattleUnitLogic::CapturePosition(Runtime, Self);
}

bool BattleUnitLogic::ShouldLoop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void BattleUnitLogic::SpendMana(Engine& Runtime, GameValue Self, GameValue ManaCost)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::BattleUnitSetMana(Runtime,
		Self,
		TextLayoutLogic::Maximum(Runtime, 0, IntMath::Subtract(Behavior::BattleObjectMana(Runtime, Self), ManaCost)));
}

void BattleUnitLogic::StartDefeat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::StartAction(Runtime, Self, 2);
	Runtime.SetField(Self, FieldId::BattleUnitStateFlag, 1);
	Runtime.SetField(Self, FieldId::BattleUnitDeactivationTicks, Behavior::BattleUnitDeathDelay(Runtime, Self));
	BattleUnitLogic::ClearStatuses(Runtime, Self);
}

void BattleUnitLogic::StartMovement(Engine& Runtime, GameValue Self, GameValue DestinationX, GameValue DestinationY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::BattleUnitCanMove(Runtime, Self) == 0)
	{
		return;
	}

	BattleUnitLogic::SetVelocity(Runtime, Self, DestinationX, DestinationY);
}

void BattleUnitLogic::TakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::BattleUnitSetHealth(Runtime,
		Self,
		TextLayoutLogic::Maximum(Runtime, 0, IntMath::Subtract(Behavior::BattleObjectHealth(Runtime, Self), Damage)));
}

void BattleUnitLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::BattleUnitStateFlag) != 0)
	{
		Behavior::BattleUnitDeactivate(Runtime, Self);
		return;
	}

	BattleObjectLogic::Tick(Runtime, Self);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue EffectTimers = Runtime.Field(Self, FieldId::BattleUnitEffectTimers);
		Runtime.SetAt(EffectTimers,
			Index,
			TextLayoutLogic::Maximum(Runtime,
				0,
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::BattleUnitEffectTimers), Index), 1)));
	}

	if (Runtime.Field(Self, FieldId::BattleUnitStatuses) == 0)
	{
		return;
	}

	const GameValue HashtableElements = Runtime.EnumerateValues(Runtime.Field(Self, FieldId::BattleUnitStatuses));

	while (Runtime.HasNext(HashtableElements) != 0)
	{
		const GameValue EnumerationNextElement = Runtime.NextElement(HashtableElements);
		Runtime.Check(EnumerationNextElement, Kind::ActorStatus);

		if (Behavior::ActorStatusAdvanceDuration(Runtime, EnumerationNextElement) != 0)
		{
			Behavior::ActorStatusOnExpire(Runtime, EnumerationNextElement);
			const GameValue HashtableI = Runtime.Field(Self, FieldId::BattleUnitStatuses);
			static_cast<void>(
				Runtime.RemoveEntry(HashtableI, ActorStatusLogic::GetStatusName(Runtime, EnumerationNextElement)));
		}
	}
}

void BattleUnitLogic::TranslateFacing(
	Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue Elevation, GameValue OffsetY, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(OffsetX))
	{
		case 0:
		{
			if (Enabled == 0 || AnimatedObjectLogic::GetFacing(Runtime, Self) == 0)
			{
				const GameValue AdjustedElevation = IntMath::Add(WorldObjectLogic::GetX2(Runtime, Self), Elevation);
				BattleUnitLogic::SetOrigin(
					Runtime, Self, AdjustedElevation, Runtime.Field(Self, FieldId::BattleUnitPreviousY));
			}

			if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 0)
			{
				return;
			}

			Behavior::BattleObjectSetFacing(Runtime, Self, 0);
			return;
		}
		case 1:
		{
			const GameValue PreviousX = Runtime.Field(Self, FieldId::BattleUnitPreviousX);
			BattleUnitLogic::SetOrigin(
				Runtime, Self, PreviousX, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), OffsetY));
			return;
		}
		case 2:
		{
			if (Enabled == 0 || AnimatedObjectLogic::GetFacing(Runtime, Self) == 2)
			{
				const GameValue AdjustedElevation =
					IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), Elevation);
				BattleUnitLogic::SetOrigin(
					Runtime, Self, AdjustedElevation, Runtime.Field(Self, FieldId::BattleUnitPreviousY));
			}

			if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 2)
			{
				return;
			}

			Behavior::BattleObjectSetFacing(Runtime, Self, 2);
			return;
		}
		case 3:
		{
			const GameValue PreviousX = Runtime.Field(Self, FieldId::BattleUnitPreviousX);
			BattleUnitLogic::SetOrigin(
				Runtime, Self, PreviousX, IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), OffsetY));
			return;
		}
		default:
		{
			return;
		}
	}
}

void BattleUnitLogic::UpdateActionState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

			if ((X == Runtime.Field(Self, FieldId::BattleUnitPreviousX)) &&
				(Y == Runtime.Field(Self, FieldId::BattleUnitPreviousY)))
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 1);
			return;
		}
		case 1:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

			if ((X == Runtime.Field(Self, FieldId::BattleUnitPreviousX)) &&
				(Y == Runtime.Field(Self, FieldId::BattleUnitPreviousY)))
			{
				AnimatedObjectLogic::StartAction(Runtime, Self, 0);
				return;
			}

			BattleUnitLogic::CheckOrigin(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

void DamageActorLogic::InitializeDamageActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::DamageActorSpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void DamageActorLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Amount = 0;
	const int ActionId = int(Action);

	if (ActionId == 5 || ActionId == 7 || ActionId == 9)
	{
		static_cast<void>(CombatActorLogic::FindReplacementTarget(Runtime, Self));

		if (ActorOwnerLogic::GetTarget(Runtime, Self) == 0 ||
			Behavior::BattleObjectHealth(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) <= 0)
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 0);
			return;
		}

		const GameValue X = WorldObjectLogic::GetX2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));

		if (TextLayoutLogic::RandomBelow(Runtime, 2) == 0)
		{
			Amount = IntMath::Subtract(X,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::DamageActorOnActionFinishedMinimum,
					RandomRules::DamageActorOnActionFinishedMaximum));
			Behavior::BattleObjectSetFacing(Runtime, Self, 0);
		}
		else
		{
			Amount = IntMath::Add(X,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::DamageActorOnActionFinishedMinimum,
					RandomRules::DamageActorOnActionFinishedMaximum));
			Behavior::BattleObjectSetFacing(Runtime, Self, 2);
		}

		BattleUnitLogic::SetPosition(Runtime, Self, Amount, 0, Y);
	}
	else
	{
		switch (ActionId)
		{
			case 6:
			{
				break;
			}
			case 8:
			{
				break;
			}
			default:
			{
				BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
				return;
			}
		}
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, IntMath::Add(Action, 1));
}

void DamageActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -75);
			}

			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-110,
				-92,
				-12,
				CombatRules::DamageActorOnFrameChangedHitWidth,
				CombatRules::DamageActorOnFrameChangedHitHeight,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
				CombatRules::DamageActorOnFrameChangedHitWidthStep2,
				CombatRules::DamageActorOnFrameChangedHitHeightStep2);
			const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 0 : 180;
			GameValue Total = FacingOffset;
			const GameValue FacingOffset2 = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 45 : -45;
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue ScaleAttack =
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower);

			for (GameValue Index = 0; Index < 8; Index = IntMath::Add(Index, 1))
			{
				const GameValue AdjustedX = IntMath::Add(
					X, IntMath::ShiftRight(IntMath::Multiply(64, TextLayoutLogic::Cosine(Runtime, Total)), 10));
				const GameValue AdjustedY = IntMath::Add(
					Y, IntMath::ShiftRight(IntMath::Multiply(64, TextLayoutLogic::Sine(Runtime, Total)), 11));
				const GameValue ScreenPulse = Runtime.New(Kind::ScreenPulse);
				ScreenPulseLogic::InitializeScreenPulse(
					Runtime, ScreenPulse, Self, AdjustedX, 0, AdjustedY, ScaleAttack);
				BattleObjectLogic::SetDelayTicks(Runtime, ScreenPulse, IntMath::ShiftLeft(Index, 1));
				BattleObjectLogic::SetHeading(Runtime, ScreenPulse, IntMath::ShiftLeft(Index, 1));
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ScreenPulse);
				Total = IntMath::Add(Total, FacingOffset2);
			}

			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -15, -64);
			}

			if (FrameIndex == 3)
			{
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::DamageActorOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
			}
			else
			{
				if (FrameIndex == 4)
				{
					const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
						Self,
						-70,
						-94,
						-12,
						CombatRules::DamageActorOnFrameChangedHitWidthStep3,
						CombatRules::DamageActorOnFrameChangedHitHeight,
						24);
					BattleObjectLogic::AttackBounds(Runtime,
						Self,
						HitBounds,
						0,
						BattleObjectLogic::ScaleAttack(
							Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
						CombatRules::DamageActorOnFrameChangedHitWidthStep2,
						CombatRules::DamageActorOnFrameChangedHitHeightStep2);
				}
			}

			if (FrameIndex == 8)
			{
				const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 2 : 0;
				Behavior::BattleObjectSetFacing(Runtime, Self, FacingOffset);
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::DamageActorOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
			}
			else
			{
				if (FrameIndex == 9)
				{
					const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
						Self,
						12,
						-120,
						-8,
						CombatRules::DamageActorOnFrameChangedHitWidthStep4,
						CombatRules::DamageActorOnFrameChangedHitHeightStep3,
						16);
					BattleObjectLogic::AttackBounds(Runtime,
						Self,
						HitBounds,
						0,
						BattleObjectLogic::ScaleAttack(
							Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
						CombatRules::DamageActorOnFrameChangedHitWidthStep2,
						CombatRules::DamageActorOnFrameChangedHitHeightStep2);
				}
			}

			if (FrameIndex != 13)
			{
				if (FrameIndex != 14)
				{
					return;
				}

				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-110,
					-92,
					-12,
					CombatRules::DamageActorOnFrameChangedHitWidth,
					CombatRules::DamageActorOnFrameChangedHitHeight,
					24);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
					CombatRules::DamageActorOnFrameChangedHitWidthStep5,
					CombatRules::DamageActorOnFrameChangedHitHeightStep2);
				return;
			}

			const GameValue FacingOffset2 = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 2 : 0;
			Behavior::BattleObjectSetFacing(Runtime, Self, FacingOffset2);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::DamageActorOnFrameChangedSpeedX,
				BattleObjectLogic::FacingAngle(Runtime, Self));
			return;
		}
		case 5:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			CombatActorLogic::SetTargetOffset(Runtime, Self, -17, -74);
			return;
		}
		case 6:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-70,
				-94,
				-12,
				CombatRules::DamageActorOnFrameChangedHitWidthStep3,
				CombatRules::DamageActorOnFrameChangedHitHeight,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
				CombatRules::DamageActorOnFrameChangedHitWidthStep2,
				CombatRules::DamageActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 8:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				12,
				-120,
				-8,
				CombatRules::DamageActorOnFrameChangedHitWidthStep4,
				CombatRules::DamageActorOnFrameChangedHitHeightStep3,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
				CombatRules::DamageActorOnFrameChangedHitWidthStep2,
				CombatRules::DamageActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 10:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-110,
				-92,
				-12,
				CombatRules::DamageActorOnFrameChangedHitWidth,
				CombatRules::DamageActorOnFrameChangedHitHeight,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::DamageActorOnFrameChangedAttackPower),
				CombatRules::DamageActorOnFrameChangedHitWidthStep5,
				CombatRules::DamageActorOnFrameChangedHitHeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void DamageActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FrameIndex = AnimatedObjectLogic::GetFrameIndex(Runtime, Self);

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 6 || ActionId == 8 || ActionId == 10)
	{
		const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
		const GameValue BranchCode = 8;
		const GameValue OnHitStep2 = Matches == 0 ? 0 : 180;
		BattleUnitLogic::StartMovement(Runtime, Target, BranchCode, OnHitStep2);
		return;
	}

	switch (ActionId)
	{
		case 3:
		{
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
			const GameValue BranchCode = 4;
			const GameValue OnHitStep2 = Matches == 0 ? 0 : 180;
			BattleUnitLogic::StartMovement(Runtime, Target, BranchCode, OnHitStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 9)
			{
				BattleUnitLogic::Launch(Runtime, Target, 8);
				return;
			}

			if (FrameIndex != 14)
			{
				return;
			}

			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
			const GameValue BranchCode = 8;
			const GameValue OnHitStep2 = Matches == 0 ? 0 : 180;
			BattleUnitLogic::StartMovement(Runtime, Target, BranchCode, OnHitStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void DamageActorLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void DamageActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		DamageActorLogic::StartActionForTarget(Runtime,
			Self,
			TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::DamageActorUpdateEnemyActionMaximum));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	DamageActorLogic::StartActionForTarget(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::DamageActorUpdateEnemyActionMaximum));
}

void EnemyActorLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::ActorDefinitionIndex(Runtime, Self) == 2)
	{
		CombatActorLogic::Attack(Runtime, Self);
		return;
	}

	if (BattleUnitLogic::CheckEffectTimers(Runtime, Self) == 0)
	{
		return;
	}

	Behavior::EnemyActorUpdateEnemyAction(Runtime, Self);
}

void EnemyActorLogic::Deactivate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(BattleObjectLogic::GetLifeState(Runtime, Self), 1);
	const GameValue DrawState = BattleObjectLogic::GetDrawState(Runtime, Self);
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX =
		IntMath::Add(X, TextLayoutLogic::RandomInRange(Runtime, IntMath::Subtract(0, ScaledValue), ScaledValue));
	const GameValue AdjustedDrawState = IntMath::Subtract(0, TextLayoutLogic::RandomBelow(Runtime, DrawState));
	BattleEffectLogic::InitializeDefaultBattleEffect(Runtime,
		BattleEffect,
		Combat2,
		7,
		AdjustedX,
		AdjustedDrawState,
		IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1),
		1);
	CombatLogic::AddActor(Runtime, Combat, BattleEffect);
	BattleUnitLogic::Deactivate(Runtime, Self);
}

GameValue EnemyActorLogic::DeathDelay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Multiply(GameLoopLogic::TicksPerSecond(Runtime), 5);
}

GameValue EnemyActorLogic::HorizontalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatActorLogic::TargetRangeY(Runtime, Self);
}

GameValue EnemyActorLogic::HorizontalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return CombatActorLogic::TargetRangeX(Runtime, Self);
}

void EnemyActorLogic::InitializeEnemyActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction,
	GameValue DurationTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatActorLogic::InitializeCombatActor(Runtime, Self, Combat, SpawnX, Elevation, SpawnY, Direction, DurationTicks);
	BattleUnitLogic::SetHorizontalValue(Runtime, Self, 2);
	BattleUnitLogic::SetVerticalValue(Runtime, Self, 2);
}

void EnemyActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);
	AnimatedObjectLogic::StartAction(Runtime, Self, 3);
}

void HitActorLogic::InitializeHitActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::HitActorSpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void HitActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -7, -110);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				0,
				-117,
				-8,
				CombatRules::HitActorOnFrameChangedHitWidth,
				CombatRules::HitActorOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HitActorOnFrameChangedAttackPower),
				CombatRules::HitActorOnFrameChangedHitWidthStep2,
				CombatRules::HitActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -8, -80);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::HitActorOnFrameChangedAmplitude,
				CombatRules::HitActorOnFrameChangedDurationTicks);
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			BattleEffectLogic::InitializeBattleEffect(
				Runtime, BattleEffect, Combat2, 31, X, 0, IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
			CombatLogic::AddActor(Runtime, Combat, BattleEffect);
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-44,
				-70,
				-24,
				CombatRules::HitActorOnFrameChangedHitWidthStep3,
				CombatRules::HitActorOnFrameChangedHitHeightStep3,
				48);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HitActorOnFrameChangedAttackPowerStep2),
				CombatRules::HitActorOnFrameChangedHitWidthStep2,
				CombatRules::HitActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -8, -80);
				Runtime.SetField(Self, FieldId::HitActorHitStep, 3);
				return;
			}

			if (FrameIndex == 2)
			{
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::HitActorOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				return;
			}

			if (FrameIndex == 3)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-54,
					-77,
					-16,
					CombatRules::HitActorOnFrameChangedHitWidthStep4,
					CombatRules::HitActorOnFrameChangedHitHeightStep4,
					32);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::HitActorOnFrameChangedAttackPower),
					CombatRules::HitActorOnFrameChangedHitWidthStep2,
					CombatRules::HitActorOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 5)
			{
				return;
			}

			Runtime.SetField(
				Self, FieldId::HitActorHitStep, IntMath::Subtract(Runtime.Field(Self, FieldId::HitActorHitStep), 1));

			if (Runtime.Field(Self, FieldId::HitActorHitStep) <= 0)
			{
				return;
			}

			AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void HitActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue OnHitSelection = 0;
	GameValue OnHitSelection2 = 0;

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
			const GameValue BranchCode = 4;
			const GameValue OnHitStep2 = Matches == 0 ? 0 : 180;
			BattleUnitLogic::StartMovement(Runtime, Target, BranchCode, OnHitStep2);
			return;
		}
		case 4:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Target);
			const GameValue DirectionAngle =
				TextLayoutLogic::DirectionAngle(Runtime, X, Y, X2, WorldObjectLogic::GetY2(Runtime, Target));
			OnHitSelection = 12;
			OnHitSelection2 = DirectionAngle;
			break;
		}
		case 5:
		{
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
			OnHitSelection = 16;
			OnHitSelection2 = Matches == 0 ? 0 : 180;
			break;
		}
		default:
		{
			return;
		}
	}

	BattleUnitLogic::StartMovement(Runtime, Target, OnHitSelection, OnHitSelection2);
}

void HitActorLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void HitActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckHorizontalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		HitActorLogic::StartActionForTarget(
			Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::HitActorUpdateEnemyActionMaximum));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	HitActorLogic::StartActionForTarget(Runtime, Self, 2);
}

void MovingActorLogic::InitializeMovingActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::MovingActorSpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void MovingActorLogic::OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(BattleEffectLogic::GetHitMode(Runtime, BattleEffect)))
	{
		case 32:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, BattleUnit);
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				4,
				TextLayoutLogic::DirectionAngle(Runtime, X, Y, X2, WorldObjectLogic::GetY2(Runtime, BattleUnit)));
			return;
		}
		default:
		{
			return;
		}
	}
}

void MovingActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Amount = 0;

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 15, -128);
			}

			if (FrameIndex != 4)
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
				CombatRules::MovingActorOnFrameChangedAmplitude,
				CombatRules::MovingActorOnFrameChangedDurationTicks);
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-44,
				-70,
				-24,
				CombatRules::MovingActorOnFrameChangedHitWidth,
				CombatRules::MovingActorOnFrameChangedHitHeight,
				48);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::MovingActorOnFrameChangedAttackPower),
				CombatRules::MovingActorOnFrameChangedHitWidthStep2,
				CombatRules::MovingActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -72);
				Runtime.SetField(Self, FieldId::MovingActorMovementStep, 4);
				return;
			}

			if (FrameIndex != 4)
			{
				if (FrameIndex != 8)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::MovingActorMovementStep) <= 0)
				{
					return;
				}

				AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
				return;
			}

			const GameValue Target = CombatActorLogic::FindTarget(Runtime, Self);
			Runtime.SetField(Self,
				FieldId::MovingActorMovementStep,
				IntMath::Subtract(Runtime.Field(Self, FieldId::MovingActorMovementStep), 1));
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Target);
			const GameValue AdjustedX = IntMath::Add(X,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::MovingActorOnFrameChangedMinimum,
					RandomRules::MovingActorOnFrameChangedMaximum));
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Target);
			const GameValue AdjustedY = IntMath::Add(Y,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::MovingActorOnFrameChangedMinimumStep2,
					RandomRules::MovingActorOnFrameChangedMaximumStep2));
			const GameValue EffectPulse = Runtime.New(Kind::EffectPulse);
			EffectPulseLogic::InitializeEffectPulse(Runtime,
				EffectPulse,
				Self,
				AdjustedX,
				0,
				AdjustedY,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::MovingActorOnFrameChangedAttackPowerStep2));
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), EffectPulse);
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-32,
				-64,
				-16,
				CombatRules::MovingActorOnFrameChangedHitWidthStep3,
				CombatRules::MovingActorOnFrameChangedHitHeightStep3,
				32);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				3,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::MovingActorOnFrameChangedAttackPowerStep2),
				0,
				CombatRules::MovingActorOnFrameChangedHitHeightStep4);
			return;
		}
		case 5:
		{
			if (FrameIndex == 2)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 40, -111);
			}

			if (FrameIndex < 3)
			{
				return;
			}

			if (FrameIndex > 9)
			{
				return;
			}

			GameValue Index = IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), 36);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue ScaleAttack =
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::MovingActorOnFrameChangedAttackPowerStep3);
			const GameValue AdjustedFrameIndex = IntMath::Subtract(FrameIndex, 2);

			if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 0)
			{
				Amount = IntMath::Multiply(AdjustedFrameIndex, 40);
			}
			else
			{
				Amount = IntMath::Multiply(IntMath::Subtract(0, AdjustedFrameIndex), 40);
			}

			const GameValue AdjustedX = IntMath::Add(X, Amount);

			for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue CaptionEffect = Runtime.New(Kind::CaptionEffect);
				CaptionEffectLogic::InitializeCaptionEffect(
					Runtime, CaptionEffect, Self, AdjustedX, 0, Index, ScaleAttack);
				const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 2 : 0;
				CaptionEffectLogic::SetFacing(Runtime, CaptionEffect, Facing);
				BattleObjectLogic::SetDelayTicks(Runtime, CaptionEffect, AdjustedFrameIndex);
				BattleObjectLogic::SetHeading(Runtime, CaptionEffect, AdjustedFrameIndex);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), CaptionEffect);
				Index = IntMath::Add(Index, 24);
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void MovingActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Target);
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				12,
				TextLayoutLogic::DirectionAngle(Runtime, X, Y, X2, WorldObjectLogic::GetY2(Runtime, Target)));
			BattleUnitLogic::Launch(Runtime, Target, 3);
			return;
		}
		case 4:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Target);
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				8,
				TextLayoutLogic::DirectionAngle(Runtime, X, Y, X2, WorldObjectLogic::GetY2(Runtime, Target)));
			return;
		}
		default:
		{
			return;
		}
	}
}

void MovingActorLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void MovingActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		MovingActorLogic::StartActionForTarget(Runtime,
			Self,
			TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::MovingActorUpdateEnemyActionMaximum));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	MovingActorLogic::StartActionForTarget(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::MovingActorUpdateEnemyActionMaximum));
}

GameValue PursuitActorLogic::ActionOffsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 0:
		{
			return IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), 32);
		}
		case 2:
		{
			return IntMath::Add(WorldObjectLogic::GetX2(Runtime, Self), 32);
		}
		default:
		{
			return WorldObjectLogic::GetX2(Runtime, Self);
		}
	}
}

GameValue PursuitActorLogic::ActionOffsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 1:
		{
			return IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), 32);
		}
		case 3:
		{
			return IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 32);
		}
		default:
		{
			return WorldObjectLogic::GetY2(Runtime, Self);
		}
	}
}

void PursuitActorLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatCanAwardDrops(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)) == 0)
	{
		return;
	}

	BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
}

void PursuitActorLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::PursuitActor, __FUNCTION__);

	Runtime.SetStatic(Kind::PursuitActor,
		Shared::PursuitActorAnimationOrder,
		Runtime.LoadTable(GameTables::PursuitActorAnimationOrder));
}

void PursuitActorLogic::InitializePursuitActor(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::InitializeBattleObject(Runtime, Self, Combat, Text, SpawnX, 0, Elevation);
}

bool PursuitActorLogic::IsTargetInRange(Engine& Runtime, GameValue Self, GameValue RangeX, GameValue RangeY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::CombatCanAwardDrops(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)) == 0)
	{
		return false;
	}

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 2)
	{
		if (Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), RangeX)) > 16)
		{
			return false;
		}

		return Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), RangeY)) <= 32;
	}
	else if (ActionId == 1 || ActionId == 3)
	{
		if (Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, Self), RangeX)) > 32)
		{
			return false;
		}

		return Runtime.AbsoluteInt(IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), RangeY)) <= 16;
	}
	else
	{
		return false;
	}
}

void StatusActorLogic::InitializeStatusActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::StatusActorSpawnX, SpawnX, Elevation, SpawnY, Direction);
}

void StatusActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -16, -96);
			}

			if (FrameIndex != 2)
			{
				return;
			}

			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				19,
				-109,
				-8,
				CombatRules::StatusActorOnFrameChangedHitWidth,
				CombatRules::StatusActorOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::StatusActorOnFrameChangedAttackPower),
				CombatRules::StatusActorOnFrameChangedHitWidthStep2,
				CombatRules::StatusActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -60);
				return;
			}

			if (FrameIndex == 2)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					13,
					-80,
					-16,
					CombatRules::StatusActorOnFrameChangedHitWidthStep3,
					CombatRules::StatusActorOnFrameChangedHitHeightStep3,
					32);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(
						Runtime, Self, CombatRules::StatusActorOnFrameChangedAttackPowerStep2),
					CombatRules::StatusActorOnFrameChangedHitWidthStep2,
					CombatRules::StatusActorOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue HitBounds2 = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				34,
				-64,
				-12,
				CombatRules::StatusActorOnFrameChangedHitWidthStep3,
				CombatRules::StatusActorOnFrameChangedHitHeightStep4,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds2,
				0,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::StatusActorOnFrameChangedAttackPowerStep3),
				CombatRules::StatusActorOnFrameChangedHitWidthStep2,
				CombatRules::StatusActorOnFrameChangedHitHeightStep2);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -60);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			CombatActorLogic::AimAtPosition(Runtime, Self, 125, 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StatusActorLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 4:
		{
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				8,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			return;
		}
		default:
		{
			return;
		}
	}
}

void StatusActorLogic::StartActionForTarget(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StatusActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckVerticalRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) != 0)
	{
		StatusActorLogic::StartActionForTarget(Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 0, 1));
		return;
	}

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	StatusActorLogic::StartActionForTarget(
		Runtime, Self, TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::StatusActorUpdateEnemyActionMaximum));
}

void TargetActorLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;

	switch (int(AnimatedObjectLogic::GetRoomIndex(Runtime, Self)))
	{
		case 0:
		{
			Matches = Behavior::CombatIsRoomCleared(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 1);
			break;
		}
		case 1:
		{
			Matches = Behavior::CombatIsRoomCleared(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 2);
			break;
		}
		case 2:
		{
			Matches = Behavior::CombatIsRoomCleared(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 4);
			break;
		}
		case 3:
		{
			Matches = Behavior::CombatIsRoomCleared(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 8);
			break;
		}
		default:
		{
			Matches = 1;
			break;
		}
	}

	if (Matches == 0)
	{
		return;
	}

	BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
}

void TargetActorLogic::InitializeTargetActor(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue Text, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::InitializeBattleObject(Runtime, Self, Combat, Text, SpawnX, 0, Elevation);
}

void TargetActorLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Behavior::CombatCanAwardDrops(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)) != 0) &&
		(AnimatedObjectLogic::GetAction(Runtime, Self) == 0))
	{
		AnimatedObjectLogic::StartAction(Runtime, Self, 1);
	}

	BattleObjectLogic::Tick(Runtime, Self);
}

void TargetModifierLogic::InitializeTargetModifier(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 34, SpawnX, 0, Elevation, SpawnY);
	BattleEffectLogic::SetEffectValue(Runtime, Self, 4);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void TargetModifierLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (FrameIndex != 1)
	{
		return;
	}

	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-24,
		-64,
		12,
		CombatRules::TargetModifierOnFrameChangedHitWidth,
		CombatRules::TargetModifierOnFrameChangedHitHeight,
		24);
	BattleObjectLogic::AttackBounds(Runtime, Self, HitBounds, 1, ActorEffectLogic::AttackPower(Runtime, Self), 0, 0);
}

void TrackingActorLogic::InitializeTrackingActor(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EnemyActorLogic::InitializeEnemyActor(
		Runtime, Self, Combat, SpawnRules::TrackingActorSpawnX, SpawnX, Elevation, SpawnY, Direction);
	Runtime.SetField(Self, FieldId::TrackingActorTrackingStep, 0);
	Runtime.SetField(Self, FieldId::TrackingActorTrackingOffset, 0);
}

void TrackingActorLogic::OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(BattleEffectLogic::GetHitMode(Runtime, BattleEffect)))
	{
		case 5:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				2,
				BattleObjectLogic::FacingToward(Runtime, BattleEffect, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			return;
		}
		case 26:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				8,
				BattleObjectLogic::FacingToward(Runtime, BattleEffect, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			return;
		}
		default:
		{
			return;
		}
	}
}

void TrackingActorLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				Runtime.SetField(Self, FieldId::TrackingActorTrackingStep, 3);
				return;
			}

			if (FrameIndex == 5)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, -14, -55);
				return;
			}

			if (FrameIndex == 6)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					4,
					-70,
					-8,
					CombatRules::TrackingActorOnFrameChangedHitWidth,
					CombatRules::TrackingActorOnFrameChangedHitHeight,
					16);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::TrackingActorOnFrameChangedAttackPower),
					CombatRules::TrackingActorOnFrameChangedHitWidthStep2,
					CombatRules::TrackingActorOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 7)
			{
				if (FrameIndex != 8)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::TrackingActorTrackingStep) <= 0)
				{
					return;
				}

				AnimatedObjectLogic::SetFrame(Runtime, Self, 5);
				return;
			}

			Runtime.SetField(Self,
				FieldId::TrackingActorTrackingStep,
				IntMath::Subtract(Runtime.Field(Self, FieldId::TrackingActorTrackingStep), 1));
			const GameValue FacingAngle = BattleObjectLogic::FacingAngle(Runtime, Self);
			const GameValue AdjustedFacingAngle = IntMath::Add(FacingAngle,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::TrackingActorOnFrameChangedMinimum,
					RandomRules::TrackingActorOnFrameChangedMaximum));
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 54 : -54;
			const GameValue AdjustedX = IntMath::Add(X, Facing);
			const GameValue Difference = IntMath::Subtract(0,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::TrackingActorOnFrameChangedMinimumStep2,
					RandomRules::TrackingActorOnFrameChangedMaximumStep2));
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue AdjustedY = IntMath::Add(Y,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::TrackingActorOnFrameChangedMinimumStep3,
					RandomRules::TrackingActorOnFrameChangedMaximumStep3));
			const GameValue CombatLabel = Runtime.New(Kind::CombatLabel);
			CombatLabelLogic::InitializeCombatLabel(Runtime,
				CombatLabel,
				Self,
				AdjustedX,
				Difference,
				AdjustedY,
				AdjustedFacingAngle,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::TrackingActorOnFrameChangedAttackPower));
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), CombatLabel);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -50);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			ActorOwnerLogic::AcquireTarget(Runtime, Self);

			if (ActorOwnerLogic::GetTarget(Runtime, Self) == 0)
			{
				return;
			}

			if (Behavior::BattleObjectHealth(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) <= 0)
			{
				return;
			}

			const GameValue Target = ActorOwnerLogic::GetTarget(Runtime, Self);
			BattleUnitLogic::SetAttribute(
				Runtime, Target, 2, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				CombatActorLogic::SetTargetOffset(Runtime, Self, 0, -50);
				Runtime.SetField(Self, FieldId::TrackingActorTrackingOffset, 5);
				ActorOwnerLogic::AcquireTarget(Runtime, Self);
				return;
			}

			if (FrameIndex != 5)
			{
				if (FrameIndex != 6)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::TrackingActorTrackingOffset) <= 0)
				{
					return;
				}

				AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
				return;
			}

			Runtime.SetField(Self,
				FieldId::TrackingActorTrackingOffset,
				IntMath::Subtract(Runtime.Field(Self, FieldId::TrackingActorTrackingOffset), 1));

			if (ActorOwnerLogic::GetTarget(Runtime, Self) == 0)
			{
				return;
			}

			if (Behavior::BattleObjectHealth(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self)) <= 0)
			{
				return;
			}

			const GameValue X = WorldObjectLogic::GetX2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, ActorOwnerLogic::GetTarget(Runtime, Self));
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue ShakeEffect = Runtime.New(Kind::ShakeEffect);
			ShakeEffectLogic::InitializeShakeEffect(Runtime,
				ShakeEffect,
				Self,
				X,
				0,
				Y,
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::TrackingActorOnFrameChangedAttackPower));
			CombatLogic::AddActor(Runtime, Combat, ShakeEffect);
			return;
		}
		default:
		{
			return;
		}
	}
}

void TrackingActorLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ActorOwnerClearStatuses(Runtime, Self);

	if (ActorOwnerLogic::CheckTargetRange(Runtime, Self, ActorOwnerLogic::GetTarget(Runtime, Self)) == 0)
	{
		return;
	}

	switch (int(TextLayoutLogic::RandomInRange(Runtime, 0, RandomRules::TrackingActorUpdateEnemyActionMaximum)))
	{
		case 0:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 3);
			return;
		}
		case 1:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 2:
		{
			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}
