#include "Behavior.h"

void Behavior::ActionPanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::Cancel(Runtime, Self);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::Cancel(Runtime, Self);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::Cancel(Runtime, Self);
		}
		case Kind::Notification:
		{
			return NotificationLogic::Cancel(Runtime, Self);
		}
		case Kind::StoryDialogue:
		{
			return StoryDialogueLogic::Cancel(Runtime, Self);
		}
		default:
		{
			return ActionPanelLogic::Cancel(Runtime, Self);
		}
	}
}

void Behavior::ActionPanelConfirm(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BuyAction:
		{
			return BuyActionLogic::Confirm(Runtime, Self);
		}
		case Kind::ExitAction:
		{
			return GameLoopLogic::RequestExit(Runtime, GameLoopLogic::Instance(Runtime));
		}
		case Kind::ConfirmRewardAction:
		{
			return ConfirmRewardActionLogic::Confirm(Runtime, Self);
		}
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::Confirm(Runtime, Self);
		}
		case Kind::Notification:
		{
			return NotificationLogic::Confirm(Runtime, Self);
		}
		case Kind::PortraitDialogue:
		{
			return PortraitDialogueLogic::Confirm(Runtime, Self);
		}
		case Kind::StoryDialogue:
		{
			return PortraitDialogueLogic::Confirm(Runtime, Self);
		}
		case Kind::SaveAction:
		{
			return SaveActionLogic::Confirm(Runtime, Self);
		}
		case Kind::SceneDialogue:
		{
			return SceneDialogueLogic::Confirm(Runtime, Self);
		}
		case Kind::SellAction:
		{
			return SellActionLogic::Confirm(Runtime, Self);
		}
		case Kind::SlotAction:
		{
			return SlotActionLogic::Confirm(Runtime, Self);
		}
		case Kind::StoryAction:
		{
			return StoryActionLogic::Confirm(Runtime, Self);
		}
		case Kind::TransitionAction:
		{
			return TransitionActionLogic::Confirm(Runtime, Self);
		}
		case Kind::TravelAction:
		{
			return TravelActionLogic::Confirm(Runtime, Self);
		}
		case Kind::UpgradeAction:
		{
			return UpgradeActionLogic::Confirm(Runtime, Self);
		}
		default:
		{
			return ActionPanelLogic::Confirm(Runtime, Self);
		}
	}
}

bool Behavior::ActorEffectHasExpired(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorModifierLogic::HasExpired(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::HasExpired(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return OffsetEffectLogic::HasExpired(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return SceneEffectLogic::HasExpired(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return TimedEffectLogic::HasExpired(Runtime, Self);
		}
		default:
		{
			return ActorEffectLogic::HasExpired(Runtime, Self);
		}
	}
}

bool Behavior::ActorFilterMatches(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::IsDoorArrow(Runtime, Self, WorldObject);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for ActorFilterMatches");
		}
	}
}

void Behavior::ActorOwnerAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatActor:
		{
			return CombatActorLogic::Attack(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::Attack(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::Attack(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
	}
}

void Behavior::ActorOwnerClearStatuses(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::ClearStatuses(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::ClearStatuses(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerCreateStatusEntry(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CreateStatusEntry(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CreateStatusEntry(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CreateStatusEntry(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CreateStatusEntry(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::CreateStatusEntry(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerFindReplacementTarget(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::FindReplacementTarget(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::FindReplacementTarget(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerFindTarget(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::FindTarget(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::FindTarget(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::FindTarget(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::FindTarget(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::FindTarget(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::FindTarget(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerHitReactionTicks(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::HitReactionTicks(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::HitReactionTicks(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::HitReactionTicks(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerHorizontalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::HorizontalRangeEnd(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::HorizontalRangeEnd(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerHorizontalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::HorizontalRangeStart(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::HorizontalRangeStart(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
	}
}

void Behavior::ActorOwnerOnStateChange(Engine& Runtime, GameValue Self, GameValue IntA)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnStateChange(Runtime, Self, IntA);
		}
		case Kind::HitText:
		{
			return HitTextLogic::OnStateChange(Runtime, Self, IntA);
		}
		default:
		{
			return ActorOwnerLogic::OnStateChange(Runtime, Self, IntA);
		}
	}
}

GameValue Behavior::ActorOwnerPrimaryActionChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::PrimaryActionChance(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::PrimaryActionChance(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::PrimaryActionChance(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerSecondaryActionChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::SecondaryActionChance(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::SecondaryActionChance(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::SecondaryActionChance(Runtime, Self);
		}
	}
}

void Behavior::ActorOwnerSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		default:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
	}
}

GameValue Behavior::ActorOwnerTargetRangeX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::TargetRangeX(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::TargetRangeX(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::TargetRangeX(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerTargetRangeY(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::TargetRangeY(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::TargetRangeY(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::TargetRangeY(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerVerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::VerticalRangeEnd(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::VerticalRangeEnd(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::VerticalRangeEnd(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorOwnerVerticalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::VerticalRangeStart(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::VerticalRangeStart(Runtime, Self);
		}
		default:
		{
			return ActorOwnerLogic::VerticalRangeStart(Runtime, Self);
		}
	}
}

bool Behavior::ActorStatusAdvanceDuration(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CurseStatus:
		{
			return CurseStatusLogic::AdvanceDuration(Runtime, Self);
		}
		default:
		{
			return ActorStatusLogic::AdvanceDuration(Runtime, Self);
		}
	}
}

void Behavior::ActorStatusApplyToUnit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BleedStatus:
		{
			return BleedStatusLogic::ApplyToUnit(Runtime, Self);
		}
		default:
		{
			return ActorStatusLogic::ApplyToUnit(Runtime, Self);
		}
	}
}

void Behavior::ActorStatusOnExpire(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CurseStatus:
		{
			return CurseStatusLogic::OnExpire(Runtime, Self);
		}
		default:
		{
			return ActorStatusLogic::OnExpire(Runtime, Self);
		}
	}
}

GameValue Behavior::ActorStatusStatusCode(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BleedStatus:
		{
			return BleedStatusLogic::StatusCode(Runtime, Self);
		}
		case Kind::CurseStatus:
		{
			return CurseStatusLogic::StatusCode(Runtime, Self);
		}
		case Kind::PoisonStatus:
		{
			return PoisonStatusLogic::StatusCode(Runtime, Self);
		}
		default:
		{
			return ActorStatusLogic::StatusCode(Runtime, Self);
		}
	}
}

bool Behavior::AnimatedObjectCanStartAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
		default:
		{
			return AnimatedObjectLogic::CanStartAction(Runtime, Self, ActionIndex);
		}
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
		{
			return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Draw(Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
		default:
		{
			return AnimatedObjectLogic::Draw3(
				Runtime, Self, Context, X, Y, OriginX, OriginY, Width, Height, Color, Anchor);
		}
	}
}

GameValue Behavior::AnimatedObjectImageAtIndex(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ImageAtIndex(Runtime, Self, Index);
		}
		default:
		{
			return AnimatedObjectLogic::ImageAtIndex(Runtime, Self, Index);
		}
	}
}

void Behavior::AnimatedObjectOnActionChanged(
	Engine& Runtime, GameValue Self, GameValue PreviousAction, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
		case Kind::AttachedEnemy:
		{
			return AttachedEnemyLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
		default:
		{
			return AnimatedObjectLogic::OnActionChanged(Runtime, Self, PreviousAction, Action);
		}
	}
}

void Behavior::AnimatedObjectOnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::EffectPulse:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::EffectTarget:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ScreenPulse:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::LinkedModifier:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::BattleEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::TimedEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CombatLabel:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::SceneEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CaptionEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::PositionEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::OffsetEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::TargetModifier:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::GroupEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ActorTextEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::DisplacementEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ShakeEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ActorEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::FollowEffect:
		{
			return BattleEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::HitActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::BreakableObject:
		{
			return BreakableObjectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CombatAura:
		{
			return CombatAuraLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::DamageActor:
		{
			return DamageActorLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::GoldPickup:
		{
			return GoldPickupLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::MapSprite:
		{
			return MapSpriteLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::MotionEffect:
		{
			return MotionEffectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::SceneObject:
		{
			return SceneObjectLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::ShadowCurse:
		{
			return ShadowCurseLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::OnActionFinished(Runtime, Self, Action);
		}
		case Kind::StoryObject:
		{
			return StoryObjectLogic::OnActionFinished(Runtime, Self, Action);
		}
		default:
		{
			return AnimatedObjectLogic::OnActionFinished(Runtime, Self, Action);
		}
	}
}

void Behavior::AnimatedObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::OnAttach(Runtime, Self);
		}
		default:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
	}
}

void Behavior::AnimatedObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnDetach(Runtime, Self);
		}
		case Kind::GoldPickup:
		{
			return GoldPickupLogic::OnDetach(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::OnDetach(Runtime, Self);
		}
		default:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
	}
}

void Behavior::AnimatedObjectOnFrameChanged(Engine& Runtime, GameValue Self, GameValue FrameIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorFollower:
		{
			return ActorFollowerLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::ActorModifier:
		{
			return ActorModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::AttachedEnemy:
		{
			return AttachedEnemyLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CombatSceneEffect:
		{
			return CombatSceneEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::DamageActor:
		{
			return DamageActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EffectPulse:
		{
			return EffectPulseLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::EffectTarget:
		{
			return EffectTargetLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::FollowEffect:
		{
			return FollowEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::GroupEffect:
		{
			return GroupEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::HitActor:
		{
			return HitActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::HitText:
		{
			return HitTextLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::LinkedModifier:
		{
			return LinkedModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::MovingActor:
		{
			return MovingActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::ScreenPulse:
		{
			return ScreenPulseLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::ShakeEffect:
		{
			return ShakeEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::StatusActor:
		{
			return StatusActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::TargetModifier:
		{
			return TargetModifierLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::TimedEffect:
		{
			return TimedEffectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		case Kind::TrackingActor:
		{
			return TrackingActorLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
		default:
		{
			return AnimatedObjectLogic::OnFrameChanged(Runtime, Self, FrameIndex);
		}
	}
}

void Behavior::AnimatedObjectSetFacing(Engine& Runtime, GameValue Self, GameValue IntH)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::HitActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CompanionEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::AimingHero:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CompanionGlow:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::MovingActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ActorFollower:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::HitText:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::HeroActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::EnemyActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ActorOwner:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::AttachedEnemy:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::Companion:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CombatActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::StatusActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CurseHero:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::SkillHero:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::DamageActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CurseCaster:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::BattleUnit:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::TrackingActor:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::CaptionEffect:
		{
			return CaptionEffectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::OffsetEffect:
		{
			return OffsetEffectLogic::SetFacing(Runtime, Self, IntH);
		}
		case Kind::PositionEffect:
		{
			return PositionEffectLogic::SetFacing(Runtime, Self, IntH);
		}
		default:
		{
			return AnimatedObjectLogic::SetFacing(Runtime, Self, IntH);
		}
	}
}

bool Behavior::AnimatedObjectShouldLoop(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::ShouldLoop(Runtime, Self);
		}
		default:
		{
			return AnimatedObjectLogic::ShouldLoop(Runtime, Self);
		}
	}
}

void Behavior::AnimatedObjectTick(Engine& Runtime, GameValue Actor)
{
	switch (Runtime.ObjectKind(Actor))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::Tick(Runtime, Actor);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::Tick(Runtime, Actor);
		}
		case Kind::HitActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::Tick(Runtime, Actor);
		}
		case Kind::CombatAura:
		{
			return CombatAuraLogic::Tick(Runtime, Actor);
		}
		case Kind::EffectPulse:
		{
			return EffectPulseLogic::Tick(Runtime, Actor);
		}
		case Kind::GoldPickup:
		{
			return GoldPickupLogic::Tick(Runtime, Actor);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Tick(Runtime, Actor);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Tick(Runtime, Actor);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Tick(Runtime, Actor);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Tick(Runtime, Actor);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::Tick(Runtime, Actor);
		}
		case Kind::TargetActor:
		{
			return TargetActorLogic::Tick(Runtime, Actor);
		}
		default:
		{
			return AnimatedObjectLogic::Tick(Runtime, Actor);
		}
	}
}

GameValue Behavior::BattleObjectAccuracy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CollisionTop(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CollisionTop(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CollisionTop(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CollisionTop(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CollisionTop(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CollisionTop(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CollisionTop(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::Accuracy(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectApplyDamageResistance(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue Damage, GameValue DamageType)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
		default:
		{
			return BattleObjectLogic::ApplyDamageResistance(Runtime, Self, BattleObject, Damage, DamageType);
		}
	}
}

GameValue Behavior::BattleObjectAttackerLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CollisionRight(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CollisionRight(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CollisionRight(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CollisionRight(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::AttackerLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::AttackPower(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::AttackPower(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::AttackPower(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::AttackPower(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectCalculateHitValue(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue AttackPower)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
		default:
		{
			return BattleObjectLogic::CalculateHitValue(Runtime, Self, BattleObject, AttackPower);
		}
	}
}

bool Behavior::BattleObjectCanReceiveEffects(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::CanReceiveEffects(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::CanReceiveEffects(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::CanReceiveEffects(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectCombatLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CollisionExtent(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CollisionExtent(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::CombatLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectCriticalChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::HitChance(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::HitChance(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::HitChance(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::HitChance(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::HitChance(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::HitChance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::HitChance(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::HitChance(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::HitChance(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::HitChance(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::CriticalChance(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectCriticalMultiplier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CriticalMultiplier(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::CriticalMultiplier(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectDefenderLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CollisionBottom(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CollisionBottom(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CollisionBottom(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CollisionBottom(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::DefenderLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectDefensePower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::DefensePower(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::DefensePower(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::DefensePower(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::DefensePower(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::DefensePower(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::DefensePower(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::DefensePower(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::DefensePower(Runtime, Self);
		}
	}
}

void Behavior::BattleObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		default:
		{
			return BattleObjectLogic::Draw(Runtime, Self, Context, RangeMath);
		}
	}
}

void Behavior::BattleObjectDraw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CaptionEffect:
		{
			return CaptionEffectLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Draw3(Runtime, Self, Context, RangeMath);
		}
		case Kind::QuestMarker:
		{
			return QuestMarkerLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::SceneEffect:
		{
			return SceneEffectLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		default:
		{
			return BattleObjectLogic::Draw4(Runtime, Self, Context, RangeMath);
		}
	}
}

GameValue Behavior::BattleObjectEvasion(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CollisionLeft(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CollisionLeft(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::Evasion(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectFindTargets(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::HitText:
		{
			return CompanionLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::Companion:
		{
			return CompanionLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::FindTargets(Runtime, Self, HitBounds);
		}
		default:
		{
			return BattleObjectLogic::FindTargets(Runtime, Self, HitBounds);
		}
	}
}

GameValue Behavior::BattleObjectFirstResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::FirstResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::FirstResistance(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::FirstResistance(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::FirstResistance(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::FirstResistance(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::FirstResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectGetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::GetX(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::GetHealth(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BreakableObjectLogic::Health(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::Health(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Health(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Health(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Health(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Health(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::Health(Runtime, Self);
		}
	}
}

bool Behavior::BattleObjectIntersectsHitBounds(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::BreakableObject:
		{
			return BreakableObjectLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
		}
		case Kind::QuestMarker:
		{
			return QuestMarkerLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
		}
		default:
		{
			return BattleObjectLogic::IntersectsHitBounds(Runtime, Self, HitBounds);
		}
	}
}

bool Behavior::BattleObjectIsHittable(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::CanActInPhase(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::CheckUnitState(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::IsActionReady(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::IsActionReady(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::IsActionReady(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::IsActionReady(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::IsHittable(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::IsHittable(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectMana(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::GetMana(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::Mana(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Mana(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Mana(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Mana(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Mana(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::Mana(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectMaxHealth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::MaxHealth(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BreakableObjectLogic::MaxHealth(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::MaxHealth(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::MaxHealth(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::MaxHealth(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectMaxMana(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::MaxMana(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::MaxMana(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::MaxMana(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::MaxMana(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::MaxMana(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::MaxMana(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectModifyOutgoingDamage(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::CombatLabel:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::ActorTextEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
		default:
		{
			return BattleObjectLogic::ModifyOutgoingDamage(Runtime, Self, BattleObject, KeyCode, Damage);
		}
	}
}

void Behavior::BattleObjectOnEffectHit(Engine& Runtime, GameValue Self, GameValue BattleEffect, GameValue BattleUnit)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::MovingActor:
		{
			return MovingActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		case Kind::TrackingActor:
		{
			return TrackingActorLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
		default:
		{
			return BattleObjectLogic::OnEffectHit(Runtime, Self, BattleEffect, BattleUnit);
		}
	}
}

void Behavior::BattleObjectOnHit(
	Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::ActorFollower:
		{
			return ActorFollowerLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CombatLabel:
		{
			return CombatLabelLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::DamageActor:
		{
			return DamageActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::FollowEffect:
		{
			return FollowEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::HitActor:
		{
			return HitActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::HitText:
		{
			return HitTextLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::MovingActor:
		{
			return MovingActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::StatusActor:
		{
			return StatusActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		default:
		{
			return BattleObjectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
	}
}

void Behavior::BattleObjectOnImpact(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::OnImpact(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::OnImpact(Runtime, Self);
		}
	}
}

void Behavior::BattleObjectOnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::EffectPulse:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::EffectTarget:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::ScreenPulse:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::LinkedModifier:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::TimedEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::SceneEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::CaptionEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::PositionEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::OffsetEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::TargetModifier:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::GroupEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::ShakeEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::ActorEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::FollowEffect:
		{
			return ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		case Kind::CombatLabel:
		{
			return CombatLabelLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
		default:
		{
			return BattleObjectLogic::OnTargetHit(Runtime, Self, BattleUnit);
		}
	}
}

void Behavior::BattleObjectOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return ActorModifierLogic::OnTick(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::OnTick(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnTick(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return CaptionEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return CombatLabelLogic::OnTick(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnTick(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return DisplacementEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return EffectTargetLogic::OnTick(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::OnTick(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnTick(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::OnTick(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::OnTick(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::OnTick(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return LinkedModifierLogic::OnTick(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return OffsetEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return PositionEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return SceneEffectLogic::OnTick(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return TimedEffectLogic::OnTick(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::OnTick(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectPhysicalResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::PhysicalResistance(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::PhysicalResistance(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::PhysicalResistance(Runtime, Self);
		}
	}
}

void Behavior::BattleObjectResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		default:
		{
			return BattleObjectLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
	}
}

bool Behavior::BattleObjectRollHit(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::Overlaps(Runtime, Self, BattleObject);
		}
		default:
		{
			return BattleObjectLogic::RollHit(Runtime, Self, BattleObject);
		}
	}
}

GameValue Behavior::BattleObjectSecondResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::SecondResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::SecondResistance(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::SecondResistance(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::SecondResistance(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::SecondResistance(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::SecondResistance(Runtime, Self);
		}
	}
}

void Behavior::BattleObjectSetFacing(Engine& Runtime, GameValue Self, GameValue Facing)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorTextEffect:
		{
			return ActorTextEffectLogic::SetFacing(Runtime, Self, Facing);
		}
		case Kind::CaptionEffect:
		{
			return CaptionEffectLogic::SetFacing(Runtime, Self, Facing);
		}
		case Kind::OffsetEffect:
		{
			return OffsetEffectLogic::SetFacing(Runtime, Self, Facing);
		}
		case Kind::PositionEffect:
		{
			return PositionEffectLogic::SetFacing(Runtime, Self, Facing);
		}
		default:
		{
			return BattleObjectLogic::SetFacing(Runtime, Self, Facing);
		}
	}
}

void Behavior::BattleObjectSetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue WorldX, GameValue WorldY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
		default:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, WorldX, WorldY);
		}
	}
}

GameValue Behavior::BattleObjectStateModifier(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::StateModifier(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::StateModifier(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::StateModifier(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::StateModifier(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::StateModifier(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::StateModifier(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleObjectThirdResistance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::ThirdResistance(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ThirdResistance(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::ThirdResistance(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ThirdResistance(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ThirdResistance(Runtime, Self);
		}
		default:
		{
			return BattleObjectLogic::ThirdResistance(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleUnitAdditionalDamage(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
		default:
		{
			return BattleUnitLogic::AdditionalDamage(Runtime, Self, IncomingBattleObject);
		}
	}
}

void Behavior::BattleUnitAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::Attack(Runtime, Self);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::Attack(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::Attack(Runtime, Self);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::Attack(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::Attack(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::Attack(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::Attack(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::Attack(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::Attack(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::Attack(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::Attack(Runtime, Self);
		}
	}
}

bool Behavior::BattleUnitCanAttack(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::CanAttack(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::IsBasicAction(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CanAttack(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CanAttack(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CanAttack(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CanAttack(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::CanAttack(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::CanAttack(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::CanAttack(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::CanAttack(Runtime, Self);
		}
	}
}

bool Behavior::BattleUnitCanLaunch(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::UsesStandardDefinition(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CanLaunch(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CanLaunch(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CanLaunch(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CanLaunch(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CanLaunch(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CanLaunch(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CanLaunch(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CanLaunch(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CanLaunch(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::CanLaunch(Runtime, Self);
		}
	}
}

bool Behavior::BattleUnitCanMove(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::UsesStandardRules(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::CanMove(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::CanMove(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::CanMove(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::CanMove(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CanMove(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CanMove(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CanMove(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CanMove(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CanMove(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::CanMove(Runtime, Self);
		}
	}
}

bool Behavior::BattleUnitCanSetAttribute(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::IsStandardActor(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::CanSetAttribute(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleUnitCollectTargets(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CollectTargets(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CollectTargets(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::CollectTargets(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleUnitCreateAnimatedObject(Engine& Runtime, GameValue Self, GameValue SpawnX)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
		default:
		{
			return BattleUnitLogic::CreateAnimatedObject(Runtime, Self, SpawnX);
		}
	}
}

void Behavior::BattleUnitDeactivate(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::Deactivate(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::Deactivate(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleUnitDeathDelay(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return EnemyActorLogic::DeathDelay(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::DeathDelay(Runtime, Self);
		}
	}
}

GameValue Behavior::BattleUnitEffectiveHorizontalValue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::EffectiveHorizontalValue(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::EffectiveHorizontalValue(Runtime, Self);
		}
	}
}

void Behavior::BattleUnitMove(Engine& Runtime, GameValue Self, GameValue MoveCode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::Move(Runtime, Self, MoveCode);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::Move(Runtime, Self, MoveCode);
		}
		default:
		{
			return BattleUnitLogic::Move(Runtime, Self, MoveCode);
		}
	}
}

void Behavior::BattleUnitOnContact(Engine& Runtime, GameValue Self, GameValue IncomingBattleObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnContact(Runtime, Self, IncomingBattleObject);
		}
		default:
		{
			return BattleUnitLogic::OnContact(Runtime, Self, IncomingBattleObject);
		}
	}
}

void Behavior::BattleUnitResolveContact(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue ContactX, GameValue ContactY, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
		default:
		{
			return BattleUnitLogic::ResolveContact(Runtime, Self, BattleObject, ContactX, ContactY, Enabled);
		}
	}
}

void Behavior::BattleUnitSetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::SetHealth(Runtime, Self, HealthPoints);
		}
		default:
		{
			return BattleUnitLogic::SetHealth(Runtime, Self, HealthPoints);
		}
	}
}

void Behavior::BattleUnitSetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::CompanionEffect:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::CompanionGlow:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::MovingActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::ActorFollower:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::HitText:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::EnemyActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::ActorOwner:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::AttachedEnemy:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::Companion:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::CombatActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::StatusActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::DamageActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::TrackingActor:
		{
			return ActorOwnerLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::SetMana(Runtime, Self, ManaPoints);
		}
		default:
		{
			return BattleUnitLogic::SetMana(Runtime, Self, ManaPoints);
		}
	}
}

void Behavior::BattleUnitStartDefeat(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::StartDefeat(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return CompanionLogic::StartDefeat(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionLogic::StartDefeat(Runtime, Self);
		}
		case Kind::HitText:
		{
			return CompanionLogic::StartDefeat(Runtime, Self);
		}
		case Kind::Companion:
		{
			return CompanionLogic::StartDefeat(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::CheckRevival(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::CheckRevival(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::CheckRevival(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::CheckRevival(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::CheckRevival(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::StartDefeat(Runtime, Self);
		}
	}
}

void Behavior::BattleUnitTakeDamage(Engine& Runtime, GameValue Self, GameValue Damage)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::TakeDamage(Runtime, Self, Damage);
		}
		default:
		{
			return BattleUnitLogic::TakeDamage(Runtime, Self, Damage);
		}
	}
}

void Behavior::BattleUnitUpdateActionState(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::UpdateActionState(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::UpdateActionState(Runtime, Self);
		}
		default:
		{
			return BattleUnitLogic::UpdateActionState(Runtime, Self);
		}
	}
}

void Behavior::CombatAddEnemy(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::AddEnemy(Runtime, Self, CombatActor);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::AddEnemy(Runtime, Self, CombatActor);
		}
		default:
		{
			return CombatLogic::AddEnemy(Runtime, Self, CombatActor);
		}
	}
}

void Behavior::CombatAwardDrops(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::AwardDrops(Runtime, Self, CombatActor);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::AwardDrops(Runtime, Self, CombatActor);
		}
		default:
		{
			return CombatLogic::AwardDrops(Runtime, Self, CombatActor);
		}
	}
}

bool Behavior::CombatCanAct(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Movement:
		{
			return MovementLogic::CanAct(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CanAct(Runtime, Self);
		}
	}
}

bool Behavior::CombatCanAwardDrops(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::CanAwardDrops(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CanAwardDrops(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CanAwardDrops(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CanAwardDrops(Runtime, Self);
		}
	}
}

bool Behavior::CombatCanTravelToRoom(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CanTravelToRoom(Runtime, Self, Index);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CanTravelToRoom(Runtime, Self, Index);
		}
		default:
		{
			return CombatLogic::CanTravelToRoom(Runtime, Self, Index);
		}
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
		{
			return CombatTutorialLogic::CreateMapObject(
				Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
		}
		case Kind::Movement:
		{
			return MovementLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
		}
		default:
		{
			return CombatLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, WorldX, WorldY, ActionIndex, Facing);
		}
	}
}

GameValue Behavior::CombatCreateInterfaceImages(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::CreateHud(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CreateInterfaceImages(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CreateInterfaceImages(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CreateInterfaceImages(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatCreateMapObject(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::CreateMap(Runtime, Self);
		}
		case Kind::Movement:
		{
			return MovementLogic::CreateMapObject(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CreateMapObject(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CreateMapObject(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CreateMapObject(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatCurrentEnemy(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::CurrentEnemy(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::CurrentEnemy(Runtime, Self);
		}
		default:
		{
			return CombatLogic::CurrentEnemy(Runtime, Self);
		}
	}
}

void Behavior::CombatEnterRoom(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::EnterRoom(Runtime, Self, RoomIndex);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::EnterRoom(Runtime, Self, RoomIndex);
		}
		default:
		{
			return CombatLogic::EnterRoom(Runtime, Self, RoomIndex);
		}
	}
}

GameValue Behavior::CombatExitRoomIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::ExitRoomIndex(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::ExitRoomIndex(Runtime, Self);
		}
		default:
		{
			return CombatLogic::ExitRoomIndex(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatGetMenu(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::GetMenu(Runtime, Self);
		}
		case Kind::Movement:
		{
			return MovementLogic::GetMenu(Runtime, Self);
		}
		default:
		{
			return CombatLogic::GetMenu(Runtime, Self);
		}
	}
}

bool Behavior::CombatHasRoomEvent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::HasRoomEvent(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::HasRoomEvent(Runtime, Self);
		}
		default:
		{
			return CombatLogic::HasRoomEvent(Runtime, Self);
		}
	}
}

bool Behavior::CombatIsRoomAvailable(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::IsRoomAvailable(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::IsRoomAvailable(Runtime, Self);
		}
		default:
		{
			return CombatLogic::IsRoomAvailable(Runtime, Self);
		}
	}
}

bool Behavior::CombatIsRoomCleared(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::IsRoomCleared(Runtime, Self, Index);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::IsRoomCleared(Runtime, Self, Index);
		}
		default:
		{
			return CombatLogic::IsRoomCleared(Runtime, Self, Index);
		}
	}
}

bool Behavior::CombatIsRoomKnown(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::IsCurrentRoom(Runtime, Self, RoomIndex);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::IsCurrentRoom(Runtime, Self, RoomIndex);
		}
		default:
		{
			return CombatLogic::IsRoomKnown(Runtime, Self, RoomIndex);
		}
	}
}

GameValue Behavior::CombatMapWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::WorldWidth(Runtime, Self);
		}
		default:
		{
			return CombatLogic::MapWidth(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatNextRoomIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::NextRoomIndex(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::NextRoomIndex(Runtime, Self);
		}
		default:
		{
			return CombatLogic::NextRoomIndex(Runtime, Self);
		}
	}
}

void Behavior::CombatOnActorChanged(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::ShowTarget(Runtime, Self, IncomingCombatActor);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnActorChanged(Runtime, Self, IncomingCombatActor);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnActorChanged(Runtime, Self, IncomingCombatActor);
		}
		default:
		{
			return CombatLogic::OnActorChanged(Runtime, Self, IncomingCombatActor);
		}
	}
}

void Behavior::CombatOnActorRemoved(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::EnemyDefeated(Runtime, Self, IncomingCombatActor);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnActorRemoved(Runtime, Self, IncomingCombatActor);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnActorRemoved(Runtime, Self, IncomingCombatActor);
		}
		default:
		{
			return CombatLogic::OnActorRemoved(Runtime, Self, IncomingCombatActor);
		}
	}
}

void Behavior::CombatOnAreaResolved(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::LeaveTutorial(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnAreaResolved(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnAreaResolved(Runtime, Self);
		}
		default:
		{
			return CombatLogic::OnAreaResolved(Runtime, Self);
		}
	}
}

void Behavior::CombatOnCombatEntry(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnCombatEntry(Runtime, Self, IncomingCombatEntry);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnCombatEntry(Runtime, Self, IncomingCombatEntry);
		}
		default:
		{
			return CombatLogic::OnCombatEntry(Runtime, Self, IncomingCombatEntry);
		}
	}
}

void Behavior::CombatOnCombatState(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnCombatState(Runtime, Self, IncomingCombatState);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnCombatState(Runtime, Self, IncomingCombatState);
		}
		default:
		{
			return CombatLogic::OnCombatState(Runtime, Self, IncomingCombatState);
		}
	}
}

void Behavior::CombatOnEntryComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatEntry)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnEntryComplete(Runtime, Self, IncomingCombatEntry);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnEntryComplete(Runtime, Self, IncomingCombatEntry);
		}
		default:
		{
			return CombatLogic::OnEntryComplete(Runtime, Self, IncomingCombatEntry);
		}
	}
}

void Behavior::CombatOnMapContact(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnMapContact(Runtime, Self, MapObject);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnMapContact(Runtime, Self, MapObject);
		}
		default:
		{
			return CombatLogic::OnMapContact(Runtime, Self, MapObject);
		}
	}
}

void Behavior::CombatOnStateComplete(Engine& Runtime, GameValue Self, GameValue IncomingCombatState)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::OnStateComplete(Runtime, Self, IncomingCombatState);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::OnStateComplete(Runtime, Self, IncomingCombatState);
		}
		default:
		{
			return CombatLogic::OnStateComplete(Runtime, Self, IncomingCombatState);
		}
	}
}

void Behavior::CombatPositionObject(
	Engine& Runtime, GameValue Self, GameValue BattleObject, GameValue KeyCode, GameValue WorldX)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Movement:
		{
			return MovementLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
		}
		default:
		{
			return CombatLogic::PositionObject(Runtime, Self, BattleObject, KeyCode, WorldX);
		}
	}
}

void Behavior::CombatRemoveBreakableReference(Engine& Runtime, GameValue Self, GameValue BreakableObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::RemoveBreakable(Runtime, Self, BreakableObject);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::RemoveBreakable(Runtime, Self, BreakableObject);
		}
		default:
		{
			return CombatLogic::RemoveBreakableReference(Runtime, Self, BreakableObject);
		}
	}
}

void Behavior::CombatRemoveEnemyReference(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::RemoveEnemy(Runtime, Self, CombatActor);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::RemoveEnemy(Runtime, Self, CombatActor);
		}
		default:
		{
			return CombatLogic::RemoveEnemyReference(Runtime, Self, CombatActor);
		}
	}
}

GameValue Behavior::CombatRoomAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::GetRoomsAt(Runtime, Self, Index);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::GetRoomsAt(Runtime, Self, Index);
		}
		default:
		{
			return CombatLogic::RoomAt(Runtime, Self, Index);
		}
	}
}

GameValue Behavior::CombatRoomCount(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::RoomCount(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::RoomCount(Runtime, Self);
		}
		default:
		{
			return CombatLogic::RoomCount(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatRoomDisplayValue(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::RoomDisplayValue(Runtime, Self, RoomIndex);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::RoomDisplayValue(Runtime, Self, RoomIndex);
		}
		default:
		{
			return CombatLogic::RoomDisplayValue(Runtime, Self, RoomIndex);
		}
	}
}

void Behavior::CombatSetMap(Engine& Runtime, GameValue Self, GameValue MapObject)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::InitializeMap(Runtime, Self, MapObject);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::LoadMapObject(Runtime, Self, MapObject);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::LoadMapObject(Runtime, Self, MapObject);
		}
		default:
		{
			return CombatLogic::SetMap(Runtime, Self, MapObject);
		}
	}
}

GameValue Behavior::CombatStageName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::StageName(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::StageName(Runtime, Self);
		}
		default:
		{
			return CombatLogic::StageName(Runtime, Self);
		}
	}
}

GameValue Behavior::CombatStartRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::StartRoom(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::StartRoom(Runtime, Self);
		}
		default:
		{
			return CombatLogic::StartRoom(Runtime, Self);
		}
	}
}

GameValue Behavior::CompanionVerticalRangeEnd(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::VerticalRangeEnd(Runtime, Self);
		}
		default:
		{
			return CompanionLogic::VerticalRangeEnd(Runtime, Self);
		}
	}
}

GameValue Behavior::CompanionVerticalRangeStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CompanionEffect:
		{
			return CompanionEffectLogic::VerticalRangeStart(Runtime, Self);
		}
		default:
		{
			return CompanionLogic::VerticalRangeStart(Runtime, Self);
		}
	}
}

void Behavior::DialoguePanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StoryDialogue:
		{
			return StoryDialogueLogic::Cancel(Runtime, Self);
		}
		default:
		{
			return DialoguePanelLogic::Cancel(Runtime, Self);
		}
	}
}

void Behavior::DialoguePanelConfirm(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::PortraitDialogue:
		{
			return PortraitDialogueLogic::Confirm(Runtime, Self);
		}
		case Kind::StoryDialogue:
		{
			return PortraitDialogueLogic::Confirm(Runtime, Self);
		}
		case Kind::SceneDialogue:
		{
			return SceneDialogueLogic::Confirm(Runtime, Self);
		}
		default:
		{
			return DialoguePanelLogic::Confirm(Runtime, Self);
		}
	}
}

void Behavior::EnemyActorUpdateEnemyAction(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorFollower:
		{
			return ActorFollowerLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return AttachedEnemyLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return DamageActorLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return HitActorLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return MovingActorLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return StatusActorLogic::UpdateEnemyAction(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return TrackingActorLogic::UpdateEnemyAction(Runtime, Self);
		}
		default:
		{
			return EnemyActorLogic::UpdateEnemyAction(Runtime, Self);
		}
	}
}

GameValue Behavior::GameLoopCreatePauseOverlay(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::CreatePauseOverlay(Runtime, Self);
		}
		default:
		{
			return GameLoopLogic::CreatePauseOverlay(Runtime, Self);
		}
	}
}

bool Behavior::GameLoopIsBack(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::IsBack(Runtime, Self, KeyCode);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for GameLoopIsBack");
		}
	}
}

bool Behavior::GameLoopIsConfirm(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::IsConfirm(Runtime, Self, KeyCode);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for GameLoopIsConfirm");
		}
	}
}

void Behavior::GameLoopOnShutdown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::OnShutdown(Runtime, Self);
		}
		default:
		{
			return GameLoopLogic::OnShutdown(Runtime, Self);
		}
	}
}

void Behavior::GameLoopOnStart(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::OnStart(Runtime, Self);
		}
		default:
		{
			return GameLoopLogic::OnStart(Runtime, Self);
		}
	}
}

void Behavior::GameLoopPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			return GameLoopLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
	}
}

void Behavior::GameLoopPointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::PointerMove(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			return GameLoopLogic::PointerMove(Runtime, Self, PointerX, PointerY);
		}
	}
}

void Behavior::GameLoopPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DynastyApp:
		{
			return DynastyAppLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			return GameLoopLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
	}
}

void Behavior::HeroActorDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		default:
		{
			return HeroActorLogic::Draw2(Runtime, Self, DrawContext, RangeMath);
		}
	}
}

GameValue Behavior::HeroActorEnergyInterval(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CurseHero:
		{
			return CurseHeroLogic::EnergyInterval(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::EnergyInterval(Runtime, Self);
		}
	}
}

void Behavior::HeroActorOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnDetach(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
	}
}

void Behavior::HeroActorOnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
		default:
		{
			return HeroActorLogic::OnHit(Runtime, Self, Target, Damage, Critical);
		}
	}
}

GameValue Behavior::HeroActorRecoveryInterval(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CurseHero:
		{
			return CurseHeroLogic::RecoveryInterval(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::RecoveryInterval(Runtime, Self);
		}
	}
}

void Behavior::HeroActorSelectAction(Engine& Runtime, GameValue Self, GameValue ActionIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::SelectAction(Runtime, Self, ActionIndex);
		}
		default:
		{
			return HeroActorLogic::SelectAction(Runtime, Self, ActionIndex);
		}
	}
}

GameValue Behavior::HeroActorSkillCooldown(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::SkillCooldown(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::SkillCooldown(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return CurseHeroLogic::SkillCooldown(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::SkillCooldown(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::SkillCooldown(Runtime, Self);
		}
	}
}

void Behavior::HeroActorUpdateSkillCost(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::UpdateSkillCost(Runtime, Self);
		}
		default:
		{
			return HeroActorLogic::UpdateSkillCost(Runtime, Self);
		}
	}
}

void Behavior::HeroPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		default:
		{
			return HeroPanelLogic::Draw2(Runtime, Self, DrawContext, X, Y);
		}
	}
}

bool Behavior::HeroPanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::HandleKey(Runtime, Self, Button);
		}
		default:
		{
			return HeroPanelLogic::HandleKey(Runtime, Self, Button);
		}
	}
}

GameValue Behavior::HeroPanelPanelImage(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::PanelImage(Runtime, Self);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::PanelImage(Runtime, Self);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::PanelImage(Runtime, Self);
		}
		default:
		{
			return HeroPanelLogic::PanelImage(Runtime, Self);
		}
	}
}

GameValue Behavior::InteractiveObjectCreateActorGroup(Engine& Runtime, GameValue Self, GameValue Capacity)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MapObject:
		{
			return MapObjectLogic::CreateActorGroup(Runtime, Self, Capacity);
		}
		default:
		{
			return InteractiveObjectLogic::CreateActorGroup(Runtime, Self, Capacity);
		}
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
		{
			return MapObjectLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, SpawnY, SpriteIndex);
		}
		default:
		{
			return InteractiveObjectLogic::CreateAnimatedObject(
				Runtime, Self, Text, AnimatedObjectCode, SpawnX, Elevation, SpawnY, SpriteIndex);
		}
	}
}

GameValue Behavior::InteractiveObjectCreateCollisionBounds(
	Engine& Runtime, GameValue Self, GameValue Radius, GameValue Text, GameValue Enabled, GameValue CollisionBoundsData)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MapObject:
		{
			return MapObjectLogic::CreateCollisionBounds(Runtime, Self, Radius, Text, Enabled, CollisionBoundsData);
		}
		default:
		{
			return InteractiveObjectLogic::CreateCollisionBounds(
				Runtime, Self, Radius, Text, Enabled, CollisionBoundsData);
		}
	}
}

void Behavior::InteractiveObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MapObject:
		{
			return MapObjectLogic::OnAttach(Runtime, Self);
		}
		default:
		{
			return InteractiveObjectLogic::OnAttach(Runtime, Self);
		}
	}
}

void Behavior::InteractiveObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MapObject:
		{
			return MapObjectLogic::OnDetach(Runtime, Self);
		}
		default:
		{
			return InteractiveObjectLogic::OnDetach(Runtime, Self);
		}
	}
}

void Behavior::InterfaceImagesDraw3(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::InventoryImages:
		{
			return InventoryImagesLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return InterfaceImagesLogic::Draw3(Runtime, Self, Context);
		}
	}
}

void Behavior::InterfaceImagesRefresh(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::InventoryImages:
		{
			return InventoryImagesLogic::Refresh(Runtime, Self);
		}
		default:
		{
			return InterfaceImagesLogic::Refresh(Runtime, Self);
		}
	}
}

void Behavior::InterfaceImagesReleaseImages(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::InventoryImages:
		{
			return InventoryImagesLogic::ReleaseImages(Runtime, Self);
		}
		default:
		{
			return InterfaceImagesLogic::ReleaseImages(Runtime, Self);
		}
	}
}

void Behavior::ItemApplyBonuses(Engine& Runtime, GameValue Self, GameValue ApplyBonusesData)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::ApplyBonuses(Runtime, Self, ApplyBonusesData);
		}
		default:
		{
			return ItemLogic::ApplyBonuses(Runtime, Self, ApplyBonusesData);
		}
	}
}

GameValue Behavior::ItemAttackPower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::AttackPower(Runtime, Self);
		}
		default:
		{
			return ItemLogic::AttackPower(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemBasePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::BasePrice(Runtime, Self);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::BasePrice(Runtime, Self);
		}
		default:
		{
			return ItemLogic::BasePrice(Runtime, Self);
		}
	}
}

bool Behavior::ItemCanEquip(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::IsBelowUpgradeLimit(Runtime, Self);
		}
		default:
		{
			return ItemLogic::CanEquip(Runtime, Self);
		}
	}
}

bool Behavior::ItemCanUpgrade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::CanUpgrade(Runtime, Self);
		}
		default:
		{
			return ItemLogic::CanUpgrade(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemClassMask(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::ClassMask(Runtime, Self);
		}
		default:
		{
			return ItemLogic::ClassMask(Runtime, Self);
		}
	}
}

void Behavior::ItemCopyFrom(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::CopyFrom(Runtime, Self, Item);
		}
		default:
		{
			return ItemLogic::CopyFrom(Runtime, Self, Item);
		}
	}
}

void Behavior::ItemCopyTo(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::CopyTo(Runtime, Self, Item);
		}
		default:
		{
			return ItemLogic::CopyTo(Runtime, Self, Item);
		}
	}
}

GameValue Behavior::ItemCreateMessagePanel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::CreateMessagePanel(Runtime, Self);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::CreateMessagePanel(Runtime, Self);
		}
		default:
		{
			return ItemLogic::CreateMessagePanel(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemDefensePower(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::DefensePower(Runtime, Self);
		}
		default:
		{
			return ItemLogic::DefensePower(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemDisplayName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::DisplayName(Runtime, Self);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::DisplayName(Runtime, Self);
		}
		default:
		{
			return ItemLogic::DisplayName(Runtime, Self);
		}
	}
}

void Behavior::ItemDraw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::Draw(Runtime, Self, Context, X, Y, DrawIndex);
		}
		default:
		{
			return ItemLogic::Draw(Runtime, Self, Context, X, Y, DrawIndex);
		}
	}
}

void Behavior::ItemDraw2(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::Draw(Runtime, Self, DrawContext, X, Y, DrawMode);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::Draw2(Runtime, Self, DrawContext, X, Y, DrawMode);
		}
		default:
		{
			return ItemLogic::Draw2(Runtime, Self, DrawContext, X, Y, DrawMode);
		}
	}
}

void Behavior::ItemDraw3(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::Draw3(Runtime, Self, DrawContext, X, Y, DrawMode);
		}
		default:
		{
			return ItemLogic::Draw3(Runtime, Self, DrawContext, X, Y, DrawMode);
		}
	}
}

void Behavior::ItemDraw4(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::Draw2(Runtime, Self, Context, X, Y, DrawMode);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::Draw4(Runtime, Self, Context, X, Y, DrawMode);
		}
		default:
		{
			return ItemLogic::Draw4(Runtime, Self, Context, X, Y, DrawMode);
		}
	}
}

void Behavior::ItemDraw5(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue Draw5Index, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::Draw5(Runtime, Self, Context, Draw5Index, Y, DrawMode);
		}
		default:
		{
			return ItemLogic::Draw5(Runtime, Self, Context, Draw5Index, Y, DrawMode);
		}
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
		{
			return EquipmentLogic::Draw6(Runtime, Self, DrawContext, Draw6Index, IncomingUnused, DrawMode);
		}
		default:
		{
			return ItemLogic::Draw6(Runtime, Self, DrawContext, Draw6Index, IncomingUnused, DrawMode);
		}
	}
}

GameValue Behavior::ItemItemName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Consumable:
		{
			return ConsumableLogic::ItemName(Runtime, Self);
		}
		case Kind::Equipment:
		{
			return EquipmentLogic::ItemName(Runtime, Self);
		}
		default:
		{
			return ItemLogic::ItemName(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemItemType(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::ItemType(Runtime, Self);
		}
		default:
		{
			return ItemLogic::ItemType(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemLevelDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::LevelDescription(Runtime, Self);
		}
		default:
		{
			return ItemLogic::LevelDescription(Runtime, Self);
		}
	}
}

bool Behavior::ItemMatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::MatchesClass(Runtime, Self, ClassIndex);
		}
		default:
		{
			return ItemLogic::MatchesClass(Runtime, Self, ClassIndex);
		}
	}
}

bool Behavior::ItemMeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::MeetsLevelRequirement(Runtime, Self, Level);
		}
		default:
		{
			return ItemLogic::MeetsLevelRequirement(Runtime, Self, Level);
		}
	}
}

GameValue Behavior::ItemModifierAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::ModifierAt(Runtime, Self, Index);
		}
		default:
		{
			return ItemLogic::ModifierAt(Runtime, Self, Index);
		}
	}
}

GameValue Behavior::ItemModifierCount(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::ModifierCount(Runtime, Self);
		}
		default:
		{
			return ItemLogic::ModifierCount(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemNameColor(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::NameColor(Runtime, Self);
		}
		default:
		{
			return ItemLogic::NameColor(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemNameColorCode(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::NameColorCode(Runtime, Self);
		}
		default:
		{
			return ItemLogic::NameColorCode(Runtime, Self);
		}
	}
}

void Behavior::ItemPanelDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue X, GameValue Y)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentPanel:
		{
			return EquipmentPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		case Kind::FusionPanel:
		{
			return FusionPanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		case Kind::PricePanel:
		{
			return PricePanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		case Kind::TradePanel:
		{
			return TradePanelLogic::Draw(Runtime, Self, DrawContext, X, Y);
		}
		default:
		{
			return ItemPanelLogic::Draw2(Runtime, Self, DrawContext, X, Y);
		}
	}
}

GameValue Behavior::ItemPurchasePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::PurchasePrice(Runtime, Self);
		}
		default:
		{
			return ItemLogic::PurchasePrice(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemQualityRank(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::QualityRank(Runtime, Self);
		}
		default:
		{
			return ItemLogic::QualityRank(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemRequiredLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::RequiredLevel(Runtime, Self);
		}
		default:
		{
			return ItemLogic::RequiredLevel(Runtime, Self);
		}
	}
}

void Behavior::ItemRollAttributes(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::RollAttributes(Runtime, Self);
		}
		default:
		{
			return ItemLogic::RollAttributes(Runtime, Self);
		}
	}
}

void Behavior::ItemRollModifiers(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::RollModifiers(Runtime, Self);
		}
		default:
		{
			return ItemLogic::RollModifiers(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemSellPrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::SellPrice(Runtime, Self);
		}
		default:
		{
			return ItemLogic::SellPrice(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemSkillIndex(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::SkillIndex(Runtime, Self);
		}
		default:
		{
			return ItemLogic::SkillIndex(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemSlot(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::Slot(Runtime, Self);
		}
		default:
		{
			return ItemLogic::Slot(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemStatDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::StatDescription(Runtime, Self);
		}
		default:
		{
			return ItemLogic::StatDescription(Runtime, Self);
		}
	}
}

void Behavior::ItemSwapWith(Engine& Runtime, GameValue Self, GameValue Item)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::SwapWith(Runtime, Self, Item);
		}
		default:
		{
			return ItemLogic::SwapWith(Runtime, Self, Item);
		}
	}
}

GameValue Behavior::ItemTypeDescription(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::TypeDescription(Runtime, Self);
		}
		default:
		{
			return ItemLogic::TypeDescription(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemTypeName(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::TypeName(Runtime, Self);
		}
		default:
		{
			return ItemLogic::TypeName(Runtime, Self);
		}
	}
}

void Behavior::ItemUpgrade(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::Upgrade(Runtime, Self);
		}
		default:
		{
			return ItemLogic::Upgrade(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemUpgradePercent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::UpgradePercent(Runtime, Self);
		}
		default:
		{
			return ItemLogic::UpgradePercent(Runtime, Self);
		}
	}
}

GameValue Behavior::ItemUpgradePrice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::UpgradePrice(Runtime, Self);
		}
		default:
		{
			return ItemLogic::UpgradePrice(Runtime, Self);
		}
	}
}

void Behavior::ItemUpgradeToLimit(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::UpgradeToLimit(Runtime, Self);
		}
		default:
		{
			return ItemLogic::UpgradeToLimit(Runtime, Self);
		}
	}
}

void Behavior::ItemWriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Equipment:
		{
			return EquipmentLogic::WriteRecord(Runtime, Self, DataOutputStream);
		}
		default:
		{
			return ItemLogic::WriteRecord(Runtime, Self, DataOutputStream);
		}
	}
}

void Behavior::LabelRowDraw(
	Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue DrawIndex, GameValue Y, GameValue DrawMode)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CaptionRow:
		{
			return CaptionRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::ColoredRow:
		{
			return ColoredRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::FontRow:
		{
			return FontRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::FractionRow:
		{
			return FractionRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::HighlightRow:
		{
			return HighlightRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::IconRow:
		{
			return IconRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::RichTextRow:
		{
			return RichTextRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::SkillRow:
		{
			return SkillRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::StyledRow:
		{
			return StyledRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::TextRow:
		{
			return TextRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		case Kind::ValueRow:
		{
			return ValueRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
		default:
		{
			return LabelRowLogic::Draw(Runtime, Self, DrawContext, DrawIndex, Y, DrawMode);
		}
	}
}

GameValue Behavior::LabelRowMeasureHeight(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CaptionRow:
		{
			return CaptionRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::ColoredRow:
		{
			return ColoredRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::FontRow:
		{
			return FontRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::FractionRow:
		{
			return FractionRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::HighlightRow:
		{
			return HighlightRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::IconRow:
		{
			return IconRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::RichTextRow:
		{
			return RichTextRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::SkillRow:
		{
			return SkillRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::StyledRow:
		{
			return StyledRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::TextRow:
		{
			return TextRowLogic::MeasureHeight(Runtime, Self);
		}
		case Kind::ValueRow:
		{
			return ValueRowLogic::MeasureHeight(Runtime, Self);
		}
		default:
		{
			return LabelRowLogic::MeasureHeight(Runtime, Self);
		}
	}
}

GameValue Behavior::LabelRowMeasureWidth(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CaptionRow:
		{
			return CaptionRowLogic::MeasureWidth(Runtime, Self);
		}
		case Kind::FontRow:
		{
			return FontRowLogic::MeasureWidth(Runtime, Self);
		}
		case Kind::StyledRow:
		{
			return StyledRowLogic::MeasureWidth(Runtime, Self);
		}
		case Kind::TextRow:
		{
			return TextRowLogic::MeasureWidth(Runtime, Self);
		}
		case Kind::ValueRow:
		{
			return ValueRowLogic::MeasureWidth(Runtime, Self);
		}
		default:
		{
			return LabelRowLogic::MeasureWidth(Runtime, Self);
		}
	}
}

void Behavior::MiniMapPanelDraw2(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::FastTravelPanel:
		{
			return FastTravelPanelLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return MiniMapPanelLogic::Draw2(Runtime, Self, Context);
		}
	}
}

GameValue Behavior::MovementTargetActorChance(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::ActorChance(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::ActorChance(Runtime, Self);
		}
	}
}

bool Behavior::MovementTargetCanGrantRewards(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::CanGrantRewards(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::CanGrantRewards(Runtime, Self);
		}
	}
}

bool Behavior::MovementTargetCanUseSkill(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::CanUseSkill(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::CanUseSkill(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetFinalRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::FinalRoom(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::FinalRoom(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetInitialRoom(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::InitialRoom(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::InitialRoom(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetNextEnemyType(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::NextEnemyType(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::NextEnemyType(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::ReadRoomValues(Runtime, Self, RoomIndex);
		}
		default:
		{
			return MovementTargetLogic::ReadRoomValues(Runtime, Self, RoomIndex);
		}
	}
}

GameValue Behavior::MovementTargetRoomParameter(Engine& Runtime, GameValue Self, GameValue ParameterIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::RoomParameter(Runtime, Self, ParameterIndex);
		}
		default:
		{
			return MovementTargetLogic::RoomParameter(Runtime, Self, ParameterIndex);
		}
	}
}

GameValue Behavior::MovementTargetStageMaximumLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::StageMaximumLevel(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::StageMaximumLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetStageMinimumLevel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::StageMinimumLevel(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::StageMinimumLevel(Runtime, Self);
		}
	}
}

GameValue Behavior::MovementTargetStageVariant(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::StageVariant(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::StageVariant(Runtime, Self);
		}
	}
}

void Behavior::MovementTargetUpdateRewards(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Campaign:
		{
			return CampaignLogic::CreateVictoryPanel(Runtime, Self);
		}
		default:
		{
			return MovementTargetLogic::UpdateRewards(Runtime, Self);
		}
	}
}

void Behavior::OptionPanelActivateChoice(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::ActivateChoice(Runtime, Self);
		}
		default:
		{
			return OptionPanelLogic::ActivateChoice(Runtime, Self);
		}
	}
}

void Behavior::OptionPanelHandleAction(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DifficultyPicker:
		{
			return DifficultyPickerLogic::HandleAction(Runtime, Self);
		}
		case Kind::FusionOptions:
		{
			return FusionOptionsLogic::HandleAction(Runtime, Self);
		}
		case Kind::GameMenu:
		{
			return GameMenuLogic::HandleAction(Runtime, Self);
		}
		case Kind::InventoryActions:
		{
			return InventoryActionsLogic::HandleItemAction(Runtime, Self);
		}
		case Kind::ShortcutPicker:
		{
			return ShortcutPickerLogic::HandleAction(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return SkillActionsLogic::HandleAction(Runtime, Self);
		}
		case Kind::TownActions:
		{
			return TownActionsLogic::HandleAction(Runtime, Self);
		}
		case Kind::UpgradeOptions:
		{
			return UpgradeOptionsLogic::HandleUpgradeAction(Runtime, Self);
		}
		default:
		{
			return OptionPanelLogic::HandleAction(Runtime, Self);
		}
	}
}

void Behavior::OverlayDraw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HudPainter:
		{
			return HudPainterLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ActionPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::DialoguePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FastTravelPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StatsPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SlotAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TransitionAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::OptionPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ClassHelp:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::RewardDialog:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::AboutPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::PricePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::VolumePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HeroPicker:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SellAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeOptions:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LoadSlotPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ExitAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MessagePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::BattlefieldPicker:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::BuyAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SlotPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FusionPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SelectionPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::EquipmentPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SaveAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MiniMapPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HeroPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ConfirmRewardAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::DifficultyPicker:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::PortraitDialogue:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TextPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TravelAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FusionOptions:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SceneDialogue:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TradePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StagePicker:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HelpPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::GameMenu:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ImagePanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeReward:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SkillActions:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ShortcutPicker:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LevelWarning:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::EquipmentPreview:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::InventoryActions:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::CreateSlotPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ItemPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryDialogue:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TownActions:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Notification:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SkillPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::QuantityPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Panel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::QuestPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::VictoryPanel:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ChoiceAction:
		{
			return PanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StageEntryScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MovementTarget:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::WorldMapScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::CombatTutorial:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StorySlides:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Movement:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::NextScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TravelScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TitleScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LogoScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MissionScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::PanelStack:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Scene:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Campaign:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Combat:
		{
			return PanelStackLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::Draw(Runtime, Self, DrawContext);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for OverlayDraw");
		}
	}
}

bool Behavior::OverlayHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ActionPanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SlotAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TransitionAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SellAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ExitAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MessagePanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::BuyAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SaveAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ConfirmRewardAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TravelAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Notification:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::UpgradeAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::QuantityPanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ChoiceAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::BattlefieldPicker:
		{
			return BattlefieldPickerLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ClassHelp:
		{
			return ClassHelpLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Combat:
		{
			return CombatLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::EquipmentPanel:
		{
			return EquipmentPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FastTravelPanel:
		{
			return FastTravelPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FusionPanel:
		{
			return FusionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HeroPanel:
		{
			return HeroPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HudPainter:
		{
			return HudPainterLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ImagePanel:
		{
			return ImagePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LevelWarning:
		{
			return LevelWarningLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MiniMapPanel:
		{
			return MiniMapPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Movement:
		{
			return MovementLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::OptionPanel:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::UpgradeOptions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SelectionPanel:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::DifficultyPicker:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FusionOptions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::GameMenu:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SkillActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ShortcutPicker:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::InventoryActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TownActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TextPanel:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ItemPanel:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::PanelStack:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Scene:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Panel:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::VictoryPanel:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::PricePanel:
		{
			return PricePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::QuestPanel:
		{
			return QuestPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::RewardDialog:
		{
			return RewardDialogLogic::HandleInput(Runtime, Self, Button);
		}
		case Kind::UpgradeReward:
		{
			return RewardDialogLogic::HandleInput(Runtime, Self, Button);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HeroPicker:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LoadSlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::CreateSlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StagePicker:
		{
			return StagePickerLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TradePanel:
		{
			return TradePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::VolumePanel:
		{
			return VolumePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::HandleKey(Runtime, Self, Button);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for OverlayHandleKey");
		}
	}
}

bool Behavior::OverlayPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::BattlefieldPicker:
		{
			return BattlefieldPickerLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MovementTarget:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Movement:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Campaign:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Combat:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::EquipmentPanel:
		{
			return EquipmentPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::HeroPanel:
		{
			return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::HudPainter:
		{
			return HudPainterLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::FusionPanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TradePanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ItemPanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MessagePanel:
		{
			return MessagePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ActionPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StageEntryScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::DialoguePanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::FastTravelPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SlotAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TransitionAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::OptionPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ClassHelp:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::RewardDialog:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::VolumePanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::HeroPicker:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SellAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::LoadSlotPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ExitAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::BuyAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SlotPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StoryScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StorySlides:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SaveAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MiniMapPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ConfirmRewardAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::PortraitDialogue:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TextPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TravelAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SceneDialogue:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StagePicker:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::NextScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::HelpPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ImagePanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::UpgradeReward:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::LevelWarning:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TravelScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::CreateSlotPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StoryDialogue:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Notification:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::LogoScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::UpgradeAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MissionScene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::PanelStack:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::QuantityPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Scene:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Panel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::QuestPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::VictoryPanel:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StoryAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ChoiceAction:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::PricePanel:
		{
			return PricePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::HandlePointer(Runtime, Self, PointerX, PointerY);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for OverlayPointerDown");
		}
	}
}

void Behavior::OverlayTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::StoryDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::HudPainter:
		{
			return HudPainterLogic::Tick(Runtime, Self);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::Tick(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::ActionPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::FastTravelPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::StatsPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::SlotAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::TransitionAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::OptionPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ClassHelp:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::RewardDialog:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::AboutPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::PricePanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::VolumePanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::SellAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ExitAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::MessagePanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::BattlefieldPicker:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::BuyAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::FusionPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::SaveAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::MiniMapPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::HeroPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ConfirmRewardAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::SoundPrompt:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::TravelAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::TradePanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::StagePicker:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::HelpPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ImagePanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeReward:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::LevelWarning:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::EquipmentPreview:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ItemPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::Notification:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::SkillPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::QuantityPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::Panel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::QuestPanel:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::StoryAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::ChoiceAction:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
		case Kind::PanelStack:
		{
			return PanelStackLogic::Tick(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Movement:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::SceneTransition:
		{
			return SceneTransitionLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::HeroPicker:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::LoadSlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::CreateSlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::Tick(Runtime, Self);
		}
		case Kind::TextPanel:
		{
			return TextPanelLogic::Tick(Runtime, Self);
		}
		case Kind::VictoryPanel:
		{
			return VictoryPanelLogic::Tick(Runtime, Self);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::Tick(Runtime, Self);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for OverlayTick");
		}
	}
}

void Behavior::PanelClose(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::WorldMapScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::StorySlides:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::Movement:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::LogoScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::Combat:
		{
			return SceneLogic::ReleaseBuffers(Runtime, Self);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::Close(Runtime, Self);
		}
		default:
		{
			return PanelLogic::Close(Runtime, Self);
		}
	}
}

void Behavior::PanelDraw(Engine& Runtime, GameValue Self, GameValue Context)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::MovementTarget:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::WorldMapScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::CombatTutorial:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::StoryScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::StorySlides:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::Movement:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::NextScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::TravelScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::TitleScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::LogoScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::MissionScene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::PanelStack:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::Scene:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::Campaign:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::Combat:
		{
			return PanelStackLogic::Draw(Runtime, Self, Context);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::Draw(Runtime, Self, Context);
		}
		default:
		{
			return PanelLogic::Draw(Runtime, Self, Context);
		}
	}
}

void Behavior::PanelDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::BattlefieldPicker:
		{
			return BattlefieldPickerLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SlotAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ExitAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SaveAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ConfirmRewardAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TravelAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Notification:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ChoiceAction:
		{
			return ChoiceActionLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ClassHelp:
		{
			return ClassHelpLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MovementTarget:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Movement:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Campaign:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Combat:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryDialogue:
		{
			return DialoguePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StatsPanel:
		{
			return HeroPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HeroPanel:
		{
			return HeroPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::EquipmentPreview:
		{
			return HeroPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SkillPanel:
		{
			return HeroPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ImagePanel:
		{
			return ImagePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::PricePanel:
		{
			return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FusionPanel:
		{
			return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::EquipmentPanel:
		{
			return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TradePanel:
		{
			return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ItemPanel:
		{
			return ItemPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LevelWarning:
		{
			return LevelWarningLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MessagePanel:
		{
			return MessagePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FastTravelPanel:
		{
			return MiniMapPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MiniMapPanel:
		{
			return MiniMapPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::OptionPanel:
		{
			return OptionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TransitionAction:
		{
			return QuantityPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SellAction:
		{
			return QuantityPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::BuyAction:
		{
			return QuantityPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::QuantityPanel:
		{
			return QuantityPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::QuestPanel:
		{
			return QuestPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::RewardDialog:
		{
			return RewardDialogLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeReward:
		{
			return RewardDialogLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Scene:
		{
			return SceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::HeroPicker:
		{
			return SlotPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::LoadSlotPanel:
		{
			return SlotPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::SlotPanel:
		{
			return SlotPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::CreateSlotPanel:
		{
			return SlotPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StagePicker:
		{
			return StagePickerLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TextPanel:
		{
			return TextPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::VictoryPanel:
		{
			return VictoryPanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::VolumePanel:
		{
			return VolumePanelLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		default:
		{
			return PanelLogic::DrawContent(Runtime, Self, DrawContext);
		}
	}
}

GameValue Behavior::PanelEventsLabels(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::OfflineRequest:
		{
			return OfflineRequestLogic::UnavailableList(Runtime, Self);
		}
		case Kind::OfflineService:
		{
			return OfflineRequestLogic::UnavailableList(Runtime, Self);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for PanelEventsLabels");
		}
	}
}

bool Behavior::PanelHandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::MovementTarget:
		{
			return CombatLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::Movement:
		{
			return CombatLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::Campaign:
		{
			return CombatLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::Combat:
		{
			return CombatLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::FastTravelPanel:
		{
			return FastTravelPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::MessagePanel:
		{
			return MessagePanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::MiniMapPanel:
		{
			return MiniMapPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::TransitionAction:
		{
			return QuantityPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::SellAction:
		{
			return QuantityPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::BuyAction:
		{
			return QuantityPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::QuantityPanel:
		{
			return QuantityPanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::HandleHeldKey(Runtime, Self, Button);
		}
		default:
		{
			return PanelLogic::HandleHeldKey(Runtime, Self, Button);
		}
	}
}

bool Behavior::PanelHandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ActionPanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SlotAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TransitionAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SellAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ExitAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MessagePanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::BuyAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SaveAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ConfirmRewardAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TravelAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Notification:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::UpgradeAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::QuantityPanel:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ChoiceAction:
		{
			return ActionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::BattlefieldPicker:
		{
			return BattlefieldPickerLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ClassHelp:
		{
			return ClassHelpLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Combat:
		{
			return CombatLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryDialogue:
		{
			return DialoguePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::EquipmentPanel:
		{
			return EquipmentPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FastTravelPanel:
		{
			return FastTravelPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FusionPanel:
		{
			return FusionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HelpPanel:
		{
			return HelpPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HeroPanel:
		{
			return HeroPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ImagePanel:
		{
			return ImagePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LevelWarning:
		{
			return LevelWarningLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MiniMapPanel:
		{
			return MiniMapPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Movement:
		{
			return MovementLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::OptionPanel:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::UpgradeOptions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SelectionPanel:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::DifficultyPicker:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::FusionOptions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::GameMenu:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SkillActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::ShortcutPicker:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::InventoryActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TownActions:
		{
			return OptionPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::PricePanel:
		{
			return PricePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::QuestPanel:
		{
			return QuestPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::RewardDialog:
		{
			return RewardDialogLogic::HandleInput(Runtime, Self, Button);
		}
		case Kind::UpgradeReward:
		{
			return RewardDialogLogic::HandleInput(Runtime, Self, Button);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::HeroPicker:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::LoadSlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::CreateSlotPanel:
		{
			return SlotPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StagePicker:
		{
			return StagePickerLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::TradePanel:
		{
			return TradePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::VolumePanel:
		{
			return VolumePanelLogic::HandleKey(Runtime, Self, Button);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::HandleKey(Runtime, Self, Button);
		}
		default:
		{
			return PanelLogic::HandleKey(Runtime, Self, Button);
		}
	}
}

void Behavior::PanelOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::OnDetach(Runtime, Self);
		}
		case Kind::StagePicker:
		{
			return StagePickerLogic::OnDetach(Runtime, Self);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::OnDetach(Runtime, Self);
		}
		case Kind::StoryAction:
		{
			return StoryActionLogic::OnDetach(Runtime, Self);
		}
		case Kind::TradePanel:
		{
			return TradePanelLogic::OnDetach(Runtime, Self);
		}
		default:
		{
			return PanelLogic::OnDetach(Runtime, Self);
		}
	}
}

bool Behavior::PanelPointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AboutPanel:
		{
			return AboutPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::BattlefieldPicker:
		{
			return BattlefieldPickerLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MovementTarget:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Movement:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Campaign:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Combat:
		{
			return CombatLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::EquipmentPanel:
		{
			return EquipmentPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::EquipmentPreview:
		{
			return EquipmentPreviewLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::HeroPanel:
		{
			return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::FusionPanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TradePanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ItemPanel:
		{
			return ItemPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::MessagePanel:
		{
			return MessagePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::PricePanel:
		{
			return PricePanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SkillPanel:
		{
			return SkillPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::SoundPrompt:
		{
			return SoundPromptLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::StatsPanel:
		{
			return StatsPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			return PanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
	}
}

bool Behavior::PanelPointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Movement:
		{
			return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Campaign:
		{
			return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::Combat:
		{
			return CombatLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
		default:
		{
			return PanelLogic::PointerUp(Runtime, Self, PointerX, PointerY);
		}
	}
}

void Behavior::PanelSetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::MovementTarget:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::WorldMapScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::CombatTutorial:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::StoryScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::StorySlides:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::Movement:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::NextScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::TravelScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::LogoScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::MissionScene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::Scene:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::Campaign:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		case Kind::Combat:
		{
			return SceneLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
		default:
		{
			return PanelLogic::SetBounds(Runtime, Self, Left, Top, Width, Height);
		}
	}
}

void Behavior::PanelStackOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Movement:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::UpdateLesson(Runtime, Self);
		}
		case Kind::WorldMapScene:
		{
			return SceneLogic::OnTick(Runtime, Self);
		}
		case Kind::StorySlides:
		{
			return SceneLogic::OnTick(Runtime, Self);
		}
		case Kind::LogoScene:
		{
			return SceneLogic::OnTick(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::OnTick(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::OnTick(Runtime, Self);
		}
		default:
		{
			return PanelStackLogic::OnTick(Runtime, Self);
		}
	}
}

void Behavior::PanelTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::DialoguePanel:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::PortraitDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::SceneDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::StoryDialogue:
		{
			return DialoguePanelLogic::Tick(Runtime, Self);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::Tick(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::PanelStack:
		{
			return PanelStackLogic::Tick(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Movement:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Scene:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
		case Kind::UpgradeOptions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SelectionPanel:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::DifficultyPicker:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::FusionOptions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::GameMenu:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SkillActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::ShortcutPicker:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::InventoryActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::TownActions:
		{
			return SelectionPanelLogic::Tick(Runtime, Self);
		}
		case Kind::HeroPicker:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::LoadSlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::SlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::CreateSlotPanel:
		{
			return SlotPanelLogic::Tick(Runtime, Self);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::Tick(Runtime, Self);
		}
		case Kind::TextPanel:
		{
			return TextPanelLogic::Tick(Runtime, Self);
		}
		case Kind::VictoryPanel:
		{
			return VictoryPanelLogic::Tick(Runtime, Self);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::Tick(Runtime, Self);
		}
		default:
		{
			return PanelLogic::Tick(Runtime, Self);
		}
	}
}

void Behavior::PortraitDialogueFinishDialogue(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StoryDialogue:
		{
			return StoryDialogueLogic::FinishDialogue(Runtime, Self);
		}
		default:
		{
			return PortraitDialogueLogic::FinishDialogue(Runtime, Self);
		}
	}
}

void Behavior::RewardDialogGrant(Engine& Runtime, GameValue Self, GameValue GrantInput)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::UpgradeReward:
		{
			return UpgradeRewardLogic::Grant(Runtime, Self, GrantInput);
		}
		default:
		{
			return RewardDialogLogic::Grant(Runtime, Self, GrantInput);
		}
	}
}

void Behavior::SceneAdvanceIntro(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::AdvanceIntro(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::AdvanceIntro(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::AdvanceIntro(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::AdvanceIntro(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::AdvanceIntro(Runtime, Self);
		}
		default:
		{
			return SceneLogic::AdvanceIntro(Runtime, Self);
		}
	}
}

void Behavior::SceneDraw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Movement:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Campaign:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::Combat:
		{
			return CombatLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::DrawContent(Runtime, Self, DrawContext);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::Draw(Runtime, Self, DrawContext);
		}
		default:
		{
			return SceneLogic::Draw(Runtime, Self, DrawContext);
		}
	}
}

void Behavior::SceneDraw2(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Movement:
		{
			return CombatLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Combat:
		{
			return CombatLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::Draw2(Runtime, Self, DrawContext);
		}
		default:
		{
			return SceneLogic::Draw2(Runtime, Self, DrawContext);
		}
	}
}

void Behavior::SceneDrawIntro(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::Draw(Runtime, Self, DrawContext);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::Draw(Runtime, Self, DrawContext);
		}
		default:
		{
			return SceneLogic::DrawIntro(Runtime, Self, DrawContext);
		}
	}
}

bool Behavior::SceneHasIntro(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::HasIntro(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::HasIntro(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::HasIntro(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::HasIntro(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::HasIntro(Runtime, Self);
		}
		default:
		{
			return SceneLogic::HasIntro(Runtime, Self);
		}
	}
}

void Behavior::SceneLoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::Combat:
		{
			return CombatLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::Movement:
		{
			return MovementLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
		default:
		{
			return SceneLogic::LoadStep(Runtime, Self, StepIndex);
		}
	}
}

void Behavior::SceneOnSceneEvent(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return CombatLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return CombatLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::Movement:
		{
			return CombatLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return CombatLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::Combat:
		{
			return CombatLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::LogoScene:
		{
			return LogoSceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::OnSceneEvent(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::OnSceneEvent(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnSceneEvent(Runtime, Self);
		}
	}
}

void Behavior::SceneOnTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MovementTarget:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Movement:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::Combat:
		{
			return CombatLogic::OnTick(Runtime, Self);
		}
		case Kind::CombatTutorial:
		{
			return CombatTutorialLogic::UpdateLesson(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::StoryScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::MissionScene:
		{
			return StorySceneLogic::OnTick(Runtime, Self);
		}
		case Kind::TitleScene:
		{
			return TitleSceneLogic::OnTick(Runtime, Self);
		}
		default:
		{
			return SceneLogic::OnTick(Runtime, Self);
		}
	}
}

void Behavior::SceneTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::LogoScene:
		{
			return LogoSceneLogic::Tick(Runtime, Self);
		}
		case Kind::MovementTarget:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::Campaign:
		{
			return MovementTargetLogic::Tick(Runtime, Self);
		}
		case Kind::StorySlides:
		{
			return StorySlidesLogic::Tick(Runtime, Self);
		}
		case Kind::WorldMapScene:
		{
			return WorldMapSceneLogic::Tick(Runtime, Self);
		}
		default:
		{
			return SceneLogic::Tick(Runtime, Self);
		}
	}
}

void Behavior::SlotPanelActivateSlot(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CreateSlotPanel:
		{
			return CreateSlotPanelLogic::AddSlotAction(Runtime, Self);
		}
		case Kind::HeroPicker:
		{
			return HeroPickerLogic::AddClassHelp(Runtime, Self);
		}
		case Kind::LoadSlotPanel:
		{
			return LoadSlotPanelLogic::ActivateSlot(Runtime, Self);
		}
		default:
		{
			return SlotPanelLogic::ActivateSlot(Runtime, Self);
		}
	}
}

void Behavior::SlotPanelCancel(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CreateSlotPanel:
		{
			return CreateSlotPanelLogic::AddHeroPicker(Runtime, Self);
		}
		default:
		{
			return SlotPanelLogic::Cancel(Runtime, Self);
		}
	}
}

GameValue Behavior::SlotPanelCreatePreview(Engine& Runtime, GameValue Self, GameValue Index)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CreateSlotPanel:
		{
			return CreateSlotPanelLogic::CreatePreview(Runtime, Self, Index);
		}
		case Kind::HeroPicker:
		{
			return HeroPickerLogic::CreatePreview(Runtime, Self, Index);
		}
		case Kind::LoadSlotPanel:
		{
			return LoadSlotPanelLogic::CreatePreview(Runtime, Self, Index);
		}
		default:
		{
			return SlotPanelLogic::CreatePreview(Runtime, Self, Index);
		}
	}
}

GameValue Behavior::SlotPanelSlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CreateSlotPanel:
		{
			return CreateSlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
		}
		case Kind::HeroPicker:
		{
			return HeroPickerLogic::SlotImage(Runtime, Self, SlotImageInput);
		}
		case Kind::LoadSlotPanel:
		{
			return LoadSlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
		}
		default:
		{
			return SlotPanelLogic::SlotImage(Runtime, Self, SlotImageInput);
		}
	}
}

GameValue Behavior::SlotPanelSlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::CreateSlotPanel:
		{
			return CreateSlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
		}
		case Kind::HeroPicker:
		{
			return HeroPickerLogic::SlotText(Runtime, Self, SlotTextInput);
		}
		case Kind::LoadSlotPanel:
		{
			return LoadSlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
		}
		default:
		{
			return SlotPanelLogic::SlotText(Runtime, Self, SlotTextInput);
		}
	}
}

void Behavior::StoryScenePrepareStory(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::MissionScene:
		{
			return MissionSceneLogic::PrepareStory(Runtime, Self);
		}
		case Kind::NextScene:
		{
			return NextSceneLogic::PrepareStory(Runtime, Self);
		}
		case Kind::StageEntryScene:
		{
			return StageEntrySceneLogic::PrepareStory(Runtime, Self);
		}
		case Kind::TravelScene:
		{
			return TravelSceneLogic::CreateMovement(Runtime, Self);
		}
		default:
		{
			return StorySceneLogic::PrepareStory(Runtime, Self);
		}
	}
}

void Behavior::TextListenerOnFailure(Engine& Runtime, GameValue Self, GameValue InputText)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RewardDialog:
		{
			return RewardDialogLogic::ShowFailure(Runtime, Self, InputText);
		}
		case Kind::UpgradeReward:
		{
			return RewardDialogLogic::ShowFailure(Runtime, Self, InputText);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for TextListenerOnFailure");
		}
	}
}

void Behavior::TextListenerOnSuccess(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::RewardDialog:
		{
			return RewardDialogLogic::ApplyReward(Runtime, Self);
		}
		case Kind::UpgradeReward:
		{
			return RewardDialogLogic::ApplyReward(Runtime, Self);
		}
		default:
		{
			throw std::runtime_error("Invalid receiver type for TextListenerOnSuccess");
		}
	}
}

void Behavior::WorldObjectDraw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::HitActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::Draw2(Runtime, Self, Context, RangeMath);
		}
		case Kind::PursuitActor:
		{
			return PursuitActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::StoryObject:
		{
			return StoryObjectLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		case Kind::TargetActor:
		{
			return TargetActorLogic::Draw(Runtime, Self, Context, RangeMath);
		}
		default:
		{
			return WorldObjectLogic::Draw(Runtime, Self, Context, RangeMath);
		}
	}
}

void Behavior::WorldObjectDrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue RangeMath)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorGroup:
		{
			return ActorGroupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::SceneObject:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::StoryObject:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::AnimatedObject:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ShadowCurse:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::GoldPickup:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CombatAura:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::MapSprite:
		{
			return AnimatedObjectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::HitActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CompanionEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CompanionGlow:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::MovingActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ActorFollower:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::HitText:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::EnemyActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ActorOwner:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::AttachedEnemy:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::Companion:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CombatActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::StatusActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::DamageActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::BattleUnit:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::TrackingActor:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::EffectPulse:
		{
			return EffectPulseLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::AimingHero:
		{
			return HeroActorLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::InteractiveObject:
		{
			return InteractiveObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::MapObject:
		{
			return InteractiveObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::MapLayer:
		{
			return MapLayerLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::OffsetEffect:
		{
			return OffsetEffectLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::PortalSprite:
		{
			return PortalSpriteLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::QuestMarker:
		{
			return QuestMarkerLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::SelectionIcon:
		{
			return SelectionIconLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::SkillHero:
		{
			return SkillHeroLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		case Kind::StoryGroup:
		{
			return StoryGroupLogic::Draw(Runtime, Self, DrawContext, RangeMath);
		}
		default:
		{
			return WorldObjectLogic::DrawContent(Runtime, Self, DrawContext, RangeMath);
		}
	}
}

GameValue Behavior::WorldObjectGetX(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::AimingHero:
		{
			return AimingHeroLogic::GetX(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::GetX(Runtime, Self);
		}
		default:
		{
			return WorldObjectLogic::GetX(Runtime, Self);
		}
	}
}

void Behavior::WorldObjectOnAttach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StoryGroup:
		{
			return ActorGroupLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorGroup:
		{
			return ActorGroupLogic::OnAttach(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnAttach(Runtime, Self);
		}
		case Kind::SceneObject:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::StoryObject:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::AnimatedObject:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ShadowCurse:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::GoldPickup:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatAura:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::MapSprite:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::PortalSprite:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ItemPickup:
		{
			return AnimatedObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnAttach(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnAttach(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return CurseCasterLogic::OnAttach(Runtime, Self);
		}
		case Kind::InteractiveObject:
		{
			return InteractiveObjectLogic::OnAttach(Runtime, Self);
		}
		case Kind::MapLayer:
		{
			return MapLayerLogic::OnAttach(Runtime, Self);
		}
		case Kind::MapObject:
		{
			return MapObjectLogic::OnAttach(Runtime, Self);
		}
		default:
		{
			return WorldObjectLogic::OnAttach(Runtime, Self);
		}
	}
}

void Behavior::WorldObjectOnDetach(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StoryGroup:
		{
			return ActorGroupLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorGroup:
		{
			return ActorGroupLogic::OnDetach(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::OnDetach(Runtime, Self);
		}
		case Kind::SceneObject:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::StoryObject:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::AnimatedObject:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ShadowCurse:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatAura:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::MapSprite:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::PortalSprite:
		{
			return AnimatedObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::OnDetach(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return CompanionGlowLogic::OnDetach(Runtime, Self);
		}
		case Kind::GoldPickup:
		{
			return GoldPickupLogic::OnDetach(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::OnDetach(Runtime, Self);
		}
		case Kind::InteractiveObject:
		{
			return InteractiveObjectLogic::OnDetach(Runtime, Self);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::OnDetach(Runtime, Self);
		}
		case Kind::MapLayer:
		{
			return MapLayerLogic::OnDetach(Runtime, Self);
		}
		case Kind::MapObject:
		{
			return MapObjectLogic::OnDetach(Runtime, Self);
		}
		default:
		{
			return WorldObjectLogic::OnDetach(Runtime, Self);
		}
	}
}

void Behavior::WorldObjectSetActive(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::HitActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::MovingActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::ActorFollower:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::EnemyActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::AttachedEnemy:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::CombatActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::StatusActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::DamageActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		case Kind::TrackingActor:
		{
			return CombatActorLogic::SetActive(Runtime, Self, Enabled);
		}
		default:
		{
			return WorldObjectLogic::SetActive(Runtime, Self, Enabled);
		}
	}
}

void Behavior::WorldObjectSetPosition(
	Engine& Runtime, GameValue Self, GameValue Position, GameValue Elevation, GameValue WorldY)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::EffectPulse:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::TargetActor:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::HitActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::AimingHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::HeroActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CurseHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::SkillHero:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::CurseCaster:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
		default:
		{
			return WorldObjectLogic::SetPosition(Runtime, Self, Position, Elevation, WorldY);
		}
	}
}

void Behavior::WorldObjectTick(Engine& Runtime, GameValue Self)
{
	switch (Runtime.ObjectKind(Self))
	{
		case Kind::StoryGroup:
		{
			return ActorGroupLogic::Tick(Runtime, Self);
		}
		case Kind::ActorGroup:
		{
			return ActorGroupLogic::Tick(Runtime, Self);
		}
		case Kind::AimingHero:
		{
			return AimingHeroLogic::Tick(Runtime, Self);
		}
		case Kind::SceneObject:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::StoryObject:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::AnimatedObject:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ShadowCurse:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::MapSprite:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::PortalSprite:
		{
			return AnimatedObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ActorModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::EffectTarget:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ScreenPulse:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::LinkedModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::CombatSceneEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::BattleEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::TimedEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::CombatLabel:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::SceneEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::MotionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::CaptionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::PositionEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::OffsetEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::TargetModifier:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::GroupEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ActorTextEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::DisplacementEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ShakeEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ActorEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::PursuitActor:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::BreakableObject:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::QuestMarker:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::FollowEffect:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::BattleObject:
		{
			return BattleObjectLogic::Tick(Runtime, Self);
		}
		case Kind::HitActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::CompanionEffect:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::CompanionGlow:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::MovingActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::ActorFollower:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::HitText:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::EnemyActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::ActorOwner:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::AttachedEnemy:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::Companion:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::CombatActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::StatusActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::DamageActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::BattleUnit:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::TrackingActor:
		{
			return BattleUnitLogic::Tick(Runtime, Self);
		}
		case Kind::CombatAura:
		{
			return CombatAuraLogic::Tick(Runtime, Self);
		}
		case Kind::EffectPulse:
		{
			return EffectPulseLogic::Tick(Runtime, Self);
		}
		case Kind::GoldPickup:
		{
			return GoldPickupLogic::Tick(Runtime, Self);
		}
		case Kind::HeroActor:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::CurseHero:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::SkillHero:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::CurseCaster:
		{
			return HeroActorLogic::Tick(Runtime, Self);
		}
		case Kind::InteractiveObject:
		{
			return InteractiveObjectLogic::Tick(Runtime, Self);
		}
		case Kind::MapObject:
		{
			return InteractiveObjectLogic::Tick(Runtime, Self);
		}
		case Kind::ItemPickup:
		{
			return ItemPickupLogic::Tick(Runtime, Self);
		}
		case Kind::SelectionIcon:
		{
			return SelectionIconLogic::Tick(Runtime, Self);
		}
		case Kind::TargetActor:
		{
			return TargetActorLogic::Tick(Runtime, Self);
		}
		default:
		{
			return WorldObjectLogic::Tick(Runtime, Self);
		}
	}
}
