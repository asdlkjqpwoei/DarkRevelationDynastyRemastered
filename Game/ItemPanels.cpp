#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BuyActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::Confirm(Runtime, Self);
	const GameValue Quantity = QuantityPanelLogic::GetQuantity(Runtime, Self);
	const GameValue Prices = Runtime.Static(Kind::Consumable, Shared::ConsumablePrices);
	const GameValue ScaledQuantity = IntMath::Multiply(Quantity,
		Runtime.At(Prices,
			InventoryActionsLogic::GetActionIndex(Runtime, Runtime.Field(Self, FieldId::BuyActionInventoryActions))));

	if (SaveGameLogic::Gold(Runtime) >= ScaledQuantity)
	{
		SaveGameLogic::AddGold(Runtime, IntMath::Subtract(0, ScaledQuantity));
		const GameValue ActionIndex =
			InventoryActionsLogic::GetActionIndex(Runtime, Runtime.Field(Self, FieldId::BuyActionInventoryActions));
		SaveGameLogic::AddItemCount(Runtime, ActionIndex, QuantityPanelLogic::GetQuantity(Runtime, Self));
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::BuyActionConfirmLabel));
		const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
		const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
			Runtime.At(Choices,
				InventoryActionsLogic::GetActionIndex(
					Runtime, Runtime.Field(Self, FieldId::BuyActionInventoryActions))));
		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::ConsumableDisplayNameLabel));
		ChoiceActionLogic::InitializeChoiceAction(Runtime,
			ChoiceAction,
			Runtime.FinishText(Runtime.AppendNumber(TextBuilder3, QuantityPanelLogic::GetQuantity(Runtime, Self))),
			0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		return;
	}

	const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction2 = Runtime.New(Kind::ChoiceAction);
	ChoiceActionLogic::InitializeChoiceAction(
		Runtime, ChoiceAction2, Runtime.Intern(GameMessages::BuyActionConfirmLabel2), 0);
	SceneLogic::OpenPanel(Runtime, CurrentScene2, ChoiceAction2);
}

void BuyActionLogic::InitializeBuyAction(
	Engine& Runtime, GameValue Self, GameValue InventoryActions, GameValue Text, GameValue, GameValue BuyActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuantityPanelLogic::InitializeQuantityPanel(Runtime, Self, Text, 1, BuyActionIndex);
	Runtime.SetField(Self, FieldId::BuyActionInventoryActions, InventoryActions);
}

void EquipmentPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledX = IntMath::ShiftRight(
		IntMath::Subtract(X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory))),
		1);
	const GameValue AdjustedY = IntMath::Subtract(
		IntMath::Subtract(
			Y, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory))),
		8);
	InventoryLogic::Draw(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory), Context, ScaledX, AdjustedY);
	const GameValue PrimaryBackground =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinPrimaryBackground);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		PrimaryBackground,
		ScaledX,
		IntMath::Subtract(AdjustedY, LayoutRules::EquipmentPanelDrawAdjustedYOffset),
		36);
	const GameValue AdjustedScaledX =
		IntMath::Add(ScaledX, InventoryLogic::GridWidth(Runtime, SaveGameLogic::ActiveInventory(Runtime)));
	InterfaceSkinLogic::Draw10(Runtime,
		Context,
		AdjustedScaledX,
		IntMath::Subtract(AdjustedY, LayoutRules::EquipmentPanelDrawAdjustedYOffset),
		40);
	const GameValue AdjustedY2 = IntMath::Subtract(AdjustedY, LayoutRules::EquipmentPanelDrawAdjustedYOffsetStep2);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::EquipmentPanelDrawFillRectangleX,
		AdjustedY2,
		IntMath::Subtract(X, LayoutRules::EquipmentPanelDrawXOffset),
		LayoutRules::EquipmentPanelDrawFillRectangleHeight);
	const GameValue AdjustedY3 = IntMath::Subtract(AdjustedY2, LayoutRules::EquipmentPanelDrawAdjustedY2Offset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::EquipmentPanelDrawFillRectangleX,
		AdjustedY3,
		IntMath::Subtract(X, LayoutRules::EquipmentPanelDrawXOffset),
		LayoutRules::EquipmentPanelDrawFillRectangleHeight);
	const GameValue Text = Runtime.Intern(GameMessages::EquipmentPanelDrawLabel);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		LayoutRules::EquipmentPanelDrawStringX,
		IntMath::Subtract(AdjustedY2, LayoutRules::EquipmentPanelDrawAdjustedY2OffsetStep2),
		36);
	GameValue Index = IntMath::Add(ScaledX, LayoutRules::EquipmentPanelDrawScaledXOffset);
	const GameValue AdjustedY4 = IntMath::Subtract(AdjustedY2, LayoutRules::EquipmentPanelDrawAdjustedY2OffsetStep3);

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentPanelItems));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		Behavior::ItemDraw4(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::EquipmentPanelItems), DrawPart),
			Context,
			Index,
			AdjustedY4,
			0);
		Index = IntMath::Add(Index, 22);
	}

	GameValue Index2 = 0;
	GameValue Index3 = 0;
	GameValue DrawPart2 = 0;

	switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
	{
		case 1:
		{
			Index2 = InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory));
			Index3 =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory), ScaledX);
			DrawPart2 =
				InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory), AdjustedY);
			break;
		}
		case 2:
		{
			const GameValue Items = Runtime.Field(Self, FieldId::EquipmentPanelItems);
			Index2 = Runtime.At(Items, Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot));
			Index3 = IntMath::Add(
				IntMath::Subtract(IntMath::Add(ScaledX,
									  IntMath::Multiply(Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot), 22)),
					1),
				64);
			DrawPart2 = IntMath::Subtract(AdjustedY4, 1);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue AdjustedIndex = IntMath::Subtract(Index3, 2);
	InterfaceSkinLogic::Draw12(Runtime,
		Context,
		AdjustedIndex,
		IntMath::Subtract(DrawPart2, 2),
		LayoutRules::EquipmentPanelDraw12OriginX,
		LayoutRules::EquipmentPanelDraw12OriginY);

	switch (int(Runtime.Field(Self, FieldId::EquipmentPanelSelectionMode)))
	{
		case 0:
		{
			if (Index2 == 0)
			{
				return;
			}

			if (ItemLogic::IsEmpty(Runtime, Index2) != 0)
			{
				return;
			}

			Behavior::ItemDraw5(Runtime, Index2, Context, 0, 4, X);
			Behavior::ItemDraw6(Runtime, Index2, Context, 0, 32, X);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool EquipmentPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue HandleKeySelection = 0;
	GameValue HandleKeySelection2 = 0;
	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
		{
			case 1:
			{
				if (InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory)) == 0)
				{
					Runtime.SetField(Self, FieldId::EquipmentPanelPanelMode, 2);
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
		{
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory)));
				return true;
			}
			case 2:
			{
				Runtime.SetField(Self, FieldId::EquipmentPanelPanelMode, 1);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
		{
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory)));
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot) <= 0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::EquipmentPanelSelectedSlot,
					IntMath::Subtract(Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot), 1));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
		{
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory)));
				return true;
			}
			case 2:
			{
				const GameValue SelectedSlot = Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot);

				if (SelectedSlot >=
					IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::EquipmentPanelItems)), 1))
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::EquipmentPanelSelectedSlot,
					IntMath::Add(Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot), 1));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPanelPanelMode)))
		{
			case 1:
			{
				const GameValue Inventory =
					InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory));

				if (Inventory != 0)
				{
					if (ItemLogic::IsEmpty(Runtime, Inventory) != 0)
					{
						return true;
					}

					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);

					switch (int(Runtime.Field(Self, FieldId::EquipmentPanelSelectionMode)))
					{
						case 0:
						{
							if (Behavior::ItemCanEquip(Runtime, Inventory) != 0)
							{
								const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
								UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 10, Inventory);
								HandleKeySelection = UpgradeOptions;
							}
							else
							{
								const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
								UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 0, Inventory);
								HandleKeySelection = UpgradeOptions;
							}

							break;
						}
						default:
						{
							HandleKeySelection = 0;
							break;
						}
					}

					SceneLogic::OpenPanel(Runtime, CurrentScene, HandleKeySelection);
				}

				return true;
			}
			case 2:
			{
				const GameValue Items = Runtime.Field(Self, FieldId::EquipmentPanelItems);
				const GameValue SelectedSlotEntry =
					Runtime.At(Items, Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot));

				if (SelectedSlotEntry == 0)
				{
					return true;
				}

				if (ItemLogic::IsEmpty(Runtime, SelectedSlotEntry) != 0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);

				switch (int(Runtime.Field(Self, FieldId::EquipmentPanelSelectionMode)))
				{
					case 0:
					{
						if (Behavior::ItemCanEquip(Runtime, SelectedSlotEntry) != 0)
						{
							const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
							UpgradeOptionsLogic::InitializeUpgradeOptions(
								Runtime, UpgradeOptions, 4, SelectedSlotEntry);
							HandleKeySelection2 = UpgradeOptions;
						}
						else
						{
							const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
							UpgradeOptionsLogic::InitializeUpgradeOptions(
								Runtime, UpgradeOptions, 1, SelectedSlotEntry);
							HandleKeySelection2 = UpgradeOptions;
						}

						break;
					}
					default:
					{
						HandleKeySelection2 = 0;
						break;
					}
				}

				SceneLogic::OpenPanel(Runtime, CurrentScene, HandleKeySelection2);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
}

void EquipmentPanelLogic::InitializeEquipmentPanel(Engine& Runtime, GameValue Self, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemPanelLogic::InitializeItemPanel(
		Runtime, Self, Text, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32), 264);
	Runtime.SetField(Self, FieldId::EquipmentPanelPanelMode, 2);
	Runtime.SetField(Self, FieldId::EquipmentPanelSelectionMode, 0);
	Runtime.SetField(Self, FieldId::EquipmentPanelInventory, SaveGameLogic::ActiveInventory(Runtime));
	Runtime.SetField(Self, FieldId::EquipmentPanelItems, SaveGameLogic::EquippedItems(Runtime));
}

bool EquipmentPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedPointerY = IntMath::Subtract(PointerY, 27);
	const GameValue DeltaPointerX = IntMath::Subtract(PointerX, PanelLogic::GetLeft(Runtime, Self));
	const GameValue AdjustedAdjustedPointerY = IntMath::Subtract(AdjustedPointerY, PanelLogic::GetTop(Runtime, Self));
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue Index = IntMath::ShiftRight(
		IntMath::Subtract(
			Width, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory))),
		1);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue Index2 = IntMath::Subtract(
		IntMath::Subtract(
			IntMath::Subtract(
				Height, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory))),
			8),
		27);
	const GameValue OrderItems = InventoryLogic::OrderItems(Runtime,
		Runtime.Field(Self, FieldId::EquipmentPanelInventory),
		DeltaPointerX,
		AdjustedAdjustedPointerY,
		Index,
		Index2);

	if (OrderItems >= 0)
	{
		if (Runtime.Field(Self, FieldId::EquipmentPanelPanelMode) != 1)
		{
			Runtime.SetField(Self, FieldId::EquipmentPanelPanelMode, 1);
		}

		if (InventoryLogic::GetSelection(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory)) != OrderItems)
		{
			InventoryLogic::SelectCell(Runtime, Runtime.Field(Self, FieldId::EquipmentPanelInventory), OrderItems);
		}
		else
		{
			static_cast<void>(EquipmentPanelLogic::HandleKey(Runtime, Self, 16));
		}

		return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
	}

	const GameValue Index3 = IntMath::Add(Index, 64);
	const GameValue Index4 = IntMath::Add(Index2, -52);

	if (AdjustedAdjustedPointerY < Index4 || AdjustedAdjustedPointerY > IntMath::Add(Index4, 22))
	{
		return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
	}

	const GameValue ScaledDifference = Runtime.Divide(IntMath::Subtract(DeltaPointerX, Index3), 22);

	if (ScaledDifference >= 0 && ScaledDifference < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentPanelItems)))
	{
		if (Runtime.Field(Self, FieldId::EquipmentPanelPanelMode) != 2)
		{
			Runtime.SetField(Self, FieldId::EquipmentPanelPanelMode, 2);
		}

		if (Runtime.Field(Self, FieldId::EquipmentPanelSelectedSlot) != ScaledDifference)
		{
			Runtime.SetField(Self, FieldId::EquipmentPanelSelectedSlot, ScaledDifference);
		}
		else
		{
			static_cast<void>(EquipmentPanelLogic::HandleKey(Runtime, Self, 16));
		}
	}

	return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
}

void FusionOptionsLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue SelectedText = OptionPanelLogic::SelectedText(Runtime, Self);

	if (SelectedText != Runtime.Intern(GameMessages::FusionOptionsHandleActionLabel))
	{
		UpgradeOptionsLogic::HandleUpgradeAction(Runtime, Self);
		return;
	}

	SelectionPanelLogic::Close(Runtime, Self);
	GameValue Index = 0;
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	for (GameValue FusionPanelAIndex = 0;
		FusionPanelAIndex < Runtime.Length(FusionPanelLogic::GetMaterialIndices(
								Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)));
		FusionPanelAIndex = IntMath::Add(FusionPanelAIndex, 1))
	{
		if (Runtime.At(
				FusionPanelLogic::GetMaterialIndices(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)),
				FusionPanelAIndex) < 0)
		{
			Index = IntMath::Add(Index, 1);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::ItemColoredNameLabel));
			const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
				EquipmentLogic::NameColorCode(Runtime,
					Runtime.At(
						FusionPanelLogic::GetResults(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)),
						FusionPanelAIndex)));
			const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder2,
				EquipmentLogic::DisplayName(Runtime,
					Runtime.At(
						FusionPanelLogic::GetResults(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)),
						FusionPanelAIndex)));
			static_cast<void>(Runtime.AppendText(TextBuffer,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::EquipmentUpgradeLabel2)))));
		}
	}

	if (Index > 0)
	{
		static_cast<void>(
			Runtime.InsertText(TextBuffer, 0, Runtime.Intern(GameMessages::FusionOptionsHandleActionLabel2)));
	}
	else
	{
		for (GameValue FusionPanelAIndex2 = 0;
			FusionPanelAIndex2 < Runtime.Length(FusionPanelLogic::GetMaterialIndices(
									 Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)));
			FusionPanelAIndex2 = IntMath::Add(FusionPanelAIndex2, 1))
		{
			if (Runtime.At(FusionPanelLogic::GetMaterialIndices(
							   Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)),
					FusionPanelAIndex2) >= 0)
			{
				const GameValue InventoryZ = SaveGameLogic::ActiveInventory(Runtime);
				ItemLogic::Clear(Runtime,
					InventoryLogic::GetItemAt(Runtime,
						InventoryZ,
						Runtime.At(FusionPanelLogic::GetMaterialIndices(
									   Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)),
							FusionPanelAIndex2)));
			}
		}

		const GameValue FusionPanel =
			FusionPanelLogic::GetMaterials(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel));
		const GameValue FusionPanelEntry = Runtime.At(FusionPanel,
			FusionPanelLogic::GetFusionMode(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)));
		static_cast<void>(
			InventoryLogic::InsertItem(Runtime, SaveGameLogic::ActiveInventory(Runtime), FusionPanelEntry));
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::FusionOptionsHandleActionLabel3));
		const GameValue TextBuilder2 =
			Runtime.AppendText(TextBuilder, Behavior::ItemNameColorCode(Runtime, FusionPanelEntry));
		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuilder2, Behavior::ItemDisplayName(Runtime, FusionPanelEntry));
		static_cast<void>(Runtime.AppendText(TextBuffer,
			Runtime.FinishText(Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2)))));
		const GameValue FusionPanelA = Runtime.Field(Self, FieldId::FusionOptionsFusionPanel);
		FusionPanelLogic::SelectEquipment(Runtime,
			FusionPanelA,
			FusionPanelLogic::GetFusionMode(Runtime, Runtime.Field(Self, FieldId::FusionOptionsFusionPanel)));
	}

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
	ChoiceActionLogic::InitializeChoiceAction(Runtime, ChoiceAction, Runtime.FinishText(TextBuffer), 0);
	SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
}

void FusionOptionsLogic::InitializeFusionOptions(
	Engine& Runtime, GameValue Self, GameValue FusionPanel, GameValue, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, Self, 11, Item);
	Runtime.SetField(Self, FieldId::FusionOptionsFusionPanel, FusionPanel);
}

void FusionPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue DrawPart = 0;
	const GameValue ScaledX = IntMath::ShiftRight(X, 1);

	const GameValue Index = IntMath::Subtract(ScaledX, LayoutRules::FusionPanelDrawScaledXOffset);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::FusionPanelDrawSetClipX,
		LayoutRules::FusionPanelDrawSetClipY,
		IntMath::Subtract(X, LayoutRules::FusionPanelDrawXOffset),
		LayoutRules::FusionPanelDrawSetClipHeight);

	for (GameValue DrawPart2 = 0; DrawPart2 < Runtime.Length(Runtime.Field(Self, FieldId::FusionPanelMaterials));
		DrawPart2 = IntMath::Add(DrawPart2, 1))
	{
		const GameValue MaterialEntry = Runtime.At(Runtime.Field(Self, FieldId::FusionPanelMaterials), DrawPart2);
		EquipmentLogic::Draw4(Runtime,
			MaterialEntry,
			Context,
			IntMath::Add(Index, IntMath::ShiftLeft(DrawPart2, 5)),
			LayoutRules::FusionPanelDraw4Y,
			3);
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	GameValue Index2 = IntMath::Subtract(ScaledX, LayoutRules::FusionPanelDrawScaledX2Offset);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	const GameValue AdjustedIndex = IntMath::Subtract(Index, 1);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		IntMath::Add(AdjustedIndex, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::FusionPanelFusionMode), 5)),
		LayoutRules::FusionPanelDrawFillRectangleY,
		LayoutRules::FusionPanelDrawFillRectangleWidth,
		LayoutRules::FusionPanelDrawFillRectangleHeight);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		Index2,
		LayoutRules::FusionPanelDrawFillRectangleYStep2,
		LayoutRules::FusionPanelDrawFillRectangleWidthStep2,
		LayoutRules::FusionPanelDrawFillRectangleHeightStep2);

	for (GameValue Index3 = 0; Index3 < 7; Index3 = IntMath::Add(Index3, 1))
	{
		DrawingContextLogic::FillRectangle(Runtime,
			Context,
			IntMath::Subtract(Index2, 1),
			LayoutRules::FusionPanelDrawFillRectangleYStep3,
			LayoutRules::FusionPanelDrawFillRectangleWidth,
			LayoutRules::FusionPanelDrawFillRectangleHeight);
		EquipmentLogic::Draw4(Runtime,
			Runtime.At(Runtime.Field(Self, FieldId::FusionPanelResults), Index3),
			Context,
			Index2,
			LayoutRules::FusionPanelDraw4YStep2,
			3);

		if (Runtime.At(Runtime.Field(Self, FieldId::FusionPanelMaterialIndices), Index3) < 0)
		{
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillMask),
				Index2,
				LayoutRules::FusionPanelDrawImageY,
				3);
		}

		Index2 = IntMath::Add(Index2, 24);
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::FusionPanelDrawLineStartX,
		LayoutRules::FusionPanelDrawLineStartY,
		IntMath::Subtract(X, LayoutRules::FusionPanelDrawXOffsetStep2),
		LayoutRules::FusionPanelDrawLineEndY);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::FusionPanelDrawLineStartX,
		LayoutRules::FusionPanelDrawLineStartYStep2,
		IntMath::Subtract(X, LayoutRules::FusionPanelDrawXOffsetStep2),
		LayoutRules::FusionPanelDrawLineEndYStep2);
	const GameValue Index4 = IntMath::ShiftRight(
		IntMath::Subtract(X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory))),
		1);
	InventoryLogic::Draw(
		Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory), Context, Index4, LayoutRules::FusionPanelDrawY);

	switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
	{
		case 0:
		{
			const GameValue AdjustedScaledX =
				IntMath::Subtract(ScaledX, LayoutRules::FusionPanelDrawScaledX2OffsetStep2);
			const GameValue Index5 = IntMath::Add(
				AdjustedScaledX, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::FusionPanelFusionMode), 5));
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				IntMath::Add(Index5, 2),
				LayoutRules::FusionPanelDraw12Y,
				LayoutRules::FusionPanelDraw12OriginX,
				LayoutRules::FusionPanelDraw12OriginY);
			const GameValue Materials = Runtime.Field(Self, FieldId::FusionPanelMaterials);
			DrawPart = Runtime.At(Materials, Runtime.Field(Self, FieldId::FusionPanelFusionMode));
			break;
		}
		case 1:
		{
			const GameValue ColumnOffset =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory), Index4);
			const GameValue RowOffset =
				InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory), 116);
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				ColumnOffset,
				RowOffset,
				LayoutRules::FusionPanelDraw12OriginXStep2,
				LayoutRules::FusionPanelDraw12OriginYStep2);
			DrawPart = InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory));
			break;
		}
		case 3:
		{
			const GameValue Index5 = IntMath::Subtract(ScaledX, LayoutRules::FusionPanelDrawScaledX2Offset);
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				IntMath::Subtract(
					IntMath::Add(Index5, IntMath::Multiply(Runtime.Field(Self, FieldId::FusionPanelSelectedSlot), 24)),
					14),
				LayoutRules::FusionPanelDraw12YStep2,
				LayoutRules::FusionPanelDraw12OriginX,
				LayoutRules::FusionPanelDraw12OriginY);
			const GameValue Results = Runtime.Field(Self, FieldId::FusionPanelResults);
			DrawPart = Runtime.At(Results, Runtime.Field(Self, FieldId::FusionPanelSelectedSlot));
			break;
		}
		default:
		{
			break;
		}
	}

	if (DrawPart == 0)
	{
		return;
	}

	if (ItemLogic::IsEmpty(Runtime, DrawPart) == 0)
	{
		Behavior::ItemDraw5(Runtime, DrawPart, Context, 0, 85, X);
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, -1);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel),
		ScaledX,
		LayoutRules::FusionPanelDrawStringY,
		17);
}

GameValue FusionPanelLogic::GetFusionMode(Engine& Runtime, GameValue FusionPanel)
{
	Frame Scope(Runtime, Kind::FusionPanel, __FUNCTION__);

	return Runtime.Field(FusionPanel, FieldId::FusionPanelFusionMode);
}

GameValue FusionPanelLogic::GetMaterialIndices(Engine& Runtime, GameValue FusionPanel)
{
	Frame Scope(Runtime, Kind::FusionPanel, __FUNCTION__);

	return Runtime.Field(FusionPanel, FieldId::FusionPanelMaterialIndices);
}

GameValue FusionPanelLogic::GetMaterials(Engine& Runtime, GameValue FusionPanel)
{
	Frame Scope(Runtime, Kind::FusionPanel, __FUNCTION__);

	return Runtime.Field(FusionPanel, FieldId::FusionPanelMaterials);
}

GameValue FusionPanelLogic::GetResults(Engine& Runtime, GameValue FusionPanel)
{
	Frame Scope(Runtime, Kind::FusionPanel, __FUNCTION__);

	return Runtime.Field(FusionPanel, FieldId::FusionPanelResults);
}

bool FusionPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
		{
			case 0:
			{
				return true;
			}
			case 1:
			{
				if (InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory)) == 0)
				{
					Runtime.SetField(Self, FieldId::FusionPanelSelectionMode, 3);
				}

				return true;
			}
			case 3:
			{
				Runtime.SetField(Self, FieldId::FusionPanelSelectionMode, 0);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
		{
			case 0:
			{
				Runtime.SetField(Self, FieldId::FusionPanelSelectionMode, 3);
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory)));
				return true;
			}
			case 3:
			{
				Runtime.SetField(Self, FieldId::FusionPanelSelectionMode, 1);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
		{
			case 0:
			{
				if (Runtime.Field(Self, FieldId::FusionPanelFusionMode) <= 0)
				{
					return true;
				}

				FusionPanelLogic::SelectEquipment(
					Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::FusionPanelFusionMode), 1));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory)));
				return true;
			}
			case 3:
			{
				if (Runtime.Field(Self, FieldId::FusionPanelSelectedSlot) <= 0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::FusionPanelSelectedSlot,
					IntMath::Subtract(Runtime.Field(Self, FieldId::FusionPanelSelectedSlot), 1));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
		{
			case 0:
			{
				const GameValue FusionMode = Runtime.Field(Self, FieldId::FusionPanelFusionMode);

				if (FusionMode >=
					IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::FusionPanelMaterials)), 1))
				{
					return true;
				}

				FusionPanelLogic::SelectEquipment(
					Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::FusionPanelFusionMode), 1));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory)));
				return true;
			}
			case 3:
			{
				const GameValue SelectedSlot = Runtime.Field(Self, FieldId::FusionPanelSelectedSlot);

				if (SelectedSlot >=
					IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::FusionPanelResults)), 1))
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::FusionPanelSelectedSlot,
					IntMath::Add(Runtime.Field(Self, FieldId::FusionPanelSelectedSlot), 1));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
		{
			case 0:
			{
				const GameValue Materials = Runtime.Field(Self, FieldId::FusionPanelMaterials);

				if (ItemLogic::IsEmpty(
						Runtime, Runtime.At(Materials, Runtime.Field(Self, FieldId::FusionPanelFusionMode))) != 0)
				{
					return true;
				}

				const GameValue SelectionPanelN = FusionPanelLogic::SelectedPanel(Runtime, Self);

				if (SelectionPanelN != 0)
				{
					SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), SelectionPanelN);
				}

				return true;
			}
			case 1:
			{
				if (ItemLogic::IsEmpty(Runtime,
						InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory))) == 0)
				{
					const GameValue SelectionPanelN = FusionPanelLogic::SelectedPanel(Runtime, Self);

					if (SelectionPanelN == 0)
					{
						return true;
					}

					SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), SelectionPanelN);
				}

				return true;
			}
			case 3:
			{
				const GameValue Results = Runtime.Field(Self, FieldId::FusionPanelResults);

				if (ItemLogic::IsEmpty(
						Runtime, Runtime.At(Results, Runtime.Field(Self, FieldId::FusionPanelSelectedSlot))) != 0)
				{
					return true;
				}

				const GameValue SelectionPanelN = FusionPanelLogic::SelectedPanel(Runtime, Self);

				if (SelectionPanelN != 0)
				{
					SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), SelectionPanelN);
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
}

void FusionPanelLogic::InitializeFusionPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = Runtime.Intern(GameMessages::FusionPanelSetupLabel);
	ItemPanelLogic::InitializeItemPanel(
		Runtime, Self, Text, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32), 240);
	Runtime.SetField(Self, FieldId::FusionPanelSelectionMode, 0);
	Runtime.SetField(Self, FieldId::FusionPanelInventory, SaveGameLogic::ActiveInventory(Runtime));
	const GameValue CurrentClass = SaveGameLogic::CurrentClass(Runtime);
	const GameValue Count =
		Runtime.Length(Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentInitialModifiers), CurrentClass));
	Runtime.SetField(Self, FieldId::FusionPanelMaterials, Runtime.Array(Kind::ArrayOfObject, Count));

	for (GameValue Index = 0; Index < Count; Index = IntMath::Add(Index, 1))
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextModifierLimits);
		const GameValue InitialModifierEntry = Runtime.At(Instance,
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentInitialModifiers), CurrentClass), Index));
		const GameValue Materials = Runtime.Field(Self, FieldId::FusionPanelMaterials);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEquipmentFromDefinition(Runtime, Equipment, InitialModifierEntry);
		Runtime.SetAt(Materials, Index, Equipment);
		const GameValue MaterialEntry = Runtime.At(Runtime.Field(Self, FieldId::FusionPanelMaterials), Index);
		EquipmentLogic::SetSpecialItem(Runtime,
			MaterialEntry,
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentInitialModifiers), CurrentClass), Index));
	}

	FusionPanelLogic::SelectEquipment(Runtime, Self, 0);
}

GameValue FusionPanelLogic::SelectedPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::FusionPanelSelectionMode)))
	{
		case 0:
		{
			const GameValue FusionOptions = Runtime.New(Kind::FusionOptions);
			const GameValue Materials = Runtime.Field(Self, FieldId::FusionPanelMaterials);
			FusionOptionsLogic::InitializeFusionOptions(Runtime,
				FusionOptions,
				Self,
				11,
				Runtime.At(Materials, Runtime.Field(Self, FieldId::FusionPanelFusionMode)));
			return FusionOptions;
		}
		case 1:
		{
			const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
			UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime,
				UpgradeOptions,
				0,
				InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::FusionPanelInventory)));
			return UpgradeOptions;
		}
		case 3:
		{
			const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
			const GameValue Results = Runtime.Field(Self, FieldId::FusionPanelResults);
			UpgradeOptionsLogic::InitializeUpgradeOptions(
				Runtime, UpgradeOptions, 1, Runtime.At(Results, Runtime.Field(Self, FieldId::FusionPanelSelectedSlot)));
			return UpgradeOptions;
		}
		default:
		{
			return 0;
		}
	}
}

void FusionPanelLogic::SelectEquipment(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::FusionPanelFusionMode, Index);
	const GameValue CurrentClass = SaveGameLogic::CurrentClass(Runtime);
	const GameValue Count = Runtime.Length(
		Runtime.At(Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentEquipmentPool), CurrentClass), Index));
	Runtime.SetField(Self, FieldId::FusionPanelResults, Runtime.Array(Kind::ArrayOfObject, Count));
	Runtime.SetField(Self, FieldId::FusionPanelMaterialIndices, Runtime.Array(Kind::ArrayOfInt, Count));

	for (GameValue Index2 = 0; Index2 < Count; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextModifierLimits);
		const GameValue EquipmentPoolEntry = Runtime.At(Instance,
			Runtime.At(
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentEquipmentPool), CurrentClass), Index),
				Index2));
		const GameValue Results = Runtime.Field(Self, FieldId::FusionPanelResults);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEquipmentFromDefinition(Runtime, Equipment, EquipmentPoolEntry);
		Runtime.SetAt(Results, Index2, Equipment);
		const GameValue ResultEntry = Runtime.At(Runtime.Field(Self, FieldId::FusionPanelResults), Index2);
		EquipmentLogic::SetSpecialItem(Runtime,
			ResultEntry,
			Runtime.At(
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentEquipmentPool), CurrentClass), Index),
				Index2));
		const GameValue MaterialIndices = Runtime.Field(Self, FieldId::FusionPanelMaterialIndices);
		const GameValue InventoryB = Runtime.Field(Self, FieldId::FusionPanelInventory);
		Runtime.SetAt(MaterialIndices,
			Index2,
			InventoryLogic::FindItem(Runtime,
				InventoryB,
				Runtime.At(Runtime.At(Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentEquipmentPool),
										  CurrentClass),
							   Index),
					Index2)));
	}
}

GameValue InventoryActionsLogic::GetActionIndex(Engine& Runtime, GameValue InventoryActions)
{
	Frame Scope(Runtime, Kind::InventoryActions, __FUNCTION__);

	return Runtime.Field(InventoryActions, FieldId::InventoryActionsActionIndex);
}

void InventoryActionsLogic::HandleItemAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue SelectedText = OptionPanelLogic::SelectedText(Runtime, Self);

	if (SelectedText == Runtime.Intern(GameMessages::SkillActionsHandleActionLabel))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue Consumable = Runtime.New(Kind::Consumable);
		ConsumableLogic::InitializeConsumable(
			Runtime, Consumable, Runtime.Field(Self, FieldId::InventoryActionsActionIndex));
		SceneLogic::OpenPanel(Runtime, CurrentScene, ConsumableLogic::CreateMessagePanel(Runtime, Consumable));
	}
	else
	{
		if (SelectedText != Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel))
		{
			if (SelectedText == Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel2))
			{
				const GameValue SkillLevel2 =
					SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex));
				const GameValue SelectionOrder = Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);

				if (SkillLevel2 < Runtime.At(SelectionOrder, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)))
				{
					const GameValue BuyAction = Runtime.New(Kind::BuyAction);
					const GameValue Text = Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel3);
					const GameValue SelectionOrder2 =
						Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);
					const GameValue ActionIndexEntry =
						Runtime.At(SelectionOrder2, Runtime.Field(Self, FieldId::InventoryActionsActionIndex));
					BuyActionLogic::InitializeBuyAction(Runtime,
						BuyAction,
						Self,
						Text,
						1,
						IntMath::Subtract(ActionIndexEntry,
							SaveGameLogic::ItemCount(
								Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex))));
					SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), BuyAction);
				}
				else
				{
					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
					const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder = Runtime.AppendText(
						TextBuffer, Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel4));
					const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
					ChoiceActionLogic::InitializeChoiceAction(Runtime,
						ChoiceAction,
						Runtime.FinishText(Runtime.AppendText(TextBuilder,
							Runtime.At(Choices, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)))),
						0);
					SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
				}
			}
			else
			{
				if (SelectedText == Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel5) &&
					SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)) > 0)
				{
					const GameValue SellAction = Runtime.New(Kind::SellAction);
					const GameValue Text = Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel6);
					SellActionLogic::InitializeSellAction(Runtime,
						SellAction,
						Self,
						Text,
						1,
						SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)));
					SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), SellAction);
				}
			}
		}
		else
		{
			if (SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)) <= 0)
			{
				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
				const GameValue TextBuilder = Runtime.AppendText(
					TextBuffer, Runtime.At(Choices, Runtime.Field(Self, FieldId::InventoryActionsActionIndex)));
				ChoiceActionLogic::InitializeChoiceAction(Runtime,
					ChoiceAction,
					Runtime.FinishText(Runtime.AppendText(
						TextBuilder, Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel7))),
					0);
				SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			}
			else
			{
				switch (int(Runtime.Field(Self, FieldId::InventoryActionsActionIndex)))
				{
					case 0:
					{
						if (Runtime.Is(GameLoopLogic::CurrentScene(Runtime), Kind::MovementTarget) != 0)
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							Runtime.Check(CurrentScene, Kind::MovementTarget);
							const GameValue CurrentScene2 = CurrentScene;
							const GameValue Health =
								HeroActorLogic::Health(Runtime, CombatLogic::GetPlayer(Runtime, CurrentScene));

							if (Health >=
								HeroActorLogic::MaxHealth(Runtime, CombatLogic::GetPlayer(Runtime, CurrentScene2)))
							{
								const GameValue CurrentScene3 = GameLoopLogic::CurrentScene(Runtime);
								const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
								ChoiceActionLogic::InitializeChoiceAction(Runtime,
									ChoiceAction,
									Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel8),
									0);
								SceneLogic::OpenPanel(Runtime, CurrentScene3, ChoiceAction);
							}
							else
							{
								const GameValue Player = CombatLogic::GetPlayer(Runtime, CurrentScene2);
								BattleUnitLogic::Heal(Runtime,
									Player,
									IntMath::ShiftRight(HeroActorLogic::MaxHealth(
															Runtime, CombatLogic::GetPlayer(Runtime, CurrentScene2)),
										1));
								const GameValue Player2 = CombatLogic::GetPlayer(Runtime, CurrentScene2);
								HeroActorLogic::QueueCaption(Runtime,
									Player2,
									Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel9),
									RenderColors::Rgb52E79C);
								SaveGameLogic::AddItemCount(
									Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex), -1);
							}
						}
						else
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
							ChoiceActionLogic::InitializeChoiceAction(Runtime,
								ChoiceAction,
								Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel10),
								0);
							SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
						}

						break;
					}
					case 1:
					{
						if (Runtime.Is(GameLoopLogic::CurrentScene(Runtime), Kind::MovementTarget) == 0)
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
							const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder = Runtime.AppendText(
								TextBuffer, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 1));
							ChoiceActionLogic::InitializeChoiceAction(Runtime,
								ChoiceAction,
								Runtime.FinishText(Runtime.AppendText(TextBuilder,
									Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel11))),
								0);
							SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
						}
						else
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							Runtime.Check(CurrentScene, Kind::MovementTarget);

							if (MovementTargetLogic::CurrentRoomFlag(Runtime, CurrentScene) == 2)
							{
								SceneLogic::ClosePanels(Runtime, CurrentScene);
								const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
								const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
								const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

								const GameValue TextBuilder = Runtime.AppendText(
									TextBuffer, Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel12));
								ChoiceActionLogic::InitializeChoiceAction(Runtime,
									ChoiceAction,
									Runtime.FinishText(Runtime.AppendText(TextBuilder,
										Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 1))),
									0);
								SceneLogic::OpenPanel(Runtime, CurrentScene2, ChoiceAction);
							}
							else
							{
								if (Runtime.Is(CurrentScene, Kind::Campaign) != 0)
								{
									MovementTargetLogic::SetRoomVisibility(Runtime, CurrentScene, 1);
								}
								else
								{
									MovementTargetLogic::SetRoomVisibility(Runtime, CurrentScene, 0);
								}

								SceneLogic::ClosePanels(Runtime, CurrentScene);
								SaveGameLogic::AddItemCount(
									Runtime, Runtime.Field(Self, FieldId::InventoryActionsActionIndex), -1);
							}
						}

						break;
					}
					case 2:
					{
						if (Runtime.Is(GameLoopLogic::CurrentScene(Runtime), Kind::MovementTarget) != 0)
						{
							if (Runtime.Is(GameLoopLogic::CurrentScene(Runtime), Kind::Campaign) != 0)
							{
								const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
								const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
								const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

								const GameValue TextBuilder = Runtime.AppendText(
									TextBuffer, Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel13));
								ChoiceActionLogic::InitializeChoiceAction(Runtime,
									ChoiceAction,
									Runtime.FinishText(Runtime.AppendText(TextBuilder,
										Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 2))),
									0);
								SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
							}
							else
							{
								const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
								Runtime.Check(CurrentScene, Kind::MovementTarget);
								const GameValue CurrentScene2 = CurrentScene;

								if (MovementTargetLogic::CurrentRoomFlag(Runtime, CurrentScene) == 2)
								{
									SceneLogic::ClosePanels(Runtime, CurrentScene);
									const GameValue CurrentScene3 = GameLoopLogic::CurrentScene(Runtime);
									const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
									const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

									const GameValue TextBuilder = Runtime.AppendText(TextBuffer,
										Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel12));
									ChoiceActionLogic::InitializeChoiceAction(Runtime,
										ChoiceAction,
										Runtime.FinishText(Runtime.AppendText(TextBuilder,
											Runtime.At(
												Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 2))),
										0);
									SceneLogic::OpenPanel(Runtime, CurrentScene3, ChoiceAction);
								}
								else
								{
									const GameValue CurrentScene3 = GameLoopLogic::CurrentScene(Runtime);
									const GameValue FastTravelPanel = Runtime.New(Kind::FastTravelPanel);
									FastTravelPanelLogic::InitializeFastTravelPanel(
										Runtime, FastTravelPanel, CurrentScene2);
									SceneLogic::OpenPanel(Runtime, CurrentScene3, FastTravelPanel);
								}
							}
						}
						else
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
							const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder = Runtime.AppendText(
								TextBuffer, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 2));
							ChoiceActionLogic::InitializeChoiceAction(Runtime,
								ChoiceAction,
								Runtime.FinishText(Runtime.AppendText(TextBuilder,
									Runtime.Intern(GameMessages::InventoryActionsHandleItemActionLabel11))),
								0);
							SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
						}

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

	SelectionPanelLogic::Close(Runtime, Self);
}

void InventoryActionsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InventoryActions, __FUNCTION__);

	Runtime.SetStatic(
		Kind::InventoryActions, Shared::InventoryActionsLabels, Runtime.LoadTable(GameTables::InventoryActionsLabels));
}

void InventoryActionsLogic::InitializeInventoryActions(
	Engine& Runtime, GameValue Self, GameValue Code, GameValue ActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.At(Runtime.Static(Kind::InventoryActions, Shared::InventoryActionsLabels), Code));
	Runtime.SetField(Self, FieldId::InventoryActionsActionIndex, ActionIndex);
}

void ItemPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive),
		0,
		0,
		ScaledValue,
		27,
		0,
		0,
		0,
		0);
	const GameValue BorderFive =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive);
	DrawingContextLogic::DrawRegion(
		Runtime, Context, BorderFive, 0, 0, ScaledValue, 27, 2, PanelLogic::GetWidth(Runtime, Self), 0, 24);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.Field(Self, FieldId::ItemPanelTitle),
		RenderColors::Rgb370801,
		RenderColors::RgbF68517,
		ScaledValue,
		LayoutRules::ItemPanelDrawStyledTextY,
		33);
	DrawingContextLogic::Translate(Runtime, Context, 0, 27);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(
		Runtime, Context, 0, 0, Width, IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27));
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	Behavior::ItemPanelDraw2(
		Runtime, Self, Context, Width2, IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27));
	DrawingContextLogic::Translate(Runtime, Context, 0, -27);
	const GameValue Difference = IntMath::Subtract(0, PanelLogic::GetLeft(Runtime, Self));
	DrawingContextLogic::Translate(
		Runtime, Context, Difference, IntMath::Subtract(0, PanelLogic::GetTop(Runtime, Self)));
	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, GameLoopLogic::ScreenHeight(Runtime), 36);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime), 40);
	const GameValue Left = PanelLogic::GetLeft(Runtime, Self);
	DrawingContextLogic::Translate(Runtime, Context, Left, PanelLogic::GetTop(Runtime, Self));
}

void ItemPanelLogic::Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ItemPanelLogic::InitializeItemPanel(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::ItemPanelTitle, Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel));
	Runtime.SetField(Self, FieldId::ItemPanelTitle, Text);
	const GameValue ScaledSpawnX =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), SpawnX), 1);
	const GameValue ScaledElevation =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), Elevation), 1);
	Behavior::PanelSetBounds(Runtime, Self, ScaledSpawnX, ScaledElevation, SpawnX, Elevation);
}

void ItemPanelLogic::InitializeItemPanelFromText(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32);
	ItemPanelLogic::InitializeItemPanel(
		Runtime, Self, Text, Difference, IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 16));
}

bool ItemPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointerY < IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 24))
	{
		return true;
	}

	if (PointerY > GameLoopLogic::ScreenHeight(Runtime))
	{
		return true;
	}

	if ((PointerX >= 0) && (PointerX <= 50))
	{
		static_cast<void>(Behavior::PanelHandleKey(Runtime, Self, 16));
		return true;
	}

	if (PointerX < IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 50))
	{
		return true;
	}

	if (PointerX > GameLoopLogic::ScreenWidth(Runtime))
	{
		return true;
	}

	static_cast<void>(Behavior::PanelHandleKey(Runtime, Self, 64));
	return true;
}

void PricePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledX = IntMath::ShiftRight(
		IntMath::Subtract(X, InventoryLogic::GridWidth(Runtime, SaveGameLogic::ActiveInventory(Runtime))), 1);
	GameValue Text = Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
	GameValue DrawPart = 0;
	InventoryLogic::Draw(
		Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory), Context, ScaledX, LayoutRules::PricePanelDrawY);
	const GameValue Index = IntMath::Add(
		IntMath::Add(8, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory))), 8);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::PricePanelDrawFillRectangleX,
		Index,
		IntMath::Subtract(X, LayoutRules::PricePanelDrawXOffset),
		LayoutRules::PricePanelDrawFillRectangleHeight);
	const GameValue AdjustedIndex = IntMath::Add(Index, 48);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::PricePanelDrawFillRectangleX,
		AdjustedIndex,
		IntMath::Subtract(X, LayoutRules::PricePanelDrawXOffset),
		LayoutRules::PricePanelDrawFillRectangleHeight);
	const GameValue ScaledX2 = IntMath::ShiftRight(
		IntMath::Subtract(
			X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory))),
		1);
	const GameValue AdjustedY = IntMath::Subtract(
		IntMath::Subtract(
			Y, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory))),
		8);
	GameValue Index2 = ScaledX2;
	const GameValue AdjustedY2 = IntMath::Subtract(AdjustedY, LayoutRules::PricePanelDrawAdjustedYOffset);

	for (GameValue Index3 = 0; Index3 < 8; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue BorderEighteen =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderEighteen);
		const GameValue AdjustedIndex2 = IntMath::Add(Index2, 1);
		DrawingContextLogic::DrawImage(
			Runtime, Context, BorderEighteen, AdjustedIndex2, IntMath::Add(AdjustedY2, 1), 20);

		if (Index3 < Runtime.Static(Kind::SaveGame, Shared::SaveGameSlotCount))
		{
			if (Index3 < 3)
			{
				const GameValue ItemIcons =
					Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
				const GameValue ScaledIndex = IntMath::ShiftLeft(Index3, 4);
				const GameValue AdjustedIndex3 = IntMath::Add(Index2, 3);
				DrawingContextLogic::DrawRegion(Runtime,
					Context,
					ItemIcons,
					ScaledIndex,
					0,
					16,
					16,
					0,
					AdjustedIndex3,
					IntMath::Add(AdjustedY2, LayoutRules::PricePanelDrawAdjustedY2Offset),
					20);
				const GameValue Text2 = Runtime.NumberText(SaveGameLogic::ItemCount(Runtime, Index3));
				const GameValue AdjustedIndex4 = IntMath::Add(Index2, 21);
				InterfaceSkinLogic::Draw4(Runtime,
					Context,
					0,
					Text2,
					AdjustedIndex4,
					IntMath::Add(AdjustedY2, LayoutRules::PricePanelDrawAdjustedY2OffsetStep2),
					LayoutRules::PricePanelDraw4Width);
			}
			else
			{
				if (SaveGameLogic::ItemCount(Runtime, Index3) > 0)
				{
					const GameValue ItemIcons =
						Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index3, 4);
					const GameValue AdjustedIndex3 = IntMath::Add(Index2, 3);
					DrawingContextLogic::DrawRegion(Runtime,
						Context,
						ItemIcons,
						ScaledIndex,
						0,
						16,
						16,
						0,
						AdjustedIndex3,
						IntMath::Add(AdjustedY2, LayoutRules::PricePanelDrawAdjustedY2Offset),
						20);
				}
			}
		}

		Index2 = IntMath::Add(Index2, 22);
	}

	const GameValue AdjustedY3 = IntMath::Subtract(AdjustedY, LayoutRules::PricePanelDrawAdjustedYOffsetStep2);
	const GameValue AdjustedX = IntMath::Subtract(X, LayoutRules::PricePanelDrawXOffset);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::PricePanelDrawLineStartX,
		AdjustedY3,
		AdjustedX,
		IntMath::Subtract(AdjustedY, LayoutRules::PricePanelDrawAdjustedYOffsetStep2));
	InventoryLogic::Draw(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory), Context, ScaledX2, AdjustedY);
	const GameValue PrimaryBackground =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinPrimaryBackground);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		PrimaryBackground,
		ScaledX2,
		IntMath::Subtract(AdjustedY, LayoutRules::PricePanelDrawAdjustedYOffsetStep3),
		36);
	const GameValue AdjustedScaledX =
		IntMath::Add(ScaledX2, InventoryLogic::GridWidth(Runtime, SaveGameLogic::ActiveInventory(Runtime)));
	InterfaceSkinLogic::Draw10(Runtime,
		Context,
		AdjustedScaledX,
		IntMath::Subtract(AdjustedY, LayoutRules::PricePanelDrawAdjustedYOffsetStep3),
		40);
	GameValue Index4 = 0;
	GameValue Index5 = 0;

	switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
	{
		case 0:
		{
			Index4 =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory), ScaledX);
			Index5 = InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory), 8);
			const GameValue LeftInventory =
				InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory));
			DrawPart = LeftInventory;

			if (ItemLogic::IsEmpty(Runtime, LeftInventory) == 0)
			{
				if (Runtime.Field(Self, FieldId::PricePanelMode) == 3)
				{
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder =
						Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::PricePanelDrawLabel));
					Text = Runtime.FinishText(
						Runtime.AppendNumber(TextBuilder, Behavior::ItemPurchasePrice(Runtime, DrawPart)));
				}
				else
				{
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder =
						Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::PricePanelDrawLabel));
					Text = Runtime.FinishText(
						Runtime.AppendNumber(TextBuilder, Behavior::ItemBasePrice(Runtime, DrawPart)));
				}
			}

			break;
		}
		case 1:
		{
			Index4 =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory), ScaledX2);
			Index5 =
				InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory), AdjustedY);
			const GameValue LeftInventory =
				InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory));
			DrawPart = LeftInventory;

			if (ItemLogic::IsEmpty(Runtime, LeftInventory) == 0)
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::PricePanelDrawLabel2));
				Text =
					Runtime.FinishText(Runtime.AppendNumber(TextBuilder, Behavior::ItemSellPrice(Runtime, DrawPart)));
			}

			break;
		}
		case 2:
		{
			Index4 =
				IntMath::Add(ScaledX2, IntMath::Multiply(Runtime.Field(Self, FieldId::PricePanelCurrentPrice), 22));
			Index5 = AdjustedY2;

			if (Runtime.Field(Self, FieldId::PricePanelCurrentPrice) < 3)
			{
				const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);

				if (Runtime.At(Choices, Runtime.Field(Self, FieldId::PricePanelCurrentPrice)) != 0)
				{
					DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
					const GameValue Choices2 = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
					const GameValue CurrentPriceEntry =
						Runtime.At(Choices2, Runtime.Field(Self, FieldId::PricePanelCurrentPrice));
					const GameValue ScaledX3 = IntMath::ShiftRight(X, 1);
					DrawingContextLogic::DrawString(
						Runtime, Context, CurrentPriceEntry, ScaledX3, IntMath::Add(Index, 22), 33);
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder =
						Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::PricePanelDrawLabel2));
					const GameValue Quantities = Runtime.Static(Kind::Consumable, Shared::ConsumableQuantities);
					const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(
						TextBuilder, Runtime.At(Quantities, Runtime.Field(Self, FieldId::PricePanelCurrentPrice))));
					const GameValue ScaledX4 = IntMath::ShiftRight(X, 1);
					DrawingContextLogic::DrawString(Runtime, Context, Text2, ScaledX4, IntMath::Add(Index, 24), 17);
				}
			}

			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue AdjustedIndex5 = IntMath::Subtract(Index4, 2);
	InterfaceSkinLogic::Draw12(Runtime,
		Context,
		AdjustedIndex5,
		IntMath::Subtract(Index5, 2),
		LayoutRules::PricePanelDraw12OriginX,
		LayoutRules::PricePanelDraw12OriginY);

	if (DrawPart == 0)
	{
		return;
	}

	if (ItemLogic::IsEmpty(Runtime, DrawPart) != 0)
	{
		return;
	}

	Behavior::ItemDraw5(Runtime, DrawPart, Context, 0, IntMath::Add(Index, 2), X);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue ScaledX5 = IntMath::ShiftRight(X, 1);
	DrawingContextLogic::DrawString(Runtime, Context, Text, ScaledX5, IntMath::Add(Index, 24), 17);
}

bool PricePanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue HandleKeySelection = 0;
	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)));
				return true;
			}
			case 1:
			{
				if (InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)) != 0)
				{
					return true;
				}

				Runtime.SetField(Self, FieldId::PricePanelSelection, 2);
				Runtime.SetField(Self,
					FieldId::PricePanelCurrentPrice,
					InventoryLogic::SelectedColumn(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)));
				return true;
			}
			case 2:
			{
				Runtime.SetField(Self, FieldId::PricePanelSelection, 0);
				const GameValue LeftInventory = Runtime.Field(Self, FieldId::PricePanelLeftInventory);
				const GameValue Capacity =
					InventoryLogic::Capacity(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory));
				InventoryLogic::SelectCell(Runtime,
					LeftInventory,
					IntMath::Subtract(
						Capacity, IntMath::Subtract(8, Runtime.Field(Self, FieldId::PricePanelCurrentPrice))));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
		{
			case 0:
			{
				if (InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)) != 0)
				{
					return true;
				}

				Runtime.SetField(Self, FieldId::PricePanelSelection, 2);
				Runtime.SetField(Self,
					FieldId::PricePanelCurrentPrice,
					InventoryLogic::SelectedColumn(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)));
				return true;
			}
			case 2:
			{
				Runtime.SetField(Self, FieldId::PricePanelSelection, 1);
				const GameValue RightInventory = Runtime.Field(Self, FieldId::PricePanelRightInventory);
				InventoryLogic::SelectCell(
					Runtime, RightInventory, Runtime.Field(Self, FieldId::PricePanelCurrentPrice));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)));
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::PricePanelCurrentPrice) > 0)
				{
					Runtime.SetField(Self,
						FieldId::PricePanelCurrentPrice,
						IntMath::Subtract(Runtime.Field(Self, FieldId::PricePanelCurrentPrice), 1));
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)));
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::PricePanelCurrentPrice) >= 7)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::PricePanelCurrentPrice,
					IntMath::Add(Runtime.Field(Self, FieldId::PricePanelCurrentPrice), 1));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		switch (int(Runtime.Field(Self, FieldId::PricePanelSelection)))
		{
			case 0:
			{
				if (ItemLogic::IsEmpty(Runtime,
						InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory))) !=
					0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue LeftInventory2 =
					InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory));

				switch (int(Runtime.Field(Self, FieldId::PricePanelMode)))
				{
					case 1:
					{
						const GameValue InventoryActions = Runtime.New(Kind::InventoryActions);
						InventoryActionsLogic::InitializeInventoryActions(
							Runtime, InventoryActions, 1, ItemLogic::GetDefinitionIndex(Runtime, LeftInventory2));
						HandleKeySelection = InventoryActions;
						break;
					}
					case 3:
					{
						const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
						UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 8, LeftInventory2);
						HandleKeySelection = UpgradeOptions;
						break;
					}
					default:
					{
						const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
						UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 2, LeftInventory2);
						HandleKeySelection = UpgradeOptions;
						break;
					}
				}

				SceneLogic::OpenPanel(Runtime, CurrentScene, HandleKeySelection);
				return true;
			}
			case 1:
			{
				if (ItemLogic::IsEmpty(Runtime,
						InventoryLogic::SelectedItem(
							Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory))) != 0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue LeftInventory2 =
					InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory));
				const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
				UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 3, LeftInventory2);
				SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeOptions);
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::PricePanelCurrentPrice) < 3)
				{
					const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);

					if (Runtime.At(Choices, Runtime.Field(Self, FieldId::PricePanelCurrentPrice)) == 0)
					{
						return true;
					}

					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
					const GameValue InventoryActions = Runtime.New(Kind::InventoryActions);
					InventoryActionsLogic::InitializeInventoryActions(
						Runtime, InventoryActions, 3, Runtime.Field(Self, FieldId::PricePanelCurrentPrice));
					SceneLogic::OpenPanel(Runtime, CurrentScene, InventoryActions);
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
}

void PricePanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::PricePanel, __FUNCTION__);
}

void PricePanelLogic::InitializePricePanel(Engine& Runtime, GameValue Self, GameValue Text, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemPanelLogic::InitializeItemPanelFromText(Runtime, Self, Text);
	Runtime.SetField(Self, FieldId::PricePanelMode, 0);
	Runtime.SetField(Self, FieldId::PricePanelSelection, 0);
	Runtime.SetField(Self, FieldId::PricePanelMode, Code);
	PanelLogic::SetPosition(Runtime, Self, PanelLogic::GetLeft(Runtime, Self), 0);
	Runtime.SetField(Self, FieldId::PricePanelRightInventory, SaveGameLogic::ActiveInventory(Runtime));

	GameValue Inventory = 0;

	switch (int(Runtime.Field(Self, FieldId::PricePanelMode)))
	{
		case 0:
		{
			const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 24);
			const GameValue Difference = IntMath::Subtract(SaveGameLogic::CurrentLevel(Runtime), 15);
			const GameValue Sum = IntMath::Add(SaveGameLogic::CurrentLevel(Runtime), 15);
			const GameValue Collection = ItemLogic::CollectEquipment(
				Runtime, Difference, Sum, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)));
			GameValue RowIndex = 0;

			while (true)
			{
				if (RowIndex < 24)
				{
					if (RowIndex < Runtime.Length(Collection))
					{
						const GameValue CollectionEntry = Runtime.At(Collection, RowIndex);
						Runtime.Check(CollectionEntry, Kind::Item);
						Runtime.SetAt(CreateRows, RowIndex, CollectionEntry);
					}
					else
					{
						Runtime.SetAt(CreateRows, RowIndex, ItemLogic::CreateItem(Runtime));
					}

					RowIndex = IntMath::Add(RowIndex, 1);
				}
				else
				{
					break;
				}
			}

			Inventory = InventoryLogic::CreateInventory2(Runtime, CreateRows, 8, 3);
			break;
		}
		case 1:
		{
			const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 24);
			GameValue RowIndex = 0;

			while (true)
			{
				if (RowIndex < Runtime.Length(CreateRows))
				{
					if (RowIndex < 3)
					{
						const GameValue Consumable = Runtime.New(Kind::Consumable);
						ConsumableLogic::InitializeConsumable(Runtime, Consumable, RowIndex);
						Runtime.SetAt(CreateRows, RowIndex, Consumable);
					}
					else
					{
						Runtime.SetAt(CreateRows, RowIndex, ItemLogic::CreateItem(Runtime));
					}

					RowIndex = IntMath::Add(RowIndex, 1);
				}
				else
				{
					break;
				}
			}

			const GameValue Inventory2 = Runtime.New(Kind::Inventory);
			InventoryLogic::InitializeInventory(Runtime, Inventory2, CreateRows, 8, 3);
			Inventory = Inventory2;
			break;
		}
		case 2:
		{
			const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 24);
			const GameValue Collection = ItemLogic::CollectItemRewards(Runtime, SaveGameLogic::CurrentClass(Runtime));
			GameValue Index = 0;

			while (true)
			{
				if (Index < 24)
				{
					if (Index < Runtime.Length(Collection))
					{
						const GameValue CollectionEntry = Runtime.At(Collection, Index);
						Runtime.Check(CollectionEntry, Kind::Item);
						Runtime.SetAt(CreateRows, Index, CollectionEntry);
					}
					else
					{
						Runtime.SetAt(CreateRows, Index, ItemLogic::CreateItem(Runtime));
					}

					Index = IntMath::Add(Index, 1);
				}
				else
				{
					break;
				}
			}

			Inventory = InventoryLogic::CreateInventory2(Runtime, CreateRows, 8, 3);
			break;
		}
		case 3:
		{
			const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 24);
			const GameValue Collection = ItemLogic::CollectShopItems(Runtime, SaveGameLogic::CurrentClass(Runtime));
			GameValue RowIndex = 0;

			while (true)
			{
				if (RowIndex < 24)
				{
					const GameValue Equipment = Runtime.New(Kind::Equipment);
					EquipmentLogic::InitializeEmptyEquipment(Runtime, Equipment);
					Runtime.SetAt(CreateRows, RowIndex, Equipment);
					const GameValue Row = Runtime.At(CreateRows, RowIndex);
					const GameValue CollectionEntry =
						Runtime.At(Collection, TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection)));
					Runtime.Check(CollectionEntry, Kind::Item);
					Behavior::ItemCopyFrom(Runtime, Row, CollectionEntry);
					RowIndex = IntMath::Add(RowIndex, 1);
				}
				else
				{
					break;
				}
			}

			Inventory = InventoryLogic::CreateInventory2(Runtime, CreateRows, 8, 3);
			break;
		}
		default:
		{
			const GameValue Inventory2 = Runtime.New(Kind::Inventory);
			InventoryLogic::InitializeInventoryGrid(Runtime, Inventory2, 8, 3);
			Inventory = Inventory2;
			break;
		}
	}

	Runtime.SetField(Self, FieldId::PricePanelLeftInventory, Inventory);
}

bool PricePanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedPointerY = IntMath::Subtract(PointerY, 27);
	const GameValue DeltaPointerX = IntMath::Subtract(PointerX, PanelLogic::GetLeft(Runtime, Self));
	const GameValue AdjustedAdjustedPointerY = IntMath::Subtract(AdjustedPointerY, PanelLogic::GetTop(Runtime, Self));
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue ScaledWidth = IntMath::ShiftRight(
		IntMath::Subtract(Width, InventoryLogic::GridWidth(Runtime, SaveGameLogic::ActiveInventory(Runtime))), 1);
	const GameValue OrderItems = InventoryLogic::OrderItems(Runtime,
		Runtime.Field(Self, FieldId::PricePanelLeftInventory),
		DeltaPointerX,
		AdjustedAdjustedPointerY,
		ScaledWidth,
		8);

	if (OrderItems >= 0)
	{
		if (Runtime.Field(Self, FieldId::PricePanelSelection) != 0)
		{
			Runtime.SetField(Self, FieldId::PricePanelSelection, 0);
		}

		if (InventoryLogic::GetSelection(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory)) != OrderItems)
		{
			InventoryLogic::SelectCell(Runtime, Runtime.Field(Self, FieldId::PricePanelLeftInventory), OrderItems);
		}
		else
		{
			static_cast<void>(PricePanelLogic::HandleKey(Runtime, Self, 16));
		}

		return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
	}

	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	const GameValue ScaledWidth2 = IntMath::ShiftRight(
		IntMath::Subtract(
			Width2, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory))),
		1);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue Index = IntMath::Subtract(
		IntMath::Subtract(
			IntMath::Subtract(
				Height, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory))),
			8),
		27);
	const GameValue RightInventory = InventoryLogic::OrderItems(Runtime,
		Runtime.Field(Self, FieldId::PricePanelRightInventory),
		DeltaPointerX,
		AdjustedAdjustedPointerY,
		ScaledWidth2,
		Index);

	if (RightInventory >= 0)
	{
		if (Runtime.Field(Self, FieldId::PricePanelSelection) != 1)
		{
			Runtime.SetField(Self, FieldId::PricePanelSelection, 1);
		}

		if (InventoryLogic::GetSelection(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory)) !=
			RightInventory)
		{
			InventoryLogic::SelectCell(Runtime, Runtime.Field(Self, FieldId::PricePanelRightInventory), RightInventory);
		}
		else
		{
			static_cast<void>(PricePanelLogic::HandleKey(Runtime, Self, 16));
		}

		return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
	}

	const GameValue Index2 = IntMath::Add(Index, -24);

	if (AdjustedAdjustedPointerY < Index2 || AdjustedAdjustedPointerY >= IntMath::Add(Index2, 24))
	{
		const GameValue AdjustedAdjustedAdjustedPointerY = IntMath::Add(AdjustedAdjustedPointerY, 27);
		const GameValue AdjustedAdjustedAdjustedAdjustedPointerY =
			IntMath::Add(AdjustedAdjustedAdjustedPointerY, PanelLogic::GetTop(Runtime, Self));
		const GameValue AdjustedDifference = IntMath::Add(DeltaPointerX, PanelLogic::GetLeft(Runtime, Self));
		return ItemPanelLogic::PointerDown(Runtime, Self, AdjustedDifference, AdjustedAdjustedAdjustedAdjustedPointerY);
	}

	const GameValue ScaledDifference = Runtime.Divide(IntMath::Subtract(DeltaPointerX, ScaledWidth2), 22);

	if (ScaledDifference >= 0 && ScaledDifference < 8)
	{
		if (Runtime.Field(Self, FieldId::PricePanelSelection) != 2)
		{
			Runtime.SetField(Self, FieldId::PricePanelSelection, 2);
			Runtime.SetField(Self, FieldId::PricePanelCurrentPrice, ScaledDifference);
		}
		else
		{
			if (Runtime.Field(Self, FieldId::PricePanelCurrentPrice) == ScaledDifference)
			{
				static_cast<void>(PricePanelLogic::HandleKey(Runtime, Self, 16));
			}
			else
			{
				Runtime.SetField(Self, FieldId::PricePanelCurrentPrice, ScaledDifference);
			}
		}
	}

	return ItemPanelLogic::PointerDown(Runtime, Self, DeltaPointerX, AdjustedAdjustedPointerY);
}

void QuantityPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, Height);
	const GameValue ScaledWidth = IntMath::ShiftRight(Width, 1);
	const GameValue ScaledHeight = IntMath::ShiftRight(Height, 1);
	const GameValue Quantity = Runtime.Field(Self, FieldId::QuantityPanelQuantity);

	if (Quantity > Runtime.Field(Self, FieldId::QuantityPanelRepeatDelay))
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			ScaledWidth,
			PanelLogic::GetHeight(Runtime, Self),
			LayoutRules::QuantityPanelDraw3OriginX,
			LayoutRules::QuantityPanelDraw3OriginY);
	}

	const GameValue Quantity2 = Runtime.Field(Self, FieldId::QuantityPanelQuantity);

	if (Quantity2 < Runtime.Field(Self, FieldId::QuantityPanelRepeatStep))
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			ScaledWidth,
			0,
			LayoutRules::QuantityPanelDraw3OriginXStep2,
			LayoutRules::QuantityPanelDraw3OriginY);
	}

	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.Field(Self, FieldId::QuantityPanelTitle),
		RenderColors::Rgb323232,
		RenderColors::RgbFAFAFA,
		ScaledWidth,
		LayoutRules::QuantityPanelDrawStyledTextY,
		33);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(ResourceNames::Path), ScaledWidth, ScaledHeight, 3);
	const GameValue Text = Runtime.NumberText(Runtime.Field(Self, FieldId::QuantityPanelRepeatStep));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text,
		IntMath::Add(ScaledWidth, LayoutRules::QuantityPanelDrawScaledWidthOffset),
		ScaledHeight,
		6);
	const GameValue Text2 = Runtime.NumberText(Runtime.Field(Self, FieldId::QuantityPanelQuantity));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Text2,
		IntMath::Subtract(ScaledWidth, LayoutRules::QuantityPanelDrawScaledWidthOffset),
		ScaledHeight,
		10);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::QuantityPanelDrawLineStartX,
		LayoutRules::QuantityPanelDrawLineStartY,
		IntMath::Subtract(Width, LayoutRules::QuantityPanelDrawWidthOffset),
		LayoutRules::QuantityPanelDrawLineEndY);
	const GameValue AdjustedHeight = IntMath::Subtract(Height, LayoutRules::QuantityPanelDrawHeightOffset);
	const GameValue AdjustedWidth = IntMath::Subtract(Width, LayoutRules::QuantityPanelDrawWidthOffset);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::QuantityPanelDrawLineStartX,
		AdjustedHeight,
		AdjustedWidth,
		IntMath::Subtract(Height, LayoutRules::QuantityPanelDrawHeightOffset));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton),
		0,
		Height,
		36);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton),
		Width,
		Height,
		40);
}

GameValue QuantityPanelLogic::GetQuantity(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::QuantityPanelQuantity);
}

bool QuantityPanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		const GameValue RepeatStep = Runtime.Field(Self, FieldId::QuantityPanelRepeatStep);
		Runtime.SetField(Self,
			FieldId::QuantityPanelQuantity,
			TextLayoutLogic::Minimum(
				Runtime, RepeatStep, IntMath::Add(Runtime.Field(Self, FieldId::QuantityPanelQuantity), 1)));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue RepeatDelay = Runtime.Field(Self, FieldId::QuantityPanelRepeatDelay);
		Runtime.SetField(Self,
			FieldId::QuantityPanelQuantity,
			TextLayoutLogic::Maximum(
				Runtime, RepeatDelay, IntMath::Subtract(Runtime.Field(Self, FieldId::QuantityPanelQuantity), 1)));
		return true;
	}
	else
	{
		return true;
	}
}

void QuantityPanelLogic::InitializeQuantityPanel(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuantityPanelLogic::InitializeQuantityPanelFromText(Runtime, Self, Text, SpawnX, 0, Elevation);
}

void QuantityPanelLogic::InitializeQuantityPanelFromText(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue Quantity, GameValue RepeatDelay, GameValue RepeatStep)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::InitializeActionPanel(Runtime, Self);
	const GameValue ScaledValue = IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 56), 1);
	Behavior::PanelSetBounds(
		Runtime, Self, 32, ScaledValue, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 64), 80);
	Runtime.SetField(Self, FieldId::QuantityPanelTitle, Text);
	Runtime.SetField(Self, FieldId::QuantityPanelQuantity, Quantity);
	Runtime.SetField(Self, FieldId::QuantityPanelRepeatDelay, RepeatDelay);
	Runtime.SetField(Self, FieldId::QuantityPanelRepeatStep, RepeatStep);
}

void SellActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::Confirm(Runtime, Self);
	const GameValue Quantity = QuantityPanelLogic::GetQuantity(Runtime, Self);
	const GameValue Quantities = Runtime.Static(Kind::Consumable, Shared::ConsumableQuantities);
	SaveGameLogic::AddGold(Runtime,
		IntMath::Multiply(Quantity,
			Runtime.At(Quantities,
				InventoryActionsLogic::GetActionIndex(
					Runtime, Runtime.Field(Self, FieldId::SellActionInventoryActions)))));
	const GameValue ActionIndex =
		InventoryActionsLogic::GetActionIndex(Runtime, Runtime.Field(Self, FieldId::SellActionInventoryActions));
	SaveGameLogic::AddItemCount(
		Runtime, ActionIndex, IntMath::Subtract(0, QuantityPanelLogic::GetQuantity(Runtime, Self)));
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SellActionConfirmLabel));
	const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
		Runtime.At(Choices,
			InventoryActionsLogic::GetActionIndex(Runtime, Runtime.Field(Self, FieldId::SellActionInventoryActions))));
	const GameValue TextBuilder3 =
		Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::ConsumableDisplayNameLabel));
	ChoiceActionLogic::InitializeChoiceAction(Runtime,
		ChoiceAction,
		Runtime.FinishText(Runtime.AppendNumber(TextBuilder3, QuantityPanelLogic::GetQuantity(Runtime, Self))),
		0);
	SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
}

void SellActionLogic::InitializeSellAction(
	Engine& Runtime, GameValue Self, GameValue InventoryActions, GameValue Text, GameValue, GameValue SellActionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuantityPanelLogic::InitializeQuantityPanel(Runtime, Self, Text, 1, SellActionIndex);
	Runtime.SetField(Self, FieldId::SellActionInventoryActions, InventoryActions);
}

void TownActionsLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	TownActionsLogic::OpenService(Runtime, OptionPanelLogic::SelectedText(Runtime, Self));
	SelectionPanelLogic::Close(Runtime, Self);
}

void TownActionsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TownActions, __FUNCTION__);

	Runtime.SetStatic(Kind::TownActions, Shared::TownActionsLabels, Runtime.LoadTable(GameTables::TownActionsLabels));
	Runtime.SetStatic(Kind::TownActions, Shared::TownActionsChoiceOrder, Runtime.Array(Kind::ArrayOfObject, 4));
}

void TownActionsLogic::InitializeTownActions(Engine& Runtime, GameValue Self, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.At(Runtime.Static(Kind::TownActions, Shared::TownActionsLabels), Code));
}

void TownActionsLogic::OpenService(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::TownActions, __FUNCTION__);

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue PricePanel = Runtime.New(Kind::PricePanel);
		PricePanelLogic::InitializePricePanel(Runtime, PricePanel, Text, 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, PricePanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel2))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue EquipmentPanel = Runtime.New(Kind::EquipmentPanel);
		EquipmentPanelLogic::InitializeEquipmentPanel(Runtime, EquipmentPanel, Text, 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, EquipmentPanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel3))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue PricePanel = Runtime.New(Kind::PricePanel);
		PricePanelLogic::InitializePricePanel(Runtime, PricePanel, Text, 2);
		SceneLogic::OpenPanel(Runtime, CurrentScene, PricePanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel4))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue TradePanel = Runtime.New(Kind::TradePanel);
		TradePanelLogic::InitializeTradePanel(Runtime, TradePanel, Text);
		SceneLogic::OpenPanel(Runtime, CurrentScene, TradePanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel5))
	{
		if (UpgradeRatesLogic::GetServiceFlag(Runtime) == 0)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue UpgradeAction = Runtime.New(Kind::UpgradeAction);
			UpgradeActionLogic::InitializeUpgradeAction(
				Runtime, UpgradeAction, Runtime.Intern(GameMessages::TownActionsOpenServiceLabel6), 0, Text);
			SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeAction);
			return;
		}

		const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
		const GameValue PricePanel = Runtime.New(Kind::PricePanel);
		PricePanelLogic::InitializePricePanel(Runtime, PricePanel, Text, 3);
		SceneLogic::OpenPanel(Runtime, CurrentScene2, PricePanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel7))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue PricePanel = Runtime.New(Kind::PricePanel);
		PricePanelLogic::InitializePricePanel(Runtime, PricePanel, Text, 1);
		SceneLogic::OpenPanel(Runtime, CurrentScene, PricePanel);
		return;
	}

	if (Text == Runtime.Intern(GameMessages::TownActionsOpenServiceLabel8))
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue BattlefieldPicker = Runtime.New(Kind::BattlefieldPicker);
		BattlefieldPickerLogic::InitializeBattlefieldPicker(Runtime, BattlefieldPicker, 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, BattlefieldPicker);
		return;
	}

	if (Text != Runtime.Intern(GameMessages::FusionPanelSetupLabel))
	{
		return;
	}

	const GameValue CurrentScene3 = GameLoopLogic::CurrentScene(Runtime);
	const GameValue FusionPanel = Runtime.New(Kind::FusionPanel);
	FusionPanelLogic::InitializeFusionPanel(Runtime, FusionPanel);
	SceneLogic::OpenPanel(Runtime, CurrentScene3, FusionPanel);
}

void TradePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledX = IntMath::ShiftRight(
		IntMath::Subtract(
			X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory))),
		1);
	const GameValue AdjustedY = IntMath::Subtract(
		IntMath::Subtract(
			Y, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory))),
		8);
	InventoryLogic::Draw(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory), Context, ScaledX, AdjustedY);
	const GameValue ScaledX2 = IntMath::ShiftRight(
		IntMath::Subtract(
			X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory))),
		1);
	InventoryLogic::Draw(Runtime,
		Runtime.Field(Self, FieldId::TradePanelShopInventory),
		Context,
		ScaledX2,
		LayoutRules::TradePanelDrawY);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	const GameValue AdjustedY2 = IntMath::Subtract(AdjustedY, LayoutRules::TradePanelDrawAdjustedYOffset);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::TradePanelDrawFillRectangleX,
		AdjustedY2,
		IntMath::Subtract(X, LayoutRules::TradePanelDrawXOffset),
		LayoutRules::TradePanelDrawFillRectangleHeight);
	const GameValue ShopInventory = IntMath::Add(
		IntMath::Add(8, InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory))), 9);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::TradePanelDrawFillRectangleX,
		ShopInventory,
		IntMath::Subtract(X, LayoutRules::TradePanelDrawXOffset),
		LayoutRules::TradePanelDrawFillRectangleHeight);
	GameValue DrawPart = 0;
	GameValue DrawPart2 = 0;
	GameValue DrawPart3 = 0;

	switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
	{
		case 0:
		{
			DrawPart2 =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory), ScaledX2);
			DrawPart3 = InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory), 8);
			DrawPart = InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory));
			break;
		}
		case 1:
		{
			DrawPart2 =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory), ScaledX);
			DrawPart3 =
				InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory), AdjustedY);
			DrawPart = InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue AdjustedSelectedValue = IntMath::Subtract(DrawPart2, 2);
	InterfaceSkinLogic::Draw12(Runtime,
		Context,
		AdjustedSelectedValue,
		IntMath::Subtract(DrawPart3, 2),
		LayoutRules::TradePanelDraw12OriginX,
		LayoutRules::TradePanelDraw12OriginY);

	if (DrawPart == 0)
	{
		return;
	}

	if (ItemLogic::IsEmpty(Runtime, DrawPart) != 0)
	{
		return;
	}

	Behavior::ItemDraw5(Runtime,
		DrawPart,
		Context,
		0,
		IntMath::ShiftRight(IntMath::Subtract(Y, LayoutRules::TradePanelDrawYOffset), 1),
		X);
}

bool TradePanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)));
				return true;
			}
			case 1:
			{
				if (InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)) == 0)
				{
					Runtime.SetField(Self, FieldId::TradePanelTradeMode, 0);
					const GameValue ShopInventory = Runtime.Field(Self, FieldId::TradePanelShopInventory);
					const GameValue Capacity =
						InventoryLogic::Capacity(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory));
					const GameValue Columns =
						InventoryLogic::GetColumns(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory));
					InventoryLogic::SelectCell(Runtime,
						ShopInventory,
						IntMath::Subtract(Capacity,
							IntMath::Subtract(Columns,
								InventoryLogic::GetSelection(
									Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)))));
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
		{
			case 0:
			{
				if (InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)) != 0)
				{
					return true;
				}

				Runtime.SetField(Self, FieldId::TradePanelTradeMode, 1);
				const GameValue PlayerInventory = Runtime.Field(Self, FieldId::TradePanelPlayerInventory);
				InventoryLogic::SelectCell(Runtime,
					PlayerInventory,
					InventoryLogic::SelectedColumn(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)));
				return true;
			}
			case 1:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)));
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		switch (int(Runtime.Field(Self, FieldId::TradePanelTradeMode)))
		{
			case 0:
			{
				if (ItemLogic::IsEmpty(Runtime,
						InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory))) !=
					0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
				UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime,
					UpgradeOptions,
					7,
					InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::TradePanelShopInventory)));
				SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeOptions);
				return true;
			}
			case 1:
			{
				if (ItemLogic::IsEmpty(Runtime,
						InventoryLogic::SelectedItem(
							Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory))) == 0)
				{
					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
					const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
					UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime,
						UpgradeOptions,
						6,
						InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::TradePanelPlayerInventory)));
					SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeOptions);
				}

				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
}

void TradePanelLogic::InitializeTradePanel(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemPanelLogic::InitializeItemPanel(
		Runtime, Self, Text, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32), 268);
	Runtime.SetField(Self, FieldId::TradePanelTradeMode, 1);
	Runtime.SetField(Self, FieldId::TradePanelPlayerInventory, SaveGameLogic::ActiveInventory(Runtime));
	Runtime.SetField(Self, FieldId::TradePanelShopInventory, SaveGameLogic::StoredInventory(Runtime));
}

void TradePanelLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::OnDetach(Runtime, Self);
	SaveGameLogic::SaveHeroSlots(Runtime);
	SaveGameLogic::SaveInventory(Runtime);
	SaveGameLogic::SaveReserveInventory(Runtime);
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
	ChoiceActionLogic::InitializeChoiceAction(
		Runtime, ChoiceAction, Runtime.Intern(GameMessages::EquipmentUpgradeLabel3), 0);
	SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
}
