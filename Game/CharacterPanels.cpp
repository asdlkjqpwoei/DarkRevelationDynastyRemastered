#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void EquipmentPreviewLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::EquipmentPreviewPreviewBackground),
		LayoutRules::EquipmentPreviewDrawImageX,
		LayoutRules::EquipmentPreviewDrawImageY,
		0);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::EquipmentPreviewListBackground),
		LayoutRules::EquipmentPreviewDrawImageXStep2,
		LayoutRules::EquipmentPreviewDrawImageYStep2,
		0);
	const GameValue AnimatedObjectAp = HeroStatsLogic::GetHeroAnimation(Runtime, SaveGameLogic::CurrentHero(Runtime));
	Behavior::WorldObjectSetPosition(Runtime, AnimatedObjectAp, 48, 72, 0);
	Behavior::AnimatedObjectTick(Runtime, AnimatedObjectAp);
	Behavior::WorldObjectDraw(Runtime, AnimatedObjectAp, Context, 0);
	DrawingContextLogic::SetColor(Runtime, Context, -1);
	const GameValue HeroNames =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinHeroNames);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		HeroNames,
		0,
		IntMath::Multiply(SaveGameLogic::CurrentClass(Runtime), 47),
		47,
		11,
		0,
		LayoutRules::EquipmentPreviewDrawRegionX,
		LayoutRules::EquipmentPreviewDrawRegionY,
		33);
	const GameValue GridWidth =
		InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory));
	const GameValue GridHeight =
		InventoryLogic::GridHeight(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory));
	const GameValue ScaledX = IntMath::ShiftRight(
		IntMath::Subtract(
			X, InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory))),
		1);
	const GameValue AdjustedScaledX = IntMath::Subtract(ScaledX, LayoutRules::EquipmentPreviewDrawScaledXOffset);
	const GameValue AdjustedGridWidth = IntMath::Add(GridWidth, LayoutRules::EquipmentPreviewDrawGridWidthOffset);
	InterfaceSkinLogic::Draw5(Runtime,
		Context,
		AdjustedScaledX,
		LayoutRules::EquipmentPreviewDraw5Y,
		AdjustedGridWidth,
		IntMath::Add(GridHeight, LayoutRules::EquipmentPreviewDrawGridHeightOffset));
	const GameValue AdjustedScaledX2 = IntMath::Subtract(ScaledX, LayoutRules::EquipmentPreviewDrawScaledXOffset);
	const GameValue AdjustedGridWidth2 = IntMath::Add(GridWidth, LayoutRules::EquipmentPreviewDrawGridWidthOffset);
	InterfaceSkinLogic::Draw13(Runtime,
		Context,
		AdjustedScaledX2,
		LayoutRules::EquipmentPreviewDraw13Y,
		AdjustedGridWidth2,
		IntMath::Add(GridHeight, LayoutRules::EquipmentPreviewDrawGridHeightOffset));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinPrimaryBackground),
		ScaledX,
		LayoutRules::EquipmentPreviewDrawImageYStep3,
		36);
	InterfaceSkinLogic::Draw10(
		Runtime, Context, IntMath::Add(ScaledX, GridWidth), LayoutRules::EquipmentPreviewDraw10Y, 40);
	InventoryLogic::Draw(Runtime,
		Runtime.Field(Self, FieldId::EquipmentPreviewInventory),
		Context,
		ScaledX,
		LayoutRules::EquipmentPreviewDrawY);

	for (GameValue Index = 0; Index < 5; Index = IntMath::Add(Index, 1))
	{
		const GameValue ItemEntry = Runtime.At(Runtime.Field(Self, FieldId::EquipmentPreviewItems), Index);
		const GameValue AdjustedIndex = IntMath::Add(90,
			Runtime.At(
				Runtime.At(Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewHitRegions), Index), 0));
		Behavior::ItemDraw4(Runtime,
			ItemEntry,
			Context,
			AdjustedIndex,
			IntMath::Add(2,
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewHitRegions), Index), 1)),
			3);
	}

	GameValue Index2 = ScaledX;
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		ScaledX,
		LayoutRules::EquipmentPreviewDrawLineStartY,
		IntMath::Add(ScaledX, GridWidth),
		LayoutRules::EquipmentPreviewDrawLineEndY);

	for (GameValue Index3 = 0; Index3 < 8; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue BorderEighteen =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderEighteen);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			BorderEighteen,
			IntMath::Add(Index2, 1),
			LayoutRules::EquipmentPreviewDrawImageYStep4,
			20);

		if (Index3 < Runtime.Static(Kind::SaveGame, Shared::SaveGameSlotCount))
		{
			if (Index3 >= 3)
			{
				if (SaveGameLogic::ItemCount(Runtime, Index3) > 0)
				{
					const GameValue ItemIcons =
						Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
					const GameValue ScaledIndex = IntMath::ShiftLeft(Index3, 4);
					DrawingContextLogic::DrawRegion(Runtime,
						Context,
						ItemIcons,
						ScaledIndex,
						0,
						16,
						16,
						0,
						IntMath::Add(Index2, 3),
						LayoutRules::EquipmentPreviewDrawRegionYStep2,
						20);
				}
			}
			else
			{
				const GameValue ItemIcons =
					Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
				const GameValue ScaledIndex = IntMath::ShiftLeft(Index3, 4);
				DrawingContextLogic::DrawRegion(Runtime,
					Context,
					ItemIcons,
					ScaledIndex,
					0,
					16,
					16,
					0,
					IntMath::Add(Index2, 3),
					LayoutRules::EquipmentPreviewDrawRegionYStep2,
					20);
				const GameValue Text = Runtime.NumberText(SaveGameLogic::ItemCount(Runtime, Index3));
				InterfaceSkinLogic::Draw4(Runtime,
					Context,
					0,
					Text,
					IntMath::Add(Index2, 21),
					LayoutRules::EquipmentPreviewDraw4OriginY,
					LayoutRules::EquipmentPreviewDraw4Width);
			}
		}

		Index2 = IntMath::Add(Index2, 22);
	}

	GameValue Index4 = 0;

	switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
	{
		case 0:
		{
			Index4 = InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory));
			const GameValue ColumnOffset =
				InventoryLogic::ColumnOffset(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory), ScaledX);
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				ColumnOffset,
				InventoryLogic::RowOffset(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory), 152),
				LayoutRules::EquipmentPreviewDraw12OriginX,
				LayoutRules::EquipmentPreviewDraw12OriginY);
			break;
		}
		case 1:
		{
			const GameValue Items = Runtime.Field(Self, FieldId::EquipmentPreviewItems);
			Index4 = Runtime.At(Items, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem));
			const GameValue HitRegions = Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewHitRegions);
			const GameValue SelectedItemEntry = IntMath::Subtract(
				IntMath::Add(90,
					Runtime.At(Runtime.At(HitRegions, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 0)),
				12);
			const GameValue HitRegions2 = Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewHitRegions);
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				SelectedItemEntry,
				IntMath::Subtract(
					IntMath::Add(2,
						Runtime.At(
							Runtime.At(HitRegions2, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 1)),
					12),
				LayoutRules::EquipmentPreviewDraw12OriginX,
				LayoutRules::EquipmentPreviewDraw12OriginY);
			break;
		}
		case 2:
		{
			InterfaceSkinLogic::Draw12(Runtime,
				Context,
				IntMath::Add(ScaledX, IntMath::Multiply(Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem), 22)),
				LayoutRules::EquipmentPreviewDraw12Y,
				LayoutRules::EquipmentPreviewDraw12OriginX,
				LayoutRules::EquipmentPreviewDraw12OriginY);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue Index5 =
		IntMath::Add(IntMath::Add(GridHeight, LayoutRules::EquipmentPreviewDrawGridHeightOffsetStep2), 8);
	const GameValue AdjustedScaledX3 = IntMath::Subtract(ScaledX, LayoutRules::EquipmentPreviewDrawScaledXOffset);
	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		AdjustedScaledX3,
		Index5,
		IntMath::Add(GridWidth, LayoutRules::EquipmentPreviewDrawGridWidthOffset),
		LayoutRules::EquipmentPreviewDraw6OriginY);

	if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode) != 2)
	{
		if (Index4 == 0)
		{
			return;
		}

		if (ItemLogic::IsEmpty(Runtime, Index4) != 0)
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
			const GameValue Text = Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel);
			const GameValue AdjustedScaledX4 = IntMath::Add(ScaledX, IntMath::ShiftRight(GridWidth, 1));
			DrawingContextLogic::DrawString(Runtime, Context, Text, AdjustedScaledX4, IntMath::Add(Index5, 20), 33);
			return;
		}

		DrawingContextLogic::SetColor(Runtime, Context, Behavior::ItemNameColor(Runtime, Index4));
		const GameValue DisplayName = Behavior::ItemDisplayName(Runtime, Index4);
		const GameValue AdjustedScaledX5 = IntMath::Add(ScaledX, IntMath::ShiftRight(GridWidth, 1));
		DrawingContextLogic::DrawString(Runtime, Context, DisplayName, AdjustedScaledX5, IntMath::Add(Index5, 20), 33);
		return;
	}

	const GameValue EnabledItems = Runtime.Static(Kind::Consumable, Shared::ConsumableEnabledItems);

	if (Runtime.At(EnabledItems, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime,
			Context,
			ConsumableLogic::EffectForType(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem)));
		const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
		const GameValue FirstItemEntry = Runtime.At(Choices, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
		const GameValue AdjustedScaledX4 = IntMath::Add(ScaledX, IntMath::ShiftRight(GridWidth, 1));
		DrawingContextLogic::DrawString(
			Runtime, Context, FirstItemEntry, AdjustedScaledX4, IntMath::Add(Index5, 20), 33);
		return;
	}

	if (SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem)) <= 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		const GameValue Text = Runtime.Intern(GameMessages::EquipmentPreviewDrawLabel);
		const GameValue AdjustedScaledX4 = IntMath::Add(ScaledX, IntMath::ShiftRight(GridWidth, 1));
		DrawingContextLogic::DrawString(Runtime, Context, Text, AdjustedScaledX4, IntMath::Add(Index5, 20), 33);
		return;
	}

	DrawingContextLogic::SetColor(Runtime,
		Context,
		ConsumableLogic::EffectForType(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem)));
	const GameValue Choices2 = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
	const GameValue FirstItemEntry2 = Runtime.At(Choices2, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
	const GameValue AdjustedScaledX6 = IntMath::Add(ScaledX, IntMath::ShiftRight(GridWidth, 1));
	DrawingContextLogic::DrawString(Runtime, Context, FirstItemEntry2, AdjustedScaledX6, IntMath::Add(Index5, 20), 33);
}

bool EquipmentPreviewLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
		{
			case 0:
			{
				if (InventoryLogic::MoveUp(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)) != 0)
				{
					return true;
				}

				Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 2);
				Runtime.SetField(Self,
					FieldId::EquipmentPreviewFirstItem,
					InventoryLogic::SelectedColumn(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)));
				return true;
			}
			case 1:
			{
				const GameValue SlotPositions =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);

				if (Runtime.At(
						Runtime.At(SlotPositions, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 0) < 0)
				{
					return true;
				}

				const GameValue SlotPositions2 =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);
				Runtime.SetField(Self,
					FieldId::EquipmentPreviewSelectedItem,
					Runtime.At(
						Runtime.At(SlotPositions2, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 0));
				return true;
			}
			case 2:
			{
				Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 1);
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
		switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
		{
			case 0:
			{
				if (InventoryLogic::MoveDown(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)) != 0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::EquipmentPreviewFirstItem,
					std::min<GameValue>(InventoryLogic::SelectedColumn(
											Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)),
						2));
				return true;
			}
			case 1:
			{
				if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem) >= 4)
				{
					Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 2);
					return true;
				}

				const GameValue SlotPositions =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);

				if (Runtime.At(
						Runtime.At(SlotPositions, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 1) < 0)
				{
					return true;
				}

				const GameValue SlotPositions2 =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);
				Runtime.SetField(Self,
					FieldId::EquipmentPreviewSelectedItem,
					Runtime.At(
						Runtime.At(SlotPositions2, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 1));
				return true;
			}
			case 2:
			{
				Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 0);
				const GameValue InventoryH = Runtime.Field(Self, FieldId::EquipmentPreviewInventory);
				InventoryLogic::SelectCell(
					Runtime, InventoryH, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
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
		switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveLeft(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)));
				return true;
			}
			case 1:
			{
				const GameValue SlotPositions =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);

				if (Runtime.At(
						Runtime.At(SlotPositions, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 2) < 0)
				{
					return true;
				}

				const GameValue SlotPositions2 =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);
				Runtime.SetField(Self,
					FieldId::EquipmentPreviewSelectedItem,
					Runtime.At(
						Runtime.At(SlotPositions2, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 2));
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem) > 0)
				{
					Runtime.SetField(Self,
						FieldId::EquipmentPreviewFirstItem,
						IntMath::Subtract(Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem), 1));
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
		switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
		{
			case 0:
			{
				static_cast<void>(
					InventoryLogic::MoveRight(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)));
				return true;
			}
			case 1:
			{
				const GameValue SlotPositions =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);

				if (Runtime.At(
						Runtime.At(SlotPositions, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 3) < 0)
				{
					return true;
				}

				const GameValue SlotPositions2 =
					Runtime.Static(Kind::EquipmentPreview, Shared::EquipmentPreviewSlotPositions);
				Runtime.SetField(Self,
					FieldId::EquipmentPreviewSelectedItem,
					Runtime.At(
						Runtime.At(SlotPositions2, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem)), 3));
				return true;
			}
			case 2:
			{
				if (Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem) >= 7)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::EquipmentPreviewFirstItem,
					IntMath::Add(Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem), 1));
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
		switch (int(Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode)))
		{
			case 0:
			{
				const GameValue Inventory =
					InventoryLogic::SelectedItem(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory));

				if (ItemLogic::IsEmpty(Runtime, Inventory) != 0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
				UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 0, Inventory);
				SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeOptions);
				return true;
			}
			case 1:
			{
				const GameValue Items = Runtime.Field(Self, FieldId::EquipmentPreviewItems);
				const GameValue SelectedItemEntry =
					Runtime.At(Items, Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem));

				if (ItemLogic::IsEmpty(Runtime, SelectedItemEntry) != 0)
				{
					return true;
				}

				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue UpgradeOptions = Runtime.New(Kind::UpgradeOptions);
				UpgradeOptionsLogic::InitializeUpgradeOptions(Runtime, UpgradeOptions, 1, SelectedItemEntry);
				SceneLogic::OpenPanel(Runtime, CurrentScene, UpgradeOptions);
				return true;
			}
			case 2:
			{
				const GameValue FirstItem = Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem);

				if (FirstItem < Runtime.Length(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices)))
				{
					if (SaveGameLogic::ItemCount(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem)) > 0)
					{
						if (Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem) < 3)
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							const GameValue InventoryActions = Runtime.New(Kind::InventoryActions);
							InventoryActionsLogic::InitializeInventoryActions(
								Runtime, InventoryActions, 0, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
							SceneLogic::OpenPanel(Runtime, CurrentScene, InventoryActions);
							return true;
						}

						const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
						const GameValue InventoryActions2 = Runtime.New(Kind::InventoryActions);
						InventoryActionsLogic::InitializeInventoryActions(
							Runtime, InventoryActions2, 2, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
						SceneLogic::OpenPanel(Runtime, CurrentScene2, InventoryActions2);
						return true;
					}

					if (Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem) >= 3)
					{
						return true;
					}

					const GameValue CurrentScene3 = GameLoopLogic::CurrentScene(Runtime);
					const GameValue InventoryActions3 = Runtime.New(Kind::InventoryActions);
					InventoryActionsLogic::InitializeInventoryActions(
						Runtime, InventoryActions3, 2, Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem));
					SceneLogic::OpenPanel(Runtime, CurrentScene3, InventoryActions3);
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
		static_cast<void>(HeroPanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void EquipmentPreviewLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::EquipmentPreview, __FUNCTION__);

	Runtime.SetStatic(Kind::EquipmentPreview,
		Shared::EquipmentPreviewHitRegions,
		Runtime.LoadTable(GameTables::EquipmentPreviewHitRegions));
	Runtime.SetStatic(Kind::EquipmentPreview,
		Shared::EquipmentPreviewSlotPositions,
		Runtime.LoadTable(GameTables::EquipmentPreviewSlotPositions));
}

void EquipmentPreviewLogic::InitializeEquipmentPreview(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroPanelLogic::InitializeCenteredHeroPanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::EquipmentPreviewSelectedItem, 4);
	Runtime.SetField(Self, FieldId::EquipmentPreviewFirstItem, 0);

	try
	{
		Runtime.SetField(Self,
			FieldId::EquipmentPreviewPreviewBackground,
			GameLoopLogic::LoadBitmapResource(
				Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiEquipPreviewBackPng)));
		Runtime.SetField(Self,
			FieldId::EquipmentPreviewListBackground,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiEquipListBackPng)));
		Runtime.SetField(Self, FieldId::EquipmentPreviewInventory, SaveGameLogic::ActiveInventory(Runtime));
		Runtime.SetField(Self, FieldId::EquipmentPreviewItems, SaveGameLogic::EquippedItems(Runtime));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return;
	}
}

void EquipmentPreviewLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::OnDetach(Runtime, Self);
	Runtime.SetField(Self, FieldId::EquipmentPreviewPreviewBackground, 0);
	Runtime.SetField(Self, FieldId::EquipmentPreviewListBackground, 0);
}

GameValue EquipmentPreviewLogic::PanelImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		return GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiDjPng));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return HeroPanelLogic::PanelImage(Runtime, Self);
	}
}

bool EquipmentPreviewLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difference = IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 24);
	const GameValue AdjustedDifference = IntMath::Add(12,
		IntMath::ShiftRight(
			IntMath::Subtract(Difference,
				InventoryLogic::GridWidth(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory))),
			1));
	const GameValue OrderItems = InventoryLogic::OrderItems(
		Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory), PointerX, PointerY, AdjustedDifference, 179);

	if (OrderItems >= 0)
	{
		if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode) != 0)
		{
			Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 0);
		}
		else
		{
			if (InventoryLogic::GetSelection(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory)) ==
				OrderItems)
			{
				static_cast<void>(EquipmentPreviewLogic::HandleKey(Runtime, Self, 16));
				return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
			}
		}

		InventoryLogic::SelectCell(Runtime, Runtime.Field(Self, FieldId::EquipmentPreviewInventory), OrderItems);
		return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	}

	if (PointerY >= 151 && PointerY < 175)
	{
		const GameValue DividedPointerX = Runtime.Divide(IntMath::Subtract(PointerX, AdjustedDifference), 22);

		if (DividedPointerX >= 0 && DividedPointerX < 8)
		{
			if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode) != 2)
			{
				Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 2);
				Runtime.SetField(Self, FieldId::EquipmentPreviewFirstItem, DividedPointerX);
			}
			else
			{
				if (Runtime.Field(Self, FieldId::EquipmentPreviewFirstItem) == DividedPointerX)
				{
					static_cast<void>(EquipmentPreviewLogic::HandleKey(Runtime, Self, 16));
				}
				else
				{
					Runtime.SetField(Self, FieldId::EquipmentPreviewFirstItem, DividedPointerX);
				}
			}
		}

		return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
	}

	GameValue Index = 0;

	while (true)
	{
		if (Index < 5)
		{
			const GameValue AdjustedIndex =
				IntMath::Subtract(IntMath::Add(IntMath::Add(90,
												   Runtime.At(Runtime.At(Runtime.Static(Kind::EquipmentPreview,
																			 Shared::EquipmentPreviewHitRegions),
																  Index),
													   0)),
									  12),
					12);
			const GameValue AdjustedIndex2 =
				IntMath::Subtract(IntMath::Add(IntMath::Add(2,
												   Runtime.At(Runtime.At(Runtime.Static(Kind::EquipmentPreview,
																			 Shared::EquipmentPreviewHitRegions),
																  Index),
													   1)),
									  27),
					12);

			if (PointerX < AdjustedIndex || PointerY < AdjustedIndex2 || PointerX >= IntMath::Add(AdjustedIndex, 24) ||
				PointerY >= IntMath::Add(AdjustedIndex2, 24))
			{
				Index = IntMath::Add(Index, 1);
			}
			else
			{
				break;
			}
		}
		else
		{
			return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
	}

	if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectionMode) != 1)
	{
		Runtime.SetField(Self, FieldId::EquipmentPreviewSelectionMode, 1);
	}
	else
	{
		if (Runtime.Field(Self, FieldId::EquipmentPreviewSelectedItem) == Index)
		{
			static_cast<void>(EquipmentPreviewLogic::HandleKey(Runtime, Self, 16));
			return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
		}
	}

	Runtime.SetField(Self, FieldId::EquipmentPreviewSelectedItem, Index);
	return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
}

void HeroPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 24);
	const GameValue Difference2 = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb2A0001);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::HeroPanelDrawFillRectangleX,
		LayoutRules::HeroPanelDrawFillRectangleY,
		Difference,
		Difference2);
	DrawingContextLogic::Translate(Runtime, Context, 12, 27);
	Behavior::HeroPanelDraw2(Runtime, Self, Context, Difference, Difference2);
	DrawingContextLogic::Translate(Runtime, Context, -12, -27);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinDefaultBorder),
		1,
		0,
		Height,
		36);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinDefaultBorder),
		3,
		Width,
		Height,
		40);
	const GameValue BorderOne =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderOne);
	DrawingContextLogic::DrawImage(Runtime, Context, BorderOne, 0, IntMath::ShiftRight(Height, 1), 6);
	const GameValue BorderOne2 =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderOne);
	DrawingContextLogic::DrawTransformedImage(
		Runtime, Context, BorderOne2, 2, Width, IntMath::ShiftRight(Height, 1), 10);
	const GameValue BorderThree =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderThree);
	DrawingContextLogic::DrawImage(Runtime, Context, BorderThree, IntMath::ShiftRight(Width, 1), Height, 33);
	const GameValue BorderFive =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive);
	const GameValue ScaledWidth = IntMath::ShiftRight(Width, 1);
	DrawingContextLogic::DrawRegion(
		Runtime, Context, BorderFive, 0, 0, ScaledWidth, 48, 0, IntMath::ShiftRight(Width, 1), 0, 24);
	const GameValue BorderFive2 =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive);
	const GameValue ScaledWidth2 = IntMath::ShiftRight(Width, 1);
	DrawingContextLogic::DrawRegion(
		Runtime, Context, BorderFive2, 0, 0, ScaledWidth2, 48, 2, IntMath::ShiftRight(Width, 1), 0, 20);

	if (Runtime.Field(Self, FieldId::HeroPanelBackground) != 0)
	{
		const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderOrnament),
			ScaledValue,
			0,
			24);
		DrawingContextLogic::DrawTransformedImage(Runtime,
			Context,
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderOrnament),
			2,
			ScaledValue,
			0,
			20);
		const GameValue Background = Runtime.Field(Self, FieldId::HeroPanelBackground);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Background,
			IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
			LayoutRules::HeroPanelDrawImageY,
			3);
	}

	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw11(Runtime, Context, Width2, PanelLogic::GetHeight(Runtime, Self));
}

void HeroPanelLogic::Draw2(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool HeroPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Button))
	{
		case 64:
		{
			Behavior::PanelClose(Runtime, Self);
			return true;
		}
		default:
		{
			return true;
		}
	}
}

void HeroPanelLogic::InitializeCenteredHeroPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	HeroPanelLogic::InitializeHeroPanel(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
}

void HeroPanelLogic::InitializeHeroPanel(
	Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, SpawnX, Elevation);
	Runtime.SetField(Self, FieldId::HeroPanelBackground, Behavior::HeroPanelPanelImage(Runtime, Self));
}

GameValue HeroPanelLogic::PanelImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

bool HeroPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DeltaPointerX = IntMath::Subtract(PointerX, PanelLogic::GetLeft(Runtime, Self));
	const GameValue AdjustedPointerY = IntMath::Subtract(PointerY, PanelLogic::GetTop(Runtime, Self));

	if (AdjustedPointerY < IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 22))
	{
		return true;
	}

	if (AdjustedPointerY > PanelLogic::GetHeight(Runtime, Self))
	{
		return true;
	}

	if ((DeltaPointerX >= 0) && (DeltaPointerX <= 50))
	{
		static_cast<void>(Behavior::HeroPanelHandleKey(Runtime, Self, 32));
		return true;
	}

	if (DeltaPointerX < IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 50))
	{
		return true;
	}

	if (DeltaPointerX >= PanelLogic::GetWidth(Runtime, Self))
	{
		return true;
	}

	static_cast<void>(Behavior::HeroPanelHandleKey(Runtime, Self, 64));
	return true;
}

void SkillActionsLogic::HandleAction(Engine& Runtime, GameValue Self)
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
		SceneLogic::OpenPanel(Runtime,
			CurrentScene,
			SkillDefinitionLogic::CreateMessagePanel(
				Runtime, Runtime.Field(Self, FieldId::SkillActionsSkillDefinition)));
	}
	else
	{
		if (SelectedText == Runtime.Intern(GameMessages::SkillActionsHandleActionLabel2))
		{
			if (HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime)) <= 0)
			{
				const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
				const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
				ChoiceActionLogic::InitializeChoiceAction(
					Runtime, ChoiceAction, Runtime.Intern(GameMessages::SkillActionsHandleActionLabel3), 0);
				SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			}
			else
			{
				if (SkillDefinitionLogic::IsAtLevelLimit(
						Runtime, Runtime.Field(Self, FieldId::SkillActionsSkillDefinition)) != 0)
				{
					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
					const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
					ChoiceActionLogic::InitializeChoiceAction(
						Runtime, ChoiceAction, Runtime.Intern(GameMessages::SkillActionsHandleActionLabel4), 0);
					SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
				}
				else
				{
					const GameValue SkillDefinition = Runtime.Field(Self, FieldId::SkillActionsSkillDefinition);

					if (SkillDefinitionLogic::MeetsLevelRequirement(
							Runtime, SkillDefinition, HeroStatsLogic::CurrentLevelByte(Runtime)) == 0)
					{
						const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
						const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
						ChoiceActionLogic::InitializeChoiceAction(
							Runtime, ChoiceAction, Runtime.Intern(GameMessages::SkillActionsHandleActionLabel5), 0);
						SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
					}
					else
					{
						if (SkillDefinitionLogic::MeetsPrerequisite(
								Runtime, Runtime.Field(Self, FieldId::SkillActionsSkillDefinition)) == 0)
						{
							const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
							const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
							ChoiceActionLogic::InitializeChoiceAction(
								Runtime, ChoiceAction, Runtime.Intern(GameMessages::SkillActionsHandleActionLabel6), 0);
							SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
						}
						else
						{
							const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
							HeroStatsLogic::LearnSkill(
								Runtime, CurrentHero, Runtime.Field(Self, FieldId::SkillActionsSkillDefinition));
						}
					}
				}
			}
		}
	}

	SelectionPanelLogic::Close(Runtime, Self);
}

void SkillActionsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillActions, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SkillActions, Shared::SkillActionsLabels, Runtime.LoadTable(GameTables::SkillActionsLabels));
	Runtime.SetStatic(
		Kind::SkillActions, Shared::SkillActionsChoiceOrder, Runtime.LoadTable(GameTables::SkillActionsChoiceOrder));
}

void SkillActionsLogic::InitializeSkillActions(
	Engine& Runtime, GameValue Self, GameValue Index, GameValue SkillDefinition)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.At(Runtime.Static(Kind::SkillActions, Shared::SkillActionsLabels), Index));
	Runtime.SetField(Self, FieldId::SkillActionsSkillDefinition, SkillDefinition);
}

GameValue SkillDefinitionLogic::CreateMessagePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MessagePanel = Runtime.New(Kind::MessagePanel);
	MessagePanelLogic::InitializeMessagePanel(Runtime, MessagePanel);
	const GameValue SkillRow = Runtime.New(Kind::SkillRow);
	SkillRowLogic::InitializeSkillRow(Runtime, SkillRow, Self);
	MessagePanelLogic::AddRow(Runtime, MessagePanel, SkillRow);
	const GameValue IconRow = Runtime.New(Kind::IconRow);
	IconRowLogic::InitializeIconRow(Runtime, IconRow, Self);
	MessagePanelLogic::AddRow(Runtime, MessagePanel, IconRow);

	if (SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex)) <= 0)
	{
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		const GameValue RichTextRow = Runtime.New(Kind::RichTextRow);
		RichTextRowLogic::InitializeRichTextRow(
			Runtime, RichTextRow, SkillDefinitionLogic::NameForLevel(Runtime, Self, 1), 3179999);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow);
	}
	else
	{
		MessagePanelLogic::BuildRows(Runtime, MessagePanel);
		const GameValue RichTextRow = Runtime.New(Kind::RichTextRow);
		RichTextRowLogic::InitializeRichTextRow(
			Runtime, RichTextRow, SkillDefinitionLogic::CurrentName(Runtime, Self), 3179999);
		MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow);

		GameValue Text = 0;

		if (IntMath::Add(SkillDefinitionLogic::CurrentLevel(Runtime, Self), 1) <= 23)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillDescriptions);
			const GameValue DefinitionIndex =
				Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
			Text = SkillDefinitionLogic::FormatEffect(
				Runtime, Self, DefinitionIndex, IntMath::Add(SkillDefinitionLogic::CurrentLevel(Runtime, Self), 1));
		}
		else
		{
			Text = 0;
		}

		if (Text != 0)
		{
			MessagePanelLogic::BuildRows(Runtime, MessagePanel);
			const GameValue RichTextRow2 = Runtime.New(Kind::RichTextRow);
			RichTextRowLogic::InitializeRichTextRow(Runtime, RichTextRow2, Text, 3179999);
			MessagePanelLogic::AddRow(Runtime, MessagePanel, RichTextRow2);
		}
	}

	return MessagePanel;
}

GameValue SkillDefinitionLogic::CurrentEffect(Engine& Runtime, GameValue Self, GameValue EffectIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentLevel = SkillDefinitionLogic::CurrentLevel(Runtime, Self);

	if (SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex)) <= 0)
	{
		return 0;
	}

	if (SkillDefinitionLogic::RequirementAt(Runtime, Self, EffectIndex) < 0)
	{
		return 0;
	}

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillEffects);
	const GameValue RequirementAt =
		Runtime.At(Instance, SkillDefinitionLogic::RequirementAt(Runtime, Self, EffectIndex));
	return Runtime.At(RequirementAt, IntMath::Subtract(CurrentLevel, 1));
}

GameValue SkillDefinitionLogic::CurrentLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::SkillDefinitionHeroClass) == 2)
	{
		if (Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex) == 2)
		{
			const GameValue SkillIndex =
				SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
			const GameValue AdjustedSaveGameValue = IntMath::Add(
				SkillIndex, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
			return IntMath::Add(AdjustedSaveGameValue,
				HeroStatsLogic::GetSecondSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
		}

		if (Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex) == 5)
		{
			const GameValue SkillIndex =
				SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
			const GameValue AdjustedSaveGameValue = IntMath::Add(
				SkillIndex, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
			return IntMath::Add(AdjustedSaveGameValue,
				HeroStatsLogic::GetFirstSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
		}
	}

	if (SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex)) <= 0)
	{
		return 0;
	}

	const GameValue SkillLevel =
		SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
	return IntMath::Add(SkillLevel, HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime)));
}

GameValue SkillDefinitionLogic::CurrentName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SkillDefinitionLogic::NameForLevel(Runtime, Self, SkillDefinitionLogic::CurrentLevel(Runtime, Self));
}

GameValue SkillDefinitionLogic::DefinitionIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroClass = IntMath::Multiply(Runtime.Field(Self, FieldId::SkillDefinitionHeroClass), 10);
	return IntMath::Add(HeroClass, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
}

GameValue SkillDefinitionLogic::DefinitionValue(Engine& Runtime, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Kind::SkillDefinition, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									 FieldId::GameTextSkillValues),
						  Index),
		Index2);
}

GameValue SkillDefinitionLogic::DisplayName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SkillDefinitionLogic::SkillType(Runtime, Self) == 0)
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillDisplayNames);
		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)));
		return Runtime.FinishText(
			Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::SkillDefinitionDisplayNameLabel)));
	}

	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillDisplayNames);
	return Runtime.At(Instance2, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
}

void SkillDefinitionLogic::Draw(Engine& Runtime, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Kind::SkillDefinition, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillMask),
		X,
		Y,
		3);
}

void SkillDefinitionLogic::Draw2(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillIndex = Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex) < 0;

	if (SkillIndex != 0)
	{
		return;
	}

	const GameValue SkillIcons =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillIcons);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		SkillIcons,
		IntMath::ShiftLeft(SkillDefinitionLogic::DefinitionIndex(Runtime, Self), 4),
		0,
		16,
		16,
		0,
		X,
		Y,
		DrawMode);
}

void SkillDefinitionLogic::Draw3(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillDefinitionLogic::Draw2(Runtime, Self, Context, X, Y, 3);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillForeground),
		X,
		Y,
		3);
}

GameValue SkillDefinitionLogic::EffectAtLevel(Engine& Runtime, GameValue Self, GameValue EffectIndex, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (EffectIndex <= 0)
	{
		return 0;
	}

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillEffects);
	const GameValue RequirementAt = Runtime.At(Instance, SkillDefinitionLogic::RequirementAt(Runtime, Self, Level));
	return Runtime.At(RequirementAt, IntMath::Subtract(EffectIndex, 1));
}

GameValue SkillDefinitionLogic::FormatEffect(Engine& Runtime, GameValue Self, GameValue Text, GameValue EffectIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue StringLength = Runtime.TextLength(Text);

	for (GameValue Index = 0; Index < StringLength; Index = IntMath::Add(Index, 1))
	{
		const GameValue StringCharAt = Runtime.CharacterAt(Text, Index);

		switch (int(StringCharAt))
		{
			case 124:
			{
				Index = IntMath::Add(Index, 1);

				switch (int(Runtime.CharacterAt(Text, Index)))
				{
					case 42:
					{
						Index = IntMath::Add(Index, 1);
						const GameValue AdjustedText = IntMath::Subtract(Runtime.CharacterAt(Text, Index), 48);
						const GameValue EffectAtLevel2 =
							SkillDefinitionLogic::EffectAtLevel(Runtime, Self, EffectIndex, AdjustedText);
						static_cast<void>(Runtime.AppendNumber(TextBuffer,
							IntMath::Multiply(EffectAtLevel2,
								std::max<GameValue>(1,
									SkillDefinitionLogic::DefinitionValue(Runtime,
										SkillDefinitionLogic::DefinitionIndex(Runtime, Self),
										AdjustedText)))));
						break;
					}
					case 43:
					{
						Index = IntMath::Add(Index, 1);
						const GameValue AdjustedText = IntMath::Subtract(Runtime.CharacterAt(Text, Index), 48);
						const GameValue EffectAtLevel2 =
							SkillDefinitionLogic::EffectAtLevel(Runtime, Self, EffectIndex, AdjustedText);
						static_cast<void>(Runtime.AppendNumber(TextBuffer,
							IntMath::Add(EffectAtLevel2,
								SkillDefinitionLogic::DefinitionValue(
									Runtime, SkillDefinitionLogic::DefinitionIndex(Runtime, Self), AdjustedText))));
						break;
					}
					case 61:
					{
						const GameValue EffectAtLevel2 =
							SkillDefinitionLogic::EffectAtLevel(Runtime, Self, EffectIndex, 0);
						const GameValue ScaledEffectAtLevel2 = IntMath::Multiply(EffectAtLevel2,
							std::max<GameValue>(1,
								SkillDefinitionLogic::DefinitionValue(
									Runtime, SkillDefinitionLogic::DefinitionIndex(Runtime, Self), 0)));
						const GameValue EffectAtLevel =
							SkillDefinitionLogic::EffectAtLevel(Runtime, Self, EffectIndex, 1);
						static_cast<void>(Runtime.AppendNumber(TextBuffer,
							IntMath::Add(ScaledEffectAtLevel2,
								IntMath::Multiply(EffectAtLevel,
									std::max<GameValue>(1,
										SkillDefinitionLogic::DefinitionValue(
											Runtime, SkillDefinitionLogic::DefinitionIndex(Runtime, Self), 1))))));
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			default:
			{
				static_cast<void>(Runtime.AppendCharacter(TextBuffer, StringCharAt));
				break;
			}
		}
	}

	return Runtime.FinishText(TextBuffer);
}

GameValue SkillDefinitionLogic::GetSkillIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex);
}

bool SkillDefinitionLogic::HasFirstFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::And(SkillDefinitionLogic::SkillType(Runtime, Self), 1) != 0;
}

bool SkillDefinitionLogic::HasSecondFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::And(SkillDefinitionLogic::SkillType(Runtime, Self), 2) != 0;
}

void SkillDefinitionLogic::IncreaseLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SaveGameLogic::IncreaseSkill(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
}

void SkillDefinitionLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillDefinition, __FUNCTION__);

	Runtime.SetStatic(Kind::SkillDefinition,
		Shared::SkillDefinitionSkillNames,
		Runtime.LoadTable(GameTables::SkillDefinitionSkillNames));
}

void SkillDefinitionLogic::InitializeSkillDefinition(
	Engine& Runtime, GameValue Self, GameValue SkillIndex, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SkillDefinitionHeroClass, SkillIndex);
	Runtime.SetField(Self, FieldId::SkillDefinitionSkillIndex, Level);
}

bool SkillDefinitionLogic::IsAtLevelLimit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex)) >= 15;
}

GameValue SkillDefinitionLogic::Level(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return SaveGameLogic::SkillLevel(Runtime, Runtime.Field(Self, FieldId::SkillDefinitionSkillIndex));
}

GameValue SkillDefinitionLogic::LevelRequirement(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SkillDefinitionLevelRequirementLabel));
	return Runtime.FinishText(Runtime.AppendNumber(TextBuilder, SkillDefinitionLogic::RequiredLevel(Runtime, Self)));
}

GameValue SkillDefinitionLogic::ManaCost(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentLevel = SkillDefinitionLogic::CurrentLevel(Runtime, Self);

	GameValue ManaCostStep = 0;

	if (CurrentLevel <= 1)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillCosts);
		ManaCostStep = Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
	}
	else
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillCosts);
		const GameValue DefinitionIndex = Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillCostFactors);
		const GameValue DefinitionIndex2 = Runtime.At(Instance2, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
		ManaCostStep =
			IntMath::Add(DefinitionIndex, IntMath::Multiply(DefinitionIndex2, IntMath::Subtract(CurrentLevel, 1)));
	}

	return IntMath::Multiply(ManaCostStep, 100);
}

bool SkillDefinitionLogic::MeetsLevelRequirement(Engine& Runtime, GameValue Self, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Level >= SkillDefinitionLogic::RequiredLevel(Runtime, Self);
}

bool SkillDefinitionLogic::MeetsPrerequisite(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillGroup = SkillDefinitionLogic::SkillGroup(Runtime, Self);

	if (SkillGroup < 0)
	{
		return true;
	}

	const GameValue SkillLevel = SaveGameLogic::SkillLevel(
		Runtime, IntMath::Subtract(SkillGroup, IntMath::Multiply(SaveGameLogic::CurrentClass(Runtime), 10)));
	return SkillLevel >= SkillDefinitionLogic::SkillFlag(Runtime, Self);
}

GameValue SkillDefinitionLogic::NameForLevel(Engine& Runtime, GameValue Self, GameValue Level)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillNames);
	return SkillDefinitionLogic::FormatEffect(
		Runtime, Self, Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), Level);
}

GameValue SkillDefinitionLogic::PrerequisiteText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SkillDefinitionPrerequisiteTextLabel));
	const GameValue SkillGroup = SkillDefinitionLogic::SkillGroup(Runtime, Self);

	GameValue Text = 0;

	if (SkillGroup >= 0)
	{
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder2 = Runtime.AppendText(TextBuffer2,
			Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
						   FieldId::GameTextSkillDisplayNames),
				SkillGroup));
		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::SkillDefinitionPrerequisiteTextLabel2));
		Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder3, SkillDefinitionLogic::SkillFlag(Runtime, Self)));
	}
	else
	{
		Text = Runtime.Intern(GameMessages::SkillDefinitionPrerequisiteTextLabel3);
	}

	return Runtime.FinishText(Runtime.AppendText(TextBuilder, Text));
}

GameValue SkillDefinitionLogic::RequiredLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillLevels);
	return Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
}

GameValue SkillDefinitionLogic::RequiredLevel2(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillPrerequisites);
	return Runtime.At(Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), 0);
}

GameValue SkillDefinitionLogic::RequiredSkill(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillPrerequisites);
	return Runtime.At(Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), 1);
}

GameValue SkillDefinitionLogic::RequirementAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillRequirements);
	return Runtime.At(Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), Index);
}

GameValue SkillDefinitionLogic::SkillFlag(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillProperties);
	return Runtime.At(Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), 1);
}

GameValue SkillDefinitionLogic::SkillGroup(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillProperties);
	return Runtime.At(Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self)), 0);
}

GameValue SkillDefinitionLogic::SkillType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillTypes);
	return Runtime.At(Instance, SkillDefinitionLogic::DefinitionIndex(Runtime, Self));
}

void SkillPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceSkinLogic::Draw5(Runtime, Context, 0, 0, X, Y);
	GameValue Total = 80;
	GameValue Index = 40;
	GameValue DrawPart = 0;

	for (GameValue Index2 = 0; Index2 < 12; Index2 = IntMath::Add(Index2, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), Index2) >= 0)
		{
			const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
			const GameValue SkillDefinitionListAmAt = HeroStatsLogic::GetSkillAt(
				Runtime, CurrentHero, Runtime.At(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), Index2));
			DrawPart = SkillDefinitionListAmAt;

			if (SkillDefinitionLogic::SkillGroup(Runtime, SkillDefinitionListAmAt) >= 0)
			{
				const GameValue SkillLine = Runtime.Field(Self, FieldId::SkillPanelSkillLine);
				DrawingContextLogic::DrawImage(Runtime, Context, SkillLine, IntMath::Subtract(Total, 20), Index, 3);
			}
		}

		Total = IntMath::Add(Total, 40);

		if (Runtime.Remainder(Index2, 4) == 3)
		{
			Total = 80;
			Index = IntMath::Add(Index, 40);
		}
	}

	GameValue Total2 = 80;
	GameValue Index3 = 40;

	for (GameValue Index4 = 0; Index4 < 12; Index4 = IntMath::Add(Index4, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), Index4) >= 0)
		{
			const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
			const GameValue SkillDefinitionListAmAt = HeroStatsLogic::GetSkillAt(
				Runtime, CurrentHero, Runtime.At(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), Index4));
			DrawPart = SkillDefinitionListAmAt;
			SkillDefinitionLogic::Draw3(Runtime, SkillDefinitionListAmAt, Context, Total2, Index3, 3);

			if (SkillDefinitionLogic::Level(Runtime, SkillDefinitionListAmAt) <= 0)
			{
				SkillDefinitionLogic::Draw(Runtime, Context, Total2, Index3);
			}
			else
			{
				const GameValue Text =
					Runtime.NumberText(SkillDefinitionLogic::CurrentLevel(Runtime, SkillDefinitionListAmAt));
				const GameValue AdjustedTotal = IntMath::Add(Total2, 8);
				InterfaceSkinLogic::Draw4(Runtime,
					Context,
					0,
					Text,
					AdjustedTotal,
					IntMath::Add(Index3, 8),
					LayoutRules::SkillPanelDraw4Width);
			}
		}

		Total2 = IntMath::Add(Total2, 40);

		if (Runtime.Remainder(Index4, 4) == 3)
		{
			Total2 = 80;
			Index3 = IntMath::Add(Index3, 40);
		}
	}

	GameValue Index5 = 40;

	for (GameValue Index6 = 0; Index6 < 3; Index6 = IntMath::Add(Index6, 1))
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(Self, FieldId::SkillPanelTextBackground),
			LayoutRules::SkillPanelDrawImageX,
			Index5,
			3);
		const GameValue Descriptions = Runtime.Static(Kind::SkillPanel, Shared::SkillPanelDescriptions);
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Runtime.At(
				Runtime.At(Descriptions, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime))),
				Index6),
			RenderColors::Rgb4E291A,
			RenderColors::RgbFCEC94,
			LayoutRules::SkillPanelDrawStyledTextX,
			Index5,
			3);
		const GameValue TextLine = Runtime.Field(Self, FieldId::SkillPanelTextLine);
		const GameValue ScaledX = IntMath::ShiftRight(X, 1);
		DrawingContextLogic::DrawImage(Runtime, Context, TextLine, ScaledX, IntMath::Add(Index5, 16), 3);
		Index5 = IntMath::Add(Index5, 40);
	}

	if (Runtime.Field(Self, FieldId::SkillPanelSkillMode) == 0)
	{
		const GameValue Selection = IntMath::Subtract(
			IntMath::Add(
				80, IntMath::Multiply(Runtime.Remainder(Runtime.Field(Self, FieldId::SkillPanelSelection), 4), 40)),
			12);
		InterfaceSkinLogic::Draw12(Runtime,
			Context,
			Selection,
			IntMath::Subtract(
				IntMath::Add(
					40, IntMath::Multiply(Runtime.Divide(Runtime.Field(Self, FieldId::SkillPanelSelection), 4), 40)),
				12),
			LayoutRules::SkillPanelDraw12OriginX,
			LayoutRules::SkillPanelDraw12OriginY);
	}

	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		LayoutRules::SkillPanelDraw6X,
		LayoutRules::SkillPanelDraw6Y,
		IntMath::Subtract(X, LayoutRules::SkillPanelDrawXOffset),
		LayoutRules::SkillPanelDraw6OriginY);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::SkillPanelFontImage),
		LayoutRules::SkillPanelDrawImageXStep2,
		LayoutRules::SkillPanelDrawImageY,
		6);
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::SkillPanelDraw4X,
		Runtime.NumberText(HeroStatsLogic::GetSkillPoints(Runtime, SaveGameLogic::CurrentHero(Runtime))),
		LayoutRules::SkillPanelDraw4OriginX,
		LayoutRules::SkillPanelDraw4OriginY,
		LayoutRules::SkillPanelDraw4WidthStep2);
	GameValue Index7 = 112;

	for (GameValue Index8 = 0; Index8 < 4; Index8 = IntMath::Add(Index8, 1))
	{
		const GameValue SkillDefinition = HeroStatsLogic::SkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), Index8);
		DrawPart = SkillDefinition;

		if (SkillDefinition != 0)
		{
			SkillDefinitionLogic::Draw2(Runtime, SkillDefinition, Context, Index7, LayoutRules::SkillPanelDraw2Y, 3);
		}

		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillForeground),
			Index7,
			LayoutRules::SkillPanelDrawImageY,
			3);
		Runtime.DrawKey(Context, Runtime.SkillHint(Index8), Index7, LayoutRules::SkillPanelDraw4OriginYStep2);
		Index7 = IntMath::Add(Index7, 24);
	}

	if (Runtime.Field(Self, FieldId::SkillPanelSkillMode) == 1)
	{
		const GameValue Cursor = Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinCursor);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Cursor,
			IntMath::Add(112,
				IntMath::Multiply(Runtime.Field(Self, FieldId::SkillPanelCurrentLevel),
					CombatRules::SkillPanelDrawCurrentLevelScale)),
			LayoutRules::SkillPanelDrawImageY,
			3);
	}

	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		LayoutRules::SkillPanelDraw6X,
		LayoutRules::SkillPanelDraw6YStep2,
		IntMath::Subtract(X, LayoutRules::SkillPanelDrawXOffset),
		LayoutRules::SkillPanelDraw6OriginYStep2);

	switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
	{
		case 0:
		{
			const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
			const GameValue SkillOrder = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);
			DrawPart = HeroStatsLogic::GetSkillAt(
				Runtime, CurrentHero, Runtime.At(SkillOrder, Runtime.Field(Self, FieldId::SkillPanelSelection)));
			break;
		}
		case 1:
		{
			const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
			DrawPart =
				HeroStatsLogic::SkillAt(Runtime, CurrentHero, Runtime.Field(Self, FieldId::SkillPanelCurrentLevel));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue AdjustedX = IntMath::Subtract(X, LayoutRules::SkillPanelDrawXOffset);

	if (DrawPart == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		SkillDefinitionLogic::DisplayName(Runtime, DrawPart),
		LayoutRules::SkillPanelDrawStringX,
		LayoutRules::SkillPanelDrawStringY,
		20);
	const GameValue Level = SkillDefinitionLogic::Level(Runtime, DrawPart);
	const GameValue SkillLevelBonus = HeroStatsLogic::GetSkillLevelBonus(Runtime, SaveGameLogic::CurrentHero(Runtime));

	if (Level <= 0)
	{
		const GameValue Text = Runtime.Intern(GameMessages::SkillPanelDrawLabel);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Text,
			IntMath::Subtract(IntMath::Add(AdjustedX, LayoutRules::SkillPanelDrawAdjustedXOffset), 8),
			LayoutRules::SkillPanelDrawStringY,
			24);
	}
	else
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SkillPanelDrawLabel2)), Level);

		GameValue Text2 = 0;

		if (SkillLevelBonus > 0)
		{
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			Text2 = Runtime.FinishText(Runtime.AppendNumber(
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::SkillPanelDrawLabel3)), SkillLevelBonus));
		}
		else
		{
			Text2 = Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
		}

		const GameValue Text = Runtime.FinishText(Runtime.AppendText(TextBuilder, Text2));
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Text,
			IntMath::Subtract(IntMath::Add(AdjustedX, LayoutRules::SkillPanelDrawAdjustedXOffset), 8),
			LayoutRules::SkillPanelDrawStringY,
			24);
	}

	if (SkillDefinitionLogic::MeetsLevelRequirement(Runtime, DrawPart, HeroStatsLogic::CurrentLevelByte(Runtime)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	DrawingContextLogic::DrawString(Runtime,
		Context,
		SkillDefinitionLogic::LevelRequirement(Runtime, DrawPart),
		LayoutRules::SkillPanelDrawStringX,
		LayoutRules::SkillPanelDrawStringYStep2,
		20);

	if (SkillDefinitionLogic::HasSecondFlag(Runtime, DrawPart) != 0)
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendNumber(TextBuffer, Runtime.Divide(SkillDefinitionLogic::ManaCost(Runtime, DrawPart), 100));
		const GameValue BonusDescriptions = Runtime.Static(Kind::HeroStats, Shared::HeroStatsBonusDescriptions);
		const GameValue Text = Runtime.FinishText(Runtime.AppendText(
			TextBuilder, Runtime.At(Runtime.At(BonusDescriptions, SaveGameLogic::CurrentClass(Runtime)), 1)));
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Text,
			IntMath::Subtract(IntMath::Add(AdjustedX, LayoutRules::SkillPanelDrawAdjustedXOffset), 8),
			LayoutRules::SkillPanelDrawStringYStep2,
			24);
	}

	if (SkillDefinitionLogic::MeetsPrerequisite(Runtime, DrawPart) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	DrawingContextLogic::DrawString(Runtime,
		Context,
		SkillDefinitionLogic::PrerequisiteText(Runtime, DrawPart),
		LayoutRules::SkillPanelDrawStringX,
		LayoutRules::SkillPanelDrawStringYStep3,
		20);
}

GameValue SkillPanelLogic::EnableSkillMode(Engine& Runtime, GameValue SkillPanel, GameValue)
{
	Frame Scope(Runtime, Kind::SkillPanel, __FUNCTION__);

	Runtime.SetField(SkillPanel, FieldId::SkillPanelSkillMode, 1);
	return 1;
}

bool SkillPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				if (Runtime.Divide(Runtime.Field(Self, FieldId::SkillPanelSelection), 4) <= 0)
				{
					return true;
				}

				const GameValue SkillOrder2 = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);

				if (Runtime.At(SkillOrder2, IntMath::Subtract(Runtime.Field(Self, FieldId::SkillPanelSelection), 4)) <
					0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::SkillPanelSelection,
					IntMath::Subtract(Runtime.Field(Self, FieldId::SkillPanelSelection), 4));
				return true;
			}
			case 1:
			{
				Runtime.SetField(Self, FieldId::SkillPanelSkillMode, 0);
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
		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				if (Runtime.Divide(Runtime.Field(Self, FieldId::SkillPanelSelection), 4) < 2)
				{
					const GameValue SkillOrder2 = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);

					if (Runtime.At(SkillOrder2, IntMath::Add(Runtime.Field(Self, FieldId::SkillPanelSelection), 4)) < 0)
					{
						return true;
					}

					Runtime.SetField(Self,
						FieldId::SkillPanelSelection,
						IntMath::Add(Runtime.Field(Self, FieldId::SkillPanelSelection), 4));
				}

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
		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				if (Runtime.Remainder(Runtime.Field(Self, FieldId::SkillPanelSelection), 4) <= 0)
				{
					return true;
				}

				const GameValue SkillOrder2 = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);

				if (Runtime.At(SkillOrder2, IntMath::Subtract(Runtime.Field(Self, FieldId::SkillPanelSelection), 1)) <
					0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::SkillPanelSelection,
					IntMath::Subtract(Runtime.Field(Self, FieldId::SkillPanelSelection), 1));
				return true;
			}
			case 1:
			{
				if (Runtime.Field(Self, FieldId::SkillPanelCurrentLevel) > 0)
				{
					Runtime.SetField(Self,
						FieldId::SkillPanelCurrentLevel,
						IntMath::Subtract(Runtime.Field(Self, FieldId::SkillPanelCurrentLevel), 1));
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
		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				if (Runtime.Remainder(Runtime.Field(Self, FieldId::SkillPanelSelection), 4) >= 3)
				{
					return true;
				}

				const GameValue SkillOrder2 = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);

				if (Runtime.At(SkillOrder2, IntMath::Add(Runtime.Field(Self, FieldId::SkillPanelSelection), 1)) < 0)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::SkillPanelSelection,
					IntMath::Add(Runtime.Field(Self, FieldId::SkillPanelSelection), 1));
				return true;
			}
			case 1:
			{
				if (Runtime.Field(Self, FieldId::SkillPanelCurrentLevel) >= 3)
				{
					return true;
				}

				Runtime.SetField(Self,
					FieldId::SkillPanelCurrentLevel,
					IntMath::Add(Runtime.Field(Self, FieldId::SkillPanelCurrentLevel), 1));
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
		const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
		const GameValue SkillOrder2 = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);
		const GameValue SkillDefinitionListAmAt = HeroStatsLogic::GetSkillAt(
			Runtime, CurrentHero, Runtime.At(SkillOrder2, Runtime.Field(Self, FieldId::SkillPanelSelection)));

		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				if (SkillDefinitionLogic::Level(Runtime, SkillDefinitionListAmAt) <= 0 ||
					SkillDefinitionLogic::HasFirstFlag(Runtime, SkillDefinitionListAmAt) == 0)
				{
					const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
					const GameValue SkillActions = Runtime.New(Kind::SkillActions);
					SkillActionsLogic::InitializeSkillActions(Runtime, SkillActions, 0, SkillDefinitionListAmAt);
					SceneLogic::OpenPanel(Runtime, CurrentScene, SkillActions);
					return true;
				}

				const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
				const GameValue ShortcutPicker = Runtime.New(Kind::ShortcutPicker);
				ShortcutPickerLogic::InitializeShortcutPicker(
					Runtime, ShortcutPicker, Self, 1, SkillDefinitionListAmAt);
				SceneLogic::OpenPanel(Runtime, CurrentScene2, ShortcutPicker);
				return true;
			}
			case 1:
			{
				const GameValue CurrentHero2 = SaveGameLogic::CurrentHero(Runtime);
				const GameValue CurrentLevel = Runtime.Field(Self, FieldId::SkillPanelCurrentLevel);
				const GameValue SkillOrder = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);
				HeroStatsLogic::AssignShortcut(Runtime,
					CurrentHero2,
					CurrentLevel,
					Runtime.At(SkillOrder, Runtime.Field(Self, FieldId::SkillPanelSelection)));
				Runtime.SetField(Self, FieldId::SkillPanelSkillMode, 0);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 64)
	{
		switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
		{
			case 0:
			{
				static_cast<void>(HeroPanelLogic::HandleKey(Runtime, Self, 64));
				return true;
			}
			case 1:
			{
				Runtime.SetField(Self, FieldId::SkillPanelSkillMode, 0);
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
		static_cast<void>(HeroPanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void SkillPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SkillPanel, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SkillPanel, Shared::SkillPanelDescriptions, Runtime.LoadTable(GameTables::SkillPanelDescriptions));
}

void SkillPanelLogic::InitializeSkillPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroPanelLogic::InitializeCenteredHeroPanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::SkillPanelSkillOrder, Runtime.Array(Kind::ArrayOfByte, 12));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::SkillPanelSkillOrder));
		Index = IntMath::Add(Index, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), Index, int8_t(-1));
	}

	GameValue Index2 = 0;

	while (Index2 < 10)
	{
		const GameValue SkillDefinitionListAmAt =
			HeroStatsLogic::GetSkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), Index2);
		const GameValue RequiredLevel2 = SkillDefinitionLogic::RequiredLevel2(Runtime, SkillDefinitionListAmAt);
		const GameValue RequiredSkill = SkillDefinitionLogic::RequiredSkill(Runtime, SkillDefinitionListAmAt);
		const GameValue SkillOrder = Runtime.Field(Self, FieldId::SkillPanelSkillOrder);
		Runtime.SetAt(SkillOrder, IntMath::Add(IntMath::ShiftLeft(RequiredSkill, 2), RequiredLevel2), int8_t(Index2));
		Index2 = int8_t(IntMath::Add(Index2, 1));
	}

	try
	{
		Runtime.SetField(Self,
			FieldId::SkillPanelTextBackground,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiJinengZitiDiPng)));
		Runtime.SetField(Self,
			FieldId::SkillPanelTextLine,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiJinengZitiXianPng)));
		Runtime.SetField(Self,
			FieldId::SkillPanelSkillLine,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiSkillLinePng)));
		Runtime.SetField(Self,
			FieldId::SkillPanelFontImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiZiti8Png)));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return;
	}
}

GameValue SkillPanelLogic::PanelImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		return GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiJnPng));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return HeroPanelLogic::PanelImage(Runtime, Self);
	}
}

bool SkillPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::SkillPanelSkillMode)))
	{
		case 0:
		{
			GameValue Index = 0;

			while (Index < 3)
			{
				const GameValue AdjustedIndex =
					IntMath::Add(IntMath::Subtract(IntMath::Add(40, IntMath::Multiply(Index, 40)), 12), 27);

				for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue AdjustedIndex2 =
						IntMath::Add(IntMath::Subtract(IntMath::Add(80, IntMath::Multiply(Index2, 40)), 12), 12);

					if (PointerX >= AdjustedIndex2 && PointerY >= AdjustedIndex &&
						PointerX < IntMath::Add(AdjustedIndex2, 24) && PointerY < IntMath::Add(AdjustedIndex, 24))
					{
						const GameValue AdjustedIndex3 = IntMath::Add(IntMath::ShiftLeft(Index, 2), Index2);

						if (Runtime.At(Runtime.Field(Self, FieldId::SkillPanelSkillOrder), AdjustedIndex3) >= 0)
						{
							if (Runtime.Field(Self, FieldId::SkillPanelSelection) == AdjustedIndex3)
							{
								static_cast<void>(SkillPanelLogic::HandleKey(Runtime, Self, 16));
							}
							else
							{
								Runtime.SetField(Self, FieldId::SkillPanelSelection, AdjustedIndex3);
							}
						}
					}
				}

				Index = IntMath::Add(Index, 1);
			}

			break;
		}
		case 1:
		{
			for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
			{
				const GameValue AdjustedIndex = IntMath::Add(112, IntMath::Multiply(Index, 24));

				if (PointerX >= AdjustedIndex && PointerY >= 181 && PointerX < IntMath::Add(AdjustedIndex, 24) &&
					PointerY < 205)
				{
					if (Runtime.Field(Self, FieldId::SkillPanelCurrentLevel) == Index)
					{
						static_cast<void>(SkillPanelLogic::HandleKey(Runtime, Self, 16));
					}
					else
					{
						Runtime.SetField(Self, FieldId::SkillPanelCurrentLevel, Index);
					}
				}
			}

			break;
		}
		default:
		{
			break;
		}
	}

	return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
}

void SkillRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::SkillRowSkillDefinition) == 0)
	{
		return;
	}

	const GameValue SkillDefinition = Runtime.Field(Self, FieldId::SkillRowSkillDefinition);
	SkillDefinitionLogic::Draw2(
		Runtime, SkillDefinition, Context, 0, IntMath::Add(Y, LayoutRules::SkillRowDrawYOffset), 36);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue DisplayName =
		SkillDefinitionLogic::DisplayName(Runtime, Runtime.Field(Self, FieldId::SkillRowSkillDefinition));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		DisplayName,
		LayoutRules::SkillRowDrawStringX,
		IntMath::Add(Y, LayoutRules::SkillRowDrawYOffset),
		36);
}

void SkillRowLogic::InitializeSkillRow(Engine& Runtime, GameValue Self, GameValue SkillDefinition)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::SkillRowSkillDefinition, SkillDefinition);
}

GameValue SkillRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 20;
}

void StatsPanelLogic::AllocatePoint(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HeroStatsLogic::GetAttributePoints(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
	{
		const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);

		if (HeroStatsLogic::IsSkillAvailable(
				Runtime, CurrentHero, Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute)) != 0)
		{
			return;
		}

		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		ChoiceActionLogic::InitializeChoiceAction(
			Runtime, ChoiceAction, Runtime.Intern(GameMessages::StatsPanelAllocatePointLabel), 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
		return;
	}

	const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction2 = Runtime.New(Kind::ChoiceAction);
	ChoiceActionLogic::InitializeChoiceAction(
		Runtime, ChoiceAction2, Runtime.Intern(GameMessages::StatsPanelAllocatePointLabel2), 0);
	SceneLogic::OpenPanel(Runtime, CurrentScene2, ChoiceAction2);
}

void StatsPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::StatsPanelFaceBackground),
		LayoutRules::StatsPanelDrawImageX,
		LayoutRules::StatsPanelDrawImageY,
		0);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::StatsPanelDrawSetClipX,
		LayoutRules::StatsPanelDrawSetClipY,
		LayoutRules::StatsPanelDrawSetClipWidth,
		LayoutRules::StatsPanelDrawSetClipHeight);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::StatsPanelHeroFace),
		LayoutRules::StatsPanelDrawImageXStep2,
		LayoutRules::StatsPanelDrawImageYStep2,
		33);
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText),
		LayoutRules::StatsPanelDrawImageXStep3,
		LayoutRules::StatsPanelDrawImageYStep3,
		36);
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::StatsPanelDraw4X,
		Runtime.NumberText(SaveGameLogic::CurrentLevel(Runtime)),
		LayoutRules::StatsPanelDraw4OriginX,
		LayoutRules::StatsPanelDraw4OriginY,
		LayoutRules::StatsPanelDraw4Width);
	DrawingContextLogic::SetColor(Runtime, Context, -1);
	const GameValue HeroNames =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinHeroNames);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		HeroNames,
		0,
		IntMath::Multiply(SaveGameLogic::CurrentClass(Runtime), 47),
		47,
		11,
		0,
		LayoutRules::StatsPanelDrawRegionX,
		LayoutRules::StatsPanelDrawRegionY,
		33);
	const GameValue Health = HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue ScaleRatio = TextLayoutLogic::ScaleRatio(
		Runtime, Health, HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)), 88);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::StatsPanelDrawFillRectangleX,
		LayoutRules::StatsPanelDrawFillRectangleY,
		LayoutRules::StatsPanelDrawFillRectangleWidth,
		LayoutRules::StatsPanelDrawFillRectangleHeight);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.At(Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinClassImages), 0),
		0,
		0,
		ScaleRatio,
		7,
		0,
		LayoutRules::StatsPanelDrawRegionXStep2,
		LayoutRules::StatsPanelDrawRegionYStep2,
		36);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendNumber(TextBuffer, HeroStatsLogic::GetHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path));
	const GameValue Text = Runtime.ObjectText(Runtime.FinishText(Runtime.AppendNumber(
		TextBuilder2, HeroStatsLogic::GetMaxHealth(Runtime, SaveGameLogic::CurrentHero(Runtime)))));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		0,
		Text,
		LayoutRules::StatsPanelDraw4OriginXStep2,
		LayoutRules::StatsPanelDraw4OriginYStep2,
		LayoutRules::StatsPanelDraw4WidthStep2);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinAttributeLabels),
		0,
		0,
		25,
		13,
		0,
		LayoutRules::StatsPanelDrawRegionXStep3,
		LayoutRules::StatsPanelDrawRegionYStep2,
		40);
	const GameValue Mana = HeroStatsLogic::GetMana(Runtime, SaveGameLogic::CurrentHero(Runtime));
	const GameValue ScaleRatio2 = TextLayoutLogic::ScaleRatio(
		Runtime, Mana, HeroStatsLogic::GetMaxMana(Runtime, SaveGameLogic::CurrentHero(Runtime)), 89);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::StatsPanelDrawFillRectangleX,
		LayoutRules::StatsPanelDrawFillRectangleYStep2,
		LayoutRules::StatsPanelDrawFillRectangleWidth,
		LayoutRules::StatsPanelDrawFillRectangleHeightStep2);
	const GameValue ClassImages =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinClassImages);
	const GameValue LabelOffsets = Runtime.Static(Kind::StatsPanel, Shared::StatsPanelLabelOffsets);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.At(ClassImages,
			Runtime.At(LabelOffsets, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)))),
		0,
		0,
		ScaleRatio2,
		6,
		0,
		LayoutRules::StatsPanelDrawRegionXStep2,
		LayoutRules::StatsPanelDrawRegionYStep3,
		36);
	const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder3 =
		Runtime.AppendNumber(TextBuffer2, HeroStatsLogic::ManaUnits(Runtime, SaveGameLogic::CurrentHero(Runtime)));
	const GameValue TextBuilder4 = Runtime.AppendText(TextBuilder3, Runtime.Intern(ResourceNames::Path));
	const GameValue Text2 = Runtime.ObjectText(Runtime.FinishText(Runtime.AppendNumber(
		TextBuilder4, HeroStatsLogic::MaxManaUnits(Runtime, SaveGameLogic::CurrentHero(Runtime)))));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		0,
		Text2,
		LayoutRules::StatsPanelDraw4OriginXStep2,
		LayoutRules::StatsPanelDraw4OriginYStep3,
		LayoutRules::StatsPanelDraw4WidthStep2);
	const GameValue AttributeLabels =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinAttributeLabels);
	const GameValue ValueOffsets = Runtime.Static(Kind::StatsPanel, Shared::StatsPanelValueOffsets);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		AttributeLabels,
		0,
		IntMath::Multiply(
			Runtime.At(ValueOffsets, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime))), 13),
		25,
		13,
		0,
		LayoutRules::StatsPanelDrawRegionXStep3,
		LayoutRules::StatsPanelDrawRegionYStep3,
		40);
	const GameValue CurrentExperience = HeroStatsLogic::CurrentExperience(Runtime);
	const GameValue ScaleRatio3 = TextLayoutLogic::ScaleRatio(Runtime,
		CurrentExperience,
		HeroStatsLogic::GetExperienceThreshold(Runtime, SaveGameLogic::CurrentHero(Runtime)),
		89);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::StatsPanelDrawFillRectangleX,
		LayoutRules::StatsPanelDrawFillRectangleYStep3,
		LayoutRules::StatsPanelDrawFillRectangleWidthStep2,
		LayoutRules::StatsPanelDrawFillRectangleHeightStep3);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.At(Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinClassImages), 4),
		0,
		0,
		ScaleRatio3,
		2,
		0,
		LayoutRules::StatsPanelDrawRegionXStep2,
		LayoutRules::StatsPanelDrawRegionYStep4,
		36);
	const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder5 = Runtime.AppendText(TextBuffer3, Runtime.NumberText(ScaleRatio3));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		0,
		Runtime.FinishText(Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::StatsPanelDrawLabel))),
		LayoutRules::StatsPanelDraw4OriginXStep2,
		LayoutRules::StatsPanelDraw4OriginYStep4,
		LayoutRules::StatsPanelDraw4WidthStep2);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinAttributeLabels),
		0,
		52,
		25,
		13,
		0,
		LayoutRules::StatsPanelDrawRegionXStep3,
		LayoutRules::StatsPanelDrawRegionYStep4,
		40);
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 32);
	InterfaceSkinLogic::Draw5(Runtime,
		Context,
		LayoutRules::StatsPanelDraw5X,
		LayoutRules::StatsPanelDraw5Y,
		Difference,
		LayoutRules::StatsPanelDraw5OriginY);
	InterfaceSkinLogic::Draw13(Runtime,
		Context,
		LayoutRules::StatsPanelDraw13X,
		LayoutRules::StatsPanelDraw13Y,
		Difference,
		LayoutRules::StatsPanelDraw13OriginY);
	GameValue Total = 121;

	if (HeroStatsLogic::GetAttributePoints(Runtime, SaveGameLogic::CurrentHero(Runtime)) > 0)
	{
		GameValue Index = 0;

		while (Index < 4)
		{
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				Runtime.Field(Self, FieldId::StatsPanelOuterBorder),
				0,
				0,
				12,
				12,
				0,
				LayoutRules::StatsPanelDrawRegionXStep4,
				Total,
				3);
			Total = IntMath::Add(Total, 24);
			Index = IntMath::Add(Index, 1);
		}
	}
	else
	{
		GameValue Index = 0;

		while (Index < 4)
		{
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				Runtime.Field(Self, FieldId::StatsPanelOuterBorder),
				12,
				0,
				12,
				12,
				0,
				LayoutRules::StatsPanelDrawRegionXStep4,
				Total,
				3);
			Total = IntMath::Add(Total, 24);
			Index = IntMath::Add(Index, 1);
		}
	}

	const GameValue SelectedAttribute =
		IntMath::Add(121, IntMath::Multiply(Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute), 24));
	InterfaceSkinLogic::Draw12(Runtime,
		Context,
		LayoutRules::StatsPanelDraw12X,
		IntMath::Subtract(SelectedAttribute, 9),
		LayoutRules::StatsPanelDraw12OriginX,
		LayoutRules::StatsPanelDraw12OriginY);
	GameValue Total2 = 120;

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue AbilityLabels = Runtime.Field(Self, FieldId::StatsPanelAbilityLabels);
		DrawingContextLogic::DrawRegion(Runtime,
			Context,
			AbilityLabels,
			0,
			IntMath::Multiply(Index2, 13),
			26,
			13,
			0,
			LayoutRules::StatsPanelDrawRegionXStep5,
			Total2,
			6);
		const GameValue SkillTableEntry =
			HeroStatsLogic::SkillTableEntry(Runtime, SaveGameLogic::CurrentHero(Runtime), Index2);
		const GameValue Index = IntMath::Add(SkillTableEntry, HeroStatsLogic::AttributeValue(Runtime, Index2));
		const GameValue SkillRequirement =
			HeroStatsLogic::GetAttributeAt(Runtime, SaveGameLogic::CurrentHero(Runtime), Index2);
		const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder6 = Runtime.AppendNumber(TextBuffer4, Index);
		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::StatsPanelDraw4X,
			Runtime.ObjectText(Runtime.FinishText(Runtime.AppendNumber(
				Runtime.AppendText(TextBuilder6, Runtime.Intern(GameMessages::SkillPanelDrawLabel3)),
				SkillRequirement))),
			LayoutRules::StatsPanelDraw4OriginXStep3,
			Total2,
			LayoutRules::StatsPanelDraw4WidthStep3);
		Total2 = IntMath::Add(Total2, 24);
	}

	GameValue Total3 = 120;

	for (GameValue Index3 = 0; Index3 < 4; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue AbilityLabels = Runtime.Field(Self, FieldId::StatsPanelAbilityLabels);
		DrawingContextLogic::DrawRegion(Runtime,
			Context,
			AbilityLabels,
			26,
			IntMath::Multiply(Index3, 13),
			26,
			13,
			0,
			LayoutRules::StatsPanelDrawRegionXStep2,
			Total3,
			6);
		const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::StatsPanelDraw4X,
			HeroStatsLogic::FormatStat(Runtime,
				CurrentHero,
				Runtime.At(Runtime.Static(Kind::StatsPanel, Shared::StatsPanelStatOrder), Index3)),
			LayoutRules::StatsPanelDraw4OriginXStep4,
			Total3,
			LayoutRules::StatsPanelDraw4WidthStep3);
		Total3 = IntMath::Add(Total3, 24);
	}

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::StatsPanelInnerBorder),
		LayoutRules::StatsPanelDrawImageX,
		LayoutRules::StatsPanelDrawImageYStep4,
		6);
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::StatsPanelDraw4X,
		Runtime.NumberText(HeroStatsLogic::GetAttributePoints(Runtime, SaveGameLogic::CurrentHero(Runtime))),
		LayoutRules::StatsPanelDraw4OriginXStep3,
		LayoutRules::StatsPanelDraw4OriginYStep5,
		LayoutRules::StatsPanelDraw4WidthStep4);
	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		LayoutRules::StatsPanelDraw6X,
		LayoutRules::StatsPanelDraw6Y,
		IntMath::Subtract(X, LayoutRules::StatsPanelDrawXOffset),
		LayoutRules::StatsPanelDraw6OriginY);

	if (Runtime.Field(Self, FieldId::StatsPanelAttributeNames) == 0)
	{
		Runtime.SetField(Self, FieldId::StatsPanelAttributeNames, Runtime.Array(Kind::ArrayOfObject, 4));

		for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
		{
			const GameValue AttributeNames3 = Runtime.Field(Self, FieldId::StatsPanelAttributeNames);
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassDescriptions);
			const GameValue CurrentClass =
				Runtime.At(Runtime.At(Instance, SaveGameLogic::CurrentClass(Runtime)), Index);
			Runtime.SetAt(AttributeNames3,
				Index,
				TextLayoutLogic::WrapText(
					Runtime, CurrentClass, IntMath::Subtract(X, LayoutRules::StatsPanelDrawXOffsetStep2)));
		}
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue AttributeNames = Runtime.Field(Self, FieldId::StatsPanelAttributeNames);
	const GameValue Count =
		Runtime.Length(Runtime.At(AttributeNames, Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute)));
	GameValue Total4 = IntMath::Add(232,
		IntMath::ShiftRight(
			IntMath::Subtract(52, IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))),
			1));
	GameValue Index4 = 0;

	while (true)
	{
		const GameValue AttributeNames3 = Runtime.Field(Self, FieldId::StatsPanelAttributeNames);

		if (Index4 <
			Runtime.Length(Runtime.At(AttributeNames3, Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute))))
		{
			const GameValue AttributeNames2 = Runtime.Field(Self, FieldId::StatsPanelAttributeNames);
			const GameValue SelectedAttributeEntry = Runtime.At(
				Runtime.At(AttributeNames2, Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute)), Index4);
			DrawingContextLogic::DrawString(
				Runtime, Context, SelectedAttributeEntry, IntMath::ShiftRight(X, 1), Total4, 3);
			Total4 = IntMath::Add(Total4, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
			Index4 = IntMath::Add(Index4, 1);
		}
		else
		{
			break;
		}
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

bool StatsPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute) <= 0)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::StatsPanelSelectedAttribute,
			IntMath::Subtract(Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute), 1));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		if (Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute) >= 3)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::StatsPanelSelectedAttribute,
			IntMath::Add(Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute), 1));
		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		StatsPanelLogic::AllocatePoint(Runtime, Self);
		return true;
	}
	else
	{
		static_cast<void>(HeroPanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void StatsPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::StatsPanel, __FUNCTION__);

	Runtime.SetStatic(
		Kind::StatsPanel, Shared::StatsPanelStatOrder, Runtime.LoadTable(GameTables::StatsPanelStatOrder));
	Runtime.SetStatic(
		Kind::StatsPanel, Shared::StatsPanelLabelOffsets, Runtime.LoadTable(GameTables::StatsPanelLabelOffsets));
	Runtime.SetStatic(
		Kind::StatsPanel, Shared::StatsPanelValueOffsets, Runtime.LoadTable(GameTables::StatsPanelValueOffsets));
}

void StatsPanelLogic::InitializeStatsPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroPanelLogic::InitializeCenteredHeroPanel(Runtime, Self);

	try
	{
		Runtime.SetField(Self,
			FieldId::StatsPanelFaceBackground,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiStatusFaceBackPng)));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImg));
		const GameValue PreviewNames = Runtime.Static(Kind::SlotPanel, Shared::SlotPanelPreviewNames);
		Runtime.SetField(Self,
			FieldId::StatsPanelHeroFace,
			GameLoopLogic::LoadBitmapResource(Runtime,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder, Runtime.At(PreviewNames, SaveGameLogic::CurrentClass(Runtime))))));
		Runtime.SetField(Self,
			FieldId::StatsPanelOuterBorder,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang17Png)));
		Runtime.SetField(Self,
			FieldId::StatsPanelInnerBorder,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang13Png)));
		Runtime.SetField(Self,
			FieldId::StatsPanelAbilityLabels,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiAbilityWordPng)));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return;
	}
}

void StatsPanelLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::OnDetach(Runtime, Self);
	Runtime.SetField(Self, FieldId::StatsPanelFaceBackground, 0);
	Runtime.SetField(Self, FieldId::StatsPanelOuterBorder, 0);
	Runtime.SetField(Self, FieldId::StatsPanelInnerBorder, 0);
	Runtime.SetField(Self, FieldId::StatsPanelAbilityLabels, 0);
}

GameValue StatsPanelLogic::PanelImage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		return GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiSxPng));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return HeroPanelLogic::PanelImage(Runtime, Self);
	}
}

bool StatsPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((PointerX >= 12) && (PointerX <= 76))
	{
		const GameValue ScaledPointerY = Runtime.Divide(IntMath::Subtract(PointerY, 131), 16);

		if ((ScaledPointerY >= 0) && (ScaledPointerY <= 3))
		{
			if (Runtime.Field(Self, FieldId::StatsPanelSelectedAttribute) == ScaledPointerY)
			{
				StatsPanelLogic::AllocatePoint(Runtime, Self);
				return true;
			}

			Runtime.SetField(Self, FieldId::StatsPanelSelectedAttribute, ScaledPointerY);
			return true;
		}
	}

	return HeroPanelLogic::PointerDown(Runtime, Self, PointerX, PointerY);
}
