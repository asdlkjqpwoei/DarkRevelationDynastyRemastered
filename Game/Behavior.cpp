#include "Behavior.h"

void Behavior::ActionPanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
		return DialoguePanelLogic::Cancel(Runtime, Self);
	case Kind::Notification:
		return NotificationLogic::Cancel(Runtime, Self);
	case Kind::StoryDialogue:
		return StoryDialogueLogic::Cancel(Runtime, Self);
	default:
		return ActionPanelLogic::Cancel(Runtime, Self);
	}
}

void Behavior::ActionPanelConfirm(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BuyAction:
		return BuyActionLogic::Confirm(Runtime, Self);
	case Kind::ExitAction:
		return GameLoopLogic::RequestExit(Runtime, GameLoopLogic::Instance(Runtime));
	case Kind::ConfirmRewardAction:
		return ConfirmRewardActionLogic::Confirm(Runtime, Self);
	case Kind::DialoguePanel:
		return DialoguePanelLogic::Confirm(Runtime, Self);
	case Kind::Notification:
		return NotificationLogic::Confirm(Runtime, Self);
	case Kind::PortraitDialogue:
	case Kind::StoryDialogue:
		return PortraitDialogueLogic::Confirm(Runtime, Self);
	case Kind::SaveAction:
		return SaveActionLogic::Confirm(Runtime, Self);
	case Kind::SceneDialogue:
		return SceneDialogueLogic::Confirm(Runtime, Self);
	case Kind::SellAction:
		return SellActionLogic::Confirm(Runtime, Self);
	case Kind::SlotAction:
		return SlotActionLogic::Confirm(Runtime, Self);
	case Kind::StoryAction:
		return StoryActionLogic::Confirm(Runtime, Self);
	case Kind::TransitionAction:
		return TransitionActionLogic::Confirm(Runtime, Self);
	case Kind::TravelAction:
		return TravelActionLogic::Confirm(Runtime, Self);
	case Kind::UpgradeAction:
		return UpgradeActionLogic::Confirm(Runtime, Self);
	default:
		return ActionPanelLogic::Confirm(Runtime, Self);
	}
}

bool Behavior::ActorEffectHasExpired(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
		return ActorModifierLogic::HasExpired(Runtime, Self);
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::HasExpired(Runtime, Self);
	case Kind::OffsetEffect:
		return OffsetEffectLogic::HasExpired(Runtime, Self);
	case Kind::SceneEffect:
		return SceneEffectLogic::HasExpired(Runtime, Self);
	case Kind::TimedEffect:
		return TimedEffectLogic::HasExpired(Runtime, Self);
	default:
		return ActorEffectLogic::HasExpired(Runtime, Self);
	}
}

bool Behavior::ActorFilterMatches(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
	default:
		throw std::runtime_error("Invalid receiver type for ActorFilterMatches");
	}
}

void Behavior::ActorOwnerAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatActor:
		return CombatActorLogic::Attack(Runtime, Self);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::Attack(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::Attack(Runtime, Self);
	default:
		return ActorOwnerLogic::Attack(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::AttackPower(Runtime, Self);
	default:
		return ActorOwnerLogic::AttackPower(Runtime, Self);
	}
}

void Behavior::ActorOwnerClearStatuses(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
		return CompanionEffectLogic::ClearStatuses(Runtime, Self);
	default:
		return ActorOwnerLogic::ClearStatuses(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerCreateStatusEntry(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CreateStatusEntry(Runtime, Self);
	default:
		return ActorOwnerLogic::CreateStatusEntry(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerFindReplacementTarget(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::FindReplacementTarget(Runtime, Self);
	default:
		return ActorOwnerLogic::FindReplacementTarget(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerFindTarget(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::FindTarget(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::FindTarget(Runtime, Self);
	default:
		return ActorOwnerLogic::FindTarget(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerHitReactionTicks(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::HitReactionTicks(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::HitReactionTicks(Runtime, Self);
	default:
		return ActorOwnerLogic::HitReactionTicks(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerHorizontalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
	default:
		return ActorOwnerLogic::HorizontalRangeEnd(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerHorizontalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
	default:
		return ActorOwnerLogic::HorizontalRangeStart(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::MaxHealth(Runtime, Self);
	default:
		return ActorOwnerLogic::MaxHealth(Runtime, Self);
	}
}

void Behavior::ActorOwnerOnStateChange(Engine& Runtime, GameValue Self, GameValue IntA)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::OnStateChange(Runtime, Self, IntA);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnStateChange(Runtime, Self, IntA);
	case Kind::HitText:
		return HitTextLogic::OnStateChange(Runtime, Self, IntA);
	default:
		return ActorOwnerLogic::OnStateChange(Runtime, Self, IntA);
	}
}

GameValue Behavior::ActorOwnerPrimaryActionChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::PrimaryActionChance(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::PrimaryActionChance(Runtime, Self);
	default:
		return ActorOwnerLogic::PrimaryActionChance(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerSecondaryActionChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::SecondaryActionChance(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::SecondaryActionChance(Runtime, Self);
	default:
		return ActorOwnerLogic::SecondaryActionChance(Runtime, Self);
	}
}

void Behavior::ActorOwnerSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
	default:
		return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
	}
}

GameValue Behavior::ActorOwnerTargetRangeX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::TargetRangeX(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::TargetRangeX(Runtime, Self);
	default:
		return ActorOwnerLogic::TargetRangeX(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerTargetRangeY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::TargetRangeY(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::TargetRangeY(Runtime, Self);
	default:
		return ActorOwnerLogic::TargetRangeY(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerVerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::VerticalRangeEnd(Runtime, Self);
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::VerticalRangeEnd(Runtime, Self);
	default:
		return ActorOwnerLogic::VerticalRangeEnd(Runtime, Self);
	}
}

GameValue Behavior::ActorOwnerVerticalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::VerticalRangeStart(Runtime, Self);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::VerticalRangeStart(Runtime, Self);
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::VerticalRangeStart(Runtime, Self);
	default:
		return ActorOwnerLogic::VerticalRangeStart(Runtime, Self);
	}
}

bool Behavior::ActorStatusAdvanceDuration(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CurseStatus:
		return CurseStatusLogic::AdvanceDuration(Runtime, Self);
	default:
		return ActorStatusLogic::AdvanceDuration(Runtime, Self);
	}
}

void Behavior::ActorStatusApplyToUnit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BleedStatus:
		return BleedStatusLogic::ApplyToUnit(Runtime, Self);
	default:
		return ActorStatusLogic::ApplyToUnit(Runtime, Self);
	}
}

void Behavior::ActorStatusOnExpire(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CurseStatus:
		return CurseStatusLogic::OnExpire(Runtime, Self);
	default:
		return ActorStatusLogic::OnExpire(Runtime, Self);
	}
}

GameValue Behavior::ActorStatusStatusCode(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BleedStatus:
		return BleedStatusLogic::StatusCode(Runtime, Self);
	case Kind::CurseStatus:
		return CurseStatusLogic::StatusCode(Runtime, Self);
	case Kind::PoisonStatus:
		return PoisonStatusLogic::StatusCode(Runtime, Self);
	default:
		return ActorStatusLogic::StatusCode(Runtime, Self);
	}
}

bool Behavior::AnimatedObjectCanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::ActorOwner:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
		return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CanStartAction(Runtime, Self, ActionIndex);
	default:
		return AnimatedObjectLogic::CanStartAction(Runtime, Self, ActionIndex);
	}
}

void Behavior::AnimatedObjectDraw3(Engine& Runtime,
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
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
	default:
		return AnimatedObjectLogic::Draw3(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
	}
}

GameValue Behavior::AnimatedObjectImageAtIndex(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
	default:
		return AnimatedObjectLogic::ImageAtIndex(Runtime, Self, Index);
	}
}

void Behavior::AnimatedObjectOnActionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	case Kind::AttachedEnemy:
		return AttachedEnemyLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	case Kind::CurseCaster:
		return CurseCasterLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	case Kind::CurseHero:
		return CurseHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	case Kind::SkillHero:
		return SkillHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	default:
		return AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
	}
}

void Behavior::AnimatedObjectOnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::BreakableObject:
		return BreakableObjectLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::CombatAura:
		return CombatAuraLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::CurseHero:
		return CurseHeroLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::DamageActor:
		return DamageActorLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::GoldPickup:
		return GoldPickupLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::MapSprite:
		return MapSpriteLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::MotionEffect:
		return MotionEffectLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::SceneObject:
		return SceneObjectLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::ShadowCurse:
		return ShadowCurseLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::SkillHero:
		return SkillHeroLogic::OnActionFinished(Runtime, Self, Action);
	case Kind::StoryObject:
		return StoryObjectLogic::OnActionFinished(Runtime, Self, Action);
	default:
		return AnimatedObjectLogic::OnActionFinished(Runtime, Self, Action);
	}
}

void Behavior::AnimatedObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnAttach(Runtime, Self);
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::OnAttach(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::BattleUnit:
		return BattleUnitLogic::OnAttach(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnAttach(Runtime, Self);
	case Kind::CurseCaster:
		return CurseCasterLogic::OnAttach(Runtime, Self);
	default:
		return AnimatedObjectLogic::OnAttach(Runtime, Self);
	}
}

void Behavior::AnimatedObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnDetach(Runtime, Self);
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::OnDetach(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::BattleUnit:
		return BattleUnitLogic::OnDetach(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnDetach(Runtime, Self);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnDetach(Runtime, Self);
	case Kind::GoldPickup:
		return GoldPickupLogic::OnDetach(Runtime, Self);
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::OnDetach(Runtime, Self);
	case Kind::ItemPickup:
		return ItemPickupLogic::OnDetach(Runtime, Self);
	default:
		return AnimatedObjectLogic::OnDetach(Runtime, Self);
	}
}

void Behavior::AnimatedObjectOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorFollower:
		return ActorFollowerLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::ActorModifier:
		return ActorModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::AimingHero:
		return AimingHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::AttachedEnemy:
		return AttachedEnemyLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EnemyActor:
	case Kind::CombatActor:
		return CombatActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::CombatSceneEffect:
		return CombatSceneEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::CurseCaster:
		return CurseCasterLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::CurseHero:
		return CurseHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::DamageActor:
		return DamageActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EffectPulse:
		return EffectPulseLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::EffectTarget:
		return EffectTargetLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::FollowEffect:
		return FollowEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::GroupEffect:
		return GroupEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::HitActor:
		return HitActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::HitText:
		return HitTextLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::LinkedModifier:
		return LinkedModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::MovingActor:
		return MovingActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::ScreenPulse:
		return ScreenPulseLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::ShakeEffect:
		return ShakeEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::SkillHero:
		return SkillHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::StatusActor:
		return StatusActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::TargetModifier:
		return TargetModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::TimedEffect:
		return TimedEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	case Kind::TrackingActor:
		return TrackingActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	default:
		return AnimatedObjectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
	}
}

void Behavior::AnimatedObjectSetFacing(Engine& Runtime, GameValue Self, GameValue IntH)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::SetFacing(Runtime, Self, IntH);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::ScreenPulse:
	case Kind::MovingActor:
	case Kind::LinkedModifier:
	case Kind::ActorFollower:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::StatusActor:
	case Kind::ActorEffect:
	case Kind::CurseHero:
	case Kind::PursuitActor:
	case Kind::SkillHero:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
	case Kind::BattleObject:
		return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
	case Kind::CaptionEffect:
		return CaptionEffectLogic::SetFacing(Runtime, Self, IntH);
	case Kind::OffsetEffect:
		return OffsetEffectLogic::SetFacing(Runtime, Self, IntH);
	case Kind::PositionEffect:
		return PositionEffectLogic::SetFacing(Runtime, Self, IntH);
	default:
		return AnimatedObjectLogic::SetFacing(Runtime, Self, IntH);
	}
}

bool Behavior::AnimatedObjectShouldLoop(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::ShouldLoop(Runtime, Self);
	default:
		return AnimatedObjectLogic::ShouldLoop(Runtime, Self);
	}
}

void Behavior::AnimatedObjectTick(Engine& Runtime, GameValue Actor)
{
	switch (Runtime.ObjectKind(Actor))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::Tick(Runtime, Actor);
	case Kind::ActorModifier:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::Tick(Runtime, Actor);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::Tick(Runtime, Actor);
	case Kind::CombatAura:
		return CombatAuraLogic::Tick(Runtime, Actor);
	case Kind::EffectPulse:
		return EffectPulseLogic::Tick(Runtime, Actor);
	case Kind::GoldPickup:
		return GoldPickupLogic::Tick(Runtime, Actor);
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Tick(Runtime, Actor);
	case Kind::ItemPickup:
		return ItemPickupLogic::Tick(Runtime, Actor);
	case Kind::TargetActor:
		return TargetActorLogic::Tick(Runtime, Actor);
	default:
		return AnimatedObjectLogic::Tick(Runtime, Actor);
	}
}

GameValue Behavior::BattleObjectAccuracy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::CollisionTop(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CollisionTop(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CollisionTop(Runtime, Self);
	default:
		return BattleObjectLogic::Accuracy(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectApplyDamageResistance(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
	default:
		return BattleObjectLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
	}
}

GameValue Behavior::BattleObjectAttackerLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CollisionRight(Runtime, Self);
	default:
		return BattleObjectLogic::AttackerLevel(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::AttackPower(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
		return ActorOwnerLogic::AttackPower(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::AttackPower(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::AttackPower(Runtime, Self);
	default:
		return BattleObjectLogic::AttackPower(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectCalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	case Kind::CurseCaster:
		return CurseCasterLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	case Kind::CurseHero:
		return CurseHeroLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::SkillHero:
		return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	default:
		return BattleObjectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
	}
}

bool Behavior::BattleObjectCanReceiveEffects(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
		return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::CanReceiveEffects(Runtime, Self);
	case Kind::CurseHero:
		return CurseHeroLogic::CanReceiveEffects(Runtime, Self);
	case Kind::SkillHero:
		return SkillHeroLogic::CanReceiveEffects(Runtime, Self);
	default:
		return BattleObjectLogic::CanReceiveEffects(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectCombatLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::CollisionExtent(Runtime, Self);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::CollisionExtent(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CollisionExtent(Runtime, Self);
	default:
		return BattleObjectLogic::CombatLevel(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::HitChance(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::HitChance(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::HitChance(Runtime, Self);
	default:
		return BattleObjectLogic::CriticalChance(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectCriticalMultiplier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CriticalMultiplier(Runtime, Self);
	default:
		return BattleObjectLogic::CriticalMultiplier(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectDefenderLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CollisionBottom(Runtime, Self);
	default:
		return BattleObjectLogic::DefenderLevel(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectDefensePower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
		return ActorOwnerLogic::DefensePower(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::DefensePower(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::DefensePower(Runtime, Self);
	default:
		return BattleObjectLogic::DefensePower(Runtime, Self);
	}
}

void Behavior::BattleObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
		return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
	default:
		return BattleObjectLogic::Draw(Runtime, Self, Context, RangeMath);
	}
}

void Behavior::BattleObjectDraw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CaptionEffect:
		return CaptionEffectLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
	case Kind::QuestMarker:
		return QuestMarkerLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::SceneEffect:
		return SceneEffectLogic::Draw(Runtime, Self, Context, RangeMath);
	default:
		return BattleObjectLogic::Draw4(Runtime, Self, Context, RangeMath);
	}
}

GameValue Behavior::BattleObjectEvasion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CollisionLeft(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CollisionLeft(Runtime, Self);
	default:
		return BattleObjectLogic::Evasion(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectFindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::FindTargets(Runtime, Self, HitBounds);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
	default:
		return BattleObjectLogic::FindTargets(Runtime, Self, HitBounds);
	}
}

GameValue Behavior::BattleObjectFirstResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::FirstResistance(Runtime, Self);
	default:
		return BattleObjectLogic::FirstResistance(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectGetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::GetX(Runtime, Self);
	default:
		return BattleObjectLogic::GetX(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::GetHealth(Runtime, Self);
	case Kind::BreakableObject:
		return BreakableObjectLogic::Health(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Health(Runtime, Self);
	default:
		return BattleObjectLogic::Health(Runtime, Self);
	}
}

bool Behavior::BattleObjectIntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::BreakableObject:
		return BreakableObjectLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
	case Kind::QuestMarker:
		return QuestMarkerLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
	default:
		return BattleObjectLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
	}
}

bool Behavior::BattleObjectIsHittable(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::CanActInPhase(Runtime, Self);
	case Kind::BattleUnit:
		return BattleUnitLogic::CheckUnitState(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::CurseCaster:
		return HeroActorLogic::IsActionReady(Runtime, Self);
	case Kind::SkillHero:
		return SkillHeroLogic::IsHittable(Runtime, Self);
	default:
		return BattleObjectLogic::IsHittable(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectMana(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::GetMana(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Mana(Runtime, Self);
	default:
		return BattleObjectLogic::Mana(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
		return ActorOwnerLogic::MaxHealth(Runtime, Self);
	case Kind::BreakableObject:
		return BreakableObjectLogic::MaxHealth(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::MaxHealth(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::MaxHealth(Runtime, Self);
	default:
		return BattleObjectLogic::MaxHealth(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectMaxMana(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::MaxMana(Runtime, Self);
	default:
		return BattleObjectLogic::MaxMana(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectModifyOutgoingDamage(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
	default:
		return BattleObjectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
	}
}

void Behavior::BattleObjectOnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	case Kind::HitActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
		return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	case Kind::CurseCaster:
		return CurseCasterLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	case Kind::MovingActor:
		return MovingActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	case Kind::TrackingActor:
		return TrackingActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	default:
		return BattleObjectLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
	}
}

void Behavior::BattleObjectOnHit(
	Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
		return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::ActorFollower:
		return ActorFollowerLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::AimingHero:
		return AimingHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::CombatLabel:
		return CombatLabelLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::CurseHero:
		return CurseHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::DamageActor:
		return DamageActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::FollowEffect:
		return FollowEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::HeroActor:
	case Kind::CurseCaster:
		return HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::HitActor:
		return HitActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::HitText:
		return HitTextLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::MovingActor:
		return MovingActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::SkillHero:
		return SkillHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::StatusActor:
		return StatusActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	default:
		return BattleObjectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	}
}

void Behavior::BattleObjectOnImpact(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::OnImpact(Runtime, Self);
	default:
		return BattleObjectLogic::OnImpact(Runtime, Self);
	}
}

void Behavior::BattleObjectOnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::TimedEffect:
	case Kind::SceneEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::FollowEffect:
		return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
	case Kind::CombatLabel:
		return CombatLabelLogic::OnTargetHit(Runtime, Self, BattleUnit);
	default:
		return BattleObjectLogic::OnTargetHit(Runtime, Self, BattleUnit);
	}
}

void Behavior::BattleObjectOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
		return ActorModifierLogic::OnTick(Runtime, Self);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::OnTick(Runtime, Self);
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::OnTick(Runtime, Self);
	case Kind::BattleUnit:
		return BattleUnitLogic::OnTick(Runtime, Self);
	case Kind::CaptionEffect:
		return CaptionEffectLogic::OnTick(Runtime, Self);
	case Kind::CombatLabel:
		return CombatLabelLogic::OnTick(Runtime, Self);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnTick(Runtime, Self);
	case Kind::DisplacementEffect:
		return DisplacementEffectLogic::OnTick(Runtime, Self);
	case Kind::EffectTarget:
		return EffectTargetLogic::OnTick(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::OnTick(Runtime, Self);
	case Kind::LinkedModifier:
		return LinkedModifierLogic::OnTick(Runtime, Self);
	case Kind::OffsetEffect:
		return OffsetEffectLogic::OnTick(Runtime, Self);
	case Kind::PositionEffect:
		return PositionEffectLogic::OnTick(Runtime, Self);
	case Kind::SceneEffect:
		return SceneEffectLogic::OnTick(Runtime, Self);
	case Kind::TimedEffect:
		return TimedEffectLogic::OnTick(Runtime, Self);
	default:
		return BattleObjectLogic::OnTick(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectPhysicalResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::PhysicalResistance(Runtime, Self);
	default:
		return BattleObjectLogic::PhysicalResistance(Runtime, Self);
	}
}

void Behavior::BattleObjectResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::BattleUnit:
		return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	case Kind::CurseHero:
		return CurseHeroLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	default:
		return BattleObjectLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	}
}

bool Behavior::BattleObjectRollHit(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
	default:
		return BattleObjectLogic::RollHit(Runtime, Self, BattleObject);
	}
}

GameValue Behavior::BattleObjectSecondResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::SecondResistance(Runtime, Self);
	default:
		return BattleObjectLogic::SecondResistance(Runtime, Self);
	}
}

void Behavior::BattleObjectSetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorTextEffect:
		return ActorTextEffectLogic::SetFacing(Runtime, Self, Facing);
	case Kind::CaptionEffect:
		return CaptionEffectLogic::SetFacing(Runtime, Self, Facing);
	case Kind::OffsetEffect:
		return OffsetEffectLogic::SetFacing(Runtime, Self, Facing);
	case Kind::PositionEffect:
		return PositionEffectLogic::SetFacing(Runtime, Self, Facing);
	default:
		return BattleObjectLogic::SetFacing(Runtime, Self, Facing);
	}
}

void Behavior::BattleObjectSetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
	default:
		return BattleObjectLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
	}
}

GameValue Behavior::BattleObjectStateModifier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::StateModifier(Runtime, Self);
	default:
		return BattleObjectLogic::StateModifier(Runtime, Self);
	}
}

GameValue Behavior::BattleObjectThirdResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ThirdResistance(Runtime, Self);
	default:
		return BattleObjectLogic::ThirdResistance(Runtime, Self);
	}
}

GameValue Behavior::BattleUnitAdditionalDamage(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
	default:
		return BattleUnitLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
	}
}

void Behavior::BattleUnitAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
		return ActorOwnerLogic::Attack(Runtime, Self);
	case Kind::AimingHero:
		return AimingHeroLogic::Attack(Runtime, Self);
	case Kind::CombatActor:
		return CombatActorLogic::Attack(Runtime, Self);
	case Kind::CompanionEffect:
		return CompanionEffectLogic::Attack(Runtime, Self);
	case Kind::CurseHero:
		return CurseHeroLogic::Attack(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::Attack(Runtime, Self);
	case Kind::SkillHero:
		return SkillHeroLogic::Attack(Runtime, Self);
	default:
		return BattleUnitLogic::Attack(Runtime, Self);
	}
}

bool Behavior::BattleUnitCanAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::CanAttack(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::IsBasicAction(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CanAttack(Runtime, Self);
	case Kind::CurseCaster:
		return CurseCasterLogic::CanAttack(Runtime, Self);
	case Kind::CurseHero:
		return CurseHeroLogic::CanAttack(Runtime, Self);
	case Kind::SkillHero:
		return SkillHeroLogic::CanAttack(Runtime, Self);
	default:
		return BattleUnitLogic::CanAttack(Runtime, Self);
	}
}

bool Behavior::BattleUnitCanLaunch(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CanLaunch(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CanLaunch(Runtime, Self);
	default:
		return BattleUnitLogic::CanLaunch(Runtime, Self);
	}
}

bool Behavior::BattleUnitCanMove(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::UsesStandardRules(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::CanMove(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CanMove(Runtime, Self);
	default:
		return BattleUnitLogic::CanMove(Runtime, Self);
	}
}

bool Behavior::BattleUnitCanSetAttribute(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::IsStandardActor(Runtime, Self);
	default:
		return BattleUnitLogic::CanSetAttribute(Runtime, Self);
	}
}

GameValue Behavior::BattleUnitCollectTargets(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::CollectTargets(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CollectTargets(Runtime, Self);
	default:
		return BattleUnitLogic::CollectTargets(Runtime, Self);
	}
}

GameValue Behavior::BattleUnitCreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
	default:
		return BattleUnitLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
	}
}

void Behavior::BattleUnitDeactivate(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::Deactivate(Runtime, Self);
	default:
		return BattleUnitLogic::Deactivate(Runtime, Self);
	}
}

GameValue Behavior::BattleUnitDeathDelay(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return EnemyActorLogic::DeathDelay(Runtime, Self);
	default:
		return BattleUnitLogic::DeathDelay(Runtime, Self);
	}
}

GameValue Behavior::BattleUnitEffectiveHorizontalValue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
	default:
		return BattleUnitLogic::EffectiveHorizontalValue(Runtime, Self);
	}
}

void Behavior::BattleUnitMove(Engine& Runtime, GameValue Self, GameValue MoveCode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::Move(Runtime, Self, MoveCode);
	case Kind::CurseHero:
		return CurseHeroLogic::Move(Runtime, Self, MoveCode);
	default:
		return BattleUnitLogic::Move(Runtime, Self, MoveCode);
	}
}

void Behavior::BattleUnitOnContact(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnContact(Runtime, Self, IncomingBattleObject);
	default:
		return BattleUnitLogic::OnContact(Runtime, Self, IncomingBattleObject);
	}
}

void Behavior::BattleUnitResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	case Kind::CurseHero:
		return CurseHeroLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	default:
		return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
	}
}

void Behavior::BattleUnitSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
		return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
	default:
		return BattleUnitLogic::SetHealth(Runtime, Self, HealthPoints);
	}
}

void Behavior::BattleUnitSetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
	default:
		return BattleUnitLogic::SetMana(Runtime, Self, ManaPoints);
	}
}

void Behavior::BattleUnitStartDefeat(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::StartDefeat(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::Companion:
		return CompanionLogic::StartDefeat(Runtime, Self);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::CheckRevival(Runtime, Self);
	default:
		return BattleUnitLogic::StartDefeat(Runtime, Self);
	}
}

void Behavior::BattleUnitTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
	default:
		return BattleUnitLogic::TakeDamage(Runtime, Self, Damage);
	}
}

void Behavior::BattleUnitUpdateActionState(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::UpdateActionState(Runtime, Self);
	case Kind::CurseHero:
		return CurseHeroLogic::UpdateActionState(Runtime, Self);
	default:
		return BattleUnitLogic::UpdateActionState(Runtime, Self);
	}
}

void Behavior::CombatAddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::AddEnemy(Runtime, Self, CombatActor);
	default:
		return CombatLogic::AddEnemy(Runtime, Self, CombatActor);
	}
}

void Behavior::CombatAwardDrops(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::AwardDrops(Runtime, Self, CombatActor);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::AwardDrops(Runtime, Self, CombatActor);
	default:
		return CombatLogic::AwardDrops(Runtime, Self, CombatActor);
	}
}

bool Behavior::CombatCanAct(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Movement:
		return MovementLogic::CanAct(Runtime, Self);
	default:
		return CombatLogic::CanAct(Runtime, Self);
	}
}

bool Behavior::CombatCanAwardDrops(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::CanAwardDrops(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CanAwardDrops(Runtime, Self);
	default:
		return CombatLogic::CanAwardDrops(Runtime, Self);
	}
}

bool Behavior::CombatCanTravelToRoom(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CanTravelToRoom(Runtime, Self, Index);
	default:
		return CombatLogic::CanTravelToRoom(Runtime, Self, Index);
	}
}

GameValue Behavior::CombatCreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue WorldX,
	GameValue WorldY,
	GameValue ActionIndex,
	GameValue Facing)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::CreateMapObject(
			Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
	case Kind::Movement:
		return MovementLogic::CreateAnimatedObject(
			Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CreateAnimatedObject(
			Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
	default:
		return CombatLogic::CreateAnimatedObject(
			Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
	}
}

GameValue Behavior::CombatCreateInterfaceImages(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::CreateHud(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CreateInterfaceImages(Runtime, Self);
	default:
		return CombatLogic::CreateInterfaceImages(Runtime, Self);
	}
}

GameValue Behavior::CombatCreateMapObject(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::CreateMap(Runtime, Self);
	case Kind::Movement:
		return MovementLogic::CreateMapObject(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CreateMapObject(Runtime, Self);
	default:
		return CombatLogic::CreateMapObject(Runtime, Self);
	}
}

GameValue Behavior::CombatCurrentEnemy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::CurrentEnemy(Runtime, Self);
	default:
		return CombatLogic::CurrentEnemy(Runtime, Self);
	}
}

void Behavior::CombatEnterRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::EnterRoom(Runtime, Self, RoomIndex);
	default:
		return CombatLogic::EnterRoom(Runtime, Self, RoomIndex);
	}
}

GameValue Behavior::CombatExitRoomIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::ExitRoomIndex(Runtime, Self);
	default:
		return CombatLogic::ExitRoomIndex(Runtime, Self);
	}
}

GameValue Behavior::CombatGetMenu(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::GetMenu(Runtime, Self);
	case Kind::Movement:
		return MovementLogic::GetMenu(Runtime, Self);
	default:
		return CombatLogic::GetMenu(Runtime, Self);
	}
}

bool Behavior::CombatHasRoomEvent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::HasRoomEvent(Runtime, Self);
	default:
		return CombatLogic::HasRoomEvent(Runtime, Self);
	}
}

bool Behavior::CombatIsRoomAvailable(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::IsRoomAvailable(Runtime, Self);
	default:
		return CombatLogic::IsRoomAvailable(Runtime, Self);
	}
}

bool Behavior::CombatIsRoomCleared(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::IsRoomCleared(Runtime, Self, Index);
	default:
		return CombatLogic::IsRoomCleared(Runtime, Self, Index);
	}
}

bool Behavior::CombatIsRoomKnown(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::IsCurrentRoom(Runtime, Self, RoomIndex);
	default:
		return CombatLogic::IsRoomKnown(Runtime, Self, RoomIndex);
	}
}

GameValue Behavior::CombatMapWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::WorldWidth(Runtime, Self);
	default:
		return CombatLogic::MapWidth(Runtime, Self);
	}
}

GameValue Behavior::CombatNextRoomIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::NextRoomIndex(Runtime, Self);
	default:
		return CombatLogic::NextRoomIndex(Runtime, Self);
	}
}

void Behavior::CombatOnActorChanged(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::ShowTarget(Runtime, Self, IncomingCombatActor);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnActorChanged(Runtime, Self, IncomingCombatActor);
	default:
		return CombatLogic::OnActorChanged(Runtime, Self, IncomingCombatActor);
	}
}

void Behavior::CombatOnActorRemoved(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::EnemyDefeated(Runtime, Self, IncomingCombatActor);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnActorRemoved(Runtime, Self, IncomingCombatActor);
	default:
		return CombatLogic::OnActorRemoved(Runtime, Self, IncomingCombatActor);
	}
}

void Behavior::CombatOnAreaResolved(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::LeaveTutorial(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnAreaResolved(Runtime, Self);
	default:
		return CombatLogic::OnAreaResolved(Runtime, Self);
	}
}

void Behavior::CombatOnCombatEntry(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnCombatEntry(Runtime, Self, IncomingCombatEntry);
	default:
		return CombatLogic::OnCombatEntry(Runtime, Self, IncomingCombatEntry);
	}
}

void Behavior::CombatOnCombatState(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnCombatState(Runtime, Self, IncomingCombatState);
	default:
		return CombatLogic::OnCombatState(Runtime, Self, IncomingCombatState);
	}
}

void Behavior::CombatOnEntryComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnEntryComplete(Runtime, Self, IncomingCombatEntry);
	default:
		return CombatLogic::OnEntryComplete(Runtime, Self, IncomingCombatEntry);
	}
}

void Behavior::CombatOnMapContact(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnMapContact(Runtime, Self, MapObject);
	default:
		return CombatLogic::OnMapContact(Runtime, Self, MapObject);
	}
}

void Behavior::CombatOnStateComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::OnStateComplete(Runtime, Self, IncomingCombatState);
	default:
		return CombatLogic::OnStateComplete(Runtime, Self, IncomingCombatState);
	}
}

void Behavior::CombatPositionObject(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue WorldX)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Movement:
		return MovementLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
	default:
		return CombatLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
	}
}

void Behavior::CombatRemoveBreakableReference(Engine& Runtime, GameValue Self, GameValue BreakableObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::RemoveBreakable(Runtime, Self, BreakableObject);
	default:
		return CombatLogic::RemoveBreakableReference(Runtime, Self, BreakableObject);
	}
}

void Behavior::CombatRemoveEnemyReference(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::RemoveEnemy(Runtime, Self, CombatActor);
	default:
		return CombatLogic::RemoveEnemyReference(Runtime, Self, CombatActor);
	}
}

GameValue Behavior::CombatRoomAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::GetRoomsAt(Runtime, Self, Index);
	default:
		return CombatLogic::RoomAt(Runtime, Self, Index);
	}
}

GameValue Behavior::CombatRoomCount(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::RoomCount(Runtime, Self);
	default:
		return CombatLogic::RoomCount(Runtime, Self);
	}
}

GameValue Behavior::CombatRoomDisplayValue(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::RoomDisplayValue(Runtime, Self, RoomIndex);
	default:
		return CombatLogic::RoomDisplayValue(Runtime, Self, RoomIndex);
	}
}

void Behavior::CombatSetMap(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CombatTutorial:
		return CombatTutorialLogic::InitializeMap(Runtime, Self, MapObject);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::LoadMapObject(Runtime, Self, MapObject);
	default:
		return CombatLogic::SetMap(Runtime, Self, MapObject);
	}
}

GameValue Behavior::CombatStageName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::StageName(Runtime, Self);
	case Kind::MovementTarget:
		return MovementTargetLogic::StageName(Runtime, Self);
	default:
		return CombatLogic::StageName(Runtime, Self);
	}
}

GameValue Behavior::CombatStartRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::StartRoom(Runtime, Self);
	default:
		return CombatLogic::StartRoom(Runtime, Self);
	}
}

GameValue Behavior::CompanionVerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
		return CompanionEffectLogic::VerticalRangeEnd(Runtime, Self);
	default:
		return CompanionLogic::VerticalRangeEnd(Runtime, Self);
	}
}

GameValue Behavior::CompanionVerticalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CompanionEffect:
		return CompanionEffectLogic::VerticalRangeStart(Runtime, Self);
	default:
		return CompanionLogic::VerticalRangeStart(Runtime, Self);
	}
}

void Behavior::DialoguePanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StoryDialogue:
		return StoryDialogueLogic::Cancel(Runtime, Self);
	default:
		return DialoguePanelLogic::Cancel(Runtime, Self);
	}
}

void Behavior::DialoguePanelConfirm(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::PortraitDialogue:
	case Kind::StoryDialogue:
		return PortraitDialogueLogic::Confirm(Runtime, Self);
	case Kind::SceneDialogue:
		return SceneDialogueLogic::Confirm(Runtime, Self);
	default:
		return DialoguePanelLogic::Confirm(Runtime, Self);
	}
}

void Behavior::EnemyActorUpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorFollower:
		return ActorFollowerLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::AttachedEnemy:
		return AttachedEnemyLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::DamageActor:
		return DamageActorLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::HitActor:
		return HitActorLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::MovingActor:
		return MovingActorLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::StatusActor:
		return StatusActorLogic::UpdateEnemyAction(Runtime, Self);
	case Kind::TrackingActor:
		return TrackingActorLogic::UpdateEnemyAction(Runtime, Self);
	default:
		return EnemyActorLogic::UpdateEnemyAction(Runtime, Self);
	}
}

GameValue Behavior::GameLoopCreatePauseOverlay(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::CreatePauseOverlay(Runtime, Self);
	default:
		return GameLoopLogic::CreatePauseOverlay(Runtime, Self);
	}
}

bool Behavior::GameLoopIsBack(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::IsBack(Runtime, Self, KeyCode);
	default:
		throw std::runtime_error("Invalid receiver type for GameLoopIsBack");
	}
}

bool Behavior::GameLoopIsConfirm(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::IsConfirm(Runtime, Self, KeyCode);
	default:
		throw std::runtime_error("Invalid receiver type for GameLoopIsConfirm");
	}
}

void Behavior::GameLoopOnShutdown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::OnShutdown(Runtime, Self);
	default:
		return GameLoopLogic::OnShutdown(Runtime, Self);
	}
}

void Behavior::GameLoopOnStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::OnStart(Runtime, Self);
	default:
		return GameLoopLogic::OnStart(Runtime, Self);
	}
}

void Behavior::GameLoopPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	default:
		return GameLoopLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	}
}

void Behavior::GameLoopPointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::PointerMove(Runtime, Self, PointerX, PointerY);
	default:
		return GameLoopLogic::PointerMove(Runtime, Self, PointerX, PointerY);
	}
}

void Behavior::GameLoopPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DynastyApp:
		return DynastyAppLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	default:
		return GameLoopLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	}
}

void Behavior::HeroActorDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	default:
		return HeroActorLogic::Draw2(Runtime, Self, DrawContext, RangeMath);
	}
}

GameValue Behavior::HeroActorEnergyInterval(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CurseHero:
		return CurseHeroLogic::EnergyInterval(Runtime, Self);
	default:
		return HeroActorLogic::EnergyInterval(Runtime, Self);
	}
}

void Behavior::HeroActorOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnDetach(Runtime, Self);
	default:
		return HeroActorLogic::OnDetach(Runtime, Self);
	}
}

void Behavior::HeroActorOnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::CurseHero:
		return CurseHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	case Kind::SkillHero:
		return SkillHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	default:
		return HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	}
}

GameValue Behavior::HeroActorRecoveryInterval(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CurseHero:
		return CurseHeroLogic::RecoveryInterval(Runtime, Self);
	default:
		return HeroActorLogic::RecoveryInterval(Runtime, Self);
	}
}

void Behavior::HeroActorSelectAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::SelectAction(Runtime, Self, ActionIndex);
	default:
		return HeroActorLogic::SelectAction(Runtime, Self, ActionIndex);
	}
}

GameValue Behavior::HeroActorSkillCooldown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::SkillCooldown(Runtime, Self);
	case Kind::CurseCaster:
		return CurseCasterLogic::SkillCooldown(Runtime, Self);
	case Kind::CurseHero:
		return CurseHeroLogic::SkillCooldown(Runtime, Self);
	case Kind::SkillHero:
		return SkillHeroLogic::SkillCooldown(Runtime, Self);
	default:
		return HeroActorLogic::SkillCooldown(Runtime, Self);
	}
}

void Behavior::HeroActorUpdateSkillCost(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::UpdateSkillCost(Runtime, Self);
	default:
		return HeroActorLogic::UpdateSkillCost(Runtime, Self);
	}
}

void Behavior::HeroPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::Draw(Runtime, Self, DrawContext, X, Y);
	case Kind::SkillPanel:
		return SkillPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	case Kind::StatsPanel:
		return StatsPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	default:
		return HeroPanelLogic::Draw2(Runtime, Self, DrawContext, X, Y);
	}
}

bool Behavior::HeroPanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
	case Kind::SkillPanel:
		return SkillPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::StatsPanel:
		return StatsPanelLogic::HandleKey(Runtime, Self, Button);
	default:
		return HeroPanelLogic::HandleKey(Runtime, Self, Button);
	}
}

GameValue Behavior::HeroPanelPanelImage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::PanelImage(Runtime, Self);
	case Kind::SkillPanel:
		return SkillPanelLogic::PanelImage(Runtime, Self);
	case Kind::StatsPanel:
		return StatsPanelLogic::PanelImage(Runtime, Self);
	default:
		return HeroPanelLogic::PanelImage(Runtime, Self);
	}
}

GameValue Behavior::InteractiveObjectCreateActorGroup(Engine& Runtime, GameValue Self, GameValue Capacity)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MapObject:
		return MapObjectLogic::CreateActorGroup(Runtime, Self, Capacity);
	default:
		return InteractiveObjectLogic::CreateActorGroup(Runtime, Self, Capacity);
	}
}

GameValue Behavior::InteractiveObjectCreateAnimatedObject(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue AnimatedObjectCode,
	GameValue SpawnX,
	GameValue Elevation,
	GameValue SpawnY,
	GameValue SpriteIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MapObject:
		return MapObjectLogic::CreateAnimatedObject(
			Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, SpawnY, SpriteIndex);
	default:
		return InteractiveObjectLogic::CreateAnimatedObject(
			Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, SpawnY, SpriteIndex);
	}
}

GameValue Behavior::InteractiveObjectCreateCollisionBounds(
	Engine& Runtime, GameValue Self, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MapObject:
		return MapObjectLogic::CreateCollisionBounds(Runtime, Self, Radius, Text, Enabled, CollisionBoundsData);
	default:
		return InteractiveObjectLogic::CreateCollisionBounds(Runtime, Self, Radius, Text, Enabled, CollisionBoundsData);
	}
}

void Behavior::InteractiveObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MapObject:
		return MapObjectLogic::OnAttach(Runtime, Self);
	default:
		return InteractiveObjectLogic::OnAttach(Runtime, Self);
	}
}

void Behavior::InteractiveObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MapObject:
		return MapObjectLogic::OnDetach(Runtime, Self);
	default:
		return InteractiveObjectLogic::OnDetach(Runtime, Self);
	}
}

void Behavior::InterfaceImagesDraw3(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::InventoryImages:
		return InventoryImagesLogic::Draw(Runtime, Self, Context);
	default:
		return InterfaceImagesLogic::Draw3(Runtime, Self, Context);
	}
}

void Behavior::InterfaceImagesRefresh(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::InventoryImages:
		return InventoryImagesLogic::Refresh(Runtime, Self);
	default:
		return InterfaceImagesLogic::Refresh(Runtime, Self);
	}
}

void Behavior::InterfaceImagesReleaseImages(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::InventoryImages:
		return InventoryImagesLogic::ReleaseImages(Runtime, Self);
	default:
		return InterfaceImagesLogic::ReleaseImages(Runtime, Self);
	}
}

void Behavior::ItemApplyBonuses(Engine& Runtime, GameValue Self, GameValue ApplyBonusesData)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::ApplyBonuses(Runtime, Self, ApplyBonusesData);
	default:
		return ItemLogic::ApplyBonuses(Runtime, Self, ApplyBonusesData);
	}
}

GameValue Behavior::ItemAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::AttackPower(Runtime, Self);
	default:
		return ItemLogic::AttackPower(Runtime, Self);
	}
}

GameValue Behavior::ItemBasePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::BasePrice(Runtime, Self);
	case Kind::Equipment:
		return EquipmentLogic::BasePrice(Runtime, Self);
	default:
		return ItemLogic::BasePrice(Runtime, Self);
	}
}

bool Behavior::ItemCanEquip(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::IsBelowUpgradeLimit(Runtime, Self);
	default:
		return ItemLogic::CanEquip(Runtime, Self);
	}
}

bool Behavior::ItemCanUpgrade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::CanUpgrade(Runtime, Self);
	default:
		return ItemLogic::CanUpgrade(Runtime, Self);
	}
}

GameValue Behavior::ItemClassMask(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::ClassMask(Runtime, Self);
	default:
		return ItemLogic::ClassMask(Runtime, Self);
	}
}

void Behavior::ItemCopyFrom(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::CopyFrom(Runtime, Self, Item);
	default:
		return ItemLogic::CopyFrom(Runtime, Self, Item);
	}
}

void Behavior::ItemCopyTo(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::CopyTo(Runtime, Self, Item);
	default:
		return ItemLogic::CopyTo(Runtime, Self, Item);
	}
}

GameValue Behavior::ItemCreateMessagePanel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::CreateMessagePanel(Runtime, Self);
	case Kind::Equipment:
		return EquipmentLogic::CreateMessagePanel(Runtime, Self);
	default:
		return ItemLogic::CreateMessagePanel(Runtime, Self);
	}
}

GameValue Behavior::ItemDefensePower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::DefensePower(Runtime, Self);
	default:
		return ItemLogic::DefensePower(Runtime, Self);
	}
}

GameValue Behavior::ItemDisplayName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::DisplayName(Runtime, Self);
	case Kind::Equipment:
		return EquipmentLogic::DisplayName(Runtime, Self);
	default:
		return ItemLogic::DisplayName(Runtime, Self);
	}
}

void Behavior::ItemDraw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Draw(Runtime, Self, Context, X, Y, DrawIndex);
	default:
		return ItemLogic::Draw(Runtime, Self, Context, X, Y, DrawIndex);
	}
}

void Behavior::ItemDraw2(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::Draw(Runtime, Self, DrawContext, X, Y, DrawMode);
	case Kind::Equipment:
		return EquipmentLogic::Draw2(Runtime, Self, DrawContext, X, Y, DrawMode);
	default:
		return ItemLogic::Draw2(Runtime, Self, DrawContext, X, Y, DrawMode);
	}
}

void Behavior::ItemDraw3(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Draw3(Runtime, Self, DrawContext, X, Y, DrawMode);
	default:
		return ItemLogic::Draw3(Runtime, Self, DrawContext, X, Y, DrawMode);
	}
}

void Behavior::ItemDraw4(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::Draw2(Runtime, Self, Context, X, Y, DrawMode);
	case Kind::Equipment:
		return EquipmentLogic::Draw4(Runtime, Self, Context, X, Y, DrawMode);
	default:
		return ItemLogic::Draw4(Runtime, Self, Context, X, Y, DrawMode);
	}
}

void Behavior::ItemDraw5(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue Draw5Index, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Draw5(Runtime, Self, Context, Draw5Index, Y, DrawMode);
	default:
		return ItemLogic::Draw5(Runtime, Self, Context, Draw5Index, Y, DrawMode);
	}
}

void Behavior::ItemDraw6(Engine& Runtime,
	GameValue Self,
	GameValue DrawContext,
	GameValue Draw6Index,
	GameValue IncomingUnused,
	GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Draw6(Runtime, Self, DrawContext, Draw6Index, IncomingUnused, DrawMode);
	default:
		return ItemLogic::Draw6(Runtime, Self, DrawContext, Draw6Index, IncomingUnused, DrawMode);
	}
}

GameValue Behavior::ItemItemName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Consumable:
		return ConsumableLogic::ItemName(Runtime, Self);
	case Kind::Equipment:
		return EquipmentLogic::ItemName(Runtime, Self);
	default:
		return ItemLogic::ItemName(Runtime, Self);
	}
}

GameValue Behavior::ItemItemType(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::ItemType(Runtime, Self);
	default:
		return ItemLogic::ItemType(Runtime, Self);
	}
}

GameValue Behavior::ItemLevelDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::LevelDescription(Runtime, Self);
	default:
		return ItemLogic::LevelDescription(Runtime, Self);
	}
}

bool Behavior::ItemMatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::MatchesClass(Runtime, Self, ClassIndex);
	default:
		return ItemLogic::MatchesClass(Runtime, Self, ClassIndex);
	}
}

bool Behavior::ItemMeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::MeetsLevelRequirement(Runtime, Self, Level);
	default:
		return ItemLogic::MeetsLevelRequirement(Runtime, Self, Level);
	}
}

GameValue Behavior::ItemModifierAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::ModifierAt(Runtime, Self, Index);
	default:
		return ItemLogic::ModifierAt(Runtime, Self, Index);
	}
}

GameValue Behavior::ItemModifierCount(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::ModifierCount(Runtime, Self);
	default:
		return ItemLogic::ModifierCount(Runtime, Self);
	}
}

GameValue Behavior::ItemNameColor(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::NameColor(Runtime, Self);
	default:
		return ItemLogic::NameColor(Runtime, Self);
	}
}

GameValue Behavior::ItemNameColorCode(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::NameColorCode(Runtime, Self);
	default:
		return ItemLogic::NameColorCode(Runtime, Self);
	}
}

void Behavior::ItemPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentPanel:
		return EquipmentPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	case Kind::FusionPanel:
		return FusionPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	case Kind::PricePanel:
		return PricePanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	case Kind::TradePanel:
		return TradePanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
	default:
		return ItemPanelLogic::Draw2(Runtime, Self, DrawContext, X, Y);
	}
}

GameValue Behavior::ItemPurchasePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::PurchasePrice(Runtime, Self);
	default:
		return ItemLogic::PurchasePrice(Runtime, Self);
	}
}

GameValue Behavior::ItemQualityRank(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::QualityRank(Runtime, Self);
	default:
		return ItemLogic::QualityRank(Runtime, Self);
	}
}

GameValue Behavior::ItemRequiredLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::RequiredLevel(Runtime, Self);
	default:
		return ItemLogic::RequiredLevel(Runtime, Self);
	}
}

void Behavior::ItemRollAttributes(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::RollAttributes(Runtime, Self);
	default:
		return ItemLogic::RollAttributes(Runtime, Self);
	}
}

void Behavior::ItemRollModifiers(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::RollModifiers(Runtime, Self);
	default:
		return ItemLogic::RollModifiers(Runtime, Self);
	}
}

GameValue Behavior::ItemSellPrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::SellPrice(Runtime, Self);
	default:
		return ItemLogic::SellPrice(Runtime, Self);
	}
}

GameValue Behavior::ItemSkillIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::SkillIndex(Runtime, Self);
	default:
		return ItemLogic::SkillIndex(Runtime, Self);
	}
}

GameValue Behavior::ItemSlot(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Slot(Runtime, Self);
	default:
		return ItemLogic::Slot(Runtime, Self);
	}
}

GameValue Behavior::ItemStatDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::StatDescription(Runtime, Self);
	default:
		return ItemLogic::StatDescription(Runtime, Self);
	}
}

void Behavior::ItemSwapWith(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::SwapWith(Runtime, Self, Item);
	default:
		return ItemLogic::SwapWith(Runtime, Self, Item);
	}
}

GameValue Behavior::ItemTypeDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::TypeDescription(Runtime, Self);
	default:
		return ItemLogic::TypeDescription(Runtime, Self);
	}
}

GameValue Behavior::ItemTypeName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::TypeName(Runtime, Self);
	default:
		return ItemLogic::TypeName(Runtime, Self);
	}
}

void Behavior::ItemUpgrade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::Upgrade(Runtime, Self);
	default:
		return ItemLogic::Upgrade(Runtime, Self);
	}
}

GameValue Behavior::ItemUpgradePercent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::UpgradePercent(Runtime, Self);
	default:
		return ItemLogic::UpgradePercent(Runtime, Self);
	}
}

GameValue Behavior::ItemUpgradePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::UpgradePrice(Runtime, Self);
	default:
		return ItemLogic::UpgradePrice(Runtime, Self);
	}
}

void Behavior::ItemUpgradeToLimit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::UpgradeToLimit(Runtime, Self);
	default:
		return ItemLogic::UpgradeToLimit(Runtime, Self);
	}
}

void Behavior::ItemWriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Equipment:
		return EquipmentLogic::WriteRecord(Runtime, Self, DataOutputStream);
	default:
		return ItemLogic::WriteRecord(Runtime, Self, DataOutputStream);
	}
}

void Behavior::LabelRowDraw(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue DrawIndex, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CaptionRow:
		return CaptionRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::ColoredRow:
		return ColoredRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::FontRow:
		return FontRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::FractionRow:
		return FractionRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::HighlightRow:
		return HighlightRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::IconRow:
		return IconRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::RichTextRow:
		return RichTextRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::SkillRow:
		return SkillRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::StyledRow:
		return StyledRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::TextRow:
		return TextRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	case Kind::ValueRow:
		return ValueRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	default:
		return LabelRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
	}
}

GameValue Behavior::LabelRowMeasureHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CaptionRow:
		return CaptionRowLogic::MeasureHeight(Runtime, Self);
	case Kind::ColoredRow:
		return ColoredRowLogic::MeasureHeight(Runtime, Self);
	case Kind::FontRow:
		return FontRowLogic::MeasureHeight(Runtime, Self);
	case Kind::FractionRow:
		return FractionRowLogic::MeasureHeight(Runtime, Self);
	case Kind::HighlightRow:
		return HighlightRowLogic::MeasureHeight(Runtime, Self);
	case Kind::IconRow:
		return IconRowLogic::MeasureHeight(Runtime, Self);
	case Kind::RichTextRow:
		return RichTextRowLogic::MeasureHeight(Runtime, Self);
	case Kind::SkillRow:
		return SkillRowLogic::MeasureHeight(Runtime, Self);
	case Kind::StyledRow:
		return StyledRowLogic::MeasureHeight(Runtime, Self);
	case Kind::TextRow:
		return TextRowLogic::MeasureHeight(Runtime, Self);
	case Kind::ValueRow:
		return ValueRowLogic::MeasureHeight(Runtime, Self);
	default:
		return LabelRowLogic::MeasureHeight(Runtime, Self);
	}
}

GameValue Behavior::LabelRowMeasureWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CaptionRow:
		return CaptionRowLogic::MeasureWidth(Runtime, Self);
	case Kind::FontRow:
		return FontRowLogic::MeasureWidth(Runtime, Self);
	case Kind::StyledRow:
		return StyledRowLogic::MeasureWidth(Runtime, Self);
	case Kind::TextRow:
		return TextRowLogic::MeasureWidth(Runtime, Self);
	case Kind::ValueRow:
		return ValueRowLogic::MeasureWidth(Runtime, Self);
	default:
		return LabelRowLogic::MeasureWidth(Runtime, Self);
	}
}

void Behavior::MiniMapPanelDraw2(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::FastTravelPanel:
		return FastTravelPanelLogic::Draw(Runtime, Self, Context);
	default:
		return MiniMapPanelLogic::Draw2(Runtime, Self, Context);
	}
}

GameValue Behavior::MovementTargetActorChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::ActorChance(Runtime, Self);
	default:
		return MovementTargetLogic::ActorChance(Runtime, Self);
	}
}

bool Behavior::MovementTargetCanGrantRewards(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::CanGrantRewards(Runtime, Self);
	default:
		return MovementTargetLogic::CanGrantRewards(Runtime, Self);
	}
}

bool Behavior::MovementTargetCanUseSkill(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::CanUseSkill(Runtime, Self);
	default:
		return MovementTargetLogic::CanUseSkill(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetFinalRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::FinalRoom(Runtime, Self);
	default:
		return MovementTargetLogic::FinalRoom(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetInitialRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::InitialRoom(Runtime, Self);
	default:
		return MovementTargetLogic::InitialRoom(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetNextEnemyType(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::NextEnemyType(Runtime, Self);
	default:
		return MovementTargetLogic::NextEnemyType(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::ReadRoomValues(Runtime, Self, RoomIndex);
	default:
		return MovementTargetLogic::ReadRoomValues(Runtime, Self, RoomIndex);
	}
}

GameValue Behavior::MovementTargetRoomParameter(Engine& Runtime, GameValue Self, GameValue ParameterIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::RoomParameter(Runtime, Self, ParameterIndex);
	default:
		return MovementTargetLogic::RoomParameter(Runtime, Self, ParameterIndex);
	}
}

GameValue Behavior::MovementTargetStageMaximumLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::StageMaximumLevel(Runtime, Self);
	default:
		return MovementTargetLogic::StageMaximumLevel(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetStageMinimumLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::StageMinimumLevel(Runtime, Self);
	default:
		return MovementTargetLogic::StageMinimumLevel(Runtime, Self);
	}
}

GameValue Behavior::MovementTargetStageVariant(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::StageVariant(Runtime, Self);
	default:
		return MovementTargetLogic::StageVariant(Runtime, Self);
	}
}

void Behavior::MovementTargetUpdateRewards(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Campaign:
		return CampaignLogic::CreateVictoryPanel(Runtime, Self);
	default:
		return MovementTargetLogic::UpdateRewards(Runtime, Self);
	}
}

void Behavior::OptionPanelActivateChoice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::ActivateChoice(Runtime, Self);
	default:
		return OptionPanelLogic::ActivateChoice(Runtime, Self);
	}
}

void Behavior::OptionPanelHandleAction(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DifficultyPicker:
		return DifficultyPickerLogic::HandleAction(Runtime, Self);
	case Kind::FusionOptions:
		return FusionOptionsLogic::HandleAction(Runtime, Self);
	case Kind::GameMenu:
		return GameMenuLogic::HandleAction(Runtime, Self);
	case Kind::InventoryActions:
		return InventoryActionsLogic::HandleItemAction(Runtime, Self);
	case Kind::ShortcutPicker:
		return ShortcutPickerLogic::HandleAction(Runtime, Self);
	case Kind::SkillActions:
		return SkillActionsLogic::HandleAction(Runtime, Self);
	case Kind::TownActions:
		return TownActionsLogic::HandleAction(Runtime, Self);
	case Kind::UpgradeOptions:
		return UpgradeOptionsLogic::HandleUpgradeAction(Runtime, Self);
	default:
		return OptionPanelLogic::HandleAction(Runtime, Self);
	}
}

void Behavior::OverlayDraw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HudPainter:
		return HudPainterLogic::Draw(Runtime, Self, DrawContext);
	case Kind::ActionPanel:
	case Kind::DialoguePanel:
	case Kind::FastTravelPanel:
	case Kind::StatsPanel:
	case Kind::SlotAction:
	case Kind::TransitionAction:
	case Kind::OptionPanel:
	case Kind::ClassHelp:
	case Kind::RewardDialog:
	case Kind::AboutPanel:
	case Kind::PricePanel:
	case Kind::VolumePanel:
	case Kind::HeroPicker:
	case Kind::SellAction:
	case Kind::UpgradeOptions:
	case Kind::LoadSlotPanel:
	case Kind::ExitAction:
	case Kind::MessagePanel:
	case Kind::BattlefieldPicker:
	case Kind::BuyAction:
	case Kind::SlotPanel:
	case Kind::FusionPanel:
	case Kind::SelectionPanel:
	case Kind::EquipmentPanel:
	case Kind::SaveAction:
	case Kind::MiniMapPanel:
	case Kind::HeroPanel:
	case Kind::ConfirmRewardAction:
	case Kind::DifficultyPicker:
	case Kind::PortraitDialogue:
	case Kind::TextPanel:
	case Kind::TravelAction:
	case Kind::FusionOptions:
	case Kind::SceneDialogue:
	case Kind::TradePanel:
	case Kind::StagePicker:
	case Kind::HelpPanel:
	case Kind::GameMenu:
	case Kind::ImagePanel:
	case Kind::UpgradeReward:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::LevelWarning:
	case Kind::EquipmentPreview:
	case Kind::InventoryActions:
	case Kind::CreateSlotPanel:
	case Kind::ItemPanel:
	case Kind::StoryDialogue:
	case Kind::TownActions:
	case Kind::Notification:
	case Kind::UpgradeAction:
	case Kind::SkillPanel:
	case Kind::QuantityPanel:
	case Kind::Panel:
	case Kind::QuestPanel:
	case Kind::VictoryPanel:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return PanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StageEntryScene:
	case Kind::MovementTarget:
	case Kind::WorldMapScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::StorySlides:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::LogoScene:
	case Kind::MissionScene:
	case Kind::PanelStack:
	case Kind::Scene:
	case Kind::Campaign:
	case Kind::Combat:
		return PanelStackLogic::Draw(Runtime, Self, DrawContext);
	case Kind::SceneTransition:
		return SceneTransitionLogic::Draw(Runtime, Self, DrawContext);
	case Kind::SoundPrompt:
		return SoundPromptLogic::Draw(Runtime, Self, DrawContext);
	default:
		throw std::runtime_error("Invalid receiver type for OverlayDraw");
	}
}

bool Behavior::OverlayHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::ActionPanel:
	case Kind::SlotAction:
	case Kind::TransitionAction:
	case Kind::SellAction:
	case Kind::ExitAction:
	case Kind::MessagePanel:
	case Kind::BuyAction:
	case Kind::SaveAction:
	case Kind::ConfirmRewardAction:
	case Kind::TravelAction:
	case Kind::Notification:
	case Kind::UpgradeAction:
	case Kind::QuantityPanel:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return ActionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::BattlefieldPicker:
		return BattlefieldPickerLogic::HandleKey(Runtime, Self, Button);
	case Kind::ClassHelp:
		return ClassHelpLogic::HandleKey(Runtime, Self, Button);
	case Kind::Combat:
		return CombatLogic::HandleKey(Runtime, Self, Button);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::HandleKey(Runtime, Self, Button);
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
	case Kind::StoryDialogue:
		return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::EquipmentPanel:
		return EquipmentPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
	case Kind::FastTravelPanel:
		return FastTravelPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::FusionPanel:
		return FusionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HelpPanel:
		return HelpPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HeroPanel:
		return HeroPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HudPainter:
		return HudPainterLogic::HandleKey(Runtime, Self, Button);
	case Kind::ImagePanel:
		return ImagePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::LevelWarning:
		return LevelWarningLogic::HandleKey(Runtime, Self, Button);
	case Kind::LogoScene:
		return LogoSceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::MiniMapPanel:
		return MiniMapPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::Movement:
		return MovementLogic::HandleKey(Runtime, Self, Button);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::HandleKey(Runtime, Self, Button);
	case Kind::OptionPanel:
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return OptionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::TextPanel:
	case Kind::ItemPanel:
	case Kind::PanelStack:
	case Kind::Scene:
	case Kind::Panel:
	case Kind::VictoryPanel:
		return PanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::PricePanel:
		return PricePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::QuestPanel:
		return QuestPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::RewardDialog:
	case Kind::UpgradeReward:
		return RewardDialogLogic::HandleInput(Runtime, Self, Button);
	case Kind::SceneTransition:
		return SceneTransitionLogic::HandleKey(Runtime, Self, Button);
	case Kind::SkillPanel:
		return SkillPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HeroPicker:
	case Kind::LoadSlotPanel:
	case Kind::SlotPanel:
	case Kind::CreateSlotPanel:
		return SlotPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::SoundPrompt:
		return SoundPromptLogic::HandleKey(Runtime, Self, Button);
	case Kind::StagePicker:
		return StagePickerLogic::HandleKey(Runtime, Self, Button);
	case Kind::StatsPanel:
		return StatsPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::StorySlides:
		return StorySlidesLogic::HandleKey(Runtime, Self, Button);
	case Kind::TitleScene:
		return TitleSceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::TradePanel:
		return TradePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::VolumePanel:
		return VolumePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::HandleKey(Runtime, Self, Button);
	default:
		throw std::runtime_error("Invalid receiver type for OverlayHandleKey");
	}
}

bool Behavior::OverlayPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::BattlefieldPicker:
		return BattlefieldPickerLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::EquipmentPanel:
		return EquipmentPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::HeroPanel:
		return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::HudPainter:
		return HudPainterLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::FusionPanel:
	case Kind::TradePanel:
	case Kind::ItemPanel:
		return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::MessagePanel:
		return MessagePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::ActionPanel:
	case Kind::StageEntryScene:
	case Kind::DialoguePanel:
	case Kind::FastTravelPanel:
	case Kind::SlotAction:
	case Kind::TransitionAction:
	case Kind::OptionPanel:
	case Kind::ClassHelp:
	case Kind::RewardDialog:
	case Kind::VolumePanel:
	case Kind::HeroPicker:
	case Kind::SellAction:
	case Kind::LoadSlotPanel:
	case Kind::ExitAction:
	case Kind::BuyAction:
	case Kind::SlotPanel:
	case Kind::StoryScene:
	case Kind::StorySlides:
	case Kind::SaveAction:
	case Kind::MiniMapPanel:
	case Kind::ConfirmRewardAction:
	case Kind::PortraitDialogue:
	case Kind::TextPanel:
	case Kind::TravelAction:
	case Kind::SceneDialogue:
	case Kind::StagePicker:
	case Kind::NextScene:
	case Kind::HelpPanel:
	case Kind::ImagePanel:
	case Kind::UpgradeReward:
	case Kind::LevelWarning:
	case Kind::TravelScene:
	case Kind::CreateSlotPanel:
	case Kind::StoryDialogue:
	case Kind::Notification:
	case Kind::LogoScene:
	case Kind::UpgradeAction:
	case Kind::MissionScene:
	case Kind::PanelStack:
	case Kind::QuantityPanel:
	case Kind::Scene:
	case Kind::Panel:
	case Kind::QuestPanel:
	case Kind::VictoryPanel:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::PricePanel:
		return PricePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::SceneTransition:
		return SceneTransitionLogic::HandlePointer(Runtime, Self, PointerX, PointerY);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::SkillPanel:
		return SkillPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::SoundPrompt:
		return SoundPromptLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::StatsPanel:
		return StatsPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::TitleScene:
		return TitleSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	default:
		throw std::runtime_error("Invalid receiver type for OverlayPointerDown");
	}
}

void Behavior::OverlayTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
	case Kind::StoryDialogue:
		return DialoguePanelLogic::Tick(Runtime, Self);
	case Kind::HudPainter:
		return HudPainterLogic::Tick(Runtime, Self);
	case Kind::LogoScene:
		return LogoSceneLogic::Tick(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::Tick(Runtime, Self);
	case Kind::ActionPanel:
	case Kind::FastTravelPanel:
	case Kind::StatsPanel:
	case Kind::SlotAction:
	case Kind::TransitionAction:
	case Kind::OptionPanel:
	case Kind::ClassHelp:
	case Kind::RewardDialog:
	case Kind::AboutPanel:
	case Kind::PricePanel:
	case Kind::VolumePanel:
	case Kind::SellAction:
	case Kind::ExitAction:
	case Kind::MessagePanel:
	case Kind::BattlefieldPicker:
	case Kind::BuyAction:
	case Kind::FusionPanel:
	case Kind::EquipmentPanel:
	case Kind::SaveAction:
	case Kind::MiniMapPanel:
	case Kind::HeroPanel:
	case Kind::ConfirmRewardAction:
	case Kind::SoundPrompt:
	case Kind::TravelAction:
	case Kind::TradePanel:
	case Kind::StagePicker:
	case Kind::HelpPanel:
	case Kind::ImagePanel:
	case Kind::UpgradeReward:
	case Kind::LevelWarning:
	case Kind::EquipmentPreview:
	case Kind::ItemPanel:
	case Kind::Notification:
	case Kind::UpgradeAction:
	case Kind::SkillPanel:
	case Kind::QuantityPanel:
	case Kind::Panel:
	case Kind::QuestPanel:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return PanelLogic::Tick(Runtime, Self);
	case Kind::PanelStack:
		return PanelStackLogic::Tick(Runtime, Self);
	case Kind::StageEntryScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::MissionScene:
	case Kind::Scene:
	case Kind::Combat:
		return SceneLogic::Tick(Runtime, Self);
	case Kind::SceneTransition:
		return SceneTransitionLogic::Tick(Runtime, Self);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::Tick(Runtime, Self);
	case Kind::HeroPicker:
	case Kind::LoadSlotPanel:
	case Kind::SlotPanel:
	case Kind::CreateSlotPanel:
		return SlotPanelLogic::Tick(Runtime, Self);
	case Kind::StorySlides:
		return StorySlidesLogic::Tick(Runtime, Self);
	case Kind::TextPanel:
		return TextPanelLogic::Tick(Runtime, Self);
	case Kind::VictoryPanel:
		return VictoryPanelLogic::Tick(Runtime, Self);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::Tick(Runtime, Self);
	default:
		throw std::runtime_error("Invalid receiver type for OverlayTick");
	}
}

void Behavior::PanelClose(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::MovementTarget:
	case Kind::WorldMapScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::StorySlides:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::LogoScene:
	case Kind::MissionScene:
	case Kind::Scene:
	case Kind::Campaign:
	case Kind::Combat:
		return SceneLogic::ReleaseBuffers(Runtime, Self);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::Close(Runtime, Self);
	default:
		return PanelLogic::Close(Runtime, Self);
	}
}

void Behavior::PanelDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::MovementTarget:
	case Kind::WorldMapScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::StorySlides:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::LogoScene:
	case Kind::MissionScene:
	case Kind::PanelStack:
	case Kind::Scene:
	case Kind::Campaign:
	case Kind::Combat:
		return PanelStackLogic::Draw(Runtime, Self, Context);
	case Kind::SoundPrompt:
		return SoundPromptLogic::Draw(Runtime, Self, Context);
	default:
		return PanelLogic::Draw(Runtime, Self, Context);
	}
}

void Behavior::PanelDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::BattlefieldPicker:
		return BattlefieldPickerLogic::Draw(Runtime, Self, DrawContext);
	case Kind::SlotAction:
	case Kind::ExitAction:
	case Kind::SaveAction:
	case Kind::ConfirmRewardAction:
	case Kind::TravelAction:
	case Kind::Notification:
	case Kind::UpgradeAction:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
	case Kind::ClassHelp:
		return ClassHelpLogic::Draw(Runtime, Self, DrawContext);
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::DrawContent(Runtime, Self, DrawContext);
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
	case Kind::StoryDialogue:
		return DialoguePanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::HelpPanel:
		return HelpPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StatsPanel:
	case Kind::HeroPanel:
	case Kind::EquipmentPreview:
	case Kind::SkillPanel:
		return HeroPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::ImagePanel:
		return ImagePanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::PricePanel:
	case Kind::FusionPanel:
	case Kind::EquipmentPanel:
	case Kind::TradePanel:
	case Kind::ItemPanel:
		return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::LevelWarning:
		return LevelWarningLogic::Draw(Runtime, Self, DrawContext);
	case Kind::LogoScene:
		return LogoSceneLogic::Draw(Runtime, Self, DrawContext);
	case Kind::MessagePanel:
		return MessagePanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::FastTravelPanel:
	case Kind::MiniMapPanel:
		return MiniMapPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::OptionPanel:
		return OptionPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::TransitionAction:
	case Kind::SellAction:
	case Kind::BuyAction:
	case Kind::QuantityPanel:
		return QuantityPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::QuestPanel:
		return QuestPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::RewardDialog:
	case Kind::UpgradeReward:
		return RewardDialogLogic::Draw(Runtime, Self, DrawContext);
	case Kind::Scene:
		return SceneLogic::Draw(Runtime, Self, DrawContext);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::HeroPicker:
	case Kind::LoadSlotPanel:
	case Kind::SlotPanel:
	case Kind::CreateSlotPanel:
		return SlotPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StagePicker:
		return StagePickerLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
	case Kind::StorySlides:
		return StorySlidesLogic::Draw(Runtime, Self, DrawContext);
	case Kind::TextPanel:
		return TextPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::TitleScene:
		return TitleSceneLogic::Draw(Runtime, Self, DrawContext);
	case Kind::VictoryPanel:
		return VictoryPanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::VolumePanel:
		return VolumePanelLogic::Draw(Runtime, Self, DrawContext);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::Draw(Runtime, Self, DrawContext);
	default:
		return PanelLogic::DrawContent(Runtime, Self, DrawContext);
	}
}

GameValue Behavior::PanelEventsLabels(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::OfflineRequest:
	case Kind::OfflineService:
		return OfflineRequestLogic::UnavailableList(Runtime, Self);
	default:
		throw std::runtime_error("Invalid receiver type for PanelEventsLabels");
	}
}

bool Behavior::PanelHandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::MovementTarget:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::FastTravelPanel:
		return FastTravelPanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::HelpPanel:
		return HelpPanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::MessagePanel:
		return MessagePanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::MiniMapPanel:
		return MiniMapPanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::TransitionAction:
	case Kind::SellAction:
	case Kind::BuyAction:
	case Kind::QuantityPanel:
		return QuantityPanelLogic::HandleHeldKey(Runtime, Self, Button);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::HandleHeldKey(Runtime, Self, Button);
	default:
		return PanelLogic::HandleHeldKey(Runtime, Self, Button);
	}
}

bool Behavior::PanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::ActionPanel:
	case Kind::SlotAction:
	case Kind::TransitionAction:
	case Kind::SellAction:
	case Kind::ExitAction:
	case Kind::MessagePanel:
	case Kind::BuyAction:
	case Kind::SaveAction:
	case Kind::ConfirmRewardAction:
	case Kind::TravelAction:
	case Kind::Notification:
	case Kind::UpgradeAction:
	case Kind::QuantityPanel:
	case Kind::StoryAction:
	case Kind::ChoiceAction:
		return ActionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::BattlefieldPicker:
		return BattlefieldPickerLogic::HandleKey(Runtime, Self, Button);
	case Kind::ClassHelp:
		return ClassHelpLogic::HandleKey(Runtime, Self, Button);
	case Kind::Combat:
		return CombatLogic::HandleKey(Runtime, Self, Button);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::HandleKey(Runtime, Self, Button);
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
	case Kind::StoryDialogue:
		return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::EquipmentPanel:
		return EquipmentPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
	case Kind::FastTravelPanel:
		return FastTravelPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::FusionPanel:
		return FusionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HelpPanel:
		return HelpPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HeroPanel:
		return HeroPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::ImagePanel:
		return ImagePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::LevelWarning:
		return LevelWarningLogic::HandleKey(Runtime, Self, Button);
	case Kind::LogoScene:
		return LogoSceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::MiniMapPanel:
		return MiniMapPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::Movement:
		return MovementLogic::HandleKey(Runtime, Self, Button);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::HandleKey(Runtime, Self, Button);
	case Kind::OptionPanel:
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return OptionPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::PricePanel:
		return PricePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::QuestPanel:
		return QuestPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::RewardDialog:
	case Kind::UpgradeReward:
		return RewardDialogLogic::HandleInput(Runtime, Self, Button);
	case Kind::SkillPanel:
		return SkillPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::HeroPicker:
	case Kind::LoadSlotPanel:
	case Kind::SlotPanel:
	case Kind::CreateSlotPanel:
		return SlotPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::SoundPrompt:
		return SoundPromptLogic::HandleKey(Runtime, Self, Button);
	case Kind::StagePicker:
		return StagePickerLogic::HandleKey(Runtime, Self, Button);
	case Kind::StatsPanel:
		return StatsPanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::StorySlides:
		return StorySlidesLogic::HandleKey(Runtime, Self, Button);
	case Kind::TitleScene:
		return TitleSceneLogic::HandleKey(Runtime, Self, Button);
	case Kind::TradePanel:
		return TradePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::VolumePanel:
		return VolumePanelLogic::HandleKey(Runtime, Self, Button);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::HandleKey(Runtime, Self, Button);
	default:
		return PanelLogic::HandleKey(Runtime, Self, Button);
	}
}

void Behavior::PanelOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::OnDetach(Runtime, Self);
	case Kind::StagePicker:
		return StagePickerLogic::OnDetach(Runtime, Self);
	case Kind::StatsPanel:
		return StatsPanelLogic::OnDetach(Runtime, Self);
	case Kind::StoryAction:
		return StoryActionLogic::OnDetach(Runtime, Self);
	case Kind::TradePanel:
		return TradePanelLogic::OnDetach(Runtime, Self);
	default:
		return PanelLogic::OnDetach(Runtime, Self);
	}
}

bool Behavior::PanelPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AboutPanel:
		return AboutPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::BattlefieldPicker:
		return BattlefieldPickerLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::EquipmentPanel:
		return EquipmentPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::EquipmentPreview:
		return EquipmentPreviewLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::HeroPanel:
		return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::FusionPanel:
	case Kind::TradePanel:
	case Kind::ItemPanel:
		return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::MessagePanel:
		return MessagePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::PricePanel:
		return PricePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::SkillPanel:
		return SkillPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::SoundPrompt:
		return SoundPromptLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::StatsPanel:
		return StatsPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::TitleScene:
		return TitleSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	default:
		return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	}
}

bool Behavior::PanelPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	case Kind::TitleScene:
		return TitleSceneLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	default:
		return PanelLogic::PointerUp(Runtime, Self, PointerX, PointerY);
	}
}

void Behavior::PanelSetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::MovementTarget:
	case Kind::WorldMapScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::StorySlides:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::LogoScene:
	case Kind::MissionScene:
	case Kind::Scene:
	case Kind::Campaign:
	case Kind::Combat:
		return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	default:
		return PanelLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
	}
}

void Behavior::PanelStackOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::OnTick(Runtime, Self);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::UpdateLesson(Runtime, Self);
	case Kind::WorldMapScene:
	case Kind::StorySlides:
	case Kind::LogoScene:
	case Kind::Scene:
		return SceneLogic::OnTick(Runtime, Self);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::OnTick(Runtime, Self);
	case Kind::TitleScene:
		return TitleSceneLogic::OnTick(Runtime, Self);
	default:
		return PanelStackLogic::OnTick(Runtime, Self);
	}
}

void Behavior::PanelTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::DialoguePanel:
	case Kind::PortraitDialogue:
	case Kind::SceneDialogue:
	case Kind::StoryDialogue:
		return DialoguePanelLogic::Tick(Runtime, Self);
	case Kind::LogoScene:
		return LogoSceneLogic::Tick(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::Tick(Runtime, Self);
	case Kind::PanelStack:
		return PanelStackLogic::Tick(Runtime, Self);
	case Kind::StageEntryScene:
	case Kind::CombatTutorial:
	case Kind::StoryScene:
	case Kind::Movement:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::TitleScene:
	case Kind::MissionScene:
	case Kind::Scene:
	case Kind::Combat:
		return SceneLogic::Tick(Runtime, Self);
	case Kind::UpgradeOptions:
	case Kind::SelectionPanel:
	case Kind::DifficultyPicker:
	case Kind::FusionOptions:
	case Kind::GameMenu:
	case Kind::SkillActions:
	case Kind::ShortcutPicker:
	case Kind::InventoryActions:
	case Kind::TownActions:
		return SelectionPanelLogic::Tick(Runtime, Self);
	case Kind::HeroPicker:
	case Kind::LoadSlotPanel:
	case Kind::SlotPanel:
	case Kind::CreateSlotPanel:
		return SlotPanelLogic::Tick(Runtime, Self);
	case Kind::StorySlides:
		return StorySlidesLogic::Tick(Runtime, Self);
	case Kind::TextPanel:
		return TextPanelLogic::Tick(Runtime, Self);
	case Kind::VictoryPanel:
		return VictoryPanelLogic::Tick(Runtime, Self);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::Tick(Runtime, Self);
	default:
		return PanelLogic::Tick(Runtime, Self);
	}
}

void Behavior::PortraitDialogueFinishDialogue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StoryDialogue:
		return StoryDialogueLogic::FinishDialogue(Runtime, Self);
	default:
		return PortraitDialogueLogic::FinishDialogue(Runtime, Self);
	}
}

void Behavior::RewardDialogGrant(Engine& Runtime, GameValue Self, GameValue GrantInput)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::UpgradeReward:
		return UpgradeRewardLogic::Grant(Runtime, Self, GrantInput);
	default:
		return RewardDialogLogic::Grant(Runtime, Self, GrantInput);
	}
}

void Behavior::SceneAdvanceIntro(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::AdvanceIntro(Runtime, Self);
	default:
		return SceneLogic::AdvanceIntro(Runtime, Self);
	}
}

void Behavior::SceneDraw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::DrawContent(Runtime, Self, DrawContext);
	case Kind::LogoScene:
		return LogoSceneLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
	case Kind::StorySlides:
		return StorySlidesLogic::Draw(Runtime, Self, DrawContext);
	case Kind::TitleScene:
		return TitleSceneLogic::Draw(Runtime, Self, DrawContext);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::Draw(Runtime, Self, DrawContext);
	default:
		return SceneLogic::Draw(Runtime, Self, DrawContext);
	}
}

void Behavior::SceneDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Movement:
	case Kind::Combat:
		return CombatLogic::Draw(Runtime, Self, DrawContext);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::Draw(Runtime, Self, DrawContext);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::Draw(Runtime, Self, DrawContext);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
	default:
		return SceneLogic::Draw2(Runtime, Self, DrawContext);
	}
}

void Behavior::SceneDrawIntro(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::Draw(Runtime, Self, DrawContext);
	default:
		return SceneLogic::DrawIntro(Runtime, Self, DrawContext);
	}
}

bool Behavior::SceneHasIntro(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::HasIntro(Runtime, Self);
	default:
		return SceneLogic::HasIntro(Runtime, Self);
	}
}

void Behavior::SceneLoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::Combat:
		return CombatLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::LogoScene:
		return LogoSceneLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::Movement:
		return MovementLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::TitleScene:
		return TitleSceneLogic::LoadStep(Runtime, Self, StepIndex);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::LoadStep(Runtime, Self, StepIndex);
	default:
		return SceneLogic::LoadStep(Runtime, Self, StepIndex);
	}
}

void Behavior::SceneOnSceneEvent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::CombatTutorial:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::OnSceneEvent(Runtime, Self);
	case Kind::LogoScene:
		return LogoSceneLogic::OnSceneEvent(Runtime, Self);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::OnSceneEvent(Runtime, Self);
	case Kind::TitleScene:
		return TitleSceneLogic::OnSceneEvent(Runtime, Self);
	default:
		return SceneLogic::OnSceneEvent(Runtime, Self);
	}
}

void Behavior::SceneOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MovementTarget:
	case Kind::Movement:
	case Kind::Campaign:
	case Kind::Combat:
		return CombatLogic::OnTick(Runtime, Self);
	case Kind::CombatTutorial:
		return CombatTutorialLogic::UpdateLesson(Runtime, Self);
	case Kind::StageEntryScene:
	case Kind::StoryScene:
	case Kind::NextScene:
	case Kind::TravelScene:
	case Kind::MissionScene:
		return StorySceneLogic::OnTick(Runtime, Self);
	case Kind::TitleScene:
		return TitleSceneLogic::OnTick(Runtime, Self);
	default:
		return SceneLogic::OnTick(Runtime, Self);
	}
}

void Behavior::SceneTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::LogoScene:
		return LogoSceneLogic::Tick(Runtime, Self);
	case Kind::MovementTarget:
	case Kind::Campaign:
		return MovementTargetLogic::Tick(Runtime, Self);
	case Kind::StorySlides:
		return StorySlidesLogic::Tick(Runtime, Self);
	case Kind::WorldMapScene:
		return WorldMapSceneLogic::Tick(Runtime, Self);
	default:
		return SceneLogic::Tick(Runtime, Self);
	}
}

void Behavior::SlotPanelActivateSlot(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CreateSlotPanel:
		return CreateSlotPanelLogic::AddSlotAction(Runtime, Self);
	case Kind::HeroPicker:
		return HeroPickerLogic::AddClassHelp(Runtime, Self);
	case Kind::LoadSlotPanel:
		return LoadSlotPanelLogic::ActivateSlot(Runtime, Self);
	default:
		return SlotPanelLogic::ActivateSlot(Runtime, Self);
	}
}

void Behavior::SlotPanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CreateSlotPanel:
		return CreateSlotPanelLogic::AddHeroPicker(Runtime, Self);
	default:
		return SlotPanelLogic::Cancel(Runtime, Self);
	}
}

GameValue Behavior::SlotPanelCreatePreview(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CreateSlotPanel:
		return CreateSlotPanelLogic::CreatePreview(Runtime, Self, Index);
	case Kind::HeroPicker:
		return HeroPickerLogic::CreatePreview(Runtime, Self, Index);
	case Kind::LoadSlotPanel:
		return LoadSlotPanelLogic::CreatePreview(Runtime, Self, Index);
	default:
		return SlotPanelLogic::CreatePreview(Runtime, Self, Index);
	}
}

GameValue Behavior::SlotPanelSlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CreateSlotPanel:
		return CreateSlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
	case Kind::HeroPicker:
		return HeroPickerLogic::SlotImage(Runtime, Self, SlotImageInput);
	case Kind::LoadSlotPanel:
		return LoadSlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
	default:
		return SlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
	}
}

GameValue Behavior::SlotPanelSlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::CreateSlotPanel:
		return CreateSlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
	case Kind::HeroPicker:
		return HeroPickerLogic::SlotText(Runtime, Self, SlotTextInput);
	case Kind::LoadSlotPanel:
		return LoadSlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
	default:
		return SlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
	}
}

void Behavior::StoryScenePrepareStory(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::MissionScene:
		return MissionSceneLogic::PrepareStory(Runtime, Self);
	case Kind::NextScene:
		return NextSceneLogic::PrepareStory(Runtime, Self);
	case Kind::StageEntryScene:
		return StageEntrySceneLogic::PrepareStory(Runtime, Self);
	case Kind::TravelScene:
		return TravelSceneLogic::CreateMovement(Runtime, Self);
	default:
		return StorySceneLogic::PrepareStory(Runtime, Self);
	}
}

void Behavior::TextListenerOnFailure(Engine& Runtime, GameValue Self, GameValue InputText)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RewardDialog:
	case Kind::UpgradeReward:
		return RewardDialogLogic::ShowFailure(Runtime, Self, InputText);
	default:
		throw std::runtime_error("Invalid receiver type for TextListenerOnFailure");
	}
}

void Behavior::TextListenerOnSuccess(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::RewardDialog:
	case Kind::UpgradeReward:
		return RewardDialogLogic::ApplyReward(Runtime, Self);
	default:
		throw std::runtime_error("Invalid receiver type for TextListenerOnSuccess");
	}
}

void Behavior::WorldObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
	case Kind::PursuitActor:
		return PursuitActorLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::StoryObject:
		return StoryObjectLogic::Draw(Runtime, Self, Context, RangeMath);
	case Kind::TargetActor:
		return TargetActorLogic::Draw(Runtime, Self, Context, RangeMath);
	default:
		return WorldObjectLogic::Draw(Runtime, Self, Context, RangeMath);
	}
}

void Behavior::WorldObjectDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorGroup:
		return ActorGroupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::SceneObject:
	case Kind::StoryObject:
	case Kind::AnimatedObject:
	case Kind::ShadowCurse:
	case Kind::GoldPickup:
	case Kind::CombatAura:
	case Kind::MapSprite:
		return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::ActorModifier:
	case Kind::EffectTarget:
	case Kind::CompanionGlow:
	case Kind::ScreenPulse:
	case Kind::MovingActor:
	case Kind::LinkedModifier:
	case Kind::ActorFollower:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::PositionEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::StatusActor:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::FollowEffect:
	case Kind::DamageActor:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
	case Kind::BattleObject:
		return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
	case Kind::EffectPulse:
		return EffectPulseLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::AimingHero:
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::CurseCaster:
		return HeroActorLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
	case Kind::InteractiveObject:
	case Kind::MapObject:
		return InteractiveObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
	case Kind::ItemPickup:
		return ItemPickupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::MapLayer:
		return MapLayerLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::OffsetEffect:
		return OffsetEffectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::PortalSprite:
		return PortalSpriteLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::QuestMarker:
		return QuestMarkerLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
	case Kind::SelectionIcon:
		return SelectionIconLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::SkillHero:
		return SkillHeroLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	case Kind::StoryGroup:
		return StoryGroupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
	default:
		return WorldObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
	}
}

GameValue Behavior::WorldObjectGetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::AimingHero:
		return AimingHeroLogic::GetX(Runtime, Self);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::CompanionGlow:
	case Kind::ScreenPulse:
	case Kind::MovingActor:
	case Kind::LinkedModifier:
	case Kind::ActorFollower:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::StatusActor:
	case Kind::ActorEffect:
	case Kind::CurseHero:
	case Kind::PursuitActor:
	case Kind::SkillHero:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
	case Kind::BattleObject:
		return BattleObjectLogic::GetX(Runtime, Self);
	default:
		return WorldObjectLogic::GetX(Runtime, Self);
	}
}

void Behavior::WorldObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StoryGroup:
	case Kind::ActorGroup:
		return ActorGroupLogic::OnAttach(Runtime, Self);
	case Kind::AimingHero:
		return AimingHeroLogic::OnAttach(Runtime, Self);
	case Kind::SceneObject:
	case Kind::StoryObject:
	case Kind::AnimatedObject:
	case Kind::ShadowCurse:
	case Kind::GoldPickup:
	case Kind::CombatAura:
	case Kind::MapSprite:
	case Kind::PortalSprite:
	case Kind::ItemPickup:
		return AnimatedObjectLogic::OnAttach(Runtime, Self);
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::OnAttach(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::BattleUnit:
		return BattleUnitLogic::OnAttach(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnAttach(Runtime, Self);
	case Kind::CurseCaster:
		return CurseCasterLogic::OnAttach(Runtime, Self);
	case Kind::InteractiveObject:
		return InteractiveObjectLogic::OnAttach(Runtime, Self);
	case Kind::MapLayer:
		return MapLayerLogic::OnAttach(Runtime, Self);
	case Kind::MapObject:
		return MapObjectLogic::OnAttach(Runtime, Self);
	default:
		return WorldObjectLogic::OnAttach(Runtime, Self);
	}
}

void Behavior::WorldObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StoryGroup:
	case Kind::ActorGroup:
		return ActorGroupLogic::OnDetach(Runtime, Self);
	case Kind::AimingHero:
		return AimingHeroLogic::OnDetach(Runtime, Self);
	case Kind::SceneObject:
	case Kind::StoryObject:
	case Kind::AnimatedObject:
	case Kind::ShadowCurse:
	case Kind::CombatAura:
	case Kind::MapSprite:
	case Kind::PortalSprite:
		return AnimatedObjectLogic::OnDetach(Runtime, Self);
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::OnDetach(Runtime, Self);
	case Kind::CompanionEffect:
	case Kind::HitText:
	case Kind::ActorOwner:
	case Kind::Companion:
	case Kind::BattleUnit:
		return BattleUnitLogic::OnDetach(Runtime, Self);
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::OnDetach(Runtime, Self);
	case Kind::CompanionGlow:
		return CompanionGlowLogic::OnDetach(Runtime, Self);
	case Kind::GoldPickup:
		return GoldPickupLogic::OnDetach(Runtime, Self);
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::OnDetach(Runtime, Self);
	case Kind::InteractiveObject:
		return InteractiveObjectLogic::OnDetach(Runtime, Self);
	case Kind::ItemPickup:
		return ItemPickupLogic::OnDetach(Runtime, Self);
	case Kind::MapLayer:
		return MapLayerLogic::OnDetach(Runtime, Self);
	case Kind::MapObject:
		return MapObjectLogic::OnDetach(Runtime, Self);
	default:
		return WorldObjectLogic::OnDetach(Runtime, Self);
	}
}

void Behavior::WorldObjectSetActive(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::HitActor:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::EnemyActor:
	case Kind::AttachedEnemy:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::TrackingActor:
		return CombatActorLogic::SetActive(Runtime, Self, Enabled);
	default:
		return WorldObjectLogic::SetActive(Runtime, Self, Enabled);
	}
}

void Behavior::WorldObjectSetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue Elevation, GameValue WorldY)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::ActorModifier:
	case Kind::EffectPulse:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::TargetActor:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::AimingHero:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::HeroActor:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::DamageActor:
	case Kind::CurseCaster:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
	case Kind::ItemPickup:
		return ItemPickupLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
	default:
		return WorldObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
	}
}

void Behavior::WorldObjectTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
	case Kind::StoryGroup:
	case Kind::ActorGroup:
		return ActorGroupLogic::Tick(Runtime, Self);
	case Kind::AimingHero:
		return AimingHeroLogic::Tick(Runtime, Self);
	case Kind::SceneObject:
	case Kind::StoryObject:
	case Kind::AnimatedObject:
	case Kind::ShadowCurse:
	case Kind::MapSprite:
	case Kind::PortalSprite:
		return AnimatedObjectLogic::Tick(Runtime, Self);
	case Kind::ActorModifier:
	case Kind::EffectTarget:
	case Kind::ScreenPulse:
	case Kind::LinkedModifier:
	case Kind::CombatSceneEffect:
	case Kind::BattleEffect:
	case Kind::TimedEffect:
	case Kind::CombatLabel:
	case Kind::SceneEffect:
	case Kind::MotionEffect:
	case Kind::CaptionEffect:
	case Kind::PositionEffect:
	case Kind::OffsetEffect:
	case Kind::TargetModifier:
	case Kind::GroupEffect:
	case Kind::ActorTextEffect:
	case Kind::DisplacementEffect:
	case Kind::ShakeEffect:
	case Kind::ActorEffect:
	case Kind::PursuitActor:
	case Kind::BreakableObject:
	case Kind::QuestMarker:
	case Kind::FollowEffect:
	case Kind::BattleObject:
		return BattleObjectLogic::Tick(Runtime, Self);
	case Kind::HitActor:
	case Kind::CompanionEffect:
	case Kind::CompanionGlow:
	case Kind::MovingActor:
	case Kind::ActorFollower:
	case Kind::HitText:
	case Kind::EnemyActor:
	case Kind::ActorOwner:
	case Kind::AttachedEnemy:
	case Kind::Companion:
	case Kind::CombatActor:
	case Kind::StatusActor:
	case Kind::DamageActor:
	case Kind::BattleUnit:
	case Kind::TrackingActor:
		return BattleUnitLogic::Tick(Runtime, Self);
	case Kind::CombatAura:
		return CombatAuraLogic::Tick(Runtime, Self);
	case Kind::EffectPulse:
		return EffectPulseLogic::Tick(Runtime, Self);
	case Kind::GoldPickup:
		return GoldPickupLogic::Tick(Runtime, Self);
	case Kind::HeroActor:
	case Kind::CurseHero:
	case Kind::SkillHero:
	case Kind::CurseCaster:
		return HeroActorLogic::Tick(Runtime, Self);
	case Kind::InteractiveObject:
	case Kind::MapObject:
		return InteractiveObjectLogic::Tick(Runtime, Self);
	case Kind::ItemPickup:
		return ItemPickupLogic::Tick(Runtime, Self);
	case Kind::SelectionIcon:
		return SelectionIconLogic::Tick(Runtime, Self);
	case Kind::TargetActor:
		return TargetActorLogic::Tick(Runtime, Self);
	default:
		return WorldObjectLogic::Tick(Runtime, Self);
	}
}
