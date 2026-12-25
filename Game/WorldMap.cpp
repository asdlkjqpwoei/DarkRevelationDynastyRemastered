#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue CampaignLogic::ActorChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CampaignLogic::AddReward(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index2 = 0;
		Index2 < Runtime.Length(Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignRewardTable), Index));
		Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Rewards = Runtime.Field(Self, FieldId::CampaignRewards);
		const GameValue Integer = Runtime.New(Kind::Integer);
		Runtime.BoxInteger(Integer,
			Runtime.At(Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignRewardTable), Index), Index2));
		Runtime.AppendElement(Rewards, Integer);
	}
}

void CampaignLogic::AwardDrops(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool CampaignLogic::CanGrantRewards(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool CampaignLogic::CanUseSkill(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void CampaignLogic::CreateVictoryPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue VictoryPanel = Runtime.New(Kind::VictoryPanel);
	VictoryPanelLogic::InitializeVictoryPanel(Runtime, VictoryPanel, Self);
	SceneLogic::OpenPanel(Runtime, Self, VictoryPanel);
	MovementTargetLogic::CheckRoomExit(Runtime, Self);
}

GameValue CampaignLogic::FinalRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RoomIndices = Runtime.Static(Kind::Campaign, Shared::CampaignRoomIndices);
	return Runtime.At(Runtime.At(RoomIndices, MovementTargetLogic::GetStageIndex(Runtime, Self)), 1);
}

void CampaignLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::Campaign, __FUNCTION__);

	Runtime.SetStatic(Kind::Campaign, Shared::CampaignStageNames, Runtime.LoadTable(GameTables::CampaignStageNames));
	Runtime.SetStatic(
		Kind::Campaign, Shared::CampaignStageOptions, Runtime.LoadTable(GameTables::CampaignStageOptions));
	Runtime.SetStatic(Kind::Campaign, Shared::CampaignMarkerX, Runtime.LoadTable(GameTables::CampaignMarkerX));
	Runtime.SetStatic(Kind::Campaign, Shared::CampaignMarkerY, Runtime.LoadTable(GameTables::CampaignMarkerY));
	Runtime.SetStatic(
		Kind::Campaign, Shared::CampaignDescriptions, Runtime.LoadTable(GameTables::CampaignDescriptions));
	Runtime.SetStatic(Kind::Campaign, Shared::CampaignRoomIndices, Runtime.LoadTable(GameTables::CampaignRoomIndices));
	Runtime.SetStatic(
		Kind::Campaign, Shared::CampaignEffectValues, Runtime.LoadTable(GameTables::CampaignEffectValues));
	Runtime.SetStatic(Kind::Campaign, Shared::CampaignLevelRanges, Runtime.LoadTable(GameTables::CampaignLevelRanges));
	Runtime.SetStatic(
		Kind::Campaign, Shared::CampaignStageVariants, Runtime.LoadTable(GameTables::CampaignStageVariants));
	Runtime.SetStatic(Kind::Campaign, Shared::CampaignRewardTable, Runtime.LoadTable(GameTables::CampaignRewardTable));
}

void CampaignLogic::InitializeCampaign(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MovementTargetLogic::InitializeMovementTarget(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(
		Collection, Runtime.Length(Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignRewardTable), Index)));
	Runtime.SetField(Self, FieldId::CampaignRewards, Collection);
	CampaignLogic::AddReward(Runtime, Self, Index);
	MovementTargetLogic::LoadRoom(Runtime, Self, Index);
}

GameValue CampaignLogic::InitialRoom(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RoomIndices = Runtime.Static(Kind::Campaign, Shared::CampaignRoomIndices);
	return Runtime.At(Runtime.At(RoomIndices, MovementTargetLogic::GetStageIndex(Runtime, Self)), 0);
}

GameValue CampaignLogic::NextEnemyType(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.Field(Self, FieldId::CampaignRewards)) > 0)
	{
		const GameValue Rewards = Runtime.Field(Self, FieldId::CampaignRewards);
		const GameValue RewardEntry = Runtime.At(Rewards,
			TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Runtime.Field(Self, FieldId::CampaignRewards))));
		Runtime.Check(RewardEntry, Kind::Integer);
		static_cast<void>(Runtime.RemoveElement(Runtime.Field(Self, FieldId::CampaignRewards), RewardEntry));
		return Runtime.UnboxByte(RewardEntry);
	}

	return -1;
}

GameValue CampaignLogic::ReadRoomValues(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return GameTextLogic::ReadNumberList(Runtime, IntMath::Add(RoomIndex, 100));
}

GameValue CampaignLogic::RoomParameter(Engine& Runtime, GameValue Self, GameValue ParameterIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants);

	switch (int(Runtime.At(Instance,
		Runtime.Field(MovementTargetLogic::GetRoomsAt(Runtime, Self, ParameterIndex), FieldId::RoomLayoutRoomIndex))))
	{
		case 1:
		{
			return 2;
		}
		case 2:
		{
			return 1;
		}
		default:
		{
			return MovementTargetLogic::RoomParameter(Runtime, Self, ParameterIndex);
		}
	}
}

GameValue CampaignLogic::StageMaximumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LevelRanges = Runtime.Static(Kind::Campaign, Shared::CampaignLevelRanges);
	const GameValue Difficulty = Runtime.At(LevelRanges, SaveGameLogic::GetDifficulty(Runtime));
	return Runtime.At(Runtime.At(Difficulty, MovementTargetLogic::GetStageIndex(Runtime, Self)), 1);
}

GameValue CampaignLogic::StageMinimumLevel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LevelRanges = Runtime.Static(Kind::Campaign, Shared::CampaignLevelRanges);
	const GameValue Difficulty = Runtime.At(LevelRanges, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue StageIndex =
		Runtime.At(Runtime.At(Difficulty, MovementTargetLogic::GetStageIndex(Runtime, Self)), 0);
	const GameValue LevelRanges2 = Runtime.Static(Kind::Campaign, Shared::CampaignLevelRanges);
	const GameValue Difficulty2 = Runtime.At(LevelRanges2, SaveGameLogic::GetDifficulty(Runtime));
	return TextLayoutLogic::RandomInRange(
		Runtime, StageIndex, Runtime.At(Runtime.At(Difficulty2, MovementTargetLogic::GetStageIndex(Runtime, Self)), 1));
}

GameValue CampaignLogic::StageName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageNames = Runtime.Static(Kind::Campaign, Shared::CampaignStageNames);
	return Runtime.At(StageNames, MovementTargetLogic::GetStageIndex(Runtime, Self));
}

GameValue CampaignLogic::StageVariant(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageVariants = Runtime.Static(Kind::Campaign, Shared::CampaignStageVariants);
	const GameValue StageIndex = Runtime.At(StageVariants, MovementTargetLogic::GetStageIndex(Runtime, Self));
	const GameValue StageVariants2 = Runtime.Static(Kind::Campaign, Shared::CampaignStageVariants);
	return Runtime.At(StageIndex,
		TextLayoutLogic::RandomBelow(
			Runtime, Runtime.Length(Runtime.At(StageVariants2, MovementTargetLogic::GetStageIndex(Runtime, Self)))));
}

void CombatEntryLogic::InitializeCombatEntry(
	Engine& Runtime, GameValue Self, GameValue Item, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::CombatEntryItem, Item);
	Runtime.SetField(Self, FieldId::CombatEntryStageIndex, StageIndex);
	Runtime.SetField(Self, FieldId::CombatEntryRoomIndex, RoomIndex);
}

void CombatStateLogic::InitializeCombatState(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue StateIndex, GameValue StageIndex, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::CombatStateStateIndex, StateIndex);

	if (StageIndex < 8)
	{
		StageIndex = 8;
	}

	if (RoomIndex < 188)
	{
		RoomIndex = 188;
	}

	if (StageIndex > IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Combat), 8))
	{
		StageIndex = IntMath::Subtract(Behavior::CombatMapWidth(Runtime, Combat), 8);
	}

	if (RoomIndex > 284)
	{
		RoomIndex = 284;
	}

	Runtime.SetField(Self, FieldId::CombatStateStageIndex, StageIndex);
	Runtime.SetField(Self, FieldId::CombatStateRoomIndex, RoomIndex);
}

GameValue MapLayerLogic::CreateBounds(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	BoundsLogic::InitializeBoundsDefaults(Runtime, Bounds);

	const int CollisionType =
		int(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MapLayerCollisionMap), Index2), Index));

	if (CollisionType == 1 || CollisionType == 6 || CollisionType == 7 || CollisionType == 8 || CollisionType == 9)
	{
		Runtime.SetField(
			Bounds, FieldId::BoundsX, IntMath::Multiply(Index, Runtime.Field(Self, FieldId::MapLayerWidth)));
		Runtime.SetField(
			Bounds, FieldId::BoundsY, IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight)));
		Runtime.SetField(Bounds, FieldId::BoundsWidth, Runtime.Field(Self, FieldId::MapLayerWidth));
		Runtime.SetField(Bounds, FieldId::BoundsHeight, Runtime.Field(Self, FieldId::MapLayerHeight));
	}
	else
	{
		switch (CollisionType)
		{
			case 2:
			{
				Runtime.SetField(
					Bounds, FieldId::BoundsX, IntMath::Multiply(Index, Runtime.Field(Self, FieldId::MapLayerWidth)));
				Runtime.SetField(
					Bounds, FieldId::BoundsY, IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight)));
				Runtime.SetField(Bounds, FieldId::BoundsWidth, Runtime.Field(Self, FieldId::MapLayerWidth));
				Runtime.SetField(Bounds,
					FieldId::BoundsHeight,
					IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerHeight), 1));
				break;
			}
			case 3:
			{
				Runtime.SetField(
					Bounds, FieldId::BoundsX, IntMath::Multiply(Index, Runtime.Field(Self, FieldId::MapLayerWidth)));
				const GameValue ScaledIndex = IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight));
				Runtime.SetField(Bounds,
					FieldId::BoundsY,
					IntMath::Add(ScaledIndex, IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerHeight), 1)));
				Runtime.SetField(Bounds, FieldId::BoundsWidth, Runtime.Field(Self, FieldId::MapLayerWidth));
				Runtime.SetField(Bounds,
					FieldId::BoundsHeight,
					IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerHeight), 1));
				break;
			}
			case 4:
			{
				Runtime.SetField(
					Bounds, FieldId::BoundsX, IntMath::Multiply(Index, Runtime.Field(Self, FieldId::MapLayerWidth)));
				Runtime.SetField(
					Bounds, FieldId::BoundsY, IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight)));
				Runtime.SetField(
					Bounds, FieldId::BoundsWidth, IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerWidth), 1));
				Runtime.SetField(Bounds, FieldId::BoundsHeight, Runtime.Field(Self, FieldId::MapLayerHeight));
				break;
			}
			case 5:
			{
				const GameValue ScaledIndex = IntMath::Multiply(Index, Runtime.Field(Self, FieldId::MapLayerWidth));
				Runtime.SetField(Bounds,
					FieldId::BoundsX,
					IntMath::Add(ScaledIndex, IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerWidth), 1)));
				Runtime.SetField(
					Bounds, FieldId::BoundsY, IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight)));
				Runtime.SetField(
					Bounds, FieldId::BoundsWidth, IntMath::ShiftRight(Runtime.Field(Self, FieldId::MapLayerWidth), 1));
				Runtime.SetField(Bounds, FieldId::BoundsHeight, Runtime.Field(Self, FieldId::MapLayerHeight));
				break;
			}
			default:
			{
				break;
			}
		}
	}

	return Bounds;
}

void MapLayerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::MapLayerTileRows) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MapLayerLayerImages) == 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	const GameValue Width = RangeMathLogic::GetWidth(Runtime, RangeMath);
	const GameValue Height = RangeMathLogic::GetHeight(Runtime, RangeMath);

	if (Width <= 0)
	{
		return;
	}

	if (Height <= 0)
	{
		return;
	}

	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime, Context, 0, 0, Width, Height);

	Scope.RecordMap(Self, Context, RangeMath, false);
	const GameValue TileRows = IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::MapLayerTileRows)), 1);
	GameValue Matches = 0;

	if (Runtime.Field(Self, FieldId::MapLayerBackBuffer) == 0 ||
		Width != Runtime.Field(Self, FieldId::MapLayerScrollX) ||
		Height != Runtime.Field(Self, FieldId::MapLayerScrollY))
	{
		Matches = 1;
	}

	if (Matches != 0)
	{
		Runtime.SetField(Self, FieldId::MapLayerScrollX, Width);
		Runtime.SetField(Self, FieldId::MapLayerScrollY, Height);
		const GameValue AdjustedWidth = IntMath::Subtract(
			IntMath::Add(Width, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::MapLayerWidth), 1)), 1);
		const GameValue ScaledAdjustedIntC = Runtime.Divide(AdjustedWidth, Runtime.Field(Self, FieldId::MapLayerWidth));
		Runtime.SetField(Self,
			FieldId::MapLayerTileOriginX,
			IntMath::Multiply(ScaledAdjustedIntC, Runtime.Field(Self, FieldId::MapLayerWidth)));
		const GameValue AdjustedHeight = IntMath::Subtract(
			IntMath::Add(Height, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::MapLayerHeight), 1)), 1);
		const GameValue ScaledAdjustedIntD =
			Runtime.Divide(AdjustedHeight, Runtime.Field(Self, FieldId::MapLayerHeight));
		Runtime.SetField(Self,
			FieldId::MapLayerTileOriginY,
			IntMath::Multiply(ScaledAdjustedIntD, Runtime.Field(Self, FieldId::MapLayerHeight)));
		Runtime.SetField(Self, FieldId::MapLayerBackBuffer, 0);
		Runtime.SetField(Self, FieldId::MapLayerBufferGraphics, 0);
		const GameValue TileOriginX = Runtime.Field(Self, FieldId::MapLayerTileOriginX);
		Runtime.SetField(Self,
			FieldId::MapLayerBackBuffer,
			Runtime.CreateBitmap(TileOriginX, Runtime.Field(Self, FieldId::MapLayerTileOriginY)));
		Runtime.SetField(Self,
			FieldId::MapLayerBufferGraphics,
			Runtime.BitmapContext(Runtime.Field(Self, FieldId::MapLayerBackBuffer)));
		Runtime.SetField(Self, FieldId::MapLayerBuffered, 1);
		Runtime.SetField(Self, FieldId::MapLayerViewX, 0);
		Runtime.SetField(Self, FieldId::MapLayerViewY, 0);
		Runtime.SetField(Self, FieldId::MapLayerViewWidth, 0);
		Runtime.SetField(Self, FieldId::MapLayerViewHeight, 0);
		const GameValue BufferGraphics = Runtime.Field(Self, FieldId::MapLayerBufferGraphics);
		const GameValue TileOriginX2 = Runtime.Field(Self, FieldId::MapLayerTileOriginX);
		Runtime.SetClip(BufferGraphics, 0, 0, TileOriginX2, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
		Runtime.SetBrushColor(Runtime.Field(Self, FieldId::MapLayerBufferGraphics), RenderColors::Black);
		const GameValue BufferGraphics2 = Runtime.Field(Self, FieldId::MapLayerBufferGraphics);
		const GameValue TileOriginX3 = Runtime.Field(Self, FieldId::MapLayerTileOriginX);
		Runtime.FillRectangle(BufferGraphics2, 0, 0, TileOriginX3, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
	}

	const GameValue ClipX = DrawingContextLogic::ClipX(Runtime, Context);
	const GameValue ClipY = DrawingContextLogic::ClipY(Runtime, Context);
	const GameValue ClipWidth = DrawingContextLogic::ClipWidth(Runtime, Context);
	const GameValue ClipHeight = DrawingContextLogic::ClipHeight(Runtime, Context);
	const GameValue Width2 = Runtime.Divide(X, Runtime.Field(Self, FieldId::MapLayerWidth));
	const GameValue Height2 = Runtime.Divide(Y, Runtime.Field(Self, FieldId::MapLayerHeight));
	const GameValue AdjustedWidth2 = IntMath::Add(X, Width);
	const GameValue ScaledAdjustedIntA = Runtime.Divide(AdjustedWidth2, Runtime.Field(Self, FieldId::MapLayerWidth));
	const GameValue AdjustedHeight2 = IntMath::Add(Y, Height);
	const GameValue ScaledAdjustedIntB = Runtime.Divide(AdjustedHeight2, Runtime.Field(Self, FieldId::MapLayerHeight));

	if (Runtime.Field(Self, FieldId::MapLayerBuffered) != 0)
	{
		Runtime.SetField(Self, FieldId::MapLayerBuffered, 0);
		MapLayerLogic::DrawTiles(Runtime, Self, 0, TileRows, Width2, Height2, ScaledAdjustedIntA, ScaledAdjustedIntB);
		Runtime.SetField(Self, FieldId::MapLayerViewX, Width2);
		Runtime.SetField(Self, FieldId::MapLayerViewY, Height2);
		Runtime.SetField(Self, FieldId::MapLayerViewWidth, ScaledAdjustedIntA);
		Runtime.SetField(Self, FieldId::MapLayerViewHeight, ScaledAdjustedIntB);
	}
	else
	{
		if (Runtime.Field(Self, FieldId::MapLayerViewX) != Width2 ||
			Runtime.Field(Self, FieldId::MapLayerViewWidth) != ScaledAdjustedIntA)
		{
			GameValue DrawPart = 0;
			GameValue Amount = 0;

			if (Runtime.Field(Self, FieldId::MapLayerViewX) >= Width2 &&
				Runtime.Field(Self, FieldId::MapLayerViewWidth) >= ScaledAdjustedIntA)
			{
				DrawPart = Width2;
				Amount = IntMath::Subtract(Runtime.Field(Self, FieldId::MapLayerViewX), 1);
			}
			else
			{
				DrawPart = IntMath::Add(Runtime.Field(Self, FieldId::MapLayerViewWidth), 1);
				Amount = ScaledAdjustedIntA;
			}

			MapLayerLogic::DrawTiles(Runtime, Self, 0, TileRows, DrawPart, Height2, Amount, ScaledAdjustedIntB);
			Runtime.SetField(Self, FieldId::MapLayerViewX, Width2);
			Runtime.SetField(Self, FieldId::MapLayerViewWidth, ScaledAdjustedIntA);
		}

		if (Runtime.Field(Self, FieldId::MapLayerViewY) != Height2 ||
			Runtime.Field(Self, FieldId::MapLayerViewHeight) != ScaledAdjustedIntB)
		{
			GameValue DrawPart2 = 0;
			GameValue Amount2 = 0;

			if (Runtime.Field(Self, FieldId::MapLayerViewY) >= Height2 &&
				Runtime.Field(Self, FieldId::MapLayerViewHeight) >= ScaledAdjustedIntB)
			{
				DrawPart2 = Height2;
				Amount2 = IntMath::Subtract(Runtime.Field(Self, FieldId::MapLayerViewY), 1);
			}
			else
			{
				DrawPart2 = IntMath::Add(Runtime.Field(Self, FieldId::MapLayerViewHeight), 1);
				Amount2 = ScaledAdjustedIntB;
			}

			MapLayerLogic::DrawTiles(Runtime, Self, 0, TileRows, Width2, DrawPart2, ScaledAdjustedIntA, Amount2);
			Runtime.SetField(Self, FieldId::MapLayerViewY, Height2);
			Runtime.SetField(Self, FieldId::MapLayerViewHeight, ScaledAdjustedIntB);
		}
	}

	const GameValue Remainder = Runtime.Remainder(X, Runtime.Field(Self, FieldId::MapLayerTileOriginX));
	const GameValue Remainder2 = Runtime.Remainder(Y, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
	const GameValue AdjustedWidth3 = IntMath::Add(X, Width);
	const GameValue Remainder3 = Runtime.Remainder(AdjustedWidth3, Runtime.Field(Self, FieldId::MapLayerTileOriginX));
	const GameValue AdjustedHeight3 = IntMath::Add(Y, Height);
	const GameValue Remainder4 = Runtime.Remainder(AdjustedHeight3, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
	DrawingContextLogic::SetClip(Runtime, Context, 0, 0, Width, Height);

	if (Remainder3 > Remainder)
	{
		if (Remainder4 > Remainder2)
		{
			MapLayerLogic::Draw3(Runtime, Self, Context, Remainder, Remainder2, Width, Height, 0, 0);
		}
		else
		{
			MapLayerLogic::Draw3(
				Runtime, Self, Context, Remainder, Remainder2, Width, IntMath::Subtract(Height, Remainder4), 0, 0);
			MapLayerLogic::Draw3(
				Runtime, Self, Context, Remainder, 0, Width, Remainder4, 0, IntMath::Subtract(Height, Remainder4));
		}
	}
	else
	{
		if (Remainder4 > Remainder2)
		{
			MapLayerLogic::Draw3(
				Runtime, Self, Context, Remainder, Remainder2, IntMath::Subtract(Width, Remainder3), Height, 0, 0);
			MapLayerLogic::Draw3(
				Runtime, Self, Context, 0, Remainder2, Remainder3, Height, IntMath::Subtract(Width, Remainder3), 0);
		}
		else
		{
			const GameValue AdjustedWidth = IntMath::Subtract(Width, Remainder3);
			MapLayerLogic::Draw3(Runtime,
				Self,
				Context,
				Remainder,
				Remainder2,
				AdjustedWidth,
				IntMath::Subtract(Height, Remainder4),
				0,
				0);
			const GameValue AdjustedWidth4 = IntMath::Subtract(Width, Remainder3);
			MapLayerLogic::Draw3(Runtime,
				Self,
				Context,
				Remainder,
				0,
				AdjustedWidth4,
				Remainder4,
				0,
				IntMath::Subtract(Height, Remainder4));
			const GameValue AdjustedHeight = IntMath::Subtract(Height, Remainder4);
			MapLayerLogic::Draw3(Runtime,
				Self,
				Context,
				0,
				Remainder2,
				Remainder3,
				AdjustedHeight,
				IntMath::Subtract(Width, Remainder3),
				0);
			const GameValue AdjustedWidth5 = IntMath::Subtract(Width, Remainder3);
			MapLayerLogic::Draw3(Runtime,
				Self,
				Context,
				0,
				0,
				Remainder3,
				Remainder4,
				AdjustedWidth5,
				IntMath::Subtract(Height, Remainder4));
		}
	}

	DrawingContextLogic::SetClip(Runtime, Context, ClipX, ClipY, ClipWidth, ClipHeight);
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

void MapLayerLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::MapLayerClipping) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MapLayerTileRows) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MapLayerLayerImages) == 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	const GameValue Width3 = RangeMathLogic::GetWidth(Runtime, RangeMath);
	const GameValue Height = RangeMathLogic::GetHeight(Runtime, RangeMath);

	if (Width3 <= 0)
	{
		return;
	}

	if (Height <= 0)
	{
		return;
	}

	Scope.RecordMap(Self, Context, RangeMath, true);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	const GameValue Height3 = Runtime.Divide(Y, Runtime.Field(Self, FieldId::MapLayerHeight));
	const GameValue Width4 = Runtime.Divide(X, Runtime.Field(Self, FieldId::MapLayerWidth));
	const GameValue AdjustedScaledIntB =
		IntMath::Add(Height3, Runtime.Divide(Height, Runtime.Field(Self, FieldId::MapLayerHeight)));
	const GameValue AdjustedScaledIntA =
		IntMath::Add(Width4, Runtime.Divide(Width3, Runtime.Field(Self, FieldId::MapLayerWidth)));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::MapLayerTileRows));
		Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::MapLayerVisibleLayers), Index) != 0)
		{
			for (GameValue Index2 = Height3; Index2 <= AdjustedScaledIntB; Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue AdjustedIndex =
					IntMath::Subtract(IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerHeight)), Y);

				if (Index2 < Runtime.Field(Self, FieldId::MapLayerTileHeight))
				{
					GameValue Index3 = Width4;

					while (Index3 <= AdjustedScaledIntA)
					{
						const GameValue AdjustedIndex2 = IntMath::Subtract(
							IntMath::Multiply(Index3, Runtime.Field(Self, FieldId::MapLayerWidth)), X);

						if (Index3 >= Runtime.Field(Self, FieldId::MapLayerTileWidth))
						{
							break;
						}
						else
						{
							const GameValue TileRowEntry =
								Runtime.At(Runtime.Field(Self, FieldId::MapLayerTileRows), Index);
							const GameValue TileWidthEntry = Runtime.At(TileRowEntry,
								IntMath::Add(IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerTileWidth)),
									Index3));

							if (TileWidthEntry >= 0)
							{
								const GameValue ByteValue =
									int8_t(IntMath::ShiftRight(IntMath::And(TileWidthEntry, 61440), 12));
								const GameValue ShortValue = int16_t(IntMath::And(TileWidthEntry, 4095));
								const GameValue ImageWidth = Runtime.BitmapWidth(
									Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index));
								const GameValue ScaledImageWidth =
									Runtime.Divide(ImageWidth, Runtime.Field(Self, FieldId::MapLayerWidth));
								const GameValue Remainder = Runtime.Remainder(ShortValue, ScaledImageWidth);
								const GameValue ScaledRemainder =
									IntMath::Multiply(Remainder, Runtime.Field(Self, FieldId::MapLayerWidth));
								const GameValue ScaledShortValue = Runtime.Divide(ShortValue, ScaledImageWidth);
								const GameValue Height2 =
									IntMath::Multiply(ScaledShortValue, Runtime.Field(Self, FieldId::MapLayerHeight));
								const GameValue Width = Runtime.Field(Self, FieldId::MapLayerWidth);
								DrawingContextLogic::SetClip(Runtime,
									Context,
									AdjustedIndex2,
									AdjustedIndex,
									Width,
									Runtime.Field(Self, FieldId::MapLayerHeight));

								if (ByteValue == 0)
								{
									const GameValue LayerImageEntry =
										Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index);
									const GameValue AdjustedIndex3 = IntMath::Subtract(AdjustedIndex2, ScaledRemainder);
									DrawingContextLogic::DrawImage(Runtime,
										Context,
										LayerImageEntry,
										AdjustedIndex3,
										IntMath::Subtract(AdjustedIndex, Height2),
										20);
								}
								else
								{
									const GameValue LayerImageEntry =
										Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index);
									const GameValue Width2 = Runtime.Field(Self, FieldId::MapLayerWidth);
									DrawingContextLogic::DrawRegion(Runtime,
										Context,
										LayerImageEntry,
										ScaledRemainder,
										Height2,
										Width2,
										Runtime.Field(Self, FieldId::MapLayerHeight),
										ByteValue,
										AdjustedIndex2,
										AdjustedIndex,
										20);
								}
							}

							Index3 = IntMath::Add(Index3, 1);
						}
					}
				}
			}
		}
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

void MapLayerLogic::Draw3(Engine& Runtime,
	GameValue Self,
	GameValue Context,
	GameValue X,
	GameValue Y,
	GameValue OriginX,
	GameValue OriginY,
	GameValue Width,
	GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetClip(Runtime.Field(Self, FieldId::MapLayerBufferGraphics), Width, Height, OriginX, OriginY);
	const GameValue BackBuffer = Runtime.Field(Self, FieldId::MapLayerBackBuffer);
	const GameValue AdjustedWidth = IntMath::Subtract(Width, X);
	DrawingContextLogic::DrawImage(Runtime, Context, BackBuffer, AdjustedWidth, IntMath::Subtract(Height, Y), 0);
}

void MapLayerLogic::DrawTiles(Engine& Runtime,
	GameValue Self,
	GameValue OriginX,
	GameValue OriginY,
	GameValue InClipX,
	GameValue InClipY,
	GameValue InWidth,
	GameValue InHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = Runtime.Field(Self, FieldId::MapLayerWidth);
	const GameValue Height = Runtime.Field(Self, FieldId::MapLayerHeight);
	const GameValue ClipX = Runtime.ClipX(Runtime.Field(Self, FieldId::MapLayerBufferGraphics));
	const GameValue ClipY = Runtime.ClipY(Runtime.Field(Self, FieldId::MapLayerBufferGraphics));
	const GameValue ClipWidth = Runtime.ClipWidth(Runtime.Field(Self, FieldId::MapLayerBufferGraphics));
	const GameValue ClipHeight = Runtime.ClipHeight(Runtime.Field(Self, FieldId::MapLayerBufferGraphics));
	const GameValue ScaledInClipX = IntMath::Multiply(InClipX, Width);
	const GameValue Remainder = Runtime.Remainder(ScaledInClipX, Runtime.Field(Self, FieldId::MapLayerTileOriginX));

	for (GameValue Index = OriginX; Index <= OriginY; Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::MapLayerVisibleLayers), Index) == 0)
		{
			for (GameValue Index2 = InClipY; Index2 <= InHeight; Index2 = IntMath::Add(Index2, 1))
			{
				if (Index2 < Runtime.Field(Self, FieldId::MapLayerTileHeight))
				{
					GameValue Remainder3 = Remainder;
					const GameValue ScaledIndex = IntMath::Multiply(Index2, Width);
					const GameValue Remainder2 =
						Runtime.Remainder(ScaledIndex, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
					GameValue Remainder22 = Remainder2;

					if (Remainder2 >= Runtime.Field(Self, FieldId::MapLayerTileOriginY))
					{
						Remainder22 = IntMath::Subtract(Remainder2, Runtime.Field(Self, FieldId::MapLayerTileOriginY));
					}

					for (GameValue Index3 = InClipX; Index3 <= InWidth; Index3 = IntMath::Add(Index3, 1))
					{
						if (Index3 < Runtime.Field(Self, FieldId::MapLayerTileWidth))
						{
							const GameValue TileRowEntry =
								Runtime.At(Runtime.Field(Self, FieldId::MapLayerTileRows), Index);
							const GameValue TileWidthEntry = Runtime.At(TileRowEntry,
								IntMath::Add(IntMath::Multiply(Index2, Runtime.Field(Self, FieldId::MapLayerTileWidth)),
									Index3));

							if (TileWidthEntry == -1)
							{
								if (Index == 0)
								{
									Runtime.SetClip(Runtime.Field(Self, FieldId::MapLayerBufferGraphics),
										Remainder3,
										Remainder22,
										Width,
										Height);
									Runtime.SetBrushColor(
										Runtime.Field(Self, FieldId::MapLayerBufferGraphics), RenderColors::Black);
									Runtime.FillRectangle(Runtime.Field(Self, FieldId::MapLayerBufferGraphics),
										Remainder3,
										Remainder22,
										Width,
										Height);
								}
							}
							else
							{
								const GameValue ByteValue =
									int8_t(IntMath::ShiftRight(IntMath::And(TileWidthEntry, 61440), 12));
								const GameValue ShortValue = int16_t(IntMath::And(TileWidthEntry, 4095));
								const GameValue ScaledIndex2 = Runtime.Divide(
									Runtime.BitmapWidth(
										Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index)),
									Width);
								const GameValue ScaledShortValue =
									IntMath::Multiply(Runtime.Remainder(ShortValue, ScaledIndex2), Width);
								const GameValue ScaledShortValue2 =
									IntMath::Multiply(Runtime.Divide(ShortValue, ScaledIndex2), Height);
								Runtime.SetClip(Runtime.Field(Self, FieldId::MapLayerBufferGraphics),
									Remainder3,
									Remainder22,
									Width,
									Height);

								if (Index == 0)
								{
									Runtime.SetBrushColor(
										Runtime.Field(Self, FieldId::MapLayerBufferGraphics), RenderColors::Black);
									Runtime.FillRectangle(Runtime.Field(Self, FieldId::MapLayerBufferGraphics),
										Remainder3,
										Remainder22,
										Width,
										Height);
								}

								if (ByteValue == 0)
								{
									const GameValue GraphicsN = Runtime.Field(Self, FieldId::MapLayerBufferGraphics);
									const GameValue LayerImageEntry =
										Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index);
									const GameValue AdjustedSelectedValue =
										IntMath::Subtract(Remainder3, ScaledShortValue);
									Runtime.DrawImage(GraphicsN,
										LayerImageEntry,
										AdjustedSelectedValue,
										IntMath::Subtract(Remainder22, ScaledShortValue2),
										20);
								}
								else
								{
									const GameValue GraphicsN = Runtime.Field(Self, FieldId::MapLayerBufferGraphics);
									Runtime.DrawRegion(GraphicsN,
										Runtime.At(Runtime.Field(Self, FieldId::MapLayerLayerImages), Index),
										ScaledShortValue,
										ScaledShortValue2,
										Width,
										Height,
										ByteValue,
										Remainder3,
										Remainder22,
										20);
								}
							}

							const GameValue AdjustedSelectedValue2 = IntMath::Add(Remainder3, Width);
							Remainder3 = AdjustedSelectedValue2;

							if (AdjustedSelectedValue2 >= Runtime.Field(Self, FieldId::MapLayerTileOriginX))
							{
								Remainder3 = IntMath::Subtract(
									AdjustedSelectedValue2, Runtime.Field(Self, FieldId::MapLayerTileOriginX));
							}
						}
					}
				}
			}
		}
	}

	Runtime.SetClip(Runtime.Field(Self, FieldId::MapLayerBufferGraphics), ClipX, ClipY, ClipWidth, ClipHeight);
}

void MapLayerLogic::InitializeMapLayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	WorldObjectLogic::InitializeWorldObject(Runtime, Self);
	Runtime.SetField(Self, FieldId::MapLayerBuffered, 1);
}

GameValue MapLayerLogic::LoadMapLayerResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::MapLayer, __FUNCTION__);

	const GameValue MapLayer = Runtime.New(Kind::MapLayer);
	MapLayerLogic::InitializeMapLayer(Runtime, MapLayer);
	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(InputStream, Runtime.OpenResource(Runtime.New(Kind::Class), Path));

	try
	{
		Runtime.SetField(MapLayer, FieldId::MapLayerWidth, Runtime.ReadShort(InputStream));
		Runtime.SetField(MapLayer, FieldId::MapLayerHeight, Runtime.ReadShort(InputStream));
		Runtime.SetField(MapLayer, FieldId::MapLayerTileWidth, Runtime.ReadShort(InputStream));
		Runtime.SetField(MapLayer, FieldId::MapLayerTileHeight, Runtime.ReadShort(InputStream));
		const GameValue DecodedByte = Runtime.ReadByte(InputStream);
		const GameValue TileWidth = Runtime.Field(MapLayer, FieldId::MapLayerTileWidth);
		const GameValue ScaledTileWidth =
			IntMath::Multiply(TileWidth, Runtime.Field(MapLayer, FieldId::MapLayerTileHeight));
		Runtime.SetField(
			MapLayer, FieldId::MapLayerTileRows, Runtime.Matrix(Kind::ArrayOfShort, {DecodedByte, ScaledTileWidth}));
		Runtime.SetField(MapLayer, FieldId::MapLayerImagePaths, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
		Runtime.SetField(MapLayer, FieldId::MapLayerVisibleLayers, Runtime.Array(Kind::ArrayOfBool, DecodedByte));

		for (GameValue Index = 0; Index < DecodedByte; Index = IntMath::Add(Index, 1))
		{
			const GameValue ImagePaths = Runtime.Field(MapLayer, FieldId::MapLayerImagePaths);
			Runtime.SetAt(ImagePaths, Index, Runtime.ReadModifiedUtf(InputStream));
			const GameValue VisibleLayers = Runtime.Field(MapLayer, FieldId::MapLayerVisibleLayers);
			Runtime.SetAt(VisibleLayers, Index, int8_t(Runtime.ReadBoolean(InputStream)));

			if (Runtime.At(Runtime.Field(MapLayer, FieldId::MapLayerVisibleLayers), Index) != 0)
			{
				Runtime.SetField(MapLayer, FieldId::MapLayerClipping, 1);
			}

			GameValue Index2 = 0;

			for (GameValue Index3 = 0; Index3 < Runtime.Field(MapLayer, FieldId::MapLayerTileHeight);
				Index3 = IntMath::Add(Index3, 1))
			{
				for (GameValue Index4 = 0; Index4 < Runtime.Field(MapLayer, FieldId::MapLayerTileWidth);
					Index4 = IntMath::Add(Index4, 1))
				{
					const GameValue TileRowEntry =
						Runtime.At(Runtime.Field(MapLayer, FieldId::MapLayerTileRows), Index);
					Runtime.SetAt(TileRowEntry, Index2, int16_t(Runtime.ReadShort(InputStream)));
					Index2 = IntMath::Add(Index2, 1);
				}
			}
		}

		GameValue Index5 = 0;
		GameValue Index6 = 0;
		GameValue Index7 = 0;
		Runtime.SetField(MapLayer, FieldId::MapLayerLayerWidths, Runtime.Array(Kind::ArrayOfShort, ScaledTileWidth));
		Runtime.SetField(MapLayer, FieldId::MapLayerLayerHeights, Runtime.Array(Kind::ArrayOfShort, ScaledTileWidth));
		const GameValue TileHeight = Runtime.Field(MapLayer, FieldId::MapLayerTileHeight);
		Runtime.SetField(MapLayer,
			FieldId::MapLayerCollisionMap,
			Runtime.Matrix(Kind::ArrayOfByte, {TileHeight, Runtime.Field(MapLayer, FieldId::MapLayerTileWidth)}));

		for (GameValue Index8 = 0; Index8 < Runtime.Field(MapLayer, FieldId::MapLayerTileHeight);
			Index8 = IntMath::Add(Index8, 1))
		{
			for (GameValue Index2 = 0; Index2 < Runtime.Field(MapLayer, FieldId::MapLayerTileWidth);
				Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue CollisionMapEntry =
					Runtime.At(Runtime.Field(MapLayer, FieldId::MapLayerCollisionMap), Index8);
				Runtime.SetAt(CollisionMapEntry, Index2, int8_t(Runtime.ReadByte(InputStream)));
				Runtime.SetAt(Runtime.Field(MapLayer, FieldId::MapLayerLayerWidths), Index5, int16_t(Index6));
				Runtime.SetAt(Runtime.Field(MapLayer, FieldId::MapLayerLayerHeights), Index5, int16_t(Index7));
				Index6 = int16_t(IntMath::Add(Index6, Runtime.Field(MapLayer, FieldId::MapLayerWidth)));
				Index5 = IntMath::Add(Index5, 1);
			}

			Index6 = 0;
			Index7 = int16_t(IntMath::Add(Index7, Runtime.Field(MapLayer, FieldId::MapLayerHeight)));
		}

		return MapLayer;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return MapLayer;
	}
}

void MapLayerLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::MapLayerTileRows));
	Runtime.SetField(Self, FieldId::MapLayerLayerImages, Runtime.Array(Kind::ArrayOfObject, Count));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::MapLayerLayerImages));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue LayerImages = Runtime.Field(Self, FieldId::MapLayerLayerImages);
		Runtime.SetAt(LayerImages,
			RowIndex,
			ResourceCacheLogic::LoadImageResource(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::MapLayerImagePaths), RowIndex)));
	}
}

void MapLayerLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MapLayerBackBuffer, 0);
	Runtime.SetField(Self, FieldId::MapLayerBufferGraphics, 0);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::MapLayerLayerImages));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		ResourceCacheLogic::Evict(Runtime, Runtime.At(Runtime.Field(Self, FieldId::MapLayerImagePaths), RowIndex));
		Runtime.SetAt(Runtime.Field(Self, FieldId::MapLayerLayerImages), RowIndex, 0);
	}

	Runtime.SetField(Self, FieldId::MapLayerLayerImages, 0);
	Runtime.SetField(Self, FieldId::MapLayerCollisionMap, 0);

	for (GameValue RowIndex2 = 0; RowIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::MapLayerImagePaths));
		RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::MapLayerImagePaths), RowIndex2, 0);
	}

	Runtime.SetField(Self, FieldId::MapLayerImagePaths, 0);
	Runtime.SetField(Self, FieldId::MapLayerTileRows, 0);
	Runtime.SetField(Self, FieldId::MapLayerVisibleLayers, 0);
	Runtime.SetField(Self, FieldId::MapLayerLayerWidths, 0);
	Runtime.SetField(Self, FieldId::MapLayerLayerHeights, 0);
}

GameValue MapLayerLogic::PixelHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Height = Runtime.Field(Self, FieldId::MapLayerHeight);
	return IntMath::Multiply(Height, Runtime.Field(Self, FieldId::MapLayerTileHeight));
}

GameValue MapLayerLogic::PixelWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = Runtime.Field(Self, FieldId::MapLayerWidth);
	return IntMath::Multiply(Width, Runtime.Field(Self, FieldId::MapLayerTileWidth));
}

GameValue MapLayerLogic::QueryTile(Engine& Runtime,
	GameValue Self,
	GameValue TileX,
	GameValue TileY,
	GameValue Width,
	GameValue Height,
	GameValue OffsetX,
	GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;
	GameValue Total = 0;

	switch (int(OffsetY))
	{
		case 0:
		{
			Index = IntMath::Add(TileX, OffsetX);
			Total = TileX;

			if (Index > IntMath::Subtract(MapLayerLogic::PixelWidth(Runtime, Self), Width))
			{
				Index = IntMath::Subtract(MapLayerLogic::PixelWidth(Runtime, Self), Width);
			}

			if (TileX > IntMath::Subtract(MapLayerLogic::PixelWidth(Runtime, Self), Width))
			{
				Total = IntMath::Subtract(MapLayerLogic::PixelWidth(Runtime, Self), Width);
			}

			break;
		}
		case 1:
		{
			Index = IntMath::Add(TileY, OffsetX);
			Total = TileY;

			if (Index > IntMath::Subtract(MapLayerLogic::PixelHeight(Runtime, Self), Height))
			{
				Index = IntMath::Subtract(MapLayerLogic::PixelHeight(Runtime, Self), Height);
			}

			if (TileY > IntMath::Subtract(MapLayerLogic::PixelHeight(Runtime, Self), Height))
			{
				Total = IntMath::Subtract(MapLayerLogic::PixelHeight(Runtime, Self), Height);
			}

			break;
		}
		case 2:
		{
			Index = IntMath::Subtract(TileX, OffsetX);
			Total = TileX;

			if (Index < 0)
			{
				Index = 0;
			}

			if (TileX < 0)
			{
				Total = 0;
			}

			break;
		}
		case 3:
		{
			Index = IntMath::Subtract(TileY, OffsetX);
			Total = TileY;

			if (Index < 0)
			{
				Index = 0;
			}

			if (TileY < 0)
			{
				Total = 0;
			}

			break;
		}
		default:
		{
			break;
		}
	}

	while (Index != Total)
	{
		switch (int(OffsetY))
		{
			case 0:
			{
				Total = TextLayoutLogic::Minimum(
					Runtime, IntMath::Add(Total, Runtime.Field(Self, FieldId::MapLayerWidth)), Index);
				GameValue Index2 = Runtime.Divide(TileY, Runtime.Field(Self, FieldId::MapLayerHeight));
				const GameValue AdjustedTileY = IntMath::Subtract(IntMath::Add(TileY, Height), 1);
				const GameValue Height2 = Runtime.Divide(AdjustedTileY, Runtime.Field(Self, FieldId::MapLayerHeight));
				const GameValue DeltaTotal = IntMath::Subtract(IntMath::Add(Total, Width), 1);
				const GameValue ScaledDifference =
					Runtime.Divide(DeltaTotal, Runtime.Field(Self, FieldId::MapLayerWidth));

				while (Index2 <= Height2)
				{
					if (Index2 >= 0 && Index2 < Runtime.Field(Self, FieldId::MapLayerTileHeight))
					{
						const GameValue Bounds = MapLayerLogic::CreateBounds(Runtime, Self, ScaledDifference, Index2);

						if (BoundsLogic::ContainsPoint(Runtime, Bounds, Total, TileY, Width, Height) != 0)
						{
							Index = TextLayoutLogic::Minimum(
								Runtime, Index, IntMath::Subtract(Runtime.Field(Bounds, FieldId::BoundsX), Width));
						}
					}

					Index2 = IntMath::Add(Index2, 1);
				}

				break;
			}
			case 1:
			{
				Total = TextLayoutLogic::Minimum(
					Runtime, IntMath::Add(Total, Runtime.Field(Self, FieldId::MapLayerHeight)), Index);
				GameValue Index2 = Runtime.Divide(TileX, Runtime.Field(Self, FieldId::MapLayerWidth));
				const GameValue DeltaTotal = IntMath::Subtract(IntMath::Add(TileX, Width), 1);
				const GameValue ScaledDifference =
					Runtime.Divide(DeltaTotal, Runtime.Field(Self, FieldId::MapLayerWidth));
				const GameValue DeltaTotal2 = IntMath::Subtract(IntMath::Add(Total, Height), 1);
				const GameValue ScaledDifference2 =
					Runtime.Divide(DeltaTotal2, Runtime.Field(Self, FieldId::MapLayerHeight));

				while (Index2 <= ScaledDifference)
				{
					if (Index2 >= 0 && Index2 < Runtime.Field(Self, FieldId::MapLayerTileWidth))
					{
						const GameValue Bounds = MapLayerLogic::CreateBounds(Runtime, Self, Index2, ScaledDifference2);

						if (BoundsLogic::ContainsPoint(Runtime, Bounds, TileX, Total, Width, Height) != 0)
						{
							Index = TextLayoutLogic::Minimum(
								Runtime, Index, IntMath::Subtract(Runtime.Field(Bounds, FieldId::BoundsY), Height));
						}
					}

					Index2 = IntMath::Add(Index2, 1);
				}

				break;
			}
			case 2:
			{
				Total = TextLayoutLogic::Maximum(
					Runtime, IntMath::Subtract(Total, Runtime.Field(Self, FieldId::MapLayerWidth)), Index);
				GameValue Index2 = Runtime.Divide(TileY, Runtime.Field(Self, FieldId::MapLayerHeight));
				const GameValue AdjustedTileY = IntMath::Subtract(IntMath::Add(TileY, Height), 1);
				const GameValue Height2 = Runtime.Divide(AdjustedTileY, Runtime.Field(Self, FieldId::MapLayerHeight));
				const GameValue Width2 = Runtime.Divide(Total, Runtime.Field(Self, FieldId::MapLayerWidth));

				while (Index2 <= Height2)
				{
					if (Index2 >= 0 && Index2 < Runtime.Field(Self, FieldId::MapLayerTileHeight))
					{
						const GameValue Bounds = MapLayerLogic::CreateBounds(Runtime, Self, Width2, Index2);

						if (BoundsLogic::ContainsPoint(Runtime, Bounds, Total, TileY, Width, Height) != 0)
						{
							const GameValue X = Runtime.Field(Bounds, FieldId::BoundsX);
							Index = TextLayoutLogic::Maximum(
								Runtime, Index, IntMath::Add(X, Runtime.Field(Bounds, FieldId::BoundsWidth)));
						}
					}

					Index2 = IntMath::Add(Index2, 1);
				}

				break;
			}
			case 3:
			{
				Total = TextLayoutLogic::Maximum(
					Runtime, IntMath::Subtract(Total, Runtime.Field(Self, FieldId::MapLayerHeight)), Index);
				GameValue Index2 = Runtime.Divide(TileX, Runtime.Field(Self, FieldId::MapLayerWidth));
				const GameValue DeltaTotal = IntMath::Subtract(IntMath::Add(TileX, Width), 1);
				const GameValue ScaledDifference =
					Runtime.Divide(DeltaTotal, Runtime.Field(Self, FieldId::MapLayerWidth));
				const GameValue Width2 = Runtime.Divide(Total, Runtime.Field(Self, FieldId::MapLayerHeight));

				while (Index2 <= ScaledDifference)
				{
					if (Index2 >= 0 && Index2 < Runtime.Field(Self, FieldId::MapLayerTileWidth))
					{
						const GameValue Bounds = MapLayerLogic::CreateBounds(Runtime, Self, Index2, Width2);

						if (BoundsLogic::ContainsPoint(Runtime, Bounds, TileX, Total, Width, Height) != 0)
						{
							const GameValue Y = Runtime.Field(Bounds, FieldId::BoundsY);
							Index = TextLayoutLogic::Maximum(
								Runtime, Index, IntMath::Add(Y, Runtime.Field(Bounds, FieldId::BoundsHeight)));
						}
					}

					Index2 = IntMath::Add(Index2, 1);
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	return Index;
}

bool RoomLayoutLogic::ContainsCell(Engine& Runtime, GameValue Self, GameValue Column, GameValue Row)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Column != RoomLayoutLogic::Width(Runtime, Self))
	{
		return false;
	}

	return Row == RoomLayoutLogic::Height(Runtime, Self);
}

GameValue RoomLayoutLogic::Height(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomHeights);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::RoomLayoutRoomIndex));
}

void RoomLayoutLogic::InitializeRoomLayout(Engine& Runtime, GameValue Self, GameValue RoomIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);
	Runtime.SetField(Self, FieldId::RoomLayoutActors, Collection);
	const GameValue Collection2 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection2, 8);
	Runtime.SetField(Self, FieldId::RoomLayoutEnemies, Collection2);
	const GameValue Collection3 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection3, 8);
	Runtime.SetField(Self, FieldId::RoomLayoutObjects, Collection3);
	const GameValue Collection4 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection4, 10);
	Runtime.SetField(Self, FieldId::RoomLayoutExits, Collection4);
	Runtime.SetField(Self, FieldId::RoomLayoutRoomIndex, RoomIndex);
}

GameValue RoomLayoutLogic::Width(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomWidths);
	return Runtime.At(Instance, Runtime.Field(Self, FieldId::RoomLayoutRoomIndex));
}
