#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

bool ActorModifierLogic::HasExpired(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

void ActorModifierLogic::InitializeActorModifier(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue EndValue,
	GameValue,
	GameValue ElapsedTicks,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 35, EndValue, 0, ElapsedTicks, SpawnY);
	Behavior::BattleObjectSetFacing(Runtime, Self, AnimatedObjectLogic::GetFacing(Runtime, BattleUnit));
	AnimatedObjectLogic::StartAction(Runtime, Self, 13);
	Runtime.SetField(Self, FieldId::ActorModifierStartValue, BattleObjectLogic::FacingAngle(Runtime, BattleUnit));
	Runtime.SetField(Self, FieldId::ActorModifierEndValue, EndValue);
	Runtime.SetField(Self, FieldId::ActorModifierElapsedTicks, ElapsedTicks);
	Runtime.SetField(Self, FieldId::ActorModifierDuration, 0);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void ActorModifierLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ActorModifierLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::OnTick(Runtime, Self);

	const int FrameIndex = int(AnimatedObjectLogic::GetFrameIndex(Runtime, Self));

	if (FrameIndex == 1 || FrameIndex == 2 || FrameIndex == 3)
	{
		const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
			Self,
			-18,
			-52,
			-8,
			CombatRules::ActorModifierOnTickHitWidth,
			CombatRules::ActorModifierOnTickHitHeight,
			16);
		BattleObjectLogic::AttackBounds(Runtime,
			Self,
			HitBounds,
			0,
			ActorEffectLogic::AttackPower(Runtime, Self),
			0,
			CombatRules::ActorModifierOnTickHitHeightStep2);
		const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		BattleEffectLogic::InitializeBattleEffect(
			Runtime, BattleEffect, Combat2, 2, X, 0, WorldObjectLogic::GetY2(Runtime, Self));
		CombatLogic::AddActor(Runtime, Combat, BattleEffect);
		Runtime.SetField(Self,
			FieldId::ActorModifierDuration,
			IntMath::Add(
				Runtime.Field(Self, FieldId::ActorModifierDuration), CombatRules::ActorModifierOnTickDurationScale));
		const GameValue EndValue = Runtime.Field(Self, FieldId::ActorModifierEndValue);
		const GameValue Duration = Runtime.Field(Self, FieldId::ActorModifierDuration);
		const GameValue AdjustedEndValue = IntMath::Add(EndValue,
			IntMath::ShiftRight(
				IntMath::Multiply(
					Duration, TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::ActorModifierStartValue))),
				10));
		const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::ActorModifierElapsedTicks);
		const GameValue Duration2 = Runtime.Field(Self, FieldId::ActorModifierDuration);
		const GameValue AdjustedElapsedTicks = IntMath::Add(ElapsedTicks,
			IntMath::ShiftRight(
				IntMath::Multiply(
					Duration2, TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::ActorModifierStartValue))),
				10));
		Behavior::BattleObjectSetPosition(Runtime, Self, AdjustedEndValue, 0, AdjustedElapsedTicks);
		return;
	}
	else if (FrameIndex == 4)
	{
		const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
			Self,
			1,
			-38,
			-8,
			CombatRules::ActorModifierOnTickHitWidthStep2,
			CombatRules::ActorModifierOnTickHitHeightStep3,
			16);
		BattleObjectLogic::AttackBounds(Runtime,
			Self,
			HitBounds,
			0,
			ActorEffectLogic::AttackPower(Runtime, Self),
			0,
			CombatRules::ActorModifierOnTickHitHeightStep2);
		return;
	}

	return;
}

bool ActorStatusLogic::AdvanceDuration(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);
	const GameValue RemainingTicks = FrameNumber >= Runtime.Field(Self, FieldId::ActorStatusRemainingTicks);

	if (RemainingTicks != 0)
	{
		Runtime.SetField(Self,
			FieldId::ActorStatusTickInterval,
			IntMath::Subtract(Runtime.Field(Self, FieldId::ActorStatusTickInterval), 1));
		const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::ActorStatusElapsedTicks);
		Runtime.SetField(Self,
			FieldId::ActorStatusRemainingTicks,
			IntMath::Add(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), ElapsedTicks));
		Behavior::ActorStatusApplyToUnit(Runtime, Self);
	}

	if (Runtime.Field(Self, FieldId::ActorStatusTickInterval) > 0)
	{
		return false;
	}

	Behavior::ActorStatusOnExpire(Runtime, Self);
	return true;
}

void ActorStatusLogic::ApplyToUnit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Target = Runtime.Field(Self, FieldId::ActorStatusTarget);
	const GameValue Source = Runtime.Field(Self, FieldId::ActorStatusSource);
	const GameValue StatusCode = Behavior::ActorStatusStatusCode(Runtime, Self);
	Behavior::BattleUnitResolveContact(
		Runtime, Target, Source, StatusCode, Runtime.Field(Self, FieldId::ActorStatusStrength), 0);
}

GameValue ActorStatusLogic::GetStatusName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorStatusStatusName);
}

GameValue ActorStatusLogic::GetTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ActorStatusTarget);
}

void ActorStatusLogic::InitializeActorStatus(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue BattleUnit,
	GameValue BattleUnit2,
	GameValue Strength,
	GameValue ElapsedTicks,
	GameValue TickInterval)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ActorStatusStatusName, Text);
	Runtime.SetField(Self, FieldId::ActorStatusTarget, BattleUnit2);
	const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);
	Runtime.SetField(Self,
		FieldId::ActorStatusRemainingTicks,
		IntMath::Add(FrameNumber, Runtime.Field(Self, FieldId::ActorStatusRemainingTicks)));
	Runtime.SetField(Self, FieldId::ActorStatusElapsedTicks, ElapsedTicks);
	Runtime.SetField(Self, FieldId::ActorStatusSource, BattleUnit);
	Runtime.SetField(Self, FieldId::ActorStatusStrength, Strength);
	Runtime.SetField(Self, FieldId::ActorStatusTickInterval, TickInterval);
}

void ActorStatusLogic::OnExpire(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ActorStatusLogic::StatusCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return -1;
}

void BleedStatusLogic::ApplyToUnit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorStatusLogic::ApplyToUnit(Runtime, Self);
	SceneLogic::StartShake(Runtime,
		GameLoopLogic::CurrentScene(Runtime),
		CombatRules::BleedStatusApplyToUnitAmplitude,
		CombatRules::BleedStatusApplyToUnitDurationTicks);
}

void BleedStatusLogic::InitializeBleedStatus(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue BleedStatusIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorStatusLogic::InitializeActorStatus(Runtime,
		Self,
		Runtime.Intern(GameMessages::BleedStatusSetupLabel),
		BattleUnit,
		BattleUnit2,
		BleedStatusIndex,
		8,
		3);
}

GameValue BleedStatusLogic::StatusCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 21;
}

bool CurseStatusLogic::AdvanceDuration(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BattleEffectA = Runtime.Field(Self, FieldId::CurseStatusBattleEffect);
	Behavior::BattleObjectSetFacing(
		Runtime, BattleEffectA, AnimatedObjectLogic::GetFacing(Runtime, ActorStatusLogic::GetTarget(Runtime, Self)));
	return ActorStatusLogic::AdvanceDuration(Runtime, Self);
}

void CurseStatusLogic::InitializeCurseStatus(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue CurseStatusIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = Runtime.Intern(GameMessages::CurseCasterOnFrameChangedLabel);
	ActorStatusLogic::InitializeActorStatus(
		Runtime, Self, Text, BattleUnit, BattleUnit2, CurseStatusIndex, GameLoopLogic::TicksPerSecond(Runtime), 5);
	const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, BattleUnit2);
	BattleEffectLogic::InitializeBattleEffect(Runtime,
		BattleEffect,
		Combat,
		18,
		0,
		IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, BattleUnit2)),
		0);
	Runtime.SetField(Self, FieldId::CurseStatusBattleEffect, BattleEffect);
	BattleEffectLogic::SetEffectValue(Runtime, Runtime.Field(Self, FieldId::CurseStatusBattleEffect), -1);
	AnimatedObjectLogic::StartAction(Runtime, Runtime.Field(Self, FieldId::CurseStatusBattleEffect), 1);
	BattleObjectLogic::AddEffect(Runtime, BattleUnit2, Runtime.Field(Self, FieldId::CurseStatusBattleEffect));
}

void CurseStatusLogic::OnExpire(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::WorldObjectSetActive(Runtime, Runtime.Field(Self, FieldId::CurseStatusBattleEffect), 0);
}

GameValue CurseStatusLogic::StatusCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 21;
}

void LinkedModifierLogic::InitializeLinkedModifier(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(Runtime, Self, BattleUnit, 6, SpawnX, Elevation, SpawnY, Direction);
	Runtime.SetField(Self, FieldId::LinkedModifierRemainingTicks, CombatRules::LinkedModifierRemainingTicks);
	Runtime.SetField(Self, FieldId::LinkedModifierFrameIndex, 1);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 32, 12, 6);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void LinkedModifierLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(FrameIndex))
	{
		case 4:
		{
			if (Runtime.Field(Self, FieldId::LinkedModifierFrameIndex) <= 0)
			{
				return;
			}

			Runtime.SetField(Self,
				FieldId::LinkedModifierFrameIndex,
				IntMath::Subtract(Runtime.Field(Self, FieldId::LinkedModifierFrameIndex), 1));
			AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void LinkedModifierLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 2)
	{
		return;
	}

	if (Runtime.Length(ActorEffectLogic::FindTargets(Runtime,
			Self,
			BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-16,
				-8,
				-8,
				CombatRules::LinkedModifierOnTickHitWidth,
				CombatRules::LinkedModifierOnTickHitHeight,
				16))) > 0)
	{
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
		const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
		BattleEffectLogic::InitializeDefaultBattleEffect(
			Runtime, BattleEffect, BattleObjectLogic::GetCombat(Runtime, Self), 7, X, VerticalOffset, Y, 1);
		CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
		const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
			Self,
			-24,
			-32,
			-16,
			CombatRules::LinkedModifierOnTickHitWidthStep2,
			CombatRules::LinkedModifierOnTickHitHeightStep2,
			32);
		BattleObjectLogic::AttackBounds(Runtime,
			Self,
			HitBounds,
			1,
			ActorEffectLogic::AttackPower(Runtime, Self),
			0,
			CombatRules::LinkedModifierOnTickHitHeightStep3);
		SceneLogic::StartShake(Runtime,
			GameLoopLogic::CurrentScene(Runtime),
			CombatRules::LinkedModifierOnTickAmplitude,
			CombatRules::LinkedModifierOnTickDurationTicks);
		Behavior::WorldObjectSetActive(Runtime, Self, 0);
	}
	else
	{
		GameValue Amount = 0;

		if (AnimatedObjectLogic::GetFacing(Runtime, Self) == 2)
		{
			Amount = IntMath::Subtract(0, Runtime.Field(Self, FieldId::LinkedModifierRemainingTicks));
		}
		else
		{
			Amount = Runtime.Field(Self, FieldId::LinkedModifierRemainingTicks);
		}

		WorldObjectLogic::Translate(Runtime, Self, Amount, 0, 0);
	}

	Runtime.SetField(Self,
		FieldId::LinkedModifierRemainingTicks,
		IntMath::Add(Runtime.Field(Self, FieldId::LinkedModifierRemainingTicks), 2));
}

void LinkedModifierLogic::StartEffect(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::LinkedModifierRemainingTicks, CombatRules::LinkedModifierStartEffectRemainingTicks);
}

void PoisonStatusLogic::InitializePoisonStatus(
	Engine& Runtime, GameValue Self, GameValue BattleUnit, GameValue BattleUnit2, GameValue PoisonStatusIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = Runtime.Intern(GameMessages::PoisonStatusSetupLabel);
	ActorStatusLogic::InitializeActorStatus(
		Runtime, Self, Text, BattleUnit, BattleUnit2, PoisonStatusIndex, GameLoopLogic::TicksPerSecond(Runtime), 5);
}

GameValue PoisonStatusLogic::StatusCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 28;
}

void ShadowCurseLogic::InitializeShadowCurse(
	Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ShadowCurseLogic::InitializeShadowCurseFromText(
		Runtime, Self, Runtime.Intern(GameMessages::ShadowCurseSetupLabel), SpawnX, Elevation, SpawnY, 0);
}

void ShadowCurseLogic::InitializeShadowCurseFromText(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::InitializeAnimatedObject(Runtime, Self, Text, SpawnX, Elevation, SpawnY);
	AnimatedObjectLogic::StartAction(Runtime, Self, Direction);
}

void ShadowCurseLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void StatusEntryLogic::InitializeStatusEntry(
	Engine& Runtime, GameValue Self, GameValue DamageValue, GameValue ReactionValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::StatusEntryDamageValue, DamageValue);
	Runtime.SetField(Self, FieldId::StatusEntryReactionValue, ReactionValue);
}

void StatusEntryLogic::InitializeStatusEntryDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StatusEntryLogic::InitializeStatusEntry(Runtime, Self, 0, 0);
}

void TimedStatusLogic::InitializeTimedStatus(
	Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue Elevation, GameValue RemainingTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StatusEntryLogic::InitializeStatusEntry(Runtime, Self, SpawnX, Elevation);
	Runtime.SetField(Self, FieldId::TimedStatusRemainingTicks, RemainingTicks);
}

void TimedStatusLogic::InitializeTimedStatusDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TimedStatusLogic::InitializeTimedStatus(Runtime, Self, 0, 0, 0);
}
