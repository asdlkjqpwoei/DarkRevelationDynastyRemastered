#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue ConsumableLogic::BasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Prices = Runtime.Static(Kind::Consumable, Shared::ConsumablePrices);
	return Runtime.At(Prices, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue ConsumableLogic::CreateMessagePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MessagePanel = Runtime.New(Kind::MessagePanel);
	MessagePanelLogic::InitializeMessagePanel(Runtime, MessagePanel);

	const int DefinitionIndex = int(ItemLogic::GetDefinitionIndex(Runtime, Self));

	if (DefinitionIndex == 0 || DefinitionIndex == 1 || DefinitionIndex == 2)
	{
		const GameValue StyledRow = Runtime.New(Kind::StyledRow);
		StyledRowLogic::InitializeStyledRow(Runtime, StyledRow, ItemLogic::GetDefinitionIndex(Runtime, Self));
		MessagePanelLogic::AddRow(Runtime, MessagePanel, StyledRow);
		const GameValue RichTextRow = Runtime.New(Kind::RichTextRow);
		RichTextRowLogic::InitializeRichTextRow(
			Runtime, RichTextRow, Runtime.Intern(GameMessages::ConsumableSetupMessagePanelLabel), 16777215);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow);
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		const GameValue RichTextRow2 = Runtime.New(Kind::RichTextRow);
		const GameValue ItemNames = Runtime.Static(Kind::Consumable, Shared::ConsumableItemNames);
		RichTextRowLogic::InitializeRichTextRow(
			Runtime, RichTextRow2, Runtime.At(ItemNames, ItemLogic::GetDefinitionIndex(Runtime, Self)), 16777215);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow2);
	}
	else if (DefinitionIndex == 3 || DefinitionIndex == 4 || DefinitionIndex == 5)
	{
		const GameValue Difference = IntMath::Subtract(ItemLogic::GetDefinitionIndex(Runtime, Self), 3);
		const GameValue StyledRow = Runtime.New(Kind::StyledRow);
		StyledRowLogic::InitializeStyledRow(Runtime, StyledRow, ItemLogic::GetDefinitionIndex(Runtime, Self));
		MessagePanelLogic::AddRow(Runtime, MessagePanel, StyledRow);
		const GameValue RichTextRow = Runtime.New(Kind::RichTextRow);
		RichTextRowLogic::InitializeRichTextRow(
			Runtime, RichTextRow, Runtime.Intern(GameMessages::ConsumableSetupMessagePanelLabel2), 16777215);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow);
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		GameValue Index = 0;

		while (true)
		{
			const GameValue Descriptions = Runtime.Static(Kind::Consumable, Shared::ConsumableDescriptions);

			if (Index <
				Runtime.Length(Runtime.At(Runtime.At(Descriptions, SaveGameLogic::CurrentClass(Runtime)), Difference)))
			{
				const GameValue RichTextRow2 = Runtime.New(Kind::RichTextRow);
				const GameValue Descriptions2 = Runtime.Static(Kind::Consumable, Shared::ConsumableDescriptions);
				RichTextRowLogic::InitializeRichTextRow(Runtime,
					RichTextRow2,
					Runtime.At(
						Runtime.At(Runtime.At(Descriptions2, SaveGameLogic::CurrentClass(Runtime)), Difference), Index),
					3179999);
				MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow2);
				Index = IntMath::Add(Index, 1);
			}
			else
			{
				break;
			}
		}
	}

	return MessagePanel;
}

GameValue ConsumableLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, ConsumableLogic::ItemName(Runtime, Self));
	const GameValue TextBuilder2 =
		Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::ConsumableDisplayNameLabel));
	return Runtime.FinishText(Runtime.AppendNumber(TextBuilder2, ItemLogic::GetQuantity(Runtime, Self)));
}

void ConsumableLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	if ((ItemLogic::GetDefinitionIndex(Runtime, Self) >= 2) && (ItemLogic::GetQuantity(Runtime, Self) <= 0))
	{
		return;
	}

	const GameValue ItemIcons =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		ItemIcons,
		IntMath::ShiftLeft(ItemLogic::GetDefinitionIndex(Runtime, Self), 4),
		0,
		16,
		16,
		0,
		X,
		Y,
		DrawMode);
}

void ConsumableLogic::Draw2(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (IntMath::And(DrawMode, 1) != 0)
	{
		X = IntMath::Add(X, LayoutRules::ConsumableDraw2XOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 8) != 0)
		{
			X = IntMath::Add(X, LayoutRules::ConsumableDraw2XOffsetStep2);
		}
	}

	if (IntMath::And(DrawMode, 2) != 0)
	{
		Y = IntMath::Add(Y, LayoutRules::ConsumableDraw2YOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 32) != 0)
		{
			Y = IntMath::Add(Y, LayoutRules::ConsumableDraw2YOffsetStep2);
		}
	}

	Behavior::ItemDraw(Runtime, Self, Context, X, Y, 20);
	const GameValue AdjustedX = IntMath::Add(X, LayoutRules::ConsumableDraw2XOffsetStep3);
	ConsumableLogic::Draw(
		Runtime, Self, Context, AdjustedX, IntMath::Add(Y, LayoutRules::ConsumableDraw2YOffsetStep3), 20);
}

GameValue ConsumableLogic::EffectForType(Engine& Runtime, GameValue EffectType)
{
	Frame Scope(Runtime, Kind::Consumable, __FUNCTION__);

	switch (int(EffectType))
	{
		case 3:
		{
			return Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignEffectValues), 0);
		}
		case 4:
		{
			return Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignEffectValues), 2);
		}
		case 5:
		{
			return Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignEffectValues), 4);
		}
		default:
		{
			return 16777215;
		}
	}
}

void ConsumableLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Consumable, __FUNCTION__);

	Runtime.SetStatic(
		Kind::Consumable, Shared::ConsumableItemNames, Runtime.LoadTable(GameTables::ConsumableItemNames));
	Runtime.SetStatic(
		Kind::Consumable, Shared::ConsumableDescriptions, Runtime.LoadTable(GameTables::ConsumableDescriptions));
	Runtime.SetStatic(Kind::Consumable, Shared::ConsumableChoices, Runtime.LoadTable(GameTables::ConsumableChoices));
	Runtime.SetStatic(Kind::Consumable, Shared::ConsumablePrices, Runtime.LoadTable(GameTables::ConsumablePrices));
	Runtime.SetStatic(
		Kind::Consumable, Shared::ConsumableQuantities, Runtime.LoadTable(GameTables::ConsumableQuantities));
	Runtime.SetStatic(
		Kind::Consumable, Shared::ConsumableSelectionOrder, Runtime.LoadTable(GameTables::ConsumableSelectionOrder));
	Runtime.SetStatic(
		Kind::Consumable, Shared::ConsumableEnabledItems, Runtime.LoadTable(GameTables::ConsumableEnabledItems));
}

void ConsumableLogic::InitializeConsumable(Engine& Runtime, GameValue Self, GameValue ConsumableIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ConsumableLogic::InitializeSingleConsumable(Runtime, Self, ConsumableIndex, 1);
}

void ConsumableLogic::InitializeSingleConsumable(Engine& Runtime, GameValue Self, GameValue ConsumableIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItem(Runtime, Self, ConsumableIndex);
	ItemLogic::SetQuantity(Runtime, Self, 1);
}

GameValue ConsumableLogic::ItemName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
	return Runtime.At(Choices, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue ConsumableLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return ItemLogic::GetDefinitionIndex(Runtime, Self);
}

void DropEntryLogic::InitializeDropEntry(
	Engine& Runtime, GameValue Self, GameValue RewardIndex, GameValue PositionX, GameValue PositionY, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::DropEntryRewardIndex, RewardIndex);
	Runtime.SetField(Self, FieldId::DropEntryPositionX, PositionX);
	Runtime.SetField(Self, FieldId::DropEntryPositionY, PositionY);
	Runtime.SetField(Self, FieldId::DropEntryGranted, Enabled);
}

void EquipmentLogic::ApplyBonuses(Engine& Runtime, GameValue Self, GameValue ApplyBonusesData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), RowIndex) != 0)
		{
			ObjectListLogic::SetEntries(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), RowIndex), ApplyBonusesData);
		}
	}
}

GameValue EquipmentLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::EquipmentType(Runtime, Self) != 0)
	{
		return 0;
	}

	const GameValue ModifierTotal = EquipmentLogic::ModifierTotal(Runtime, Self, 3);

	if (ModifierTotal > 0)
	{
		const GameValue Quantity = ItemLogic::GetQuantity(Runtime, Self);
		return IntMath::Add(Quantity,
			TextLayoutLogic::ScaleRatio(Runtime, ModifierTotal, 100, EquipmentLogic::UpgradePercent(Runtime, Self)));
	}

	return ItemLogic::GetQuantity(Runtime, Self);
}

GameValue EquipmentLogic::BasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) == 4)
	{
		switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
		{
			case 0:
			{
				const GameValue Instance = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentPriceOverrides);
				return Runtime.At(Instance, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			case 1:
			{
				const GameValue Instance3 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardPrices);
				return Runtime.At(Instance3, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			default:
			{
				break;
			}
		}
	}

	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentPrices);
	return Runtime.At(Instance2, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

bool EquipmentLogic::CanUpgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
	{
		case 0:
		{
			return EquipmentLogic::ModifierTotal(Runtime, Self, 3) > 0;
		}
		case 1:
		{
			return EquipmentLogic::ModifierTotal(Runtime, Self, 14) > 0;
		}
		default:
		{
			return false;
		}
	}
}

GameValue EquipmentLogic::ClassMask(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentClassMasks);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

void EquipmentLogic::CopyFrom(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::CopyFrom(Runtime, Self, Item);

	if (Runtime.Is(Item, Kind::Equipment) == 0)
	{
		return;
	}

	Runtime.Check(Item, Kind::Equipment);
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, Runtime.Field(Item, FieldId::EquipmentUpgradeLevel));
	Runtime.SetField(Self, FieldId::EquipmentQuality, Runtime.Field(Item, FieldId::EquipmentQuality));
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Field(Item, FieldId::EquipmentModifiers));
	Runtime.SetField(Self, FieldId::EquipmentSpecialIndex, Runtime.Field(Item, FieldId::EquipmentSpecialIndex));
}

void EquipmentLogic::CopyTo(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::CopyTo(Runtime, Self, Item);

	if (Runtime.Is(Item, Kind::Equipment) == 0)
	{
		return;
	}

	Runtime.Check(Item, Kind::Equipment);
	Runtime.SetField(Item, FieldId::EquipmentUpgradeLevel, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
	Runtime.SetField(Item, FieldId::EquipmentQuality, Runtime.Field(Self, FieldId::EquipmentQuality));
	Runtime.SetField(Item, FieldId::EquipmentModifiers, Runtime.Field(Self, FieldId::EquipmentModifiers));
	Runtime.SetField(Item, FieldId::EquipmentSpecialIndex, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
}

GameValue EquipmentLogic::CreateMessagePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MessagePanel = ItemLogic::CreateMessagePanel(Runtime, Self);
	MessagePanelLogic::BuildRows(Runtime, MessagePanel);
	const GameValue ValueRow = Runtime.New(Kind::ValueRow);
	ValueRowLogic::InitializeValueRow(Runtime, ValueRow, Self);
	MessagePanelLogic::AddRow(Runtime, MessagePanel, ValueRow);

	if ((Runtime.Field(Self, FieldId::EquipmentModifiers) != 0) &&
		(Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers)) > 0))
	{
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		const GameValue TextRow = Runtime.New(Kind::TextRow);
		TextRowLogic::InitializeTextRow(Runtime, TextRow, Self);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, TextRow);
	}

	if ((Runtime.Field(Self, FieldId::EquipmentQuality) >= 4) && (EquipmentLogic::EquipmentType(Runtime, Self) == 1))
	{
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		const GameValue FractionRow = Runtime.New(Kind::FractionRow);
		FractionRowLogic::InitializeFractionRow(Runtime, FractionRow, Self);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, FractionRow);
	}

	return MessagePanel;
}

GameValue EquipmentLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EquipmentLogic::EquipmentType(Runtime, Self) != 1)
	{
		return 0;
	}

	const GameValue ModifierTotal = EquipmentLogic::ModifierTotal(Runtime, Self, 14);

	if (ModifierTotal > 0)
	{
		const GameValue Quantity = ItemLogic::GetQuantity(Runtime, Self);
		return IntMath::Add(Quantity,
			TextLayoutLogic::ScaleRatio(Runtime, ModifierTotal, 100, EquipmentLogic::UpgradePercent(Runtime, Self)));
	}

	return ItemLogic::GetQuantity(Runtime, Self);
}

GameValue EquipmentLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) == 4)
	{
		switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
		{
			case 0:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue Instance = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentNames);
				const GameValue TextBuilder = Runtime.AppendText(
					TextBuffer, Runtime.At(Instance, Runtime.Field(Self, FieldId::EquipmentSpecialIndex)));
				return Runtime.FinishText(
					Runtime.AppendText(TextBuilder, EquipmentLogic::UpgradeSuffix(Runtime, Self)));
			}
			case 1:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue Instance2 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSpecialNames);
				const GameValue TextBuilder = Runtime.AppendText(
					TextBuffer, Runtime.At(Instance2, Runtime.Field(Self, FieldId::EquipmentSpecialIndex)));
				return Runtime.FinishText(
					Runtime.AppendText(TextBuilder, EquipmentLogic::UpgradeSuffix(Runtime, Self)));
			}
			default:
			{
				break;
			}
		}
	}

	const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

	const GameValue DisplayPrefixes = Runtime.Static(Kind::Equipment, Shared::EquipmentDisplayPrefixes);
	const GameValue TextBuilder2 =
		Runtime.AppendText(TextBuffer2, Runtime.At(DisplayPrefixes, EquipmentLogic::QualityRank(Runtime, Self)));
	const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder2, EquipmentLogic::ItemName(Runtime, Self));
	return Runtime.FinishText(Runtime.AppendText(TextBuilder3, EquipmentLogic::UpgradeSuffix(Runtime, Self)));
}

void EquipmentLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderEighteen),
		X,
		Y,
		20);
}

void EquipmentLogic::Draw2(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue EquipmentIcons =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinEquipmentIcons);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		EquipmentIcons,
		IntMath::ShiftLeft(EquipmentLogic::RequiredLevel2(Runtime, Self), 4),
		0,
		16,
		16,
		0,
		X,
		Y,
		DrawMode);
}

void EquipmentLogic::Draw3(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue QualityRank = EquipmentLogic::QualityRank(Runtime, Self);
	const GameValue TypeIcons =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinTypeIcons);
	DrawingContextLogic::DrawRegion(
		Runtime, Context, TypeIcons, IntMath::Multiply(QualityRank, 18), 0, 18, 18, 0, X, Y, DrawMode);
}

void EquipmentLogic::Draw4(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (IntMath::And(DrawMode, 1) != 0)
	{
		X = IntMath::Add(X, LayoutRules::EquipmentDraw4XOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 8) != 0)
		{
			X = IntMath::Add(X, LayoutRules::EquipmentDraw4XOffsetStep2);
		}
	}

	if (IntMath::And(DrawMode, 2) != 0)
	{
		Y = IntMath::Add(Y, LayoutRules::EquipmentDraw4YOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 32) != 0)
		{
			Y = IntMath::Add(Y, LayoutRules::EquipmentDraw4YOffsetStep2);
		}
	}

	EquipmentLogic::Draw(Runtime, Self, Context, X, Y, 20);
	const GameValue AdjustedX = IntMath::Add(X, 1);
	EquipmentLogic::Draw3(Runtime, Self, Context, AdjustedX, IntMath::Add(Y, 1), 20);
	const GameValue AdjustedX2 = IntMath::Add(X, LayoutRules::EquipmentDraw4XOffsetStep3);
	EquipmentLogic::Draw2(
		Runtime, Self, Context, AdjustedX2, IntMath::Add(Y, LayoutRules::EquipmentDraw4YOffsetStep3), 20);
}

void EquipmentLogic::Draw5(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DisplayName = EquipmentLogic::DisplayName(Runtime, Self);
	const GameValue ScaledDrawMode = IntMath::ShiftRight(
		IntMath::Subtract(
			DrawMode, IntMath::Add(20, Runtime.MeasureText(DrawingContextLogic::GetFont(Runtime), DisplayName))),
		1);
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::EquipmentDraw5YOffset);
	EquipmentLogic::Draw3(Runtime, Self, Context, ScaledDrawMode, AdjustedY, 36);
	const GameValue AdjustedScaledValue = IntMath::Add(ScaledDrawMode, 1);
	EquipmentLogic::Draw2(Runtime, Self, Context, AdjustedScaledValue, IntMath::Subtract(AdjustedY, 1), 36);
	DrawingContextLogic::SetColor(Runtime, Context, EquipmentLogic::NameColor(Runtime, Self));
	const GameValue AdjustedScaledValue2 = IntMath::Add(ScaledDrawMode, 20);
	DrawingContextLogic::DrawString(
		Runtime, Context, DisplayName, AdjustedScaledValue2, IntMath::Subtract(AdjustedY, 1), 36);
}

void EquipmentLogic::Draw6(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TotalDrawMode = IntMath::Add(0, IntMath::ShiftRight(DrawMode, 1));

	if (EquipmentLogic::IsBelowUpgradeLimit(Runtime, Self) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb3085DF);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue UpgradeLabels = Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeLabels);
		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.At(UpgradeLabels, EquipmentLogic::EquipmentType(Runtime, Self)));
		const GameValue TextBuilder2 =
			Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentDraw6Label));
		const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2, EquipmentLogic::MainStat(Runtime, Self));
		const GameValue TextBuilder4 =
			Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::EquipmentDraw6Label2));
		const GameValue MainStat = EquipmentLogic::MainStat(Runtime, Self);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.FinishText(Runtime.AppendNumber(
				TextBuilder4, IntMath::Add(MainStat, EquipmentLogic::SpecialValue(Runtime, Self)))),
			TotalDrawMode,
			LayoutRules::EquipmentDraw6StringY,
			17);
		const GameValue Sum2 =
			IntMath::Add(32, IntMath::Add(Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)), 2));
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder5 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::EquipmentDraw6Label3));
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.FinishText(Runtime.AppendNumber(TextBuilder5, EquipmentLogic::UpgradePrice(Runtime, Self))),
			TotalDrawMode,
			Sum2,
			17);
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.Intern(GameMessages::EquipmentDraw6Label4),
		TotalDrawMode,
		LayoutRules::EquipmentDraw6StringY,
		17);
}

GameValue EquipmentLogic::EquipmentType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentTypes);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

void EquipmentLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Equipment, __FUNCTION__);

	Runtime.SetStatic(Kind::Equipment, Shared::EquipmentTypeNames, Runtime.LoadTable(GameTables::EquipmentTypeNames));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentUpgradeLabels, Runtime.LoadTable(GameTables::EquipmentUpgradeLabels));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentQualityWeights, Runtime.LoadTable(GameTables::EquipmentQualityWeights));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentUpgradeRates, Runtime.LoadTable(GameTables::EquipmentUpgradeRates));
	Runtime.SetStatic(Kind::Equipment, Shared::EquipmentNameColors, Runtime.LoadTable(GameTables::EquipmentNameColors));
	Runtime.SetStatic(Kind::Equipment, Shared::EquipmentHexColors, Runtime.LoadTable(GameTables::EquipmentHexColors));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentDisplayPrefixes, Runtime.LoadTable(GameTables::EquipmentDisplayPrefixes));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentQualityRanges, Runtime.LoadTable(GameTables::EquipmentQualityRanges));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentQualityThresholds, Runtime.LoadTable(GameTables::EquipmentQualityThresholds));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentHeroDropWeights, Runtime.LoadTable(GameTables::EquipmentHeroDropWeights));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentInitialModifiers, Runtime.LoadTable(GameTables::EquipmentInitialModifiers));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentEquipmentPool, Runtime.LoadTable(GameTables::EquipmentEquipmentPool));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentModifierCounts, Runtime.LoadTable(GameTables::EquipmentModifierCounts));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentModifierRates, Runtime.LoadTable(GameTables::EquipmentModifierRates));
	Runtime.SetStatic(
		Kind::Equipment, Shared::EquipmentSellDivisors, Runtime.LoadTable(GameTables::EquipmentSellDivisors));
}

void EquipmentLogic::InitializeEmptyEquipment(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItem(Runtime, Self, -1);
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, 0);
	Runtime.SetField(Self, FieldId::EquipmentQuality, 0);
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Array(Kind::ArrayOfObject, 0));
}

void EquipmentLogic::InitializeEquipment(Engine& Runtime, GameValue Self, GameValue EquipmentIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	EquipmentLogic::InitializeEquipmentFromDefinition(Runtime, Self, int16_t(EquipmentIndex));
}

void EquipmentLogic::InitializeEquipmentFromDataInputStream(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItemFromDataInputStream(Runtime, Self, DataInputStream);
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, 0);
	Runtime.SetField(Self, FieldId::EquipmentQuality, 0);
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Array(Kind::ArrayOfObject, 0));

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::EquipmentQuality, Runtime.ReadByte(DataInputStream));
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, Runtime.ReadByte(DataInputStream));
	const GameValue DecodedByte = Runtime.ReadByte(DataInputStream);
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Array(Kind::ArrayOfObject, DecodedByte));

	if (Runtime.Field(Self, FieldId::EquipmentQuality) < 4)
	{
		GameValue RowIndex = 0;

		while (RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers)))
		{
			const GameValue Modifiers = Runtime.Field(Self, FieldId::EquipmentModifiers);
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			ObjectListLogic::InitializeObjectListFromDataInputStream(Runtime, ObjectList, DataInputStream);
			Runtime.SetAt(Modifiers, RowIndex, ObjectList);
			RowIndex = IntMath::Add(RowIndex, 1);
		}
	}
	else
	{
		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue Modifiers = Runtime.Field(Self, FieldId::EquipmentModifiers);
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			ObjectListLogic::InitializeObjectListFromDataInputStream(Runtime, ObjectList, DataInputStream);
			Runtime.SetAt(Modifiers, RowIndex, ObjectList);
		}
	}

	Runtime.SetField(Self, FieldId::EquipmentSpecialIndex, Runtime.ReadByte(DataInputStream));
}

void EquipmentLogic::InitializeEquipmentFromDefinition(Engine& Runtime, GameValue Self, GameValue DefinitionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItemFromDefinition(Runtime, Self, DefinitionIndex);
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, 0);
	Runtime.SetField(Self, FieldId::EquipmentQuality, 0);
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Array(Kind::ArrayOfObject, 0));
	EquipmentLogic::RollAttributes(Runtime, Self);
}

bool EquipmentLogic::IsBelowUpgradeLimit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) < 20;
}

GameValue EquipmentLogic::ItemName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) == 4)
	{
		switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
		{
			case 0:
			{
				const GameValue Instance = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentNames);
				return Runtime.At(Instance, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			case 1:
			{
				const GameValue Instance2 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSpecialNames);
				return Runtime.At(Instance2, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			default:
			{
				break;
			}
		}
	}

	const GameValue Instance3 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextItemNames);
	return Runtime.At(Instance3, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue EquipmentLogic::ItemType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::EquipmentSpecialIndex);
}

GameValue EquipmentLogic::LevelDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentLevelDescriptionLabel));
	return Runtime.FinishText(Runtime.AppendNumber(TextBuilder, EquipmentLogic::RequiredLevel(Runtime, Self)));
}

GameValue EquipmentLogic::MainStat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
	{
		case 0:
		{
			return EquipmentLogic::AttackPower(Runtime, Self);
		}
		case 1:
		{
			return EquipmentLogic::DefensePower(Runtime, Self);
		}
		default:
		{
			return 0;
		}
	}
}

bool EquipmentLogic::MatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::And(EquipmentLogic::ClassMask(Runtime, Self), ClassIndex) != 0;
}

bool EquipmentLogic::MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Level >= EquipmentLogic::RequiredLevel(Runtime, Self);
}

GameValue EquipmentLogic::ModifierAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), Index);
}

GameValue EquipmentLogic::ModifierCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers));
}

GameValue EquipmentLogic::ModifierTotal(Engine& Runtime, GameValue Self, GameValue ModifierType)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), RowIndex) != 0)
		{
			Total = IntMath::Add(Total,
				ObjectListLogic::ModifierValue(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), RowIndex), ModifierType));
		}
	}

	return Total;
}

GameValue EquipmentLogic::NameColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue NameColors = Runtime.Static(Kind::Equipment, Shared::EquipmentNameColors);
	return Runtime.At(NameColors, EquipmentLogic::QualityRank(Runtime, Self));
}

GameValue EquipmentLogic::NameColorCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HexColors = Runtime.Static(Kind::Equipment, Shared::EquipmentHexColors);
	return Runtime.At(HexColors, EquipmentLogic::QualityRank(Runtime, Self));
}

GameValue EquipmentLogic::PurchasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Multiply(EquipmentLogic::BasePrice(Runtime, Self), 5);
}

GameValue EquipmentLogic::QualityRank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::EquipmentQuality) == 4) &&
		(Runtime.Field(Self, FieldId::EquipmentSpecialIndex) >= 84))
	{
		return 5;
	}

	return Runtime.Field(Self, FieldId::EquipmentQuality);
}

GameValue EquipmentLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) == 4)
	{
		switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
		{
			case 0:
			{
				const GameValue Instance = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentThresholds);
				return Runtime.At(Instance, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			case 1:
			{
				const GameValue Instance2 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardLevels);
				return Runtime.At(Instance2, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
			}
			default:
			{
				break;
			}
		}
	}

	const GameValue Instance3 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentLevels);
	return Runtime.At(Instance3, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue EquipmentLogic::RequiredLevel2(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance = Runtime.Field(
		Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentRequiredLevels);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

void EquipmentLogic::RollAttributes(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	const GameValue UpgradePercent = EquipmentLogic::UpgradePercent(Runtime, Self);
	ItemLogic::SetQuantity(Runtime,
		Self,
		TextLayoutLogic::ScaleRatio(Runtime,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::EquipmentRollAttributesMinimum, RandomRules::EquipmentRollAttributesMaximum),
			100,
			UpgradePercent));
}

void EquipmentLogic::RollModifiers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue RollModifiersSelection = 0;

	if (TextLayoutLogic::RandomBelow(Runtime, 100) < ChanceRules::EquipmentRollModifiersPercent)
	{
		const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);
		GameValue Index = 0;

		while (Index < Runtime.Length(Runtime.Static(Kind::Equipment, Shared::EquipmentModifierRates)))
		{
			if (RandomBelow < Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentModifierRates), Index))
			{
				RollModifiersSelection =
					Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentModifierCounts), Index);
				break;
			}
			else
			{
				Index = IntMath::Add(Index, 1);
			}
		}
	}

	if (RollModifiersSelection < 4)
	{
		EquipmentLogic::RollQuality(Runtime, Self, int8_t(RollModifiersSelection));
		return;
	}

	GameValue Index2 = 0;

	GameValue RollModifiersSelection2 = 0;

	while (true)
	{
		if (Index2 < Runtime.Length(Runtime.Field(
						 Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentNames)))
		{
			const GameValue DefinitionIndex = ItemLogic::GetDefinitionIndex(Runtime, Self);

			if (DefinitionIndex !=
				Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
							   FieldId::GameTextModifierLimits),
					Index2))
			{
				Index2 = IntMath::Add(Index2, 1);
				continue;
			}

			RollModifiersSelection2 = Index2;
		}
		else
		{
			RollModifiersSelection2 = -1;
		}

		break;
	}

	if (RollModifiersSelection2 >= 0)
	{
		EquipmentLogic::SetSpecialItem(Runtime, Self, RollModifiersSelection2);
		return;
	}

	EquipmentLogic::RollQuality(Runtime, Self, int8_t(RollModifiersSelection));
}

void EquipmentLogic::RollQuality(Engine& Runtime, GameValue Self, GameValue RollQualityCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (RollQualityCode >= 3)
	{
		RollQualityCode = 3;
	}

	if (RollQualityCode < 0)
	{
		RollQualityCode = 0;
	}

	Runtime.SetField(Self, FieldId::EquipmentQuality, RollQualityCode);
	const GameValue QualityThresholds = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityThresholds);
	const GameValue QualityEntry =
		Runtime.At(Runtime.At(QualityThresholds, Runtime.Field(Self, FieldId::EquipmentQuality)), 0);
	const GameValue QualityThresholds2 = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityThresholds);
	const GameValue RandomInRange = TextLayoutLogic::RandomInRange(Runtime,
		QualityEntry,
		Runtime.At(Runtime.At(QualityThresholds2, Runtime.Field(Self, FieldId::EquipmentQuality)), 1));
	const GameValue QualityWeights = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityWeights);
	const GameValue Slot = Runtime.At(QualityWeights, EquipmentLogic::Slot(Runtime, Self));
	const GameValue Collection =
		ObjectListLogic::RollModifiers(Runtime, Slot, EquipmentLogic::RequiredLevel(Runtime, Self), RandomInRange);
	const GameValue QualityRanges = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityRanges);
	const GameValue QualityEntry2 =
		Runtime.At(Runtime.At(QualityRanges, Runtime.Field(Self, FieldId::EquipmentQuality)), 0);
	const GameValue QualityRanges2 = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityRanges);
	const GameValue QualityEntry3 = TextLayoutLogic::RandomInRange(Runtime,
		QualityEntry2,
		Runtime.At(Runtime.At(QualityRanges2, Runtime.Field(Self, FieldId::EquipmentQuality)), 1));
	const GameValue QualityWeights2 = Runtime.Static(Kind::Equipment, Shared::EquipmentQualityWeights);
	const GameValue Slot2 = Runtime.At(QualityWeights2, EquipmentLogic::Slot(Runtime, Self));
	const GameValue Collection2 = ObjectListLogic::RollExtraModifiers(
		Runtime, Slot2, EquipmentLogic::RequiredLevel(Runtime, Self), QualityEntry3);
	const GameValue VectorSize = Runtime.Length(Collection);
	const GameValue AdjustedVectorSize = IntMath::Add(VectorSize, Runtime.Length(Collection2));
	GameValue Index = 0;
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Array(Kind::ArrayOfObject, AdjustedVectorSize));

	for (GameValue Index2 = 0; Index2 < Runtime.Length(Collection); Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Index3 = Index;
		Index = IntMath::Add(Index, 1);
		const GameValue Modifiers = Runtime.Field(Self, FieldId::EquipmentModifiers);
		const GameValue CollectionEntry = Runtime.At(Collection, Index2);
		Runtime.Check(CollectionEntry, Kind::ObjectList);
		Runtime.SetAt(Modifiers, Index3, CollectionEntry);
	}

	for (GameValue Index4 = 0; Index4 < Runtime.Length(Collection2); Index4 = IntMath::Add(Index4, 1))
	{
		const GameValue Index3 = Index;
		Index = IntMath::Add(Index, 1);
		const GameValue Modifiers = Runtime.Field(Self, FieldId::EquipmentModifiers);
		const GameValue CollectionEntry = Runtime.At(Collection2, Index4);
		Runtime.Check(CollectionEntry, Kind::ObjectList);
		Runtime.SetAt(Modifiers, Index3, CollectionEntry);
	}
}

GameValue EquipmentLogic::SellPrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) >= 4)
	{
		return 1;
	}

	const GameValue BasePrice = EquipmentLogic::BasePrice(Runtime, Self);
	const GameValue SellDivisors = Runtime.Static(Kind::Equipment, Shared::EquipmentSellDivisors);
	return Runtime.Divide(BasePrice, Runtime.At(SellDivisors, Runtime.Field(Self, FieldId::EquipmentQuality)));
}

void EquipmentLogic::SetSpecialItem(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::EquipmentQuality, 4);
	Runtime.SetField(Self, FieldId::EquipmentSpecialIndex, int8_t(Index));

	switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
	{
		case 0:
		{
			const GameValue Collection = Runtime.New(Kind::Vector);
			Runtime.InitializeList(Collection, 8);
			GameValue Index2 = 0;

			while (true)
			{
				if (Index2 < 9)
				{
					if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
												  FieldId::GameTextSpecialEquipmentTypes),
									   Index),
							Index2) >= 0)
					{
						const GameValue ObjectList = Runtime.New(Kind::ObjectList);
						const GameValue InstanceEntry = Runtime.At(
							Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										   FieldId::GameTextSpecialEquipmentTypes),
								Index),
							Index2);
						ObjectListLogic::InitializeObjectList(Runtime,
							ObjectList,
							InstanceEntry,
							Runtime.At(
								Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											   FieldId::GameTextSpecialEquipmentValues),
									Index),
								Index2));
						Runtime.AppendElement(Collection, ObjectList);
					}

					Index2 = IntMath::Add(Index2, 1);
				}
				else
				{
					break;
				}
			}

			const GameValue SetSpecialItemStep = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Collection));
			GameValue SetSpecialItemStep2 = 0;

			while (true)
			{
				if (SetSpecialItemStep2 < Runtime.Length(SetSpecialItemStep))
				{
					const GameValue CollectionEntry = Runtime.At(Collection, SetSpecialItemStep2);
					Runtime.Check(CollectionEntry, Kind::ObjectList);
					Runtime.SetAt(SetSpecialItemStep, SetSpecialItemStep2, CollectionEntry);
					SetSpecialItemStep2 = IntMath::Add(SetSpecialItemStep2, 1);
				}
				else
				{
					break;
				}
			}

			Runtime.SetField(Self, FieldId::EquipmentModifiers, SetSpecialItemStep);
			return;
		}
		case 1:
		{
			Runtime.SetField(Self, FieldId::EquipmentModifiers, ObjectListLogic::CreateObjectList(Runtime, Index));
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue EquipmentLogic::SkillIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) >= 4)
	{
		if (EquipmentLogic::EquipmentType(Runtime, Self) != 1)
		{
			return -1;
		}

		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardSkills);
		return Runtime.At(Instance, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
	}

	return -1;
}

GameValue EquipmentLogic::Slot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentSlots);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue EquipmentLogic::SpecialValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextItemEffects);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue EquipmentLogic::StatDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EquipmentLogic::EquipmentType(Runtime, Self)))
	{
		case 0:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(
				TextBuffer, Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeLabels), 0));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentStatDescriptionLabel));
			return Runtime.FinishText(Runtime.AppendNumber(TextBuilder2, EquipmentLogic::AttackPower(Runtime, Self)));
		}
		case 1:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(
				TextBuffer, Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeLabels), 1));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentStatDescriptionLabel));
			return Runtime.FinishText(Runtime.AppendNumber(TextBuilder2, EquipmentLogic::DefensePower(Runtime, Self)));
		}
		default:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue UpgradeLabels = Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeLabels);
			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.At(UpgradeLabels, EquipmentLogic::EquipmentType(Runtime, Self)));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentStatDescriptionLabel));
			return Runtime.FinishText(Runtime.AppendNumber(TextBuilder2, EquipmentLogic::AttackPower(Runtime, Self)));
		}
	}
}

void EquipmentLogic::SwapWith(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::SwapWith(Runtime, Self, Item);

	if (Runtime.Is(Item, Kind::Equipment) == 0)
	{
		return;
	}

	Runtime.Check(Item, Kind::Equipment);
	const GameValue UpgradeLevel = Runtime.Field(Self, FieldId::EquipmentUpgradeLevel);
	const GameValue Quality = Runtime.Field(Self, FieldId::EquipmentQuality);
	const GameValue Modifiers = Runtime.Field(Self, FieldId::EquipmentModifiers);
	const GameValue SpecialIndex = Runtime.Field(Self, FieldId::EquipmentSpecialIndex);
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, Runtime.Field(Item, FieldId::EquipmentUpgradeLevel));
	Runtime.SetField(Self, FieldId::EquipmentQuality, Runtime.Field(Item, FieldId::EquipmentQuality));
	Runtime.SetField(Self, FieldId::EquipmentModifiers, Runtime.Field(Item, FieldId::EquipmentModifiers));
	Runtime.SetField(Self, FieldId::EquipmentSpecialIndex, Runtime.Field(Item, FieldId::EquipmentSpecialIndex));
	Runtime.SetField(Item, FieldId::EquipmentUpgradeLevel, UpgradeLevel);
	Runtime.SetField(Item, FieldId::EquipmentQuality, Quality);
	Runtime.SetField(Item, FieldId::EquipmentModifiers, Modifiers);
	Runtime.SetField(Item, FieldId::EquipmentSpecialIndex, SpecialIndex);
}

GameValue EquipmentLogic::TypeDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentTypeDescriptionLabel));
	return Runtime.FinishText(Runtime.AppendText(TextBuilder, EquipmentLogic::TypeName(Runtime, Self)));
}

GameValue EquipmentLogic::TypeName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TypeNames = Runtime.Static(Kind::Equipment, Shared::EquipmentTypeNames);
	const GameValue EquipmentType = Runtime.At(TypeNames, EquipmentLogic::EquipmentType(Runtime, Self));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentGroups);
	return Runtime.At(EquipmentType, Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self)));
}

void EquipmentLogic::Upgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) >= 20)
	{
		return;
	}

	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);
	const GameValue UpgradeRates = Runtime.Static(Kind::Equipment, Shared::EquipmentUpgradeRates);

	if (RandomBelow < Runtime.At(UpgradeRates, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel)))
	{
		Runtime.SetField(Self,
			FieldId::EquipmentUpgradeLevel,
			int8_t(IntMath::Add(Runtime.Field(Self, FieldId::EquipmentUpgradeLevel), 1)));
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentUpgradeLabel));
		const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, EquipmentLogic::NameColorCode(Runtime, Self));
		const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder2, EquipmentLogic::DisplayName(Runtime, Self));
		const GameValue TextBuilder4 =
			Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::EquipmentUpgradeLabel2));
		ChoiceActionLogic::InitializeChoiceAction(Runtime,
			ChoiceAction,
			Runtime.FinishText(Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::EquipmentUpgradeLabel3))),
			0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
	}
	else
	{
		const GameValue RandomInRange =
			TextLayoutLogic::RandomInRange(Runtime, 1, RandomRules::EquipmentUpgradeMaximum);
		Runtime.SetField(Self,
			FieldId::EquipmentUpgradeLevel,
			int8_t(std::max<GameValue>(
				0, IntMath::Subtract(Runtime.Field(Self, FieldId::EquipmentUpgradeLevel), RandomInRange))));
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		ChoiceActionLogic::InitializeChoiceAction(
			Runtime, ChoiceAction, Runtime.Intern(GameMessages::EquipmentUpgradeLabel4), 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
	}

	const GameValue UpgradePercent = EquipmentLogic::UpgradePercent(Runtime, Self);
	const GameValue UpgradeLevel = Runtime.Field(Self, FieldId::EquipmentUpgradeLevel);
	ItemLogic::SetQuantity(Runtime,
		Self,
		IntMath::Add(UpgradePercent, IntMath::Multiply(UpgradeLevel, EquipmentLogic::SpecialValue(Runtime, Self))));
}

GameValue EquipmentLogic::UpgradePercent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::EquipmentQuality) >= 4) && (EquipmentLogic::EquipmentType(Runtime, Self) == 1))
	{
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextUpgradeOverrides);
		return Runtime.At(Instance2, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
	}

	if (ItemLogic::GetDefinitionIndex(Runtime, Self) < 0)
	{
		return 0;
	}

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextUpgradePercentages);
	return Runtime.At(Instance, ItemLogic::GetDefinitionIndex(Runtime, Self));
}

GameValue EquipmentLogic::UpgradePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentQuality) == 4)
	{
		return Runtime.Divide(EquipmentLogic::BasePrice(Runtime, Self), 20);
	}

	return EquipmentLogic::BasePrice(Runtime, Self);
}

GameValue EquipmentLogic::UpgradeSuffix(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::EquipmentUpgradeLevel) > 0)
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentUpgradeSuffixLabel));
		return Runtime.FinishText(
			Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel)));
	}

	return Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
}

void EquipmentLogic::UpgradeToLimit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue UpgradeLevel = IntMath::Subtract(20, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
	Runtime.SetField(Self, FieldId::EquipmentUpgradeLevel, 20);
	const GameValue Quantity = ItemLogic::GetQuantity(Runtime, Self);
	ItemLogic::SetQuantity(Runtime,
		Self,
		IntMath::Add(Quantity, IntMath::Multiply(EquipmentLogic::SpecialValue(Runtime, Self), UpgradeLevel)));
}

void EquipmentLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::WriteRecord(Runtime, Self, DataOutputStream);

	if (ItemLogic::IsEmpty(Runtime, Self) != 0)
	{
		return;
	}

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentQuality));
	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentUpgradeLevel));
	Runtime.WriteByte(DataOutputStream, Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers)));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::EquipmentModifiers));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		ObjectListLogic::WriteRecord(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::EquipmentModifiers), RowIndex), DataOutputStream);
	}

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::EquipmentSpecialIndex));
}

GameValue InventoryLogic::Capacity(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Columns = Runtime.Field(Self, FieldId::InventoryColumns);
	return IntMath::Multiply(Columns, Runtime.Field(Self, FieldId::InventoryRows));
}

GameValue InventoryLogic::ColumnOffset(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	return IntMath::Add(
		CellIndex, IntMath::Multiply(Runtime.Remainder(Selection, Runtime.Field(Self, FieldId::InventoryColumns)), 22));
}

GameValue InventoryLogic::CreateInventory(Engine& Runtime, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::Inventory, __FUNCTION__);

	const GameValue Inventory = Runtime.New(Kind::Inventory);
	InventoryLogic::InitializeInventoryGrid(Runtime, Inventory, 8, 4);
	return Inventory;
}

GameValue InventoryLogic::CreateInventory2(Engine& Runtime, GameValue ItemList, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::Inventory, __FUNCTION__);

	const GameValue Inventory = Runtime.New(Kind::Inventory);
	InventoryLogic::InitializeInventory(Runtime, Inventory, ItemList, 8, 3);
	return Inventory;
}

void InventoryLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = IntMath::Add(X, 1);
	GameValue Total = IntMath::Add(Y, 1);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	GameValue Index2 = 0;

	for (GameValue Index3 = 0; Index3 < Runtime.Field(Self, FieldId::InventoryRows); Index3 = IntMath::Add(Index3, 1))
	{
		for (GameValue Index4 = 0; Index4 < Runtime.Field(Self, FieldId::InventoryColumns);
			Index4 = IntMath::Add(Index4, 1))
		{
			Behavior::ItemDraw4(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), Index2), Context, Index, Total, 20);
			Index2 = IntMath::Add(Index2, 1);
			Index = IntMath::Add(Index, 22);
		}

		Total = IntMath::Add(Total, 22);
		Index = IntMath::Add(X, 1);
	}
}

GameValue InventoryLogic::FindFreeSlot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue FindFreeSlotResult = 0;
		FindFreeSlotResult < Runtime.Length(Runtime.Field(Self, FieldId::InventoryItems));
		FindFreeSlotResult = IntMath::Add(FindFreeSlotResult, 1))
	{
		if (ItemLogic::IsEmpty(Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), FindFreeSlotResult)) !=
			0)
		{
			return FindFreeSlotResult;
		}
	}

	return -1;
}

GameValue InventoryLogic::FindItem(Engine& Runtime, GameValue Self, GameValue ItemIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue FindItemResult = 0; FindItemResult < Runtime.Length(Runtime.Field(Self, FieldId::InventoryItems));
		FindItemResult = IntMath::Add(FindItemResult, 1))
	{
		if ((ItemLogic::IsEmpty(Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), FindItemResult)) ==
				0) &&
			(Behavior::ItemQualityRank(
				 Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), FindItemResult)) > 3) &&
			(Behavior::ItemItemType(
				 Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), FindItemResult)) == ItemIndex))
		{
			return FindItemResult;
		}
	}

	return -1;
}

GameValue InventoryLogic::GetColumns(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InventoryColumns);
}

GameValue InventoryLogic::GetItemAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), Index);
}

GameValue InventoryLogic::GetSelection(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InventorySelection);
}

GameValue InventoryLogic::GridHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Multiply(Runtime.Field(Self, FieldId::InventoryRows), 22);
}

GameValue InventoryLogic::GridWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Multiply(Runtime.Field(Self, FieldId::InventoryColumns), 22);
}

void InventoryLogic::InitializeInventory(
	Engine& Runtime, GameValue Self, GameValue ItemList, GameValue Columns, GameValue Rows)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::InventoryItems, ItemList);
	Runtime.SetField(Self, FieldId::InventoryColumns, Columns);
	Runtime.SetField(Self, FieldId::InventoryRows, Rows);
}

void InventoryLogic::InitializeInventoryFromDataInputStream(
	Engine& Runtime, GameValue Self, GameValue DataInputStream, GameValue Columns, GameValue Rows)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::InventoryItems, Runtime.Array(Kind::ArrayOfObject, IntMath::Multiply(Columns, Rows)));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InventoryItems));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Items = Runtime.Field(Self, FieldId::InventoryItems);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEquipmentFromDataInputStream(Runtime, Equipment, DataInputStream);
		Runtime.SetAt(Items, RowIndex, Equipment);
	}

	Runtime.SetField(Self, FieldId::InventoryColumns, Columns);
	Runtime.SetField(Self, FieldId::InventoryRows, Rows);
}

void InventoryLogic::InitializeInventoryGrid(Engine& Runtime, GameValue Self, GameValue Columns, GameValue Rows)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::InventoryItems, Runtime.Array(Kind::ArrayOfObject, IntMath::Multiply(Columns, Rows)));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InventoryItems));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Items = Runtime.Field(Self, FieldId::InventoryItems);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEmptyEquipment(Runtime, Equipment);
		Runtime.SetAt(Items, RowIndex, Equipment);
	}

	Runtime.SetField(Self, FieldId::InventoryColumns, Columns);
	Runtime.SetField(Self, FieldId::InventoryRows, Rows);
}

GameValue InventoryLogic::InsertItem(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FindFreeSlot = InventoryLogic::FindFreeSlot(Runtime, Self);

	if (FindFreeSlot >= 0)
	{
		Behavior::ItemCopyTo(Runtime, Item, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), FindFreeSlot));
	}

	return FindFreeSlot;
}

bool InventoryLogic::MoveDown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	const GameValue Columns = Runtime.Divide(Selection, Runtime.Field(Self, FieldId::InventoryColumns));

	if (Columns >= IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryRows), 1))
	{
		return false;
	}

	const GameValue Selection2 = Runtime.Field(Self, FieldId::InventorySelection);
	Runtime.SetField(
		Self, FieldId::InventorySelection, IntMath::Add(Selection2, Runtime.Field(Self, FieldId::InventoryColumns)));
	return true;
}

bool InventoryLogic::MoveLeft(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);

	if (Runtime.Remainder(Selection, Runtime.Field(Self, FieldId::InventoryColumns)) <= 0)
	{
		return false;
	}

	Runtime.SetField(
		Self, FieldId::InventorySelection, IntMath::Subtract(Runtime.Field(Self, FieldId::InventorySelection), 1));
	return true;
}

bool InventoryLogic::MoveRight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	const GameValue Remainder = Runtime.Remainder(Selection, Runtime.Field(Self, FieldId::InventoryColumns));

	if (Remainder >= IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryColumns), 1))
	{
		return false;
	}

	Runtime.SetField(
		Self, FieldId::InventorySelection, IntMath::Add(Runtime.Field(Self, FieldId::InventorySelection), 1));
	return true;
}

bool InventoryLogic::MoveUp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);

	if (Runtime.Divide(Selection, Runtime.Field(Self, FieldId::InventoryColumns)) <= 0)
	{
		return false;
	}

	const GameValue Selection2 = Runtime.Field(Self, FieldId::InventorySelection);
	Runtime.SetField(Self,
		FieldId::InventorySelection,
		IntMath::Subtract(Selection2, Runtime.Field(Self, FieldId::InventoryColumns)));
	return true;
}

GameValue InventoryLogic::OrderItems(Engine& Runtime,
	GameValue Self,
	GameValue OrderItemsInput,
	GameValue OrderItemsInput2,
	GameValue OrderItemsInput3,
	GameValue OrderItemsInput4)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DeltaOrderItemsInput = IntMath::Subtract(OrderItemsInput, OrderItemsInput3);
	const GameValue AdjustedOrderItemsInput2 = IntMath::Subtract(OrderItemsInput2, OrderItemsInput4);

	if (DeltaOrderItemsInput < 0 || AdjustedOrderItemsInput2 < 0)
	{
		return -1;
	}

	const GameValue ScaledDifference = Runtime.Divide(DeltaOrderItemsInput, 22);
	const GameValue ScaledAdjustedValue = Runtime.Divide(AdjustedOrderItemsInput2, 22);

	if (ScaledAdjustedValue < 0)
	{
		return -1;
	}

	if (ScaledAdjustedValue >= Runtime.Field(Self, FieldId::InventoryRows))
	{
		return -1;
	}

	if (ScaledDifference < 0)
	{
		return -1;
	}

	if (ScaledDifference >= Runtime.Field(Self, FieldId::InventoryColumns))
	{
		return -1;
	}

	return IntMath::Add(
		IntMath::Multiply(ScaledAdjustedValue, Runtime.Field(Self, FieldId::InventoryColumns)), ScaledDifference);
}

GameValue InventoryLogic::ReadRecord(Engine& Runtime, GameValue DataInputStream, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::Inventory, __FUNCTION__);

	const GameValue Inventory = Runtime.New(Kind::Inventory);
	InventoryLogic::InitializeInventoryFromDataInputStream(Runtime, Inventory, DataInputStream, 8, 4);
	return Inventory;
}

GameValue InventoryLogic::RowOffset(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	return IntMath::Add(
		CellIndex, IntMath::Multiply(Runtime.Divide(Selection, Runtime.Field(Self, FieldId::InventoryColumns)), 22));
}

void InventoryLogic::SelectCell(Engine& Runtime, GameValue Self, GameValue CellIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CellIndex < 0)
	{
		CellIndex = 0;
	}

	if (CellIndex > IntMath::Subtract(InventoryLogic::Capacity(Runtime, Self), 1))
	{
		CellIndex = IntMath::Subtract(InventoryLogic::Capacity(Runtime, Self), 1);
	}

	Runtime.SetField(Self, FieldId::InventorySelection, CellIndex);
}

GameValue InventoryLogic::SelectedColumn(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	return Runtime.Remainder(Selection, Runtime.Field(Self, FieldId::InventoryColumns));
}

GameValue InventoryLogic::SelectedItem(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Selection = Runtime.Field(Self, FieldId::InventorySelection);
	return Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), Selection);
}

void InventoryLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::InventoryItems));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		Behavior::ItemWriteRecord(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::InventoryItems), RowIndex), DataOutputStream);
	}
}

void ItemLogic::ApplyBonuses(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ItemLogic::AttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::BasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

bool ItemLogic::CanEquip(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool ItemLogic::CanUpgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

GameValue ItemLogic::ClassMask(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void ItemLogic::Clear(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ItemDefinitionIndex, -1);
	Runtime.SetField(Self, FieldId::ItemQuantity, 0);
}

GameValue ItemLogic::CollectEquipment(
	Engine& Runtime, GameValue CollectEquipmentInput, GameValue CollectEquipmentInput2, GameValue Index)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 16);
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	const GameValue EquipmentGroupEntry =
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0);
	const GameValue EquipmentGroupEntry2 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1);
	const GameValue LargerOperand = std::max<GameValue>(
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0),
		CollectEquipmentInput);
	const GameValue MathMin = std::min<GameValue>(
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1),
		CollectEquipmentInput2);
	const GameValue MathMin2 = std::min<GameValue>(LargerOperand, 99);
	const GameValue MathMin3 = std::min<GameValue>(MathMin, 99);

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(
					   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextItemNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue InstanceEntry =
			Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
						   FieldId::GameTextEquipmentClassMasks),
				RowIndex);

		if (IntMath::And(
				InstanceEntry, Runtime.At(Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds), Index)) != 0)
		{
			if ((Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										   FieldId::GameTextEquipmentDefinitions),
								RowIndex),
					 0) >= EquipmentGroupEntry) &&
				(Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										   FieldId::GameTextEquipmentDefinitions),
								RowIndex),
					 1) <= EquipmentGroupEntry2))
			{
				if ((Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									FieldId::GameTextEquipmentLevels),
						 RowIndex) >= MathMin2) &&
					(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									FieldId::GameTextEquipmentLevels),
						 RowIndex) <= MathMin3))
				{
					const GameValue Equipment = Runtime.New(Kind::Equipment);
					EquipmentLogic::InitializeEquipment(Runtime, Equipment, RowIndex);
					Runtime.AppendElement(Collection, Equipment);
				}
			}
		}
	}

	return Collection;
}

GameValue ItemLogic::CollectItemRewards(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 16);
	const GameValue Instance = Runtime.Divide(
		Runtime.Length(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentNames)),
		3);
	GameValue Index2 = 0;

	while (Index2 < Instance)
	{
		if (Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardTypes),
				Index2) >= 0)
		{
			const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);

			if (ItemRewardsLogic::HasReward(Runtime,
					ItemRewardsO,
					Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								   FieldId::GameTextRewardTypes),
						Index2)) != 0)
			{
				Index2 = IntMath::Add(Index2, 1);
				continue;
			}
		}

		const GameValue Instance2 = Runtime.Field(
			Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentClassMasks);
		const GameValue InstanceEntry = Runtime.At(Instance2,
			Runtime.At(Runtime.Field(
						   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextModifierLimits),
				Index2));

		if (IntMath::And(
				InstanceEntry, Runtime.At(Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds), Index)) != 0)
		{
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
				Equipment,
				Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
							   FieldId::GameTextModifierLimits),
					Index2));
			EquipmentLogic::SetSpecialItem(Runtime, Equipment, Index2);
			Runtime.AppendElement(Collection, Equipment);
		}

		Index2 = IntMath::Add(Index2, 1);
	}

	const GameValue Instance3 = Runtime.Divide(
		Runtime.Length(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardNames)),
		3);
	GameValue Index3 = 0;

	while (Index3 < Instance3)
	{
		if (Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardItemIds),
				Index3) >= 0)
		{
			const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);

			if (ItemRewardsLogic::HasReward(Runtime,
					ItemRewardsO,
					Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								   FieldId::GameTextRewardItemIds),
						Index3)) != 0)
			{
				Index3 = IntMath::Add(Index3, 1);
				continue;
			}
		}

		const GameValue Instance2 = Runtime.Field(
			Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentClassMasks);
		const GameValue InstanceEntry = Runtime.At(Instance2,
			Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardValues),
				Index3));

		if (IntMath::And(
				InstanceEntry, Runtime.At(Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds), Index)) != 0)
		{
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
				Equipment,
				Runtime.At(Runtime.Field(
							   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardValues),
					Index3));
			EquipmentLogic::SetSpecialItem(Runtime, Equipment, Index3);
			Runtime.AppendElement(Collection, Equipment);
		}

		Index3 = IntMath::Add(Index3, 1);
	}

	return Collection;
}

GameValue ItemLogic::CollectShopItems(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 32);
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	const GameValue EquipmentGroupEntry =
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0);
	const GameValue EquipmentGroupEntry2 =
		Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1);

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(
					   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextItemNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue InstanceEntry =
			Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
						   FieldId::GameTextEquipmentClassMasks),
				RowIndex);

		if ((IntMath::And(
				 InstanceEntry, Runtime.At(Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds), Index)) != 0) &&
			(Runtime.At(Runtime.Field(
							Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentLevels),
				 RowIndex) >= EquipmentGroupEntry) &&
			(Runtime.At(Runtime.Field(
							Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentLevels),
				 RowIndex) <= EquipmentGroupEntry2))
		{
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipment(Runtime, Equipment, RowIndex);
			Runtime.AppendElement(Collection, Equipment);
		}
	}

	return Collection;
}

GameValue ItemLogic::ColoredName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::ItemColoredNameLabel));
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, Behavior::ItemNameColorCode(Runtime, Self));
	const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder2, Behavior::ItemDisplayName(Runtime, Self));
	return Runtime.FinishText(Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemColoredNameLabel2)));
}

void ItemLogic::CopyFrom(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ItemDefinitionIndex, Runtime.Field(Item, FieldId::ItemDefinitionIndex));
	Runtime.SetField(Self, FieldId::ItemQuantity, Runtime.Field(Item, FieldId::ItemQuantity));
}

void ItemLogic::CopyTo(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Item, FieldId::ItemDefinitionIndex, Runtime.Field(Self, FieldId::ItemDefinitionIndex));
	Runtime.SetField(Item, FieldId::ItemQuantity, Runtime.Field(Self, FieldId::ItemQuantity));
}

GameValue ItemLogic::CreateItem(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue Item = Runtime.New(Kind::Item);
	ItemLogic::InitializeItem(Runtime, Item, -1);
	return Item;
}

GameValue ItemLogic::CreateMessagePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MessagePanel = Runtime.New(Kind::MessagePanel);
	MessagePanelLogic::InitializeMessagePanel(Runtime, MessagePanel);
	const GameValue FontRow = Runtime.New(Kind::FontRow);
	FontRowLogic::InitializeFontRow(Runtime, FontRow, Self);
	MessagePanelLogic::AddRow(Runtime, MessagePanel, FontRow);
	const GameValue CaptionRow = Runtime.New(Kind::CaptionRow);
	CaptionRowLogic::InitializeCaptionRow(Runtime, CaptionRow, Self);
	MessagePanelLogic::AddRow(Runtime, MessagePanel, CaptionRow);
	return MessagePanel;
}

GameValue ItemLogic::DefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::ItemItemName(Runtime, Self);
}

void ItemLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderEighteen),
		X,
		Y,
		20);
}

void ItemLogic::Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ItemLogic::Draw3(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ItemLogic::Draw4(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (IntMath::And(DrawMode, 1) != 0)
	{
		X = IntMath::Add(X, LayoutRules::ItemDraw4XOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 8) != 0)
		{
			X = IntMath::Add(X, LayoutRules::ItemDraw4XOffsetStep2);
		}
	}

	if (IntMath::And(DrawMode, 2) != 0)
	{
		Y = IntMath::Add(Y, LayoutRules::ItemDraw4YOffset);
	}
	else
	{
		if (IntMath::And(DrawMode, 32) != 0)
		{
			Y = IntMath::Add(Y, LayoutRules::ItemDraw4YOffsetStep2);
		}
	}

	Behavior::ItemDraw(Runtime, Self, Context, X, Y, 20);
	const GameValue AdjustedX = IntMath::Add(X, 1);
	Behavior::ItemDraw3(Runtime, Self, Context, AdjustedX, IntMath::Add(Y, 1), 20);
	const GameValue AdjustedX2 = IntMath::Add(X, LayoutRules::ItemDraw4XOffsetStep3);
	Behavior::ItemDraw2(Runtime, Self, Context, AdjustedX2, IntMath::Add(Y, LayoutRules::ItemDraw4YOffsetStep3), 20);
}

void ItemLogic::Draw5(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DisplayName = Behavior::ItemDisplayName(Runtime, Self);
	const GameValue ScaledDrawMode = IntMath::ShiftRight(
		IntMath::Subtract(
			DrawMode, IntMath::Add(20, Runtime.MeasureText(DrawingContextLogic::GetFont(Runtime), DisplayName))),
		1);
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::ItemDraw5YOffset);
	Behavior::ItemDraw3(Runtime, Self, Context, ScaledDrawMode, AdjustedY, 36);
	const GameValue AdjustedScaledValue = IntMath::Add(ScaledDrawMode, 1);
	Behavior::ItemDraw2(Runtime, Self, Context, AdjustedScaledValue, IntMath::Subtract(AdjustedY, 1), 36);
	DrawingContextLogic::SetColor(Runtime, Context, Behavior::ItemNameColor(Runtime, Self));
	const GameValue AdjustedScaledValue2 = IntMath::Add(ScaledDrawMode, 20);
	DrawingContextLogic::DrawString(
		Runtime, Context, DisplayName, AdjustedScaledValue2, IntMath::Subtract(AdjustedY, 1), 36);
}

void ItemLogic::Draw6(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ItemLogic::EquipmentType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::GetDefinitionIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemDefinitionIndex);
}

GameValue ItemLogic::GetQuantity(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemQuantity);
}

void ItemLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	Runtime.SetStatic(Kind::Item, Shared::ItemEquipmentGroups, Runtime.LoadTable(GameTables::ItemEquipmentGroups));
}

void ItemLogic::InitializeEmptyItem(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItem(Runtime, Self, -1);
}

void ItemLogic::InitializeItem(Engine& Runtime, GameValue Self, GameValue ItemIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemLogic::InitializeItemFromDefinition(Runtime, Self, int16_t(ItemIndex));
}

void ItemLogic::InitializeItemFromDataInputStream(Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ItemDefinitionIndex, Runtime.ReadShort(DataInputStream));
	Runtime.SetField(Self, FieldId::ItemQuantity, Runtime.ReadInt(DataInputStream));
}

void ItemLogic::InitializeItemFromDefinition(Engine& Runtime, GameValue Self, GameValue DefinitionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ItemDefinitionIndex, DefinitionIndex);
	Behavior::ItemRollAttributes(Runtime, Self);
}

bool ItemLogic::IsEmpty(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ItemDefinitionIndex) < 0;
}

GameValue ItemLogic::ItemName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel);
}

GameValue ItemLogic::ItemType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return -1;
}

GameValue ItemLogic::LevelDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentLevelDescriptionLabel));
	return Runtime.FinishText(Runtime.AppendNumber(TextBuilder, Behavior::ItemRequiredLevel(Runtime, Self)));
}

bool ItemLogic::MatchesClass(Engine& Runtime, GameValue Self, GameValue ClassIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::And(Behavior::ItemClassMask(Runtime, Self), ClassIndex) != 0;
}

bool ItemLogic::MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Level >= Behavior::ItemRequiredLevel(Runtime, Self);
}

GameValue ItemLogic::ModifierAt(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::ModifierCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::ModifierTotal(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::NameColor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 16777215;
}

GameValue ItemLogic::NameColorCode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::ItemNameColorCodeLabel);
}

GameValue ItemLogic::PurchasePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Multiply(Behavior::ItemBasePrice(Runtime, Self), 5);
}

GameValue ItemLogic::QualityRank(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::RequiredLevel2(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void ItemLogic::RollAttributes(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ItemLogic::RollEquipment(Engine& Runtime, GameValue RollEquipmentInput, GameValue Index)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

	if (RandomBelow < Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
												FieldId::GameTextEquipmentDrops),
									 Index),
						  0))
	{
		for (GameValue RowIndex = 0;
			RowIndex < Runtime.Length(Runtime.Field(
						   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentNames));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue EquipmentGroupEntry =
				Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0);
			const GameValue LargerOperand = std::max<GameValue>(EquipmentGroupEntry,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextEquipmentStats),
							   RowIndex),
					0));
			const GameValue EquipmentGroupEntry2 =
				Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1);
			const GameValue MathMin = std::min<GameValue>(EquipmentGroupEntry2,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextEquipmentStats),
							   RowIndex),
					1));

			if ((RollEquipmentInput >= LargerOperand) && (RollEquipmentInput <= MathMin))
			{
				const GameValue Equipment = Runtime.New(Kind::Equipment);
				EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
					Equipment,
					Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								   FieldId::GameTextModifierLimits),
						RowIndex));
				EquipmentLogic::SetSpecialItem(Runtime, Equipment, RowIndex);
				Runtime.AppendElement(Collection, Equipment);
			}
		}

		for (GameValue RowIndex2 = 0;
			RowIndex2 < Runtime.Length(Runtime.Field(
							Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardNames));
			RowIndex2 = IntMath::Add(RowIndex2, 1))
		{
			const GameValue EquipmentGroupEntry =
				Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0);
			const GameValue LargerOperand = std::max<GameValue>(EquipmentGroupEntry,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextRewardStats),
							   RowIndex2),
					0));
			const GameValue EquipmentGroupEntry2 =
				Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1);
			const GameValue MathMin = std::min<GameValue>(EquipmentGroupEntry2,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextRewardStats),
							   RowIndex2),
					1));

			if ((RollEquipmentInput >= LargerOperand) && (RollEquipmentInput <= MathMin))
			{
				const GameValue Equipment = Runtime.New(Kind::Equipment);
				EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
					Equipment,
					Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								   FieldId::GameTextRewardValues),
						RowIndex2));
				EquipmentLogic::SetSpecialItem(Runtime, Equipment, RowIndex2);
				Runtime.AppendElement(Collection, Equipment);
			}
		}
	}

	return Collection;
}

GameValue ItemLogic::RollHeroDrops(Engine& Runtime, GameValue RollHeroDropsInput, GameValue Index)
{
	Frame Scope(Runtime, Kind::Item, __FUNCTION__);

	const GameValue ItemDropModifier =
		HeroStatsLogic::GetItemDropModifier(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);
	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	GameValue RollHeroDropsSelection = 0;
	const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, 100);

	if (RandomBelow < Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									 FieldId::GameTextDropWeights),
						  Index))
	{
		const GameValue RandomBelow2 = TextLayoutLogic::RandomBelow(Runtime, 100);
		GameValue Index2 = 1;

		while (Index2 < 4)
		{
			GameValue InstanceEntry =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextEquipmentDrops),
							   Index),
					Index2);

			if (ItemDropModifier > 0)
			{
				InstanceEntry =
					TextLayoutLogic::ScaleRatio(Runtime, IntMath::Add(ItemDropModifier, 100), 100, InstanceEntry);
			}

			if (RandomBelow2 < InstanceEntry)
			{
				RollHeroDropsSelection =
					Runtime.At(Runtime.Static(Kind::Equipment, Shared::EquipmentHeroDropWeights), Index2);
				break;
			}
			else
			{
				Index2 = IntMath::Add(Index2, 1);
			}
		}
	}
	else
	{
		RollHeroDropsSelection = 0;
	}

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(
					   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextItemNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue EquipmentGroupEntry =
			Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 0);
		const GameValue LargerOperand = std::max<GameValue>(EquipmentGroupEntry,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									  FieldId::GameTextEquipmentDefinitions),
						   RowIndex),
				0));
		const GameValue EquipmentGroupEntry2 =
			Runtime.At(Runtime.At(Runtime.Static(Kind::Item, Shared::ItemEquipmentGroups), Difficulty), 1);
		const GameValue MathMin = std::min<GameValue>(EquipmentGroupEntry2,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									  FieldId::GameTextEquipmentDefinitions),
						   RowIndex),
				1));

		if (RollHeroDropsInput >= LargerOperand && RollHeroDropsInput <= MathMin)
		{
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipment(Runtime, Equipment, RowIndex);
			EquipmentLogic::RollQuality(Runtime, Equipment, RollHeroDropsSelection);
			Runtime.AppendElement(Collection, Equipment);
		}
	}

	return Collection;
}

void ItemLogic::RollModifiers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ItemLogic::SellPrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::ShiftRight(Behavior::ItemBasePrice(Runtime, Self), 2);
}

void ItemLogic::SetQuantity(Engine& Runtime, GameValue Self, GameValue IntB)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ItemQuantity, IntB);
}

GameValue ItemLogic::SkillIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return -1;
}

GameValue ItemLogic::Slot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::SpecialValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::StatDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel);
}

void ItemLogic::SwapWith(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DefinitionIndex = Runtime.Field(Self, FieldId::ItemDefinitionIndex);
	const GameValue Quantity = Runtime.Field(Self, FieldId::ItemQuantity);
	Runtime.SetField(Self, FieldId::ItemDefinitionIndex, Runtime.Field(Item, FieldId::ItemDefinitionIndex));
	Runtime.SetField(Self, FieldId::ItemQuantity, Runtime.Field(Item, FieldId::ItemQuantity));
	Runtime.SetField(Item, FieldId::ItemDefinitionIndex, DefinitionIndex);
	Runtime.SetField(Item, FieldId::ItemQuantity, Quantity);
}

GameValue ItemLogic::TypeDescription(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::EquipmentTypeDescriptionLabel));
	return Runtime.FinishText(Runtime.AppendText(TextBuilder, Behavior::ItemTypeName(Runtime, Self)));
}

GameValue ItemLogic::TypeName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel);
}

void ItemLogic::Upgrade(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue ItemLogic::UpgradePercent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue ItemLogic::UpgradePrice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Behavior::ItemBasePrice(Runtime, Self);
}

GameValue ItemLogic::UpgradeSuffix(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
}

void ItemLogic::UpgradeToLimit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void ItemLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteShort(DataOutputStream, Runtime.Field(Self, FieldId::ItemDefinitionIndex));
	Runtime.WriteInt(DataOutputStream, Runtime.Field(Self, FieldId::ItemQuantity));
}

GameValue ItemRewardsLogic::CreateItemRewards(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ItemRewards, __FUNCTION__);

	const GameValue ItemRewards = Runtime.New(Kind::ItemRewards);
	ItemRewardsLogic::InitializeItemRewards(Runtime, ItemRewards);
	return ItemRewards;
}

void ItemRewardsLogic::GrantRewards(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	const GameValue RewardData = Runtime.Field(Self, FieldId::ItemRewardsRewardData);
	Runtime.SetAt(RewardData, Difficulty, IntMath::Add(Runtime.At(RewardData, Difficulty), 1));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextQuestRewardTypes);

	if (Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Difficulty)) > 0)
	{
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextQuestRewards);
		const GameValue RewardDataEntry = Runtime.At(
			Runtime.At(Instance2, Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Difficulty)), 0);
		const GameValue ClaimedRewards = Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards);
		Runtime.SetAt(Runtime.At(ClaimedRewards, SaveGameLogic::GetDifficulty(Runtime)), RewardDataEntry, int8_t(0));
	}

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Difficulty)))
	{
		case 2:
		{
			if (Difficulty != 0)
			{
				return;
			}

			SaveGameLogic::AddItemCount(Runtime, 0, 10);
			SaveGameLogic::AddItemCount(Runtime, 1, 3);
			SaveGameLogic::AddItemCount(Runtime, 2, 3);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			static_cast<void>(
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::ItemRewardsGrantRewardsLabel)));
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(
				TextBuffer2, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 0));
			static_cast<void>(Runtime.AppendText(TextBuffer,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::ItemRewardsGrantRewardsLabel2)))));
			const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder2 = Runtime.AppendText(
				TextBuffer3, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 1));
			static_cast<void>(Runtime.AppendText(TextBuffer,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::ItemRewardsGrantRewardsLabel3)))));
			const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder3 = Runtime.AppendText(
				TextBuffer4, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), 2));
			static_cast<void>(Runtime.AppendText(TextBuffer,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::ItemRewardsGrantRewardsLabel3)))));
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(Runtime, ChoiceAction, Runtime.FinishText(TextBuffer), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}
		case 3:
		{
			if (Difficulty != 0)
			{
				return;
			}

			const GameValue ScaledDifficulty = IntMath::Multiply(Difficulty, 36);
			const GameValue RewardValues = Runtime.Static(Kind::ItemRewards, Shared::ItemRewardsRewardValues);
			const GameValue GrantRewardsStep =
				IntMath::Add(Runtime.At(RewardValues, SaveGameLogic::CurrentClass(Runtime)), ScaledDifficulty);
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipment(Runtime, Equipment, GrantRewardsStep);
			EquipmentLogic::RollQuality(Runtime, Equipment, 1);
			static_cast<void>(InventoryLogic::InsertItem(Runtime, SaveGameLogic::ActiveInventory(Runtime), Equipment));
			SaveGameLogic::SaveHeroSlots(Runtime);
			SaveGameLogic::SaveInventory(Runtime);
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::ItemRewardsGrantRewardsLabel4));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, EquipmentLogic::NameColorCode(Runtime, Equipment));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, EquipmentLogic::DisplayName(Runtime, Equipment));
			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::EquipmentUpgradeLabel2));
			ChoiceActionLogic::InitializeChoiceAction(Runtime,
				ChoiceAction,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::EquipmentUpgradeLabel3))),
				0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}
		default:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Difficulty) < 4)
			{
				return;
			}

			SaveGameLogic::SaveHeroSlots(Runtime);
			SaveGameLogic::SaveInventory(Runtime);
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::EquipmentUpgradeLabel3), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return;
		}
	}
}

bool ItemRewardsLogic::HasReward(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ClaimedRewards = Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards);

	if (Index >= Runtime.Length(Runtime.At(ClaimedRewards, SaveGameLogic::GetDifficulty(Runtime))))
	{
		return true;
	}

	const GameValue ClaimedRewards2 = Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards);
	return Runtime.At(Runtime.At(ClaimedRewards2, SaveGameLogic::GetDifficulty(Runtime)), Index);
}

void ItemRewardsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ItemRewards, __FUNCTION__);

	Runtime.SetStatic(
		Kind::ItemRewards, Shared::ItemRewardsRewardValues, Runtime.LoadTable(GameTables::ItemRewardsRewardValues));
}

void ItemRewardsLogic::InitializeItemRewards(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::ItemRewardsClaimedRewards,
		Runtime.Matrix(Kind::ArrayOfBool,
			{3,
				Runtime.Length(Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress))}));
	Runtime.SetField(Self, FieldId::ItemRewardsRewardData, Runtime.Array(Kind::ArrayOfInt, 3));

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0;
			Index2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards), Index));
			Index2 = IntMath::Add(Index2, 1))
		{
			Runtime.SetAt(
				Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards), Index), Index2, int8_t(1));
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Index, 0);
	}
}

void ItemRewardsLogic::InitializeItemRewardsFromDataInputStream(
	Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::ItemRewardsClaimedRewards,
		Runtime.Matrix(Kind::ArrayOfBool,
			{3,
				Runtime.Length(Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress))}));
	Runtime.SetField(Self, FieldId::ItemRewardsRewardData, Runtime.Array(Kind::ArrayOfInt, 3));

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue RewardData = Runtime.Field(Self, FieldId::ItemRewardsRewardData);
		Runtime.SetAt(RewardData, Index, Runtime.ReadShort(DataInputStream));

		for (GameValue Index2 = 0;
			Index2 < Runtime.Length(Runtime.Field(
						 Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress));
			Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue ClaimedRewardEntry =
				Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards), Index);
			Runtime.SetAt(ClaimedRewardEntry, Index2, int8_t(Runtime.ReadBoolean(DataInputStream)));
		}
	}
}

bool ItemRewardsLogic::MeetsCondition(Engine& Runtime, GameValue Self, GameValue MeetsConditionInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemRewardsLogic::RewardType(Runtime, Self) != 0)
	{
		return false;
	}

	return ItemRewardsLogic::RewardParameter(Runtime, Self, 0) == MeetsConditionInput;
}

GameValue ItemRewardsLogic::ReadRecord(Engine& Runtime, GameValue DataInputStream)
{
	Frame Scope(Runtime, Kind::ItemRewards, __FUNCTION__);

	const GameValue ItemRewards = Runtime.New(Kind::ItemRewards);
	ItemRewardsLogic::InitializeItemRewardsFromDataInputStream(Runtime, ItemRewards, DataInputStream);
	return ItemRewards;
}

GameValue ItemRewardsLogic::RewardIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardData = Runtime.Field(Self, FieldId::ItemRewardsRewardData);
	return Runtime.At(RewardData, SaveGameLogic::GetDifficulty(Runtime));
}

GameValue ItemRewardsLogic::RewardParameter(Engine& Runtime, GameValue Self, GameValue RewardParameterInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardData = Runtime.Field(Self, FieldId::ItemRewardsRewardData);

	const GameValue Difficulty = Runtime.At(RewardData, SaveGameLogic::GetDifficulty(Runtime));
	return Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									 FieldId::GameTextQuestRewards),
						  Difficulty),
		RewardParameterInput);
}

GameValue ItemRewardsLogic::RewardQuantity(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ItemRewards, __FUNCTION__);

	return ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 1);
}

GameValue ItemRewardsLogic::RewardType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardData = Runtime.Field(Self, FieldId::ItemRewardsRewardData);
	const GameValue Difficulty = Runtime.At(RewardData, SaveGameLogic::GetDifficulty(Runtime));
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextQuestRewardTypes),
		Difficulty);
}

GameValue ItemRewardsLogic::RewardValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ItemRewardsLogic::RewardType(Runtime, Self) == 0)
	{
		return ItemRewardsLogic::RewardParameter(Runtime, Self, 0);
	}

	return -1;
}

void ItemRewardsLogic::UpdateProgress(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difficulty = SaveGameLogic::GetDifficulty(Runtime);
	Runtime.SetAt(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Difficulty, 47);
}

void ItemRewardsLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		Runtime.WriteShort(DataOutputStream, Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsRewardData), Index));

		for (GameValue Index2 = 0;
			Index2 < Runtime.Length(Runtime.Field(
						 Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress));
			Index2 = IntMath::Add(Index2, 1))
		{
			Runtime.WriteBoolean(DataOutputStream,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ItemRewardsClaimedRewards), Index), Index2));
		}
	}
}

void UpgradeRewardLogic::Grant(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::ItemUpgradeToLimit(
		Runtime, UpgradeOptionsLogic::GetItem(Runtime, Runtime.Field(Self, FieldId::UpgradeRewardUpgradeOptions)));
	SaveGameLogic::SaveHeroSlots(Runtime);
	SaveGameLogic::SaveInventory(Runtime);
}

void UpgradeRewardLogic::InitializeUpgradeReward(Engine& Runtime, GameValue Self, GameValue UpgradeOptions, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	RewardDialogLogic::InitializeRewardDialog(Runtime, Self, 7);
	Runtime.SetField(Self, FieldId::UpgradeRewardUpgradeOptions, UpgradeOptions);
}
