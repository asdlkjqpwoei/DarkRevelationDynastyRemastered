#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void AimingHeroLogic::Aim(Engine& Runtime, GameValue Self, GameValue AimCode, GameValue TargetX, GameValue TargetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AimingHeroLogic::AimAtPosition(Runtime, Self, AimCode, TargetX, TargetY, 0);
}

void AimingHeroLogic::AimAtPosition(Engine& Runtime,
	GameValue Self,
	GameValue AimAtPositionCode,
	GameValue TargetX,
	GameValue TargetY,
	GameValue AimAtPositionInput3)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX = IntMath::Add(X,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::AimingHeroAimAtPositionMinimum, RandomRules::AimingHeroAimAtPositionMaximum));
	const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), 40);
	const GameValue AdjustedDifference = IntMath::Add(Difference,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::AimingHeroAimAtPositionMinimum, RandomRules::AimingHeroAimAtPositionMaximum));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue AdjustedY = IntMath::Add(Y,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::AimingHeroAimAtPositionMinimum, RandomRules::AimingHeroAimAtPositionMaximum));
	const GameValue ActorTextEffect = Runtime.New(Kind::ActorTextEffect);
	ActorTextEffectLogic::InitializeActorTextEffect(
		Runtime, ActorTextEffect, Self, AimAtPositionCode, AdjustedX, AdjustedDifference, AdjustedY, TargetX, TargetY);

	if (AimAtPositionInput3 > 0)
	{
		BattleObjectLogic::SetHeading(Runtime, ActorTextEffect, AimAtPositionInput3);
		BattleObjectLogic::SetDelayTicks(Runtime, ActorTextEffect, AimAtPositionInput3);
	}

	CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ActorTextEffect);
}

void AimingHeroLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1)
	{
		Runtime.SetField(Self, FieldId::AimingHeroAttackStep, 2);
		BattleUnitLogic::Attack(Runtime, Self);
		return;
	}

	switch (ActionId)
	{
		case 3:
		{
			if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 3)
			{
				return;
			}

			if (Runtime.Field(Self, FieldId::AimingHeroAttackStep) > 0)
			{
				Runtime.SetField(Self,
					FieldId::AimingHeroAttackStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::AimingHeroAttackStep), 1));
				AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 10:
		{
			const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);

			if (FrameNumber < Runtime.Field(Self, FieldId::AimingHeroShotIndex))
			{
				return;
			}

			Runtime.SetField(Self,
				FieldId::AimingHeroShotIndex,
				IntMath::Add(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 12));

			if (Runtime.Field(Self, FieldId::AimingHeroAnimatedObject) != 0)
			{
				AnimatedObjectLogic::StartAction(Runtime, Runtime.Field(Self, FieldId::AimingHeroAnimatedObject), 1);
			}

			const GameValue HitBounds = Runtime.New(Kind::HitBounds);
			const GameValue TargetX = IntMath::Subtract(Runtime.Field(Self, FieldId::AimingHeroTargetX), 40);
			HitBoundsLogic::InitializeHitBounds(Runtime,
				HitBounds,
				TargetX,
				-80,
				IntMath::Subtract(Runtime.Field(Self, FieldId::AimingHeroTargetY), 40),
				80,
				80,
				120);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
				CombatRules::AimingHeroAttackHitWidth,
				CombatRules::AimingHeroAttackHitHeight);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::AimingHeroAttackAmplitude,
				CombatRules::AimingHeroAttackDurationTicks);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool AimingHeroLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetAction(Runtime, Self) <= 4;
}

void AimingHeroLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) != 10)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::AimingHeroAnimatedObject) == 0)
	{
		return;
	}

	const GameValue AnimatedObjectD = Runtime.Field(Self, FieldId::AimingHeroAnimatedObject);
	const GameValue TargetX = Runtime.Field(Self, FieldId::AimingHeroTargetX);
	Behavior::WorldObjectSetPosition(
		Runtime, AnimatedObjectD, TargetX, Runtime.Field(Self, FieldId::AimingHeroTargetY), 0);
	Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::AimingHeroAnimatedObject));
	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::AimingHeroAnimatedObject), Context, RangeMath);
}

GameValue AimingHeroLogic::GetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 10)
	{
		return Runtime.Field(Self, FieldId::AimingHeroTargetX);
	}

	return BattleObjectLogic::GetX(Runtime, Self);
}

void AimingHeroLogic::InitializeAimingHero(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue ClassIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActor(Runtime, Self, Combat, ClassIndex, SpawnX, Elevation, SpawnY);
	HeroActorLogic::AddEffect(Runtime, Self, 0, CombatRules::AimingHeroStrength, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 1, CombatRules::AimingHeroStrengthStep2, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 3, CombatRules::AimingHeroStrengthStep3, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 4, CombatRules::AimingHeroStrengthStep4, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 5, CombatRules::AimingHeroStrengthStep5, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 2, CombatRules::AimingHeroStrengthStep6, 0);
}

void AimingHeroLogic::Move(Engine& Runtime, GameValue Self, GameValue MoveCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 10)
	{
		switch (int(MoveCode))
		{
			case 0:
			{
				const GameValue MapWidth =
					Behavior::CombatMapWidth(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
				Runtime.SetField(Self,
					FieldId::AimingHeroTargetX,
					std::min<GameValue>(MapWidth, IntMath::Add(Runtime.Field(Self, FieldId::AimingHeroTargetX), 8)));
				return;
			}
			case 1:
			{
				const GameValue ScreenHeight = GameLoopLogic::ScreenHeight(Runtime);
				Runtime.SetField(Self,
					FieldId::AimingHeroTargetY,
					std::min<GameValue>(
						ScreenHeight, IntMath::Add(Runtime.Field(Self, FieldId::AimingHeroTargetY), 8)));
				return;
			}
			case 2:
			{
				Runtime.SetField(Self,
					FieldId::AimingHeroTargetX,
					std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::AimingHeroTargetX), 8)));
				return;
			}
			case 3:
			{
				Runtime.SetField(Self,
					FieldId::AimingHeroTargetY,
					std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::AimingHeroTargetY), 8)));
				return;
			}
			default:
			{
				return;
			}
		}
	}

	BattleUnitLogic::Move(Runtime, Self, MoveCode);
}

void AimingHeroLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);

	const int ActionId = int(Action);

	if (ActionId == 3 || ActionId == 4)
	{
		HeroActorLogic::RollSkillEffect(Runtime, Self);
		return;
	}
	else if (ActionId == 10)
	{
		Runtime.SetField(Self, FieldId::AimingHeroTargetX, WorldObjectLogic::GetX2(Runtime, Self));
		Runtime.SetField(Self, FieldId::AimingHeroTargetY, WorldObjectLogic::GetY2(Runtime, Self));
		return;
	}

	return;
}

void AimingHeroLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnAttach(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 3);
	Runtime.SetField(Self, FieldId::AimingHeroPrimaryTargets, Collection);
	const GameValue Collection2 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection2, 1);
	Runtime.SetField(Self, FieldId::AimingHeroSecondaryTargets, Collection2);
	const GameValue SceneObject = Runtime.New(Kind::SceneObject);
	SceneObjectLogic::InitializeSceneObject(
		Runtime, SceneObject, Self, Runtime.Intern(GameMessages::AimingHeroOnAttachLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::AimingHeroAnimatedObject, SceneObject);
	Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::AimingHeroAnimatedObject));
}

void AimingHeroLogic::OnContact(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Is(BattleObject, Kind::TimedEffect) != 0)
	{
		static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets), BattleObject));
		return;
	}

	if (Runtime.Is(BattleObject, Kind::FollowEffect) == 0)
	{
		return;
	}

	static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets), BattleObject));
}

void AimingHeroLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnDetach(Runtime, Self);

	if (Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets));
		Runtime.SetField(Self, FieldId::AimingHeroPrimaryTargets, 0);
	}

	if (Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets) != 0)
	{
		Runtime.ClearCollection(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets));
		Runtime.SetField(Self, FieldId::AimingHeroSecondaryTargets, 0);
	}

	if (Runtime.Field(Self, FieldId::AimingHeroAnimatedObject) == 0)
	{
		return;
	}

	Behavior::AnimatedObjectOnDetach(Runtime, Runtime.Field(Self, FieldId::AimingHeroAnimatedObject));
	Runtime.SetField(Self, FieldId::AimingHeroAnimatedObject, 0);
}

void AimingHeroLogic::OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(BattleEffectLogic::GetHitMode(Runtime, BattleEffect)))
	{
		case 10:
		{
			HeroActorLogic::UpdateSkillState(Runtime, Self);
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				2,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow < HeroStatsLogic::SecondEffectChance(Runtime, SaveGameLogic::CurrentHero(Runtime)))
			{
				Behavior::BattleUnitResolveContact(Runtime,
					BattleUnit,
					Self,
					28,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AimingHeroOnEffectHitAttackPower),
					0);
			}

			const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow2 < HeroStatsLogic::FirstEffectChance(Runtime, SaveGameLogic::CurrentHero(Runtime)))
			{
				Behavior::BattleUnitResolveContact(Runtime,
					BattleUnit,
					Self,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AimingHeroOnEffectHitAttackPowerStep2),
					0);
			}

			const GameValue HitModifier = HeroActorLogic::HitModifier(Runtime);

			if ((HitModifier > 0) && (TextLayoutLogic::RandomBelow(Runtime, 100) < HitModifier))
			{
				BattleUnitLogic::SetAttribute(
					Runtime, BattleUnit, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			}

			HeroActorLogic::RefreshStats(Runtime, Self);
			return;
		}
		case 11:
		{
			HeroActorLogic::UpdateSkillState(Runtime, Self);
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow < HeroStatsLogic::SecondEffectChance(Runtime, SaveGameLogic::CurrentHero(Runtime)))
			{
				Behavior::BattleUnitResolveContact(Runtime,
					BattleUnit,
					Self,
					28,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AimingHeroOnEffectHitAttackPower),
					0);
			}

			const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);

			if (RandomBelow2 < HeroStatsLogic::FirstEffectChance(Runtime, SaveGameLogic::CurrentHero(Runtime)))
			{
				Behavior::BattleUnitResolveContact(Runtime,
					BattleUnit,
					Self,
					0,
					BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::AimingHeroOnEffectHitAttackPowerStep2),
					0);
			}

			const GameValue HitModifier = HeroActorLogic::HitModifier(Runtime);

			if ((HitModifier > 0) && (TextLayoutLogic::RandomBelow(Runtime, 100) < HitModifier))
			{
				BattleUnitLogic::SetAttribute(
					Runtime, BattleUnit, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			}

			HeroActorLogic::RefreshStats(Runtime, Self);
			return;
		}
		case 12:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			return;
		}
		case 13:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				8,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			return;
		}
		case 16:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				4,
				BattleObjectLogic::FacingToward(Runtime, BattleEffect, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			BattleUnitLogic::SetAttribute(
				Runtime, BattleUnit, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			return;
		}
		default:
		{
			return;
		}
	}
}

void AimingHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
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

			const GameValue RollAttack2 = BattleObjectLogic::RollAttack(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedMinimumAttack,
				CombatRules::AimingHeroOnFrameChangedMaximumAttack);
			AimingHeroLogic::Aim(Runtime,
				Self,
				10,
				RollAttack2,
				SkillDefinitionLogic::CurrentEffect(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7), 0));

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
			{
				return;
			}

			const GameValue RollAttack = BattleObjectLogic::RollAttack(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedMinimumAttack,
				CombatRules::AimingHeroOnFrameChangedMaximumAttack);
			AimingHeroLogic::AimAtPosition(Runtime,
				Self,
				10,
				RollAttack,
				SkillDefinitionLogic::CurrentEffect(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7), 0),
				1);
			return;
		}
		case 4:
		{
			if (FrameIndex != 4)
			{
				return;
			}

			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedSpeedX,
				IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
			const GameValue RollAttack2 = BattleObjectLogic::RollAttack(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedMinimumAttackStep2,
				CombatRules::AimingHeroOnFrameChangedMaximumAttackStep2);
			AimingHeroLogic::Aim(Runtime,
				Self,
				11,
				RollAttack2,
				IntMath::Add(50,
					SkillDefinitionLogic::CurrentEffect(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7), 0)));
			return;
		}
		case 5:
		{
			if (FrameIndex == 1 || FrameIndex == 4)
			{
				if (FrameIndex == 1)
				{
					BattleUnitLogic::SpendMana(Runtime,
						Self,
						SkillDefinitionLogic::ManaCost(
							Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 0)));
				}

				AimingHeroLogic::Aim(Runtime, Self, 12, HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0), 100);
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::AimingHeroOnFrameChangedSpeedX,
					IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::AimingHeroOnFrameChangedAmplitude,
					CombatRules::AimingHeroOnFrameChangedDurationTicks);
				return;
			}

			if (FrameIndex != 10)
			{
				return;
			}

			AimingHeroLogic::Aim(Runtime, Self, 13, HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0), 100);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedSpeedXStep2,
				IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
			const GameValue BranchCode = 4;
			const GameValue BranchCode2 = 0;
			const GameValue BranchCode3 = 0;
			const GameValue OnFrameChangedStep4 = Matches == 0 ? 2 : 0;
			BattleEffectLogic::InitializeBattleEffectByType(
				Runtime, BattleEffect, Combat2, BranchCode, X, BranchCode2, Y, BranchCode3, OnFrameChangedStep4);
			CombatLogic::AddActor(Runtime, Combat, BattleEffect);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::AimingHeroOnFrameChangedAmplitudeStep2,
				CombatRules::AimingHeroOnFrameChangedDurationTicks);
			return;
		}
		case 6:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 1)));
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 1, 0);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), 40);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue OffsetEffect = Runtime.New(Kind::OffsetEffect);
			OffsetEffectLogic::InitializeOffsetEffect(Runtime, OffsetEffect, Self, X, Difference, Y, 6, RollSkillValue);
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), OffsetEffect);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::AimingHeroOnFrameChangedAmplitude,
				CombatRules::AimingHeroOnFrameChangedDurationTicks);
			return;
		}
		case 7:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 3)));
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);

			if (Runtime.Length(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets)) > 0)
			{
				const GameValue VectorFirstElement =
					Runtime.FirstElement(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets));
				Runtime.Check(VectorFirstElement, Kind::FollowEffect);
				Behavior::WorldObjectSetActive(Runtime, VectorFirstElement, 0);
				Runtime.RemoveElementAt(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets), 0);
			}

			const GameValue FollowEffect = Runtime.New(Kind::FollowEffect);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			FollowEffectLogic::InitializeFollowEffect(
				Runtime, FollowEffect, Self, X, VerticalOffset, WorldObjectLogic::GetY2(Runtime, Self), RollSkillValue);
			CombatLogic::AddMapDecoration(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), FollowEffect);
			Runtime.AppendElement(Runtime.Field(Self, FieldId::AimingHeroSecondaryTargets), FollowEffect);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedSpeedXStep3,
				IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
			return;
		}
		case 8:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 4)));
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			if (Runtime.Length(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets)) >= 3)
			{
				const GameValue VectorFirstElement =
					Runtime.FirstElement(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets));
				Runtime.Check(VectorFirstElement, Kind::TimedEffect);
				Behavior::WorldObjectSetActive(Runtime, VectorFirstElement, 0);
				Runtime.RemoveElementAt(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets), 0);
			}

			const GameValue TimedEffect = Runtime.New(Kind::TimedEffect);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			TimedEffectLogic::InitializeTimedEffect(
				Runtime, TimedEffect, Self, X, VerticalOffset, Y, HeroActorLogic::RollSkillValue(Runtime, Self, 4, 0));
			CombatLogic::AddMapDecoration(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), TimedEffect);
			Runtime.AppendElement(Runtime.Field(Self, FieldId::AimingHeroPrimaryTargets), TimedEffect);
			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::AimingHeroOnFrameChangedSpeedXStep3,
				IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
			return;
		}
		case 9:
		{
			if (FrameIndex != 4)
			{
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 5)));
			const GameValue Collection =
				CombatLogic::ActorsOfType(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 2);

			GameValue VectorSize = Runtime.Length(Collection);

			while (true)
			{
				VectorSize = IntMath::Add(VectorSize, -1);

				if (VectorSize >= 0)
				{
					const GameValue Collection2Entry = Runtime.At(Collection, VectorSize);
					Runtime.Check(Collection2Entry, Kind::Companion);
					Behavior::ActorOwnerSetHealth(Runtime, Collection2Entry, 0);
				}
				else
				{
					break;
				}
			}

			const GameValue CurrentLevel = SkillDefinitionLogic::CurrentLevel(
				Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 5));
			const GameValue AdjustedX = BattleUnitLogic::AdjustedX(Runtime, Self);
			const GameValue Companion = CompanionLogic::CreateCompanion(
				Runtime, Self, 2, AdjustedX, 0, BattleUnitLogic::AdjustedY(Runtime, Self));
			Behavior::ActorOwnerOnStateChange(Runtime, Companion, CurrentLevel);
			BattleUnitLogic::CapturePosition(Runtime, Companion);
			BattleUnitLogic::CheckOrigin(Runtime, Companion);
			Behavior::BattleObjectSetFacing(Runtime, Companion, AnimatedObjectLogic::GetFacing(Runtime, Self));
			CombatLogic::AddCompanion(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Companion);
			return;
		}
		case 10:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			AnimatedObjectLogic::SetFrame(Runtime, Self, 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void AimingHeroLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) != 10)
	{
		return;
	}

	const GameValue TargetX = Runtime.Field(Self, FieldId::AimingHeroTargetX);
	const GameValue TargetY = Runtime.Field(Self, FieldId::AimingHeroTargetY);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Target);
	BattleUnitLogic::StartMovement(Runtime,
		Target,
		4,
		TextLayoutLogic::DirectionAngle(Runtime, X, WorldObjectLogic::GetY2(Runtime, Target), TargetX, TargetY));
	BattleUnitLogic::SetAttribute(Runtime, Target, 0, GameLoopLogic::TicksPerSecond(Runtime));
}

void AimingHeroLogic::SelectAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ActionIndex != 6)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(Runtime, Self, 0);
}

GameValue AimingHeroLogic::SkillCooldown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Add(CombatRules::AimingHeroSkillCooldownBase,
		HeroStatsLogic::BaseExtraStat(Runtime, SaveGameLogic::CurrentHero(Runtime)));
}

void AimingHeroLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::Tick(Runtime, Self);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) != 10)
	{
		return;
	}

	const GameValue LifeState = BattleObjectLogic::GetLifeState(Runtime, Self);
	const GameValue Timer = BattleObjectLogic::GetTimer(Runtime, Self);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue ScaledLifeState = IntMath::ShiftRight(IntMath::Subtract(0, LifeState), 1);
	const GameValue AdjustedX =
		IntMath::Add(X, TextLayoutLogic::RandomInRange(Runtime, ScaledLifeState, IntMath::ShiftRight(LifeState, 1)));
	const GameValue Difference =
		IntMath::Subtract(0, TextLayoutLogic::RandomBelow(Runtime, BattleObjectLogic::GetDrawState(Runtime, Self)));
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue ScaledTimer = IntMath::ShiftRight(IntMath::Subtract(0, Timer), 1);
	const GameValue AdjustedY =
		IntMath::Add(Y, TextLayoutLogic::RandomInRange(Runtime, ScaledTimer, IntMath::ShiftRight(Timer, 1)));
	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
	const GameValue DisplacementEffect = Runtime.New(Kind::DisplacementEffect);
	DisplacementEffectLogic::InitializeDisplacementEffect(
		Runtime, DisplacementEffect, BattleObjectLogic::GetCombat(Runtime, Self), AdjustedX, Difference, AdjustedY);
	CombatLogic::AddActor(Runtime, Combat, DisplacementEffect);
}

void AimingHeroLogic::UpdateActionState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 4:
		{
			return;
		}
		default:
		{
			BattleUnitLogic::UpdateActionState(Runtime, Self);
			return;
		}
	}
}

void AimingHeroLogic::UpdateSkillCost(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 10)
	{
		BattleUnitLogic::SpendMana(Runtime, Self, CombatRules::AimingHeroUpdateSkillCostManaCost);

		if (HeroActorLogic::Mana(Runtime, Self) > 0)
		{
			return;
		}

		AnimatedObjectLogic::StartAction(Runtime, Self, 0);
		HeroActorLogic::UpdateEnergy(Runtime, Self);
		return;
	}

	HeroActorLogic::UpdateSkillCost(Runtime, Self);
}

bool CompanionLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CompanionLogic::CanLaunch(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CompanionLogic::CanMove(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CompanionLogic::CanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(ActionIndex))
	{
		case 3:
		{
			if (AnimatedObjectLogic::GetAction(Runtime, Self) == 0)
			{
				return true;
			}

			return AnimatedObjectLogic::GetAction(Runtime, Self) == 1;
		}
		default:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
	}
}

GameValue CompanionLogic::CollisionBottom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCombatLevel(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
}

GameValue CompanionLogic::CollisionLeft(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectEvasion(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
}

GameValue CompanionLogic::CollisionRight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCombatLevel(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
}

GameValue CompanionLogic::CollisionTop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectAccuracy(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
}

GameValue CompanionLogic::CreateCompanion(
	Engine& Runtime, GameValue BattleUnit, GameValue CompanionCode, GameValue SpawnX, GameValue, GameValue SpawnY)
{
	Frame Scope(Runtime, Kind::Companion, __FUNCTION__);

	switch (int(CompanionCode))
	{
		case 0:
		{
			const GameValue HitText = Runtime.New(Kind::HitText);
			HitTextLogic::InitializeHitText(Runtime, HitText, BattleUnit, SpawnX, 0, SpawnY);
			return HitText;
		}
		case 1:
		{
			const GameValue CompanionGlow = Runtime.New(Kind::CompanionGlow);
			CompanionGlowLogic::InitializeCompanionGlow(Runtime, CompanionGlow, BattleUnit, SpawnX, 0, SpawnY);
			return CompanionGlow;
		}
		case 2:
		{
			const GameValue CompanionEffect = Runtime.New(Kind::CompanionEffect);
			CompanionEffectLogic::InitializeCompanionEffect(Runtime, CompanionEffect, BattleUnit, SpawnX, 0, SpawnY);
			return CompanionEffect;
		}
		default:
		{
			const GameValue Companion = Runtime.New(Kind::Companion);
			CompanionLogic::InitializeCompanion(Runtime, Companion, BattleUnit, CompanionCode, SpawnX, 0, SpawnY);
			return Companion;
		}
	}
}

GameValue CompanionLogic::CreateStatusEntry(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CompanionBattleUnit) != 0)
	{
		const GameValue StatusEntry = Runtime.New(Kind::StatusEntry);
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
		const GameValue AdjustedX = IntMath::Add(X,
			TextLayoutLogic::RandomInRange(Runtime,
				RandomRules::CompanionCreateStatusEntryMinimum,
				RandomRules::CompanionCreateStatusEntryMaximum));
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
		StatusEntryLogic::InitializeStatusEntry(Runtime,
			StatusEntry,
			AdjustedX,
			IntMath::Add(Y,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::CompanionCreateStatusEntryMinimumStep2,
					RandomRules::CompanionCreateStatusEntryMaximumStep2)));
		return StatusEntry;
	}

	return ActorOwnerLogic::CreateStatusEntry(Runtime, Self);
}

GameValue CompanionLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorNames);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::CompanionCompanionType));
}

GameValue CompanionLogic::FindTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Enemies = CombatLogic::GetEnemies(Runtime, BattleObjectLogic::GetCombat(Runtime, Self));
	GameValue FindTargetResult = 0;

	if (Runtime.Length(Enemies) > 0)
	{
		const GameValue EnemieEntry = Runtime.At(Enemies, 0);
		Runtime.Check(EnemieEntry, Kind::BattleUnit);
		FindTargetResult = EnemieEntry;
	}

	for (GameValue Index = 1; Index < Runtime.Length(Enemies); Index = IntMath::Add(Index, 1))
	{
		const GameValue EnemieEntry = Runtime.At(Enemies, Index);
		Runtime.Check(EnemieEntry, Kind::BattleUnit);
		const GameValue EnemieEntry2 = EnemieEntry;
		const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue AbsoluteValue = TextLayoutLogic::AbsoluteValue(
			Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, FindTargetResult)));
		const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
		const GameValue AbsoluteValue2 = TextLayoutLogic::AbsoluteValue(
			Runtime, IntMath::Subtract(Y, WorldObjectLogic::GetY2(Runtime, FindTargetResult)));
		const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
		const GameValue AbsoluteValue3 = TextLayoutLogic::AbsoluteValue(
			Runtime, IntMath::Subtract(X2, WorldObjectLogic::GetX2(Runtime, EnemieEntry2)));
		const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);
		const GameValue AbsoluteValue4 = TextLayoutLogic::AbsoluteValue(
			Runtime, IntMath::Subtract(Y2, WorldObjectLogic::GetY2(Runtime, EnemieEntry2)));
		const GameValue AdjustedTextLayoutValue = IntMath::Add(AbsoluteValue, AbsoluteValue2);

		if (AdjustedTextLayoutValue > IntMath::Add(AbsoluteValue3, AbsoluteValue4))
		{
			FindTargetResult = EnemieEntry2;
		}
	}

	return FindTargetResult;
}

GameValue CompanionLogic::FindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectFindTargets(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit), HitBounds);
}

GameValue CompanionLogic::GetCompanionType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CompanionCompanionType);
}

GameValue CompanionLogic::GetOwner(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CompanionBattleUnit);
}

GameValue CompanionLogic::HitChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::BattleObjectCriticalChance(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit));
}

GameValue CompanionLogic::HitReactionTicks(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return TextLayoutLogic::RandomInRange(
		Runtime, RandomRules::CompanionHitReactionTicksMinimum, RandomRules::CompanionHitReactionTicksMaximum);
}

void CompanionLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Companion, __FUNCTION__);

	Runtime.SetStatic(Kind::Companion, Shared::CompanionNames, Runtime.LoadTable(GameTables::CompanionNames));
}

void CompanionLogic::InitializeCompanion(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue Code,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, BattleUnit);
	ActorOwnerLogic::InitializeActorOwner(Runtime,
		Self,
		Combat,
		Runtime.At(Runtime.Static(Kind::Companion, Shared::CompanionNames), Code),
		SpawnX,
		Elevation,
		SpawnY);
	Runtime.SetField(Self, FieldId::CompanionBattleUnit, BattleUnit);
	Runtime.SetField(Self, FieldId::CompanionCompanionType, Code);
}

GameValue CompanionLogic::PrimaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 100;
}

GameValue CompanionLogic::SecondaryActionChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 100;
}

void CompanionLogic::StartDefeat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::StartDefeat(Runtime, Self);
	Behavior::BattleUnitOnContact(Runtime, Runtime.Field(Self, FieldId::CompanionBattleUnit), Self);
	CombatLogic::RemoveActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Self);
}

GameValue CompanionLogic::TargetRangeX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::CompanionVerticalRangeStart(Runtime, Self);
}

GameValue CompanionLogic::TargetRangeY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::CompanionVerticalRangeEnd(Runtime, Self);
}

GameValue CompanionLogic::VerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 12;
}

GameValue CompanionLogic::VerticalRangeStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 100;
}

GameValue CurseCasterLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			const GameValue HitValue = HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
			return IntMath::Add(HitValue, HeroActorLogic::AdditionalDamage(Runtime, Self, BattleObject));
		}
		default:
		{
			return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
	}
}

bool CurseCasterLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetAction(Runtime, Self) <= 3;
}

void CurseCasterLogic::InitializeCurseCaster(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActor(Runtime, Self, Combat, SpawnX, Elevation, SpawnY, Direction);
	HeroActorLogic::AddEffect(Runtime, Self, 0, CombatRules::CurseCasterStrength, 0);
	HeroActorLogic::AddEffect(
		Runtime, Self, 1, CombatRules::CurseCasterStrengthStep2, CombatRules::CurseCasterDurationTicks);
	HeroActorLogic::AddEffect(Runtime, Self, 3, CombatRules::CurseCasterStrengthStep3, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 4, CombatRules::CurseCasterStrengthStep4, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 6, CombatRules::CurseCasterStrengthStep5, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 7, CombatRules::CurseCasterStrengthStep6, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 8, CombatRules::CurseCasterStrengthStep7, 0);
}

void CurseCasterLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);

	switch (int(Action))
	{
		case 3:
		{
			HeroActorLogic::RollSkillEffect(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CurseCasterLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnAttach(Runtime, Self);
}

void CurseCasterLogic::OnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(BattleEffectLogic::GetHitMode(Runtime, BattleEffect)))
	{
		case 6:
		{
			BattleUnitLogic::StartMovement(Runtime,
				BattleUnit,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, BattleUnit)));
			return;
		}
		case 7:
		{
			BattleUnitLogic::StartMovement(Runtime, BattleUnit, 2, BattleObjectLogic::FacingAngle(Runtime, Self));
			BattleUnitLogic::Launch(Runtime, BattleUnit, 4);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CurseCasterLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					0,
					-50,
					-8,
					CombatRules::CurseCasterOnFrameChangedHitWidth,
					CombatRules::CurseCasterOnFrameChangedHitHeight,
					16);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					HitBounds,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::CurseCasterOnFrameChangedMinimumAttack,
						CombatRules::CurseCasterOnFrameChangedMaximumAttack),
					CombatRules::CurseCasterOnFrameChangedHitWidthStep2,
					CombatRules::CurseCasterOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
			{
				return;
			}

			const GameValue HitBounds2 = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				0,
				-50,
				-8,
				CombatRules::CurseCasterOnFrameChangedHitWidth,
				CombatRules::CurseCasterOnFrameChangedHitHeight,
				16);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds2,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::CurseCasterOnFrameChangedMinimumAttack,
					CombatRules::CurseCasterOnFrameChangedMaximumAttack),
				CombatRules::CurseCasterOnFrameChangedHitWidthStep2,
				CombatRules::CurseCasterOnFrameChangedHitHeightStep2);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 0)));
				Runtime.SetField(Self,
					FieldId::CurseCasterCastStep,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextSkillValues),
								   20),
						0));
				return;
			}

			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				if (Runtime.Field(Self, FieldId::CurseCasterCastStep) <= 0)
				{
					return;
				}

				AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
				return;
			}

			Runtime.SetField(Self,
				FieldId::CurseCasterCastStep,
				IntMath::Subtract(Runtime.Field(Self, FieldId::CurseCasterCastStep), 1));

			if (Runtime.Field(Self, FieldId::CurseCasterCastStep) <= 0)
			{
				return;
			}

			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 2 ? -32 : 32;
			const GameValue AdjustedX = IntMath::Add(X, Facing);
			const GameValue Index = IntMath::Add(AdjustedX,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::CurseCasterOnFrameChangedMinimum,
					RandomRules::CurseCasterOnFrameChangedMaximum));
			const GameValue Difference = IntMath::Subtract(WorldObjectLogic::GetVerticalOffset(Runtime, Self), 47);
			const GameValue Index2 = IntMath::Add(Difference,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::CurseCasterOnFrameChangedMinimumStep2,
					RandomRules::CurseCasterOnFrameChangedMaximumStep2));
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue Index3 = IntMath::Add(Y,
				TextLayoutLogic::RandomInRange(Runtime,
					RandomRules::CurseCasterOnFrameChangedMinimumStep2,
					RandomRules::CurseCasterOnFrameChangedMaximumStep2));
			const GameValue LinkedModifier = Runtime.New(Kind::LinkedModifier);
			LinkedModifierLogic::InitializeLinkedModifier(Runtime,
				LinkedModifier,
				Self,
				Index,
				Index2,
				Index3,
				HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0));
			Behavior::BattleObjectSetFacing(Runtime, LinkedModifier, AnimatedObjectLogic::GetFacing(Runtime, Self));
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), LinkedModifier);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 3)));
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);
			GameValue Index = 0;

			while (Index < 3)
			{
				HeroActorLogic::SetTargetOffset(Runtime, Self, Index, RollSkillValue);
				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 6:
		{
			if (FrameIndex != 1)
			{
				if (FrameIndex != 2)
				{
					return;
				}

				HeroActorLogic::SetTargetPosition(Runtime, Self, HeroActorLogic::RollSkillValue(Runtime, Self, 4, 0));
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 4)));
			return;
		}
		case 7:
		{
			if (FrameIndex != 1)
			{
				if (FrameIndex != 2)
				{
					return;
				}

				const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 1, 0);
				HeroActorLogic::AimAtPosition(Runtime, Self, RollSkillValue, RollSkillValue);
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 1)));
			return;
		}
		case 8:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 6)));
				return;
			}

			if (FrameIndex != 7)
			{
				return;
			}

			const GameValue CollectTargets = HeroActorLogic::CollectTargets(Runtime, Self);

			if (Runtime.Length(CollectTargets) <= 0)
			{
				return;
			}

			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CurseCasterOnFrameChangedAmplitude,
				CombatRules::CurseCasterOnFrameChangedDurationTicks);
			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 6, 0);
			GameValue Index = 0;

			while (Index < Runtime.Length(CollectTargets))
			{
				if (Runtime.Is(Runtime.At(CollectTargets, Index), Kind::BattleUnit) != 0)
				{
					const GameValue VectorA2Entry = Runtime.At(CollectTargets, Index);
					Runtime.Check(VectorA2Entry, Kind::BattleUnit);

					if (BattleUnitLogic::HasStatus(
							Runtime, VectorA2Entry, Runtime.Intern(GameMessages::CurseCasterOnFrameChangedLabel)) != 0)
					{
						BattleUnitLogic::RemoveStatus(
							Runtime, VectorA2Entry, Runtime.Intern(GameMessages::CurseCasterOnFrameChangedLabel));
						const GameValue Matches = BattleObjectLogic::RollCriticalHit(Runtime, Self);
						GameValue ApplyDamageResistance = Behavior::BattleObjectApplyDamageResistance(Runtime,
							VectorA2Entry,
							Self,
							0,
							HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, VectorA2Entry, 0, RollSkillValue));

						if (Matches != 0)
						{
							ApplyDamageResistance =
								BattleObjectLogic::ScaleCriticalDamage(Runtime, Self, ApplyDamageResistance);
						}

						const GameValue Maximum = TextLayoutLogic::Maximum(Runtime, 1, ApplyDamageResistance);
						Behavior::HeroActorOnHit(Runtime, Self, VectorA2Entry, Maximum, Matches);
						Behavior::BattleUnitResolveContact(Runtime, VectorA2Entry, Self, 0, Maximum, 0);
						BattleUnitLogic::BeginAttack(Runtime, VectorA2Entry);
						BattleUnitLogic::SetDelay(
							Runtime, VectorA2Entry, CombatRules::CurseCasterOnFrameChangedDelayTicks);
					}
				}

				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 9:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7)));
			const GameValue Collection =
				CombatLogic::ActorsOfType(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 0);
			const GameValue Collection2 = Collection;
			GameValue VectorSize = Runtime.Length(Collection);

			while (true)
			{
				VectorSize = IntMath::Add(VectorSize, -1);

				if (VectorSize >= 0)
				{
					const GameValue VectorA2Entry = Runtime.At(Collection2, VectorSize);
					Runtime.Check(VectorA2Entry, Kind::Companion);
					Behavior::ActorOwnerSetHealth(Runtime, VectorA2Entry, 0);
				}
				else
				{
					break;
				}
			}

			const GameValue CurrentEffect2 = SkillDefinitionLogic::CurrentEffect(
				Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7), 0);
			const GameValue CurrentEffect = SkillDefinitionLogic::CurrentEffect(
				Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7), 1);

			for (GameValue Index = 0; Index < CurrentEffect2; Index = IntMath::Add(Index, 1))
			{
				const GameValue AdjustedX2 = BattleUnitLogic::AdjustedX(Runtime, Self);
				const GameValue Companion = CompanionLogic::CreateCompanion(
					Runtime, Self, 0, AdjustedX2, 0, BattleUnitLogic::AdjustedY(Runtime, Self));
				Behavior::ActorOwnerOnStateChange(Runtime, Companion, CurrentEffect);
				BattleUnitLogic::CapturePosition(Runtime, Companion);
				BattleUnitLogic::CheckOrigin(Runtime, Companion);
				Behavior::BattleObjectSetFacing(Runtime, Companion, AnimatedObjectLogic::GetFacing(Runtime, Self));
				const GameValue MotionEffect = Runtime.New(Kind::MotionEffect);
				MotionEffectLogic::InitializeMotionEffect(
					Runtime, MotionEffect, BattleObjectLogic::GetCombat(Runtime, Self), Companion);
				BattleObjectLogic::SetDelayTicks(Runtime, MotionEffect, IntMath::ShiftLeft(Index, 1));
				BattleObjectLogic::SetHeading(Runtime, MotionEffect, IntMath::ShiftLeft(Index, 1));
				Runtime.AppendElement(
					CombatLogic::GetActors(Runtime, BattleObjectLogic::GetCombat(Runtime, Self)), Companion);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), MotionEffect);
			}

			return;
		}
		case 10:
		{
			if (FrameIndex != 4)
			{
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 8)));
			const GameValue Collection =
				CombatLogic::ActorsOfType(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), 1);
			const GameValue Collection2 = Collection;
			GameValue VectorSize = Runtime.Length(Collection);

			while (true)
			{
				VectorSize = IntMath::Add(VectorSize, -1);

				if (VectorSize >= 0)
				{
					const GameValue VectorA2Entry = Runtime.At(Collection2, VectorSize);
					Runtime.Check(VectorA2Entry, Kind::Companion);
					Behavior::ActorOwnerSetHealth(Runtime, VectorA2Entry, 0);
				}
				else
				{
					break;
				}
			}

			const GameValue CurrentEffect2 = SkillDefinitionLogic::CurrentEffect(
				Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 8), 0);
			const GameValue AdjustedX2 = BattleUnitLogic::AdjustedX(Runtime, Self);
			const GameValue Companion = CompanionLogic::CreateCompanion(
				Runtime, Self, 1, AdjustedX2, 0, BattleUnitLogic::AdjustedY(Runtime, Self));
			Behavior::ActorOwnerOnStateChange(Runtime, Companion, CurrentEffect2);
			BattleUnitLogic::CapturePosition(Runtime, Companion);
			BattleUnitLogic::CheckOrigin(Runtime, Companion);
			Behavior::BattleObjectSetFacing(Runtime, Companion, AnimatedObjectLogic::GetFacing(Runtime, Self));
			CombatLogic::AddCompanion(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), Companion);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue CurseCasterLogic::SkillCooldown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Sum = IntMath::Add(CombatRules::CurseCasterSkillCooldownBase,
		IntMath::ShiftLeft(HeroStatsLogic::SkillRequirement(Runtime, SaveGameLogic::CurrentHero(Runtime), 2), 1));
	const GameValue ExtraStat = HeroStatsLogic::ExtraStat(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (ExtraStat > 0)
	{
		return TextLayoutLogic::ScaleRatio(Runtime, IntMath::Add(ExtraStat, 100), 100, Sum);
	}

	return Sum;
}

void CurseHeroLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1)
	{
		BattleUnitLogic::Attack(Runtime, Self);
		return;
	}
	else if (ActionId == 3 || ActionId == 4 || ActionId == 5)
	{
		if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 5)
		{
			return;
		}

		AnimatedObjectLogic::StartAction(Runtime, Self, IntMath::Add(AnimatedObjectLogic::GetAction(Runtime, Self), 1));
		return;
	}

	return;
}

void CurseHeroLogic::AttackArea(Engine& Runtime,
	GameValue Self,
	GameValue OffsetX,
	GameValue,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::AttackBounds(
		Runtime, Self, CurseHeroLogic::SkillHitBounds(Runtime, Self, OffsetX), 0, OffsetY, HitWidth, HitHeight);
}

GameValue CurseHeroLogic::CalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 3 || ActionId == 4 || ActionId == 5 || ActionId == 6)
	{
		const GameValue HitValue = HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		return IntMath::Add(HitValue, HeroActorLogic::AdditionalDamage(Runtime, Self, BattleObject));
	}
	else
	{
		return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	}
}

bool CurseHeroLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetAction(Runtime, Self) <= 6;
}

bool CurseHeroLogic::CanReceiveEffects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 9:
		{
			return false;
		}
		default:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
	}
}

GameValue CurseHeroLogic::EnergyInterval(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CurseHeroLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::CurseHero, __FUNCTION__);

	Runtime.SetStatic(
		Kind::CurseHero, Shared::CurseHeroSkillBounds, Runtime.LoadTable(GameTables::CurseHeroSkillBounds));
}

void CurseHeroLogic::InitializeCurseHero(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue ClassIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActor(Runtime, Self, Combat, ClassIndex, SpawnX, Elevation, SpawnY);
	Runtime.SetField(Self, FieldId::CurseHeroCastStep, 5);
	Runtime.SetField(Self, FieldId::CurseHeroCastCount, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 0, CombatRules::CurseHeroStrength, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 1, CombatRules::CurseHeroStrengthStep2, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 2, CombatRules::CurseHeroStrengthStep3, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 3, CombatRules::CurseHeroStrengthStep4, 0);
}

void CurseHeroLogic::Move(Engine& Runtime, GameValue Self, GameValue MoveCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 9:
		{
			if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 2)
			{
				return;
			}

			if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) > 6)
			{
				return;
			}

			const GameValue ScaledValue =
				IntMath::ShiftRight(HeroActorLogic::EffectiveHorizontalValue(Runtime, Self), 1);
			BattleUnitLogic::TranslateFacing(Runtime,
				Self,
				MoveCode,
				ScaledValue,
				IntMath::ShiftRight(BattleUnitLogic::EffectiveVerticalValue(Runtime, Self), 1),
				0);
			return;
		}
		default:
		{
			BattleUnitLogic::Move(Runtime, Self, MoveCode);
			return;
		}
	}
}

void CurseHeroLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);

	const int ActionId = int(Action);

	if (ActionId == 3 || ActionId == 4 || ActionId == 5 || ActionId == 6)
	{
		HeroActorLogic::RollSkillEffect(Runtime, Self);
		return;
	}

	return;
}

void CurseHeroLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
}

void CurseHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 2)
			{
				Runtime.SetField(Self, FieldId::CurseHeroCasting, 0);
				CurseHeroLogic::AttackArea(Runtime,
					Self,
					0,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::CurseHeroOnFrameChangedMinimumAttack,
						CombatRules::CurseHeroOnFrameChangedMaximumAttack),
					CombatRules::CurseHeroOnFrameChangedHitWidth,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
			{
				return;
			}

			CurseHeroLogic::AttackArea(Runtime,
				Self,
				0,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::CurseHeroOnFrameChangedMinimumAttackStep2,
					CombatRules::CurseHeroOnFrameChangedMaximumAttackStep2),
				0,
				0);
			return;
		}
		case 4:
		{
			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
				{
					return;
				}

				CurseHeroLogic::AttackArea(Runtime,
					Self,
					1,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::CurseHeroOnFrameChangedMinimumAttackStep2,
						CombatRules::CurseHeroOnFrameChangedMaximumAttackStep2),
					0,
					0);
				return;
			}

			Runtime.SetField(Self, FieldId::CurseHeroCasting, 0);
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
			const GameValue BranchCode = 4;
			const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
			BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
			CurseHeroLogic::AttackArea(Runtime,
				Self,
				1,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::CurseHeroOnFrameChangedMinimumAttackStep2,
					CombatRules::CurseHeroOnFrameChangedMaximumAttackStep3),
				CombatRules::CurseHeroOnFrameChangedHitWidth,
				CombatRules::CurseHeroOnFrameChangedHitHeight);
			return;
		}
		case 5:
		{
			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
				{
					return;
				}

				CurseHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::CurseHeroOnFrameChangedMinimumAttackStep2,
						CombatRules::CurseHeroOnFrameChangedMaximumAttackStep2),
					0,
					0);
				return;
			}

			Runtime.SetField(Self, FieldId::CurseHeroCasting, 0);
			const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
			const GameValue BranchCode = 4;
			const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
			BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
			CurseHeroLogic::AttackArea(Runtime,
				Self,
				2,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::CurseHeroOnFrameChangedMinimumAttackStep3,
					CombatRules::CurseHeroOnFrameChangedMaximumAttackStep2),
				CombatRules::CurseHeroOnFrameChangedHitWidth,
				CombatRules::CurseHeroOnFrameChangedHitHeight);
			return;
		}
		case 6:
		{
			if (FrameIndex == 2)
			{
				Runtime.SetField(Self, FieldId::CurseHeroCasting, 0);
				BattleUnitLogic::SetHeight(Runtime, Self, 8);
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 4;
				const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
				BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
				return;
			}

			if (FrameIndex != 5)
			{
				if (FrameIndex != 6)
				{
					return;
				}

				if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
				{
					return;
				}

				CurseHeroLogic::AttackArea(Runtime,
					Self,
					3,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::CurseHeroOnFrameChangedMinimumAttackStep2,
						CombatRules::CurseHeroOnFrameChangedMaximumAttackStep2),
					0,
					0);
				return;
			}

			CurseHeroLogic::AttackArea(Runtime,
				Self,
				3,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::CurseHeroOnFrameChangedMinimumAttackStep4,
					CombatRules::CurseHeroOnFrameChangedMaximumAttackStep4),
				CombatRules::CurseHeroOnFrameChangedHitWidthStep2,
				CombatRules::CurseHeroOnFrameChangedHitHeight);
			BattleUnitLogic::ResetHeight(Runtime, Self);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CurseHeroOnFrameChangedAmplitude,
				CombatRules::CurseHeroOnFrameChangedDurationTicks);
			return;
		}
		case 7:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 0)));
				return;
			}

			if (FrameIndex >= 2 && FrameIndex <= 4)
			{
				CurseHeroLogic::AttackArea(Runtime,
					Self,
					1,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0),
					CombatRules::CurseHeroOnFrameChangedHitWidth,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 8;
				const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
				BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);

				if (FrameIndex != 2)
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

			if (FrameIndex == 7)
			{
				CurseHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0),
					CombatRules::CurseHeroOnFrameChangedHitWidth,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex != 10)
			{
				if (FrameIndex != 12)
				{
					return;
				}

				CurseHeroLogic::AttackArea(Runtime,
					Self,
					3,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 0, 1),
					CombatRules::CurseHeroOnFrameChangedHitWidth,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::CurseHeroOnFrameChangedAmplitudeStep2,
					CombatRules::CurseHeroOnFrameChangedDurationTicks);
				return;
			}

			const GameValue Matches2 = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
			const GameValue BranchCode2 = 8;
			const GameValue OnFrameChangedStep4 = Matches2 == 0 ? 180 : 0;
			BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode2, OnFrameChangedStep4);
			const GameValue Combat3 = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue BattleEffect2 = Runtime.New(Kind::BattleEffect);
			const GameValue Combat4 = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);
			BattleEffectLogic::InitializeBattleEffectByType(
				Runtime, BattleEffect2, Combat4, 4, X2, 0, Y2, 0, AnimatedObjectLogic::GetFacing(Runtime, Self));
			CombatLogic::AddActor(Runtime, Combat3, BattleEffect2);
			return;
		}
		case 8:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 1)));
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 6;
				const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
				BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
				return;
			}

			if (FrameIndex == 3)
			{
				CurseHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 1, 0),
					CombatRules::CurseHeroOnFrameChangedHitWidth,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex == 4)
			{
				BattleUnitLogic::SetHeight(Runtime, Self, 8);
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 2;
				const GameValue OnFrameChangedStep2 = Matches == 0 ? 180 : 0;
				BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
				return;
			}

			if (FrameIndex != 7)
			{
				return;
			}

			BattleUnitLogic::ResetHeight(Runtime, Self);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CurseHeroOnFrameChangedAmplitudeStep3,
				CombatRules::CurseHeroOnFrameChangedDurationTicks);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 2 ? -32 : 32;
			const GameValue AdjustedX = IntMath::Add(X, FacingOffset);
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
			BattleEffectLogic::InitializeBattleEffect(
				Runtime, BattleEffect, Combat2, 1, AdjustedX, 0, WorldObjectLogic::GetY2(Runtime, Self));
			CombatLogic::AddActor(Runtime, Combat, BattleEffect);
			GameValue Index = 0;

			while (Index < 4)
			{
				const GameValue Combat3 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue BattleEffect2 = Runtime.New(Kind::BattleEffect);
				const GameValue Combat4 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue AdjustedX2 = IntMath::Add(AdjustedX,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::CurseHeroOnFrameChangedMinimum,
						RandomRules::CurseHeroOnFrameChangedMaximum));
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffect(Runtime,
					BattleEffect2,
					Combat4,
					3,
					AdjustedX2,
					0,
					IntMath::Add(Y,
						TextLayoutLogic::RandomInRange(Runtime,
							RandomRules::CurseHeroOnFrameChangedMinimumStep2,
							RandomRules::CurseHeroOnFrameChangedMaximumStep2)));
				CombatLogic::AddActor(Runtime, Combat3, BattleEffect2);
				Index = IntMath::Add(Index, 1);
			}

			CurseHeroLogic::AttackArea(Runtime,
				Self,
				3,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 1, 1),
				CombatRules::CurseHeroOnFrameChangedHitWidth,
				CombatRules::CurseHeroOnFrameChangedHitHeight);
			return;
		}
		case 9:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 2)));
				Runtime.SetField(Self,
					FieldId::CurseHeroCastStep,
					IntMath::Subtract(
						Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
												  FieldId::GameTextSkillValues),
									   2),
							0),
						1));
				return;
			}

			if (FrameIndex == 3)
			{
				Runtime.SetField(Self,
					FieldId::CurseHeroCastStep,
					IntMath::Subtract(Runtime.Field(Self, FieldId::CurseHeroCastStep), 1));
				CurseHeroLogic::AttackArea(Runtime,
					Self,
					6,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
					0,
					CombatRules::CurseHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex == 6)
			{
				if (Runtime.Field(Self, FieldId::CurseHeroCastStep) <= 0)
				{
					return;
				}

				AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
				return;
			}

			if (FrameIndex != 7)
			{
				return;
			}

			CurseHeroLogic::AttackArea(Runtime,
				Self,
				6,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
				CombatRules::CurseHeroOnFrameChangedHitWidth,
				CombatRules::CurseHeroOnFrameChangedHitHeight);
			return;
		}
		case 16:
		{
			if (FrameIndex == 1)
			{
				Runtime.SetField(
					Self, FieldId::CurseHeroCastCount, Runtime.Divide(HeroActorLogic::Mana(Runtime, Self), 100));
				BattleUnitLogic::SpendMana(Runtime, Self, HeroActorLogic::MaxMana(Runtime, Self));
				return;
			}

			if (FrameIndex == 2)
			{
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue FacingOffset = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 64 : -64;
				const GameValue AdjustedX = IntMath::Add(X, FacingOffset);
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

				for (GameValue Index = 0; Index <= 0; Index = IntMath::Add(Index, 1))
				{
					const GameValue GroupEffect = Runtime.New(Kind::GroupEffect);
					GroupEffectLogic::InitializeGroupEffect(Runtime,
						GroupEffect,
						Self,
						AdjustedX,
						0,
						IntMath::Add(
							Y, IntMath::ShiftRight(IntMath::Multiply(24, TextLayoutLogic::Sine(Runtime, 90)), 10)),
						90);
					BattleObjectLogic::SetHeading(Runtime, GroupEffect, 0);
					BattleObjectLogic::SetDelayTicks(Runtime, GroupEffect, 0);
					CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), GroupEffect);
					const GameValue GroupEffect2 = Runtime.New(Kind::GroupEffect);
					GroupEffectLogic::InitializeGroupEffect(Runtime,
						GroupEffect2,
						Self,
						AdjustedX,
						0,
						IntMath::Add(
							Y, IntMath::ShiftRight(IntMath::Multiply(24, TextLayoutLogic::Sine(Runtime, 270)), 10)),
						270);
					BattleObjectLogic::SetHeading(Runtime, GroupEffect2, 0);
					BattleObjectLogic::SetDelayTicks(Runtime, GroupEffect2, 0);
					CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), GroupEffect2);
				}

				const GameValue RollSkillValue2 = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);
				const GameValue Index2 =
					IntMath::Multiply(RollSkillValue2, Runtime.Field(Self, FieldId::CurseHeroCastCount));
				const GameValue ScaleRatio2 = TextLayoutLogic::ScaleRatio(Runtime, 15, 100, Index2);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					CurseHeroLogic::SkillHitBounds(Runtime, Self, 7),
					0,
					ScaleRatio2,
					0,
					CombatRules::CurseHeroOnFrameChangedHitHeightStep2);
				SceneLogic::StartShake(Runtime,
					GameLoopLogic::CurrentScene(Runtime),
					CombatRules::CurseHeroOnFrameChangedAmplitudeStep4,
					CombatRules::CurseHeroOnFrameChangedDurationTicksStep2);
				return;
			}

			if (FrameIndex != 6)
			{
				if (FrameIndex != 11)
				{
					return;
				}

				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 0;
				const GameValue BranchCode = 14;
				const GameValue OnFrameChangedStep2 = Matches == 0 ? 0 : 180;
				BattleUnitLogic::SetVelocity(Runtime, Self, BranchCode, OnFrameChangedStep2);
				const GameValue RollSkillValue2 = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);
				const GameValue CastCount =
					IntMath::Multiply(RollSkillValue2, Runtime.Field(Self, FieldId::CurseHeroCastCount));
				const GameValue ScaleRatio2 = TextLayoutLogic::ScaleRatio(Runtime, 70, 100, CastCount);
				BattleObjectLogic::AttackBounds(Runtime,
					Self,
					CurseHeroLogic::SkillHitBounds(Runtime, Self, 9),
					0,
					ScaleRatio2,
					CombatRules::CurseHeroOnFrameChangedHitWidthStep3,
					CombatRules::CurseHeroOnFrameChangedHitHeightStep2);
				return;
			}

			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 64 : -64;
			const GameValue AdjustedX2 = IntMath::Add(X2, Facing);
			const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);

			for (GameValue Index3 = 0; Index3 <= 0; Index3 = IntMath::Add(Index3, 1))
			{
				const GameValue GroupEffect = Runtime.New(Kind::GroupEffect);
				GroupEffectLogic::InitializeGroupEffect(Runtime,
					GroupEffect,
					Self,
					IntMath::Add(AdjustedX2,
						IntMath::ShiftRight(IntMath::Multiply(48, TextLayoutLogic::Cosine(Runtime, 0)), 10)),
					0,
					Y2,
					0);
				BattleObjectLogic::SetHeading(Runtime, GroupEffect, 0);
				BattleObjectLogic::SetDelayTicks(Runtime, GroupEffect, 0);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), GroupEffect);
				const GameValue GroupEffect2 = Runtime.New(Kind::GroupEffect);
				GroupEffectLogic::InitializeGroupEffect(Runtime,
					GroupEffect2,
					Self,
					IntMath::Add(AdjustedX2,
						IntMath::ShiftRight(IntMath::Multiply(48, TextLayoutLogic::Cosine(Runtime, 180)), 10)),
					0,
					Y2,
					180);
				BattleObjectLogic::SetHeading(Runtime, GroupEffect2, 0);
				BattleObjectLogic::SetDelayTicks(Runtime, GroupEffect2, 0);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), GroupEffect2);
			}

			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);
			const GameValue Index4 =
				IntMath::Multiply(RollSkillValue, Runtime.Field(Self, FieldId::CurseHeroCastCount));
			const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(Runtime, 15, 100, Index4);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				CurseHeroLogic::SkillHitBounds(Runtime, Self, 8),
				0,
				ScaleRatio,
				0,
				CombatRules::CurseHeroOnFrameChangedHitHeightStep2);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CurseHeroOnFrameChangedAmplitudeStep4,
				CombatRules::CurseHeroOnFrameChangedDurationTicksStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void CurseHeroLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);

	if (Runtime.Field(Self, FieldId::CurseHeroCasting) == 0)
	{
		Runtime.SetField(Self, FieldId::CurseHeroCasting, 1);
		BattleUnitLogic::AddMana(Runtime, Self, CombatRules::CurseHeroOnHitManaGain);
		HeroActorLogic::SetHitState(Runtime, Self, IntMath::Multiply(GameLoopLogic::TicksPerSecond(Runtime), 3));
	}

	const GameValue AttackMode = HeroActorLogic::AttackMode(Runtime);
	HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	const GameValue FrameIndex = AnimatedObjectLogic::GetFrameIndex(Runtime, Self);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));

			if (IntMath::And(AttackMode, 2) == 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::CurseHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 0, HeroActorLogic::RollSkillValue(Runtime, Self, 8, 0), 0);
			return;
		}
		case 4:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));

			if (IntMath::And(AttackMode, 2) == 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::CurseHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 0, HeroActorLogic::RollSkillValue(Runtime, Self, 8, 0), 0);
			return;
		}
		case 5:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				2,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			BattleUnitLogic::Launch(Runtime, Target, 8);

			if (IntMath::And(AttackMode, 2) == 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::CurseHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 0, HeroActorLogic::RollSkillValue(Runtime, Self, 8, 0), 0);
			return;
		}
		case 6:
		{
			if (FrameIndex != 5)
			{
				return;
			}

			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Target);
			const GameValue DirectionAngle =
				TextLayoutLogic::DirectionAngle(Runtime, X, Y, X2, WorldObjectLogic::GetY2(Runtime, Target));
			BattleUnitLogic::StartMovement(Runtime, Target, 10, DirectionAngle);
			BattleUnitLogic::Launch(Runtime, Target, -4);

			if (IntMath::And(AttackMode, 2) == 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::CurseHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 0, HeroActorLogic::RollSkillValue(Runtime, Self, 8, 0), 0);
			return;
		}
		case 7:
		{
			if (FrameIndex >= 2 && FrameIndex <= 4)
			{
				const GameValue HitState = BattleUnitLogic::GetHitState(Runtime, Self);
				BattleUnitLogic::StartMovement(
					Runtime, Target, HitState, BattleObjectLogic::FacingAngle(Runtime, Self));
				return;
			}

			if (FrameIndex == 7)
			{
				BattleUnitLogic::StartMovement(Runtime,
					Target,
					2,
					BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
				BattleUnitLogic::Launch(Runtime, Target, 8);
				return;
			}

			if (FrameIndex != 12)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				6,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			BattleUnitLogic::Launch(Runtime, Target, -4);
			return;
		}
		case 8:
		{
			if (FrameIndex == 3)
			{
				BattleUnitLogic::StartMovement(Runtime,
					Target,
					2,
					BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
				BattleUnitLogic::Launch(Runtime, Target, 10);
				return;
			}

			if (FrameIndex != 7)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				10,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			BattleUnitLogic::Launch(Runtime, Target, -8);
			BattleUnitLogic::SetAttribute(
				Runtime, Target, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			return;
		}
		case 9:
		{
			if (FrameIndex != 3)
			{
				if (FrameIndex != 7)
				{
					return;
				}

				BattleUnitLogic::StartMovement(Runtime, Target, 2, BattleObjectLogic::FacingAngle(Runtime, Self));
				BattleUnitLogic::Launch(Runtime, Target, 8);
				return;
			}

			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue ScaledX = IntMath::ShiftRight(
				TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, Target))),
				2);
			BattleUnitLogic::StartMovement(Runtime,
				Target,
				ScaledX,
				IntMath::Add(
					BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)), 180));
			return;
		}
		case 16:
		{
			if (FrameIndex == 11)
			{
				const GameValue X = WorldObjectLogic::GetX2(Runtime, Target);
				const GameValue Facing = AnimatedObjectLogic::GetFacing(Runtime, Self) == 0 ? 32 : -32;
				const GameValue AdjustedX = IntMath::Add(X, Facing);
				const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
				const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue AdjustedTarget = IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Target));
				const GameValue Y = WorldObjectLogic::GetY2(Runtime, Target);
				const GameValue Matches = AnimatedObjectLogic::GetFacing(Runtime, Self) != 2;
				const GameValue BranchCode = 21;
				const GameValue BranchCode2 = 0;
				const GameValue OnHitStep3 = Matches == 0 ? 0 : 2;
				BattleEffectLogic::InitializeBattleEffectByType(
					Runtime, BattleEffect, Combat2, BranchCode, AdjustedX, AdjustedTarget, Y, BranchCode2, OnHitStep3);
				CombatLogic::AddActor(Runtime, Combat, BattleEffect);
				const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);
				const GameValue X3 = WorldObjectLogic::GetX2(Runtime, Target);
				const GameValue DirectionAngle =
					TextLayoutLogic::DirectionAngle(Runtime, X2, Y2, X3, WorldObjectLogic::GetY2(Runtime, Target));
				BattleUnitLogic::StartMovement(Runtime, Target, 12, DirectionAngle);
			}

			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::CurseHeroOnHitAmplitude,
				CombatRules::CurseHeroOnHitDurationTicks);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue CurseHeroLogic::RecoveryInterval(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HeroActorLogic::RollSkillValue(Runtime, Self, 7, 0);
}

void CurseHeroLogic::ResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AttackMode = HeroActorLogic::AttackMode(Runtime);
	HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	BattleUnitLogic::AddMana(Runtime, Self, CombatRules::CurseHeroResolveContactManaGain);
	HeroActorLogic::SetHitState(Runtime, Self, IntMath::Multiply(GameLoopLogic::TicksPerSecond(Runtime), 3));

	if (IntMath::And(AttackMode, 4) == 0)
	{
		return;
	}

	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

	if (RandomBelow >= SkillDefinitionLogic::CurrentEffect(
						   Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 9), 0))
	{
		return;
	}

	CurseHeroLogic::AttackArea(Runtime, Self, 6, 0, HeroActorLogic::AttackPower(Runtime, Self), 0, 0);
}

GameValue CurseHeroLogic::SkillCooldown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Subtract(0, GameLoopLogic::TicksPerSecond(Runtime));
}

GameValue CurseHeroLogic::SkillHitBounds(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillBoundEntry =
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 0);
	const GameValue SkillBoundEntry2 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 1);
	const GameValue SkillBoundEntry3 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 2);
	const GameValue SkillBoundEntry4 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 3);
	const GameValue SkillBoundEntry5 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 4);
	return BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		SkillBoundEntry,
		SkillBoundEntry2,
		SkillBoundEntry3,
		SkillBoundEntry4,
		SkillBoundEntry5,
		Runtime.At(Runtime.At(Runtime.Static(Kind::CurseHero, Shared::CurseHeroSkillBounds), Index), 5));
}

void CurseHeroLogic::UpdateActionState(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 4:
		{
			return;
		}
		case 5:
		{
			return;
		}
		case 6:
		{
			return;
		}
		case 7:
		{
			return;
		}
		case 8:
		{
			return;
		}
		case 9:
		{
			BattleUnitLogic::CheckOrigin(Runtime, Self);
			return;
		}
		default:
		{
			BattleUnitLogic::UpdateActionState(Runtime, Self);
			return;
		}
	}
}

void SkillHeroLogic::Attack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(AnimatedObjectLogic::GetAction(Runtime, Self));

	if (ActionId == 0 || ActionId == 1)
	{
		BattleUnitLogic::Attack(Runtime, Self);
		return;
	}

	switch (ActionId)
	{
		case 3:
		{
			if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 5)
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 4);
			return;
		}
		case 4:
		{
			if (AnimatedObjectLogic::GetFrameIndex(Runtime, Self) < 4)
			{
				return;
			}

			AnimatedObjectLogic::StartAction(Runtime, Self, 5);
			return;
		}
		default:
		{
			return;
		}
	}
}

void SkillHeroLogic::AttackArea(Engine& Runtime,
	GameValue Self,
	GameValue OffsetX,
	GameValue,
	GameValue OffsetY,
	GameValue HitWidth,
	GameValue HitHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleObjectLogic::AttackBounds(
		Runtime, Self, SkillHeroLogic::SkillHitBounds(Runtime, Self, OffsetX), 0, OffsetY, HitWidth, HitHeight);
}

bool SkillHeroLogic::CanAttack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return AnimatedObjectLogic::GetAction(Runtime, Self) <= 5;
}

bool SkillHeroLogic::CanReceiveEffects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 12:
		{
			return true;
		}
		default:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
	}
}

void SkillHeroLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((AnimatedObjectLogic::GetAction(Runtime, Self) == 12) &&
		(Runtime.Field(Self, FieldId::SkillHeroRemainingActions) > 0))
	{
		return;
	}

	HeroActorLogic::DrawContent(Runtime, Self, Context, RangeMath);
}

void SkillHeroLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillHero, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SkillHero, Shared::SkillHeroSkillBounds, Runtime.LoadTable(GameTables::SkillHeroSkillBounds));
}

void SkillHeroLogic::InitializeSkillHero(Engine& Runtime,
	GameValue Self,
	GameValue Combat,
	GameValue ClassIndex,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::InitializeHeroActor(Runtime, Self, Combat, ClassIndex, SpawnX, Elevation, SpawnY);
	HeroActorLogic::AddEffect(Runtime, Self, 0, CombatRules::SkillHeroStrength, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 1, CombatRules::SkillHeroStrengthStep2, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 2, CombatRules::SkillHeroStrengthStep3, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 3, CombatRules::SkillHeroStrengthStep4, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 4, CombatRules::SkillHeroStrengthStep5, 0);
	HeroActorLogic::AddEffect(Runtime, Self, 5, CombatRules::SkillHeroStrengthStep6, 0);
}

bool SkillHeroLogic::IsHittable(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (AnimatedObjectLogic::GetAction(Runtime, Self) == 12)
	{
		return false;
	}

	return HeroActorLogic::IsActionReady(Runtime, Self);
}

void SkillHeroLogic::OnActionChanged(Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);

	const int ActionId = int(Action);

	if (ActionId == 3 || ActionId == 4 || ActionId == 5)
	{
		HeroActorLogic::RollSkillEffect(Runtime, Self);
		return;
	}

	return;
}

void SkillHeroLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Action))
	{
		case 12:
		{
			if (Runtime.Field(Self, FieldId::SkillHeroCompletedActions) <= 0)
			{
				BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
				return;
			}

			if (Runtime.Field(Self, FieldId::SkillHeroRemainingActions) > 0)
			{
				Runtime.SetField(Self,
					FieldId::SkillHeroRemainingActions,
					IntMath::Subtract(Runtime.Field(Self, FieldId::SkillHeroRemainingActions), 1));
				return;
			}

			const GameValue Targets = HeroActorLogic::FindTargets(Runtime,
				Self,
				BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-120,
					-64,
					-32,
					CombatRules::SkillHeroOnActionFinishedHitWidth,
					CombatRules::SkillHeroOnActionFinishedHitHeight,
					64));

			for (GameValue Index = 0; Index < Runtime.Length(Targets); Index = IntMath::Add(Index, 1))
			{
				if (Runtime.Is(Runtime.At(Targets, Index), Kind::BattleUnit) == 0)
				{
					Runtime.RemoveElementAt(Targets, Index);
					Index = IntMath::Add(Index, -1);
				}
			}

			if (Runtime.Length(Targets) <= 0)
			{
				Runtime.SetField(Self, FieldId::SkillHeroRemainingActions, 0);
				AnimatedObjectLogic::StartAction(Runtime, Self, 0);
				return;
			}

			const GameValue RandomBelow2 =
				Runtime.At(Targets, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Targets)));
			Runtime.Check(RandomBelow2, Kind::BattleUnit);
			const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 2) == 0 ? 0 : 2;

			if (RandomBelow == 0)
			{
				const GameValue X = WorldObjectLogic::GetX2(Runtime, RandomBelow2);
				const GameValue AdjustedX = IntMath::Subtract(X,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::SkillHeroOnActionFinishedMinimum,
						RandomRules::SkillHeroOnActionFinishedMaximum));
				BattleUnitLogic::SetPosition(
					Runtime, Self, AdjustedX, 0, WorldObjectLogic::GetY2(Runtime, RandomBelow2));
			}
			else
			{
				const GameValue X = WorldObjectLogic::GetX2(Runtime, RandomBelow2);
				const GameValue AdjustedX = IntMath::Add(X,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::SkillHeroOnActionFinishedMinimum,
						RandomRules::SkillHeroOnActionFinishedMaximum));
				BattleUnitLogic::SetPosition(
					Runtime, Self, AdjustedX, 0, WorldObjectLogic::GetY2(Runtime, RandomBelow2));
			}

			BattleUnitLogic::CapturePosition(Runtime, Self);
			Behavior::BattleObjectSetFacing(Runtime, Self, RandomBelow);
			AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
			return;
		}
		default:
		{
			BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
			return;
		}
	}
}

void SkillHeroLogic::OnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex == 1)
			{
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					0,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttack,
						CombatRules::SkillHeroOnFrameChangedMaximumAttack),
					0,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				SkillHeroLogic::AttackArea(Runtime,
					Self,
					0,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttack,
						CombatRules::SkillHeroOnFrameChangedMaximumAttack),
					0,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
			{
				return;
			}

			SkillHeroLogic::AttackArea(Runtime,
				Self,
				0,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedMinimumAttackStep2,
					CombatRules::SkillHeroOnFrameChangedMaximumAttackStep2),
				0,
				CombatRules::SkillHeroOnFrameChangedHitHeight);
			return;
		}
		case 4:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					1,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttackStep3,
						CombatRules::SkillHeroOnFrameChangedMaximumAttackStep3),
					CombatRules::SkillHeroOnFrameChangedHitWidth,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex != 2)
			{
				return;
			}

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) != 0)
			{
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					1,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttackStep2,
						CombatRules::SkillHeroOnFrameChangedMaximumAttackStep2),
					0,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
			}

			if (SkillDefinitionLogic::Level(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7)) <= 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::SkillHeroOnFrameChangedPercent)
			{
				return;
			}

			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 7, 0);
			BattleObjectLogic::AttackBoundsWithOptions(
				Runtime, Self, SkillHeroLogic::SkillHitBounds(Runtime, Self, 0), 28, 4, RollSkillValue, 0, 0);
			return;
		}
		case 5:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedXStep2,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttackStep4,
						CombatRules::SkillHeroOnFrameChangedMaximumAttackStep4),
					CombatRules::SkillHeroOnFrameChangedHitWidthStep2,
					CombatRules::SkillHeroOnFrameChangedHitHeightStep2);
				return;
			}

			if (FrameIndex != 2)
			{
				if (FrameIndex != 3)
				{
					return;
				}

				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					BattleObjectLogic::RollAttack(Runtime,
						Self,
						CombatRules::SkillHeroOnFrameChangedMinimumAttackStep3,
						CombatRules::SkillHeroOnFrameChangedMaximumAttackStep3),
					CombatRules::SkillHeroOnFrameChangedHitWidthStep2,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (HeroActorLogic::CheckSkillActivation(Runtime, Self) == 0)
			{
				return;
			}

			SkillHeroLogic::AttackArea(Runtime,
				Self,
				2,
				0,
				BattleObjectLogic::RollAttack(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedMinimumAttackStep2,
					CombatRules::SkillHeroOnFrameChangedMaximumAttackStep2),
				0,
				CombatRules::SkillHeroOnFrameChangedHitHeightStep2);
			return;
		}
		case 6:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 0)));
			}

			if (FrameIndex <= 0 || FrameIndex > 3)
			{
				if (FrameIndex == 4)
				{
					BattleUnitLogic::ClearHitState(Runtime, Self);
					return;
				}

				if (FrameIndex != 5)
				{
					return;
				}

				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 0, 1),
					CombatRules::SkillHeroOnFrameChangedHitWidthStep2,
					CombatRules::SkillHeroOnFrameChangedHitHeightStep2);
				return;
			}

			BattleUnitLogic::SetVelocity(Runtime,
				Self,
				CombatRules::SkillHeroOnFrameChangedSpeedXStep3,
				BattleObjectLogic::FacingAngle(Runtime, Self));
			SkillHeroLogic::AttackArea(Runtime,
				Self,
				3,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 0, 0),
				0,
				CombatRules::SkillHeroOnFrameChangedHitHeightStep2);
			return;
		}
		case 7:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			BattleUnitLogic::SpendMana(Runtime,
				Self,
				SkillDefinitionLogic::ManaCost(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 1)));
			SkillHeroLogic::AttackArea(Runtime,
				Self,
				4,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 1, 0),
				CombatRules::SkillHeroOnFrameChangedHitWidthStep2,
				CombatRules::SkillHeroOnFrameChangedHitHeightStep3);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::SkillHeroOnFrameChangedAmplitude,
				CombatRules::SkillHeroOnFrameChangedDurationTicks);
			return;
		}
		case 8:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 2)));
			}

			if (FrameIndex == 1 || FrameIndex == 4 || FrameIndex == 7)
			{
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
					0,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex == 11)
			{
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
					CombatRules::SkillHeroOnFrameChangedHitWidth,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex == 15)
			{
				SkillHeroLogic::AttackArea(Runtime,
					Self,
					2,
					0,
					HeroActorLogic::RollSkillValue(Runtime, Self, 2, 0),
					CombatRules::SkillHeroOnFrameChangedHitWidth,
					CombatRules::SkillHeroOnFrameChangedHitHeight);
				return;
			}

			if (FrameIndex == 17)
			{
				BattleUnitLogic::SetHeight(Runtime, Self, 10);
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedX,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				return;
			}

			if (FrameIndex == 18)
			{
				BattleUnitLogic::ResetHeight(Runtime, Self);
				return;
			}

			if (FrameIndex != 21)
			{
				return;
			}

			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::SkillHeroOnFrameChangedAmplitudeStep2,
				CombatRules::SkillHeroOnFrameChangedDurationTicks);
			const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
				Self,
				-40,
				-32,
				-12,
				CombatRules::SkillHeroOnFrameChangedHitWidthStep3,
				CombatRules::SkillHeroOnFrameChangedHitHeightStep4,
				24);
			BattleObjectLogic::AttackBounds(Runtime,
				Self,
				HitBounds,
				0,
				HeroActorLogic::RollSkillValue(Runtime, Self, 2, 1),
				CombatRules::SkillHeroOnFrameChangedHitWidthStep4,
				CombatRules::SkillHeroOnFrameChangedHitHeight);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			const GameValue ScaleAttack =
				BattleObjectLogic::ScaleAttack(Runtime, Self, CombatRules::SkillHeroOnFrameChangedAttackPower);
			GameValue Index = 0;

			while (Index < 8)
			{
				const GameValue AdjustedX = IntMath::Add(X,
					IntMath::ShiftRight(
						IntMath::Multiply(64, TextLayoutLogic::Cosine(Runtime, IntMath::Multiply(Index, 45))), 10));
				const GameValue AdjustedY = IntMath::Add(Y,
					IntMath::ShiftRight(
						IntMath::Multiply(64, TextLayoutLogic::Sine(Runtime, IntMath::Multiply(Index, 45))), 11));
				const GameValue TargetModifier = Runtime.New(Kind::TargetModifier);
				TargetModifierLogic::InitializeTargetModifier(
					Runtime, TargetModifier, Self, AdjustedX, 0, AdjustedY, ScaleAttack);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), TargetModifier);
				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 9:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 3)));
				return;
			}

			if (FrameIndex != 3)
			{
				return;
			}

			const GameValue Targets =
				HeroActorLogic::FindTargets(Runtime, Self, SkillHeroLogic::SkillHitBounds(Runtime, Self, 0));
			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 3, 0);
			GameValue Index = 0;

			while (Index < Runtime.Length(Targets))
			{
				if (Runtime.Is(Runtime.At(Targets, Index), Kind::BattleUnit) != 0)
				{
					const GameValue TargetEntry = Runtime.At(Targets, Index);
					Runtime.Check(TargetEntry, Kind::BattleUnit);
					BattleUnitLogic::SetDelay(Runtime, TargetEntry, CombatRules::SkillHeroOnFrameChangedDelayTicks);
					BattleUnitLogic::BeginAttack(Runtime, TargetEntry);
					const GameValue BleedStatus = Runtime.New(Kind::BleedStatus);
					BleedStatusLogic::InitializeBleedStatus(Runtime, BleedStatus, Self, TargetEntry, RollSkillValue);
					BattleUnitLogic::AddStatus(Runtime, TargetEntry, BleedStatus);
					const GameValue TimedStatus = BattleUnitLogic::CreateTimedStatus(Runtime, TargetEntry);
					const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
					const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
					const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
					const GameValue DamageValue = Runtime.Field(TimedStatus, FieldId::StatusEntryDamageValue);
					const GameValue ReactionValue = Runtime.Field(TimedStatus, FieldId::StatusEntryReactionValue);
					BattleEffectLogic::InitializeBattleEffect(Runtime,
						BattleEffect,
						Combat2,
						0,
						DamageValue,
						ReactionValue,
						Runtime.Field(TimedStatus, FieldId::TimedStatusRemainingTicks));
					CombatLogic::AddMapEffect(Runtime, Combat, BattleEffect);
				}

				Index = IntMath::Add(Index, 1);
			}

			return;
		}
		case 10:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 4)));
				return;
			}

			if (FrameIndex == 3)
			{
				Runtime.SetField(Self, FieldId::SkillHeroCastStep, WorldObjectLogic::GetX2(Runtime, Self));
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedXStep4,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				return;
			}

			if (FrameIndex != 4)
			{
				return;
			}

			BattleUnitLogic::ClearHitState(Runtime, Self);
			const GameValue ReactionValue = Runtime.Field(Self, FieldId::SkillHeroCastStep);
			const GameValue ScaledReactionValue =
				IntMath::ShiftRight(TextLayoutLogic::AbsoluteValue(Runtime,
										IntMath::Subtract(ReactionValue, WorldObjectLogic::GetX2(Runtime, Self))),
					3);
			GameValue X2Index = Runtime.Field(Self, FieldId::SkillHeroCastStep);
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue Difference = IntMath::Subtract(0,
				TextLayoutLogic::RandomInRange(
					Runtime, 16, IntMath::Subtract(BattleObjectLogic::GetDrawState(Runtime, Self), 16)));
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			BattleEffectLogic::InitializeBattleEffect(Runtime,
				BattleEffect,
				Combat,
				28,
				X2Index,
				Difference,
				IntMath::Add(Y,
					TextLayoutLogic::RandomInRange(Runtime,
						RandomRules::SkillHeroOnFrameChangedMinimum,
						RandomRules::SkillHeroOnFrameChangedMaximum)));
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect);
			GameValue Index = 1;

			while (X2Index != WorldObjectLogic::GetX2(Runtime, Self))
			{
				if (X2Index < WorldObjectLogic::GetX2(Runtime, Self))
				{
					const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
					X2Index = TextLayoutLogic::Minimum(Runtime, X, IntMath::Add(X2Index, ScaledReactionValue));
				}
				else
				{
					const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
					X2Index = TextLayoutLogic::Maximum(Runtime, X, IntMath::Subtract(X2Index, ScaledReactionValue));
				}

				const GameValue BattleEffect2 = Runtime.New(Kind::BattleEffect);
				const GameValue Combat2 = BattleObjectLogic::GetCombat(Runtime, Self);
				const GameValue Difference2 = IntMath::Subtract(0,
					TextLayoutLogic::RandomInRange(
						Runtime, 16, IntMath::Subtract(BattleObjectLogic::GetDrawState(Runtime, Self), 16)));
				const GameValue Y2 = WorldObjectLogic::GetY2(Runtime, Self);
				BattleEffectLogic::InitializeBattleEffect(Runtime,
					BattleEffect2,
					Combat2,
					28,
					X2Index,
					Difference2,
					IntMath::Add(Y2,
						TextLayoutLogic::RandomInRange(Runtime,
							RandomRules::SkillHeroOnFrameChangedMinimum,
							RandomRules::SkillHeroOnFrameChangedMaximum)));
				BattleObjectLogic::SetDelayTicks(Runtime, BattleEffect2, Index);
				BattleObjectLogic::SetHeading(Runtime, BattleEffect2, Index);
				CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), BattleEffect2);
				Index = IntMath::Add(Index, 1);
			}

			const GameValue CastStep = Runtime.Field(Self, FieldId::SkillHeroCastStep);
			const GameValue Minimum =
				TextLayoutLogic::Minimum(Runtime, CastStep, WorldObjectLogic::GetX2(Runtime, Self));
			const GameValue CastStep3 = Runtime.Field(Self, FieldId::SkillHeroCastStep);
			const GameValue Maximum =
				TextLayoutLogic::Maximum(Runtime, CastStep3, WorldObjectLogic::GetX2(Runtime, Self));
			const GameValue RollSkillValue = HeroActorLogic::RollSkillValue(Runtime, Self, 4, 0);
			const GameValue HitBounds = Runtime.New(Kind::HitBounds);
			const GameValue Difference3 = IntMath::Subtract(WorldObjectLogic::GetY2(Runtime, Self), 16);
			HitBoundsLogic::InitializeHitBounds(
				Runtime, HitBounds, Minimum, -64, Difference3, IntMath::Subtract(Maximum, Minimum), 64, 32);
			const GameValue Targets = HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
			const GameValue Targets2 = Targets;
			GameValue VectorSize = Runtime.Length(Targets);

			while (true)
			{
				VectorSize = IntMath::Add(VectorSize, -1);

				if (VectorSize < 0)
				{
					break;
				}
				else
				{
					if (Runtime.Is(Runtime.At(Targets2, VectorSize), Kind::BattleUnit) != 0)
					{
						const GameValue TargetEntry = Runtime.At(Targets2, VectorSize);
						Runtime.Check(TargetEntry, Kind::BattleUnit);

						if (Behavior::BattleObjectRollHit(Runtime, Self, TargetEntry) == 0)
						{
							continue;
						}

						const GameValue PoisonStatus = Runtime.New(Kind::PoisonStatus);
						PoisonStatusLogic::InitializePoisonStatus(
							Runtime, PoisonStatus, Self, TargetEntry, RollSkillValue);
						BattleUnitLogic::AddStatus(Runtime, TargetEntry, PoisonStatus);
						continue;
					}
				}
			}

			return;
		}
		case 11:
		{
			if (FrameIndex == 1)
			{
				BattleUnitLogic::SpendMana(Runtime,
					Self,
					SkillDefinitionLogic::ManaCost(
						Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 5)));
				BattleUnitLogic::SetVelocity(Runtime,
					Self,
					CombatRules::SkillHeroOnFrameChangedSpeedXStep5,
					BattleObjectLogic::FacingAngle(Runtime, Self));
				Runtime.SetField(Self, FieldId::SkillHeroEffectIndex, 8);
				Runtime.SetField(Self, FieldId::SkillHeroRemainingActions, 0);
			}
			else
			{
				if (FrameIndex == 3)
				{
					Runtime.SetField(Self,
						FieldId::SkillHeroEffectIndex,
						IntMath::Subtract(Runtime.Field(Self, FieldId::SkillHeroEffectIndex), 1));

					if (Runtime.Field(Self, FieldId::SkillHeroEffectIndex) > 0)
					{
						AnimatedObjectLogic::SetFrame(Runtime, Self, 2);
					}
					else
					{
						BattleUnitLogic::ClearHitState(Runtime, Self);
					}
				}
			}

			if (FrameIndex != 2 && FrameIndex != 3)
			{
				return;
			}

			const GameValue Targets = HeroActorLogic::FindTargets(Runtime,
				Self,
				BattleObjectLogic::CreateHitBounds2(Runtime,
					Self,
					-16,
					-64,
					-12,
					CombatRules::SkillHeroOnFrameChangedHitWidthStep5,
					CombatRules::SkillHeroOnFrameChangedHitHeightStep5,
					24));

			if (Runtime.Length(Targets) <= 0)
			{
				return;
			}

			Runtime.SetField(Self, FieldId::SkillHeroCompletedActions, 8);

			if (Runtime.Is(Runtime.FirstElement(Targets), Kind::BattleUnit) == 0)
			{
				return;
			}

			BattleUnitLogic::ClearHitState(Runtime, Self);
			const GameValue VectorFirstElement = Runtime.FirstElement(Targets);
			Runtime.Check(VectorFirstElement, Kind::BattleUnit);
			const GameValue Minimum = TextLayoutLogic::RandomBelow(Runtime, 2) == 0 ? 0 : 2;

			if (Minimum == 0)
			{
				const GameValue AdjustedVectorFirstElement =
					IntMath::Subtract(WorldObjectLogic::GetX2(Runtime, VectorFirstElement), 32);
				BattleUnitLogic::SetPosition(
					Runtime, Self, AdjustedVectorFirstElement, 0, WorldObjectLogic::GetY2(Runtime, VectorFirstElement));
			}
			else
			{
				const GameValue AdjustedVectorFirstElement =
					IntMath::Add(WorldObjectLogic::GetX2(Runtime, VectorFirstElement), 32);
				BattleUnitLogic::SetPosition(
					Runtime, Self, AdjustedVectorFirstElement, 0, WorldObjectLogic::GetY2(Runtime, VectorFirstElement));
			}

			BattleUnitLogic::BeginAttack(Runtime, VectorFirstElement);
			BattleUnitLogic::SetDelay(Runtime, VectorFirstElement, CombatRules::SkillHeroOnFrameChangedDelayTicksStep2);
			Behavior::BattleUnitResolveContact(Runtime, VectorFirstElement, Self, 0, 0, 0);
			BattleUnitLogic::CapturePosition(Runtime, Self);
			Behavior::BattleObjectSetFacing(Runtime, Self, Minimum);
			AnimatedObjectLogic::StartAction(Runtime, Self, 12);
			return;
		}
		case 12:
		{
			if (FrameIndex != 2)
			{
				return;
			}

			Runtime.SetField(Self,
				FieldId::SkillHeroCompletedActions,
				IntMath::Subtract(Runtime.Field(Self, FieldId::SkillHeroCompletedActions), 1));

			if (Runtime.Field(Self, FieldId::SkillHeroCompletedActions) > 0)
			{
				Runtime.SetField(Self, FieldId::SkillHeroRemainingActions, 8);
			}

			const GameValue ActorModifier = Runtime.New(Kind::ActorModifier);
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
			ActorModifierLogic::InitializeActorModifier(
				Runtime, ActorModifier, Self, X, 0, Y, HeroActorLogic::RollSkillValue(Runtime, Self, 5, 0));
			CombatLogic::AddActor(Runtime, BattleObjectLogic::GetCombat(Runtime, Self), ActorModifier);
			return;
		}
		default:
		{
			return;
		}
	}
}

void SkillHeroLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	const GameValue FrameIndex = AnimatedObjectLogic::GetFrameIndex(Runtime, Self);

	switch (int(AnimatedObjectLogic::GetAction(Runtime, Self)))
	{
		case 3:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));

			if (SkillDefinitionLogic::Level(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7)) <= 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::SkillHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 28, HeroActorLogic::RollSkillValue(Runtime, Self, 7, 0), 0);
			return;
		}
		case 4:
		{
			if (FrameIndex != 1)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				4,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));

			if (SkillDefinitionLogic::Level(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7)) <= 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::SkillHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 28, HeroActorLogic::RollSkillValue(Runtime, Self, 7, 0), 0);
			return;
		}
		case 5:
		{
			if (FrameIndex != 3)
			{
				return;
			}

			BattleUnitLogic::StartMovement(Runtime,
				Target,
				10,
				BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));

			if (SkillDefinitionLogic::Level(
					Runtime, HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), 7)) <= 0)
			{
				return;
			}

			if (TextLayoutLogic::RandomBelow(Runtime, 100) >= ChanceRules::SkillHeroOnHitPercent)
			{
				return;
			}

			Behavior::BattleUnitResolveContact(
				Runtime, Target, Self, 28, HeroActorLogic::RollSkillValue(Runtime, Self, 7, 0), 0);
			return;
		}
		case 6:
		{
			if (FrameIndex > 0 && FrameIndex <= 3)
			{
				const GameValue HitState = BattleUnitLogic::GetHitState(Runtime, Self);
				BattleUnitLogic::StartMovement(Runtime,
					Target,
					HitState,
					BattleObjectLogic::FacingToward(Runtime, Self, WorldObjectLogic::GetX2(Runtime, Target)));
			}

			if (FrameIndex != 5)
			{
				return;
			}

			BattleUnitLogic::SetAttribute(
				Runtime, Target, 0, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
			return;
		}
		case 7:
		{
			const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue ScaledX = IntMath::ShiftRight(
				TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(X, WorldObjectLogic::GetX2(Runtime, Target))),
				3);
			const GameValue LargerOperand = std::max<GameValue>(1, ScaledX);
			BattleUnitLogic::SetVelocity(
				Runtime, Target, LargerOperand, IntMath::Add(BattleObjectLogic::FacingAngle(Runtime, Self), 180));
			return;
		}
		case 8:
		{
			if (FrameIndex == 1 || FrameIndex == 4 || FrameIndex == 7 || FrameIndex == 11)
			{
				BattleUnitLogic::Launch(Runtime, Target, 2);
				return;
			}

			if (FrameIndex == 15)
			{
				BattleUnitLogic::StartMovement(Runtime, Target, 4, BattleObjectLogic::FacingAngle(Runtime, Self));
				return;
			}

			if (FrameIndex != 21)
			{
				return;
			}

			BattleUnitLogic::ClearHitState(Runtime, Target);
			BattleUnitLogic::Launch(Runtime, Target, 6);
			return;
		}
		case 12:
		{
			const GameValue BattleEffect = Runtime.New(Kind::BattleEffect);
			const GameValue Combat = BattleObjectLogic::GetCombat(Runtime, Self);
			const GameValue ScaledTarget =
				IntMath::ShiftRight(IntMath::Subtract(0, BattleObjectLogic::GetDrawState(Runtime, Target)), 1);
			BattleEffectLogic::InitializeBattleEffectByType(Runtime,
				BattleEffect,
				Combat,
				21,
				0,
				ScaledTarget,
				0,
				0,
				AnimatedObjectLogic::GetFacing(Runtime, Self));
			BattleObjectLogic::AddEffect(Runtime, Target, BattleEffect);
			SceneLogic::StartShake(Runtime,
				GameLoopLogic::CurrentScene(Runtime),
				CombatRules::SkillHeroOnHitAmplitude,
				CombatRules::SkillHeroOnHitDurationTicks);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue SkillHeroLogic::SkillCooldown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Sum = IntMath::Add(CombatRules::SkillHeroSkillCooldownBase,
		HeroStatsLogic::BaseExtraStat(Runtime, SaveGameLogic::CurrentHero(Runtime)));

	if (AnimatedObjectLogic::GetAction(Runtime, Self) >= 6)
	{
		return IntMath::ShiftRight(Sum, 1);
	}

	return Sum;
}

GameValue SkillHeroLogic::SkillHitBounds(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillBoundEntry =
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 0);
	const GameValue SkillBoundEntry2 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 1);
	const GameValue SkillBoundEntry3 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 2);
	const GameValue SkillBoundEntry4 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 3);
	const GameValue SkillBoundEntry5 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 4);
	return BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		SkillBoundEntry,
		SkillBoundEntry2,
		SkillBoundEntry3,
		SkillBoundEntry4,
		SkillBoundEntry5,
		Runtime.At(Runtime.At(Runtime.Static(Kind::SkillHero, Shared::SkillHeroSkillBounds), Index), 5));
}
