#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void NotificationLogic::Cancel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	NotificationLogic::Confirm(Runtime, Self);
}

void NotificationLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	SaveGameLogic::SaveHeroSlots(Runtime);
	SaveGameLogic::SaveInventory(Runtime);
	const GameValue TitleScene = Runtime.New(Kind::TitleScene);
	TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
	GameLoopLogic::RequestScene(Runtime, TitleScene);
}

void NotificationLogic::InitializeNotification(
	Engine& Runtime, GameValue Self, GameValue IncomingStorySlides, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 0);
}

void RewardDialogLogic::AcceptReward(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return RewardDialogLogic::ApplyReward(Runtime, Self);
}

void RewardDialogLogic::ApplyReward(Engine& Runtime, GameValue Dialog)
{
	Frame Scope(Runtime, Dialog, __FUNCTION__);
	GameValue Reward = Runtime.Field(Dialog, FieldId::RewardDialogKind);
	GameValue Scene = GameLoopLogic::CurrentScene(Runtime);
	GameValue Names = Runtime.Static(Kind::UpgradeRates, Shared::RewardNames);
	Wide Message = Runtime.ToString(Runtime.At(Names, Reward)) + GameMessages::RewardDialogApplyRewardLabel;
	GameValue Popup = Runtime.New(Kind::ChoiceAction);
	ChoiceActionLogic::InitializeChoiceAction(Runtime, Popup, Runtime.String(Message), 0);
	SceneLogic::OpenPanel(Runtime, Scene, Popup);
	UpgradeRatesLogic::RecordReward(Runtime, Reward);
	Behavior::RewardDialogGrant(Runtime, Dialog, Reward);
	SaveGameLogic::Commit(Runtime);
	Behavior::PanelClose(Runtime, Dialog);
}

void RewardDialogLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceSkinLogic::Draw6(
		Runtime, Context, 0, 0, PanelLogic::GetWidth(Runtime, Self), LayoutRules::RewardDialogDraw6OriginY);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		0,
		LayoutRules::RewardDialogDraw6Y,
		Width,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 32));
	const GameValue RewardNames = Runtime.Static(Kind::UpgradeRates, Shared::RewardNames);
	const GameValue RewardName = Runtime.At(RewardNames, Runtime.Field(Self, FieldId::RewardDialogKind));
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		RewardName,
		0,
		RenderColors::White,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::RewardDialogDrawStyledTextY,
		33);
	RichTextLogic::Draw(Runtime,
		Runtime.Field(Self, FieldId::RewardDialogRichText),
		Context,
		LayoutRules::RewardDialogDrawX,
		LayoutRules::RewardDialogDrawY);
	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, PanelLogic::GetHeight(Runtime, Self), 36);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
}

void RewardDialogLogic::Grant(Engine& Runtime, GameValue Self, GameValue RewardIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (RewardIndex)
	{
		case 3:
		{
			SaveGameLogic::AddGold(Runtime, RewardRules::GoldPack);
			SaveGameLogic::AddItemCount(Runtime, 2, RewardRules::PackItems);
			break;
		}
		case 4:
		{
			SaveGameLogic::AddGold(Runtime, RewardRules::LevelPackGold);
			const GameValue Scene = GameLoopLogic::CurrentScene(Runtime);
			const bool InCombat = Runtime.Is(Scene, Kind::Combat);

			for (int Level = 0; Level < RewardRules::LevelPackLevels; ++Level)
			{
				const GameValue Hero = SaveGameLogic::CurrentHero(Runtime);
				const GameValue RequiredExperience = HeroStatsLogic::GetExperienceThreshold(Runtime, Hero);

				if (InCombat)
				{
					const GameValue Player = CombatLogic::GetPlayer(Runtime, Scene);
					HeroActorLogic::AwardExperience(Runtime, Player, RequiredExperience);
				}
				else
				{
					HeroStatsLogic::GainExperience(Runtime, Hero, RequiredExperience);
				}
			}

			break;
		}
		case 5:
		{
			SaveGameLogic::SelectSlot(Runtime, IntMath::Add(SaveGameLogic::SlotValue(Runtime), 5));
			HeroStatsLogic::ResetShortcuts(Runtime);
			HeroStatsLogic::RecalculateEquipmentStats(Runtime, SaveGameLogic::CurrentHero(Runtime));
			break;
		}
		default:
		{
			return;
		}
	}

	SaveGameLogic::SaveHeroSlots(Runtime);
	SaveGameLogic::SaveInventory(Runtime);
}

bool RewardDialogLogic::HandleInput(Engine& Runtime, GameValue Dialog, GameValue Button)
{
	Frame Scope(Runtime, Dialog, __FUNCTION__);

	if (Button == 64)
	{
		Behavior::PanelClose(Runtime, Dialog);
		return true;
	}

	if (Button != 32)
	{
		return true;
	}

	GameValue Reward = Runtime.Field(Dialog, FieldId::RewardDialogKind);

	if (Reward == 4 && SaveGameLogic::CurrentLevel(Runtime) + 5 > 99)
	{
		GameValue Names = Runtime.Static(Kind::UpgradeRates, Shared::RewardNames);
		Wide Prompt = GameMessages::RewardDialogHandleInputLabel;
		Prompt += Runtime.ToString(Runtime.At(Names, Reward));
		GameValue Scene = GameLoopLogic::CurrentScene(Runtime);
		GameValue Warning = Runtime.New(Kind::ConfirmRewardAction);
		ConfirmRewardActionLogic::InitializeConfirmRewardAction(Runtime, Warning, Dialog, Runtime.String(Prompt), 1);
		SceneLogic::OpenPanel(Runtime, Scene, Warning);
	}
	else
	{
		RewardDialogLogic::AcceptReward(Runtime, Dialog);
	}

	return true;
}

void RewardDialogLogic::InitializeRewardDialog(Engine& Runtime, GameValue Self, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	Runtime.SetField(Self, FieldId::RewardDialogKind, Code);
	const GameValue RichText = Runtime.New(Kind::RichText);
	const GameValue ServiceNameEntry =
		Runtime.At(Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesServiceNames), Code);
	RichTextLogic::InitializeRichText(
		Runtime, RichText, ServiceNameEntry, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 16), 10000);
	Runtime.SetField(Self, FieldId::RewardDialogRichText, RichText);
	RichTextLogic::LayoutLines(Runtime, Runtime.Field(Self, FieldId::RewardDialogRichText));
}

void RewardDialogLogic::ShowFailure(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	ChoiceActionLogic::InitializeChoiceAction(Runtime,
		ChoiceAction,
		Runtime.FinishText(Runtime.AppendText(
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::RewardDialogShowFailureLabel)), Text)),
		0);
	SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
	Behavior::PanelClose(Runtime, Self);
}

GameValue UpgradeOptionsLogic::GetItem(Engine& Runtime, GameValue UpgradeOptions)
{
	Frame Scope(Runtime, Kind::UpgradeOptions, __FUNCTION__);

	return Runtime.Field(UpgradeOptions, FieldId::UpgradeOptionsItem);
}

void UpgradeOptionsLogic::HandleUpgradeAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	SelectionPanelLogic::Close(Runtime, Self);
	const GameValue SelectedText = OptionPanelLogic::SelectedText(Runtime, Self);

	if (SelectedText == Runtime.Intern(GameMessages::SkillActionsHandleActionLabel))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		SceneLogic::OpenPanel(Runtime,
			CurrentScene,
			Behavior::ItemCreateMessagePanel(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::EquipmentPanelDrawLabel))
	{
		const GameValue Item = Runtime.Field(Self, FieldId::UpgradeOptionsItem);

		if (Behavior::ItemMatchesClass(Runtime, Item, SaveGameLogic::CurrentLevel2(Runtime)) == 0)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel));
			const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, SaveGameLogic::SlotName(Runtime));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel2));
			ChoiceActionLogic::InitializeChoiceAction(Runtime,
				ChoiceAction,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, ItemLogic::ColoredName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)))),
				0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}

		const GameValue Item2 = Runtime.Field(Self, FieldId::UpgradeOptionsItem);

		if (Behavior::ItemMeetsLevelRequirement(Runtime, Item2, SaveGameLogic::CurrentLevel(Runtime)) != 0)
		{
			const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
			HeroStatsLogic::ApplyItemBonuses(Runtime, CurrentHero, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
			return;
		}

		const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction2 = Runtime.New(Kind::ChoiceAction);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder4 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::EquipmentPanelDrawLabel));
		const GameValue TextBuilder5 = Runtime.AppendText(
			TextBuilder4, ItemLogic::ColoredName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		const GameValue TextBuilder6 =
			Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel3));
		const GameValue TextBuilder7 = Runtime.AppendNumber(
			TextBuilder6, Behavior::ItemRequiredLevel(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		ChoiceActionLogic::InitializeChoiceAction(Runtime,
			ChoiceAction2,
			Runtime.FinishText(Runtime.AppendText(
				TextBuilder7, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel4))),
			0);
		SceneLogic::OpenPanel(Runtime, CurrentScene2, ChoiceAction2);
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel5))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel6));
		const GameValue TextBuilder2 = Runtime.AppendText(
			TextBuilder, Behavior::ItemNameColorCode(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		const GameValue TextBuilder3 = Runtime.AppendText(
			TextBuilder2, Behavior::ItemDisplayName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		ChoiceActionLogic::InitializeChoiceAction(Runtime,
			ChoiceAction,
			Runtime.FinishText(Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2))),
			0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		ItemLogic::Clear(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel2))
	{
		const GameValue BasePrice = Behavior::ItemBasePrice(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));

		if (SaveGameLogic::Gold(Runtime) < BasePrice)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::BuyActionConfirmLabel2), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}

		const GameValue InventoryZ = SaveGameLogic::ActiveInventory(Runtime);

		if (InventoryLogic::InsertItem(Runtime, InventoryZ, Runtime.Field(Self, FieldId::UpgradeOptionsItem)) >= 0)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel7));
			const GameValue TextBuilder2 = Runtime.AppendText(
				TextBuilder, Behavior::ItemNameColorCode(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
			const GameValue TextBuilder3 = Runtime.AppendText(
				TextBuilder2, Behavior::ItemDisplayName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
			ChoiceActionLogic::InitializeChoiceAction(Runtime,
				ChoiceAction,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2))),
				0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			SaveGameLogic::AddGold(Runtime, IntMath::Subtract(0, BasePrice));
		}
		else
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel8), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		}

		Behavior::ItemRollAttributes(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel9))
	{
		const GameValue PurchasePrice =
			Behavior::ItemPurchasePrice(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));

		if (SaveGameLogic::Gold(Runtime) < PurchasePrice)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::BuyActionConfirmLabel2), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}

		const GameValue FreeSlot = InventoryLogic::FindFreeSlot(Runtime, SaveGameLogic::ActiveInventory(Runtime));

		if (FreeSlot >= 0)
		{
			Behavior::ItemRollModifiers(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
			const GameValue ItemListAAt =
				InventoryLogic::GetItemAt(Runtime, SaveGameLogic::ActiveInventory(Runtime), FreeSlot);
			Behavior::ItemCopyFrom(Runtime, ItemListAAt, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel7));
			const GameValue TextBuilder2 = Runtime.AppendText(
				TextBuilder, Behavior::ItemNameColorCode(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
			const GameValue TextBuilder3 = Runtime.AppendText(
				TextBuilder2, Behavior::ItemDisplayName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
			ChoiceActionLogic::InitializeChoiceAction(Runtime,
				ChoiceAction,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2))),
				0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			SaveGameLogic::AddGold(Runtime, IntMath::Subtract(0, PurchasePrice));
			ItemLogic::Clear(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
		}
		else
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel8), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		}

		SaveGameLogic::SaveHeroSlots(Runtime);
		SaveGameLogic::SaveInventory(Runtime);
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel5))
	{
		SaveGameLogic::AddGold(
			Runtime, Behavior::ItemSellPrice(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel10));
		const GameValue TextBuilder2 = Runtime.AppendText(
			TextBuilder, Behavior::ItemNameColorCode(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		const GameValue TextBuilder3 = Runtime.AppendText(
			TextBuilder2, Behavior::ItemDisplayName(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)));
		ChoiceActionLogic::InitializeChoiceAction(Runtime,
			ChoiceAction,
			Runtime.FinishText(Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2))),
			0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		ItemLogic::Clear(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel11))
	{
		const GameValue UpgradePrice =
			Behavior::ItemUpgradePrice(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));

		if (SaveGameLogic::Gold(Runtime) < UpgradePrice)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::BuyActionConfirmLabel2), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}

		SaveGameLogic::AddGold(Runtime, IntMath::Subtract(0, UpgradePrice));
		Behavior::ItemUpgrade(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem));

		if (SaveGameLogic::ItemValue(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)) >= 0)
		{
			HeroStatsLogic::RecalculateEquipmentStats(Runtime, SaveGameLogic::CurrentHero(Runtime));
		}

		SaveGameLogic::SaveHeroSlots(Runtime);
		SaveGameLogic::SaveInventory(Runtime);
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel12))
	{
		if (Behavior::ItemCanEquip(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem)) == 0)
		{
			return;
		}

		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue UpgradeReward = Runtime.New(Kind::UpgradeReward);
		UpgradeRewardLogic::InitializeUpgradeReward(Runtime, UpgradeReward, Self, 7);
		SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeReward);
		return;
	}

	if (SelectedText == Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel13))
	{
		const GameValue FreeSlot = InventoryLogic::FindFreeSlot(Runtime, SaveGameLogic::StoredInventory(Runtime));

		if (FreeSlot < 0)
		{
			return;
		}

		const GameValue ItemListAAt =
			InventoryLogic::GetItemAt(Runtime, SaveGameLogic::StoredInventory(Runtime), FreeSlot);
		Behavior::ItemSwapWith(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem), ItemListAAt);
		return;
	}

	if (SelectedText != Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel14))
	{
		return;
	}

	const GameValue FindFreeSlot = InventoryLogic::FindFreeSlot(Runtime, SaveGameLogic::ActiveInventory(Runtime));

	if (FindFreeSlot < 0)
	{
		return;
	}

	const GameValue ItemListAAt2 =
		InventoryLogic::GetItemAt(Runtime, SaveGameLogic::ActiveInventory(Runtime), FindFreeSlot);
	Behavior::ItemSwapWith(Runtime, Runtime.Field(Self, FieldId::UpgradeOptionsItem), ItemListAAt2);
}

void UpgradeOptionsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeOptions, __FUNCTION__);

	Runtime.SetStatic(
		Kind::UpgradeOptions, Shared::UpgradeOptionsLabels, Runtime.LoadTable(GameTables::UpgradeOptionsLabels));
	Runtime.SetStatic(Kind::UpgradeOptions,
		Shared::UpgradeOptionsChoiceOrder,
		Runtime.LoadTable(GameTables::UpgradeOptionsChoiceOrder));
	Runtime.UpgradeMenu(Runtime.Static(Kind::UpgradeOptions, Shared::UpgradeOptionsLabels),
		Runtime.Intern(GameMessages::UpgradeOptionsHandleUpgradeActionLabel12));
}

void UpgradeOptionsLogic::InitializeUpgradeOptions(Engine& Runtime, GameValue Self, GameValue Index, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.At(Runtime.Static(Kind::UpgradeOptions, Shared::UpgradeOptionsLabels), Index));
	Runtime.SetField(Self, FieldId::UpgradeOptionsItem, Item);
}

GameValue UpgradeRatesLogic::BreakableMultiplier(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);
	return RewardRules::BreakablePercent;
}

GameValue UpgradeRatesLogic::DropMultiplier(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);
	return RewardRules::DropPercent;
}

void UpgradeRatesLogic::EnableService(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	Runtime.SetField(
		Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance), FieldId::UpgradeRatesServiceEnabled, 1);
}

bool UpgradeRatesLogic::GetServiceFlag(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	return Runtime.Field(
		Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance), FieldId::UpgradeRatesServiceEnabled);
}

void UpgradeRatesLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	const GameValue UpgradeRates = Runtime.New(Kind::UpgradeRates);
	UpgradeRatesLogic::InitializeUpgradeRates(Runtime, UpgradeRates);
	Runtime.SetStatic(Kind::UpgradeRates, Shared::UpgradeRatesInstance, UpgradeRates);
	Runtime.SetStatic(Kind::UpgradeRates, Shared::RewardNames, Runtime.LoadTable(GameTables::RewardNames));
	const GameValue InitializeStep = Runtime.Array(Kind::ArrayOfObject, 8);
	Runtime.SetAt(InitializeStep, 0, Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel));
	Runtime.Fill(InitializeStep,
		1,
		{Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel2),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel3),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel4),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel5),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel6),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel7),
			Runtime.Intern(GameMessages::UpgradeRatesInitializeLabel8)});
	Runtime.SetStatic(Kind::UpgradeRates, Shared::UpgradeRatesServiceNames, InitializeStep);
}

void UpgradeRatesLogic::InitializeUpgradeRates(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::UpgradeRatesServicesUnlocked, Runtime.Array(Kind::ArrayOfBool, 3));
}

void UpgradeRatesLogic::ReadRecord(Engine& Runtime, GameValue DataInputStream)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue Instance2 = Runtime.Field(
			Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance), FieldId::UpgradeRatesServicesUnlocked);
		Runtime.SetAt(Instance2, Index, int8_t(Runtime.ReadBoolean(DataInputStream)));
	}

	const GameValue Instance = Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance);
	Runtime.SetField(Instance, FieldId::UpgradeRatesServiceEnabled, Runtime.ReadBoolean(DataInputStream));
}

void UpgradeRatesLogic::RecordReward(Engine& Runtime, GameValue RecordRewardCode)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	if (RecordRewardCode < 0)
	{
		return;
	}

	if (RecordRewardCode >= 3)
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance),
					  FieldId::UpgradeRatesServicesUnlocked),
		RecordRewardCode,
		int8_t(1));
}

void UpgradeRatesLogic::WriteRecord(Engine& Runtime, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Kind::UpgradeRates, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteBoolean(DataOutputStream,
			Runtime.At(Runtime.Field(Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance),
						   FieldId::UpgradeRatesServicesUnlocked),
				Index));
	}

	Runtime.WriteBoolean(DataOutputStream,
		Runtime.Field(
			Runtime.Static(Kind::UpgradeRates, Shared::UpgradeRatesInstance), FieldId::UpgradeRatesServiceEnabled));
}
