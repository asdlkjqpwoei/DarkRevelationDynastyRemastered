#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

bool BoundsLogic::ContainsPoint(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Width <= 0)
	{
		return false;
	}

	if (Height <= 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::BoundsWidth) <= 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::BoundsHeight) <= 0)
	{
		return false;
	}

	const GameValue TotalLeft = IntMath::Add(Left, Width);

	if (TotalLeft <= Runtime.Field(Self, FieldId::BoundsX))
	{
		return false;
	}

	const GameValue AdjustedTop = IntMath::Add(Top, Height);

	if (AdjustedTop <= Runtime.Field(Self, FieldId::BoundsY))
	{
		return false;
	}

	const GameValue X = Runtime.Field(Self, FieldId::BoundsX);

	if (Left >= IntMath::Add(X, Runtime.Field(Self, FieldId::BoundsWidth)))
	{
		return false;
	}

	const GameValue Y = Runtime.Field(Self, FieldId::BoundsY);
	return Top < IntMath::Add(Y, Runtime.Field(Self, FieldId::BoundsHeight));
}

void BoundsLogic::InitializeBounds(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BoundsX, X);
	Runtime.SetField(Self, FieldId::BoundsY, Y);
	Runtime.SetField(Self, FieldId::BoundsWidth, Width);
	Runtime.SetField(Self, FieldId::BoundsHeight, Height);
}

void BoundsLogic::InitializeBoundsDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BoundsLogic::InitializeBounds(Runtime, Self, 0, 0, 0, 0);
}

void CollisionBoundsLogic::InitializeCollisionBounds(
	Engine& Runtime, GameValue Self, GameValue, GameValue InputText, GameValue, GameValue Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ShortEntry = Runtime.At(Data, 0);
	const GameValue ShortEntry2 = Runtime.At(Data, 1);
	const GameValue ShortEntry3 = Runtime.At(Data, 2);
	BoundsLogic::InitializeBounds(Runtime, Self, ShortEntry, ShortEntry2, ShortEntry3, Runtime.At(Data, 3));
}

bool HitBoundsLogic::ContainsPoint(Engine& Runtime,
	GameValue Self,
	GameValue Left,
	GameValue Top,
	GameValue Width,
	GameValue Height,
	GameValue PointX,
	GameValue PointY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointY <= 0)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::HitBoundsDepthExtent) <= 0)
	{
		return false;
	}

	const GameValue AdjustedWidth = IntMath::Add(Width, PointY);

	if (AdjustedWidth <= Runtime.Field(Self, FieldId::HitBoundsDepth))
	{
		return false;
	}

	const GameValue Depth = Runtime.Field(Self, FieldId::HitBoundsDepth);

	if (Width >= IntMath::Add(Depth, Runtime.Field(Self, FieldId::HitBoundsDepthExtent)))
	{
		return false;
	}

	return BoundsLogic::ContainsPoint(Runtime, Self, Left, Top, Height, PointX) != 0;
}

void HitBoundsLogic::InitializeHitBounds(Engine& Runtime,
	GameValue Self,
	GameValue X,
	GameValue Y,
	GameValue Width,
	GameValue Height,
	GameValue SpawnX,
	GameValue DepthExtent)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BoundsLogic::InitializeBounds(Runtime, Self, X, Y, Height, SpawnX);
	Runtime.SetField(Self, FieldId::HitBoundsDepth, Width);
	Runtime.SetField(Self, FieldId::HitBoundsDepthExtent, DepthExtent);
}

void HitBoundsLogic::InitializeHitBoundsDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HitBoundsLogic::InitializeHitBounds(Runtime, Self, 0, 0, 0, 0, 0, 0);
}

bool HitBoundsLogic::Intersects(Engine& Runtime, GameValue Self, GameValue HitBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(HitBounds, FieldId::BoundsX);
	const GameValue Y = Runtime.Field(HitBounds, FieldId::BoundsY);
	const GameValue Depth = Runtime.Field(HitBounds, FieldId::HitBoundsDepth);
	const GameValue Width = Runtime.Field(HitBounds, FieldId::BoundsWidth);
	const GameValue Height = Runtime.Field(HitBounds, FieldId::BoundsHeight);
	return HitBoundsLogic::ContainsPoint(
		Runtime, Self, X, Y, Depth, Width, Height, Runtime.Field(HitBounds, FieldId::HitBoundsDepthExtent));
}

void HitBoundsLogic::SetPosition(Engine& Runtime,
	GameValue Self,
	GameValue WorldX,
	GameValue WorldY,
	GameValue SetPositionInput3,
	GameValue,
	GameValue,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SetPositionStep = 0;
	const GameValue SetPositionStep2 = 0;
	Runtime.SetField(Self, FieldId::BoundsX, IntMath::Add(Runtime.Field(Self, FieldId::BoundsX), WorldX));
	Runtime.SetField(Self, FieldId::BoundsY, IntMath::Add(Runtime.Field(Self, FieldId::BoundsY), WorldY));
	Runtime.SetField(
		Self, FieldId::BoundsWidth, IntMath::Add(Runtime.Field(Self, FieldId::BoundsWidth), SetPositionStep2));
	Runtime.SetField(
		Self, FieldId::BoundsHeight, IntMath::Add(Runtime.Field(Self, FieldId::BoundsHeight), SetPositionStep));
	Runtime.SetField(
		Self, FieldId::HitBoundsDepth, IntMath::Add(Runtime.Field(Self, FieldId::HitBoundsDepth), SetPositionInput3));
	Runtime.SetField(Self, FieldId::HitBoundsDepthExtent, Runtime.Field(Self, FieldId::HitBoundsDepthExtent));
}

GameValue ObjectListLogic::CreateObjectList(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::ObjectList, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);

	for (GameValue Index2 = 0; Index2 < 5; Index2 = IntMath::Add(Index2, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									  FieldId::GameTextModifierTypes),
						   Index),
				Index2) >= 0)
		{
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			const GameValue InstanceEntry =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextModifierTypes),
							   Index),
					Index2);
			ObjectListLogic::InitializeObjectList(Runtime,
				ObjectList,
				InstanceEntry,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextModifierValues),
							   Index),
					Index2));
			Runtime.AppendElement(Collection, ObjectList);
		}
	}

	const GameValue CreateObjectListRows = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Collection));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(CreateObjectListRows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue CollectionEntry = Runtime.At(Collection, RowIndex);
		Runtime.Check(CollectionEntry, Kind::ObjectList);
		Runtime.SetAt(CreateObjectListRows, RowIndex, CollectionEntry);
	}

	return CreateObjectListRows;
}

GameValue ObjectListLogic::DescribeItem(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextModifierNames);
	const GameValue ModifierTypeEntry = Runtime.At(Instance, Runtime.Field(Self, FieldId::ObjectListModifierType));
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue StringLength = Runtime.TextLength(ModifierTypeEntry);

	for (GameValue Index = 0; Index < StringLength; Index = IntMath::Add(Index, 1))
	{
		const GameValue StringCharAt = Runtime.CharacterAt(ModifierTypeEntry, Index);

		switch (int(StringCharAt))
		{
			case 124:
			{
				Index = IntMath::Add(Index, 1);

				switch (int(Runtime.CharacterAt(ModifierTypeEntry, Index)))
				{
					case 115:
					{
						const GameValue UpgradePercent = Behavior::ItemUpgradePercent(Runtime, Item);
						static_cast<void>(Runtime.AppendNumber(TextBuffer,
							TextLayoutLogic::ScaleRatio(
								Runtime, Runtime.Field(Self, FieldId::ObjectListModifierValue), 100, UpgradePercent)));
						break;
					}
					case 118:
					{
						static_cast<void>(
							Runtime.AppendNumber(TextBuffer, Runtime.Field(Self, FieldId::ObjectListModifierValue)));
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

void ObjectListLogic::InitializeObjectList(Engine& Runtime, GameValue Self, GameValue SpawnX, GameValue ModifierValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ObjectListModifierType, int8_t(SpawnX));
	Runtime.SetField(Self, FieldId::ObjectListModifierValue, ModifierValue);
}

void ObjectListLogic::InitializeObjectListFromDataInputStream(
	Engine& Runtime, GameValue Self, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ObjectListModifierType, Runtime.ReadByte(DataInputStream));
	Runtime.SetField(Self, FieldId::ObjectListModifierValue, Runtime.ReadInt(DataInputStream));
}

GameValue ObjectListLogic::ModifierValue(Engine& Runtime, GameValue Self, GameValue ModifierIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ObjectListModifierType) != ModifierIndex)
	{
		return 0;
	}

	return Runtime.Field(Self, FieldId::ObjectListModifierValue);
}

GameValue ObjectListLogic::RollExtraModifiers(Engine& Runtime, GameValue Index, GameValue Quality, GameValue Level)
{
	Frame Scope(Runtime, Kind::ObjectList, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);

	const GameValue Count = Runtime.Length(
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextExtraModifierWeights));

	for (GameValue Index2 = 144; Index2 < Count; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Instance = Runtime.Field(
			Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextExtraModifierGroups);

		if ((IntMath::And(Runtime.At(Instance,
							  Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											 FieldId::GameTextExtraModifierWeights),
								  Index2)),
				 Index) != 0) &&
			(Quality >= Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									   FieldId::GameTextExtraModifierValues),
							Index2)))
		{
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			const GameValue InstanceEntry =
				Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
							   FieldId::GameTextExtraModifierWeights),
					Index2);
			const GameValue InstanceEntry2 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextExtraModifierRanges),
							   Index2),
					0);
			ObjectListLogic::InitializeObjectList(Runtime,
				ObjectList,
				InstanceEntry,
				TextLayoutLogic::RandomInRange(Runtime,
					InstanceEntry2,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextExtraModifierRanges),
								   Index2),
						1)));
			Runtime.AppendElement(Collection, ObjectList);
		}
	}

	const GameValue Collection3 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection3, 8);

	for (GameValue Index3 = 0; Index3 < Level; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection));
		const GameValue Collection2Entry = Runtime.At(Collection, RandomBelow);
		Runtime.Check(Collection2Entry, Kind::ObjectList);

		Runtime.AppendElement(Collection3, Collection2Entry);

		for (GameValue Index4 = 0; Index4 < Runtime.Length(Collection); Index4 = IntMath::Add(Index4, 1))
		{
			const GameValue Collection2Entry3 = Runtime.At(Collection, Index4);
			Runtime.Check(Collection2Entry3, Kind::ObjectList);
			const GameValue ModifierType = Runtime.Field(Collection2Entry3, FieldId::ObjectListModifierType);

			if (ModifierType == Runtime.Field(Collection2Entry, FieldId::ObjectListModifierType))
			{
				Runtime.RemoveElementAt(Collection, Index4);
				Index4 = IntMath::Add(Index4, -1);
			}
		}
	}

	return Collection3;
}

GameValue ObjectListLogic::RollModifiers(Engine& Runtime, GameValue Index, GameValue Quality, GameValue Level)
{
	Frame Scope(Runtime, Kind::ObjectList, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);

	for (GameValue Index2 = 0; Index2 < 144; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Instance = Runtime.Field(
			Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextExtraModifierGroups);

		if ((IntMath::And(Runtime.At(Instance,
							  Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											 FieldId::GameTextExtraModifierWeights),
								  Index2)),
				 Index) != 0) &&
			(Quality >= Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									   FieldId::GameTextExtraModifierValues),
							Index2)))
		{
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			const GameValue InstanceEntry =
				Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
							   FieldId::GameTextExtraModifierWeights),
					Index2);
			const GameValue InstanceEntry2 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextExtraModifierRanges),
							   Index2),
					0);
			ObjectListLogic::InitializeObjectList(Runtime,
				ObjectList,
				InstanceEntry,
				TextLayoutLogic::RandomInRange(Runtime,
					InstanceEntry2,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextExtraModifierRanges),
								   Index2),
						1)));
			Runtime.AppendElement(Collection, ObjectList);
		}
	}

	const GameValue Collection3 = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection3);

	for (GameValue Index3 = 0; Index3 < Level; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue RandomBelow = TextLayoutLogic::RandomBelow(Runtime, Runtime.Length(Collection));
		const GameValue Collection2Entry = Runtime.At(Collection, RandomBelow);
		Runtime.Check(Collection2Entry, Kind::ObjectList);

		Runtime.AppendElement(Collection3, Collection2Entry);

		for (GameValue Index4 = 0; Index4 < Runtime.Length(Collection); Index4 = IntMath::Add(Index4, 1))
		{
			const GameValue Collection2Entry3 = Runtime.At(Collection, Index4);
			Runtime.Check(Collection2Entry3, Kind::ObjectList);
			const GameValue ModifierType = Runtime.Field(Collection2Entry3, FieldId::ObjectListModifierType);

			if (ModifierType == Runtime.Field(Collection2Entry, FieldId::ObjectListModifierType))
			{
				Runtime.RemoveElementAt(Collection, Index4);
				Index4 = IntMath::Add(Index4, -1);
			}
		}
	}

	return Collection3;
}

void ObjectListLogic::SetEntries(Engine& Runtime, GameValue Self, GameValue SetEntriesData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ModifierType = Runtime.Field(Self, FieldId::ObjectListModifierType);
	const GameValue IntEntry = Runtime.At(SetEntriesData, ModifierType);
	Runtime.SetAt(
		SetEntriesData, ModifierType, IntMath::Add(IntEntry, Runtime.Field(Self, FieldId::ObjectListModifierValue)));
}

void ObjectListLogic::WriteRecord(Engine& Runtime, GameValue Self, GameValue DataOutputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.WriteByte(DataOutputStream, Runtime.Field(Self, FieldId::ObjectListModifierType));
	Runtime.WriteInt(DataOutputStream, Runtime.Field(Self, FieldId::ObjectListModifierValue));
}

void RangeMathLogic::CenterOn(Engine& Runtime, GameValue Self, GameValue CenterX, GameValue CenterY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
	GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);

	if (IntMath::And(Runtime.Field(Self, FieldId::RangeMathOrigin), 1) != 0)
	{
		X = IntMath::Subtract(CenterX,
			IntMath::ShiftRight(Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsWidth), 1));
	}

	if (IntMath::And(Runtime.Field(Self, FieldId::RangeMathOrigin), 2) != 0)
	{
		Y = IntMath::Subtract(CenterY,
			IntMath::ShiftRight(
				Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsHeight), 1));
	}

	RangeMathLogic::ClampPosition(Runtime, Self, X, Y);
}

void RangeMathLogic::ClampPosition(Engine& Runtime, GameValue Self, GameValue Position, GameValue Limit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX, Position);
	Runtime.SetField(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY, Limit);
	const GameValue Bounds = Runtime.Field(Self, FieldId::RangeMathBounds);
	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
	Runtime.SetField(Bounds,
		FieldId::BoundsX,
		std::max<GameValue>(X, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsX)));
	const GameValue Bounds2 = Runtime.Field(Self, FieldId::RangeMathBounds);
	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);
	Runtime.SetField(Bounds2,
		FieldId::BoundsY,
		std::max<GameValue>(Y, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsY)));
	const GameValue Bounds3 = Runtime.Field(Self, FieldId::RangeMathBounds);
	const GameValue X2 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
	const GameValue X3 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsX);
	const GameValue AdjustedX =
		IntMath::Add(X3, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsWidth));
	Runtime.SetField(Bounds3,
		FieldId::BoundsX,
		std::min<GameValue>(X2,
			IntMath::Subtract(
				AdjustedX, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsWidth))));
	const GameValue Bounds4 = Runtime.Field(Self, FieldId::RangeMathBounds);
	const GameValue Y2 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);
	const GameValue Y3 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsY);
	const GameValue AdjustedY =
		IntMath::Add(Y3, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsHeight));
	Runtime.SetField(Bounds4,
		FieldId::BoundsY,
		std::min<GameValue>(Y2,
			IntMath::Subtract(
				AdjustedY, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsHeight))));
}

GameValue RangeMathLogic::GetHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsHeight);
}

GameValue RangeMathLogic::GetWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsWidth);
}

GameValue RangeMathLogic::GetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
}

GameValue RangeMathLogic::GetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);
}

void RangeMathLogic::InitializeRangeMath(Engine& Runtime, GameValue Self, GameValue Bounds, GameValue Bounds2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RangeMathOrigin, 1);
	Runtime.SetField(Self, FieldId::RangeMathBounds, Bounds);
	Runtime.SetField(Self, FieldId::RangeMathViewBounds, Bounds2);
	const GameValue BoundsC = Runtime.Field(Self, FieldId::RangeMathViewBounds);
	const GameValue X = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsX);
	Runtime.SetField(BoundsC,
		FieldId::BoundsX,
		std::min<GameValue>(X, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX)));
	const GameValue BoundsC2 = Runtime.Field(Self, FieldId::RangeMathViewBounds);
	const GameValue Y = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsY);
	Runtime.SetField(BoundsC2,
		FieldId::BoundsY,
		std::min<GameValue>(Y, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY)));
	const GameValue BoundsC3 = Runtime.Field(Self, FieldId::RangeMathViewBounds);
	const GameValue Width = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsWidth);
	Runtime.SetField(BoundsC3,
		FieldId::BoundsWidth,
		std::max<GameValue>(Width, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsWidth)));
	const GameValue BoundsC4 = Runtime.Field(Self, FieldId::RangeMathViewBounds);
	const GameValue Height = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathViewBounds), FieldId::BoundsHeight);
	Runtime.SetField(BoundsC4,
		FieldId::BoundsHeight,
		std::max<GameValue>(
			Height, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsHeight)));
}

void RangeMathLogic::SetEnabled(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RangeMathEnabled, Enabled);
}

void RangeMathLogic::SetOwner(Engine& Runtime, GameValue Self, GameValue WorldObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RangeMathWorldObject, WorldObject);
}

void RangeMathLogic::UpdateFromTarget(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::RangeMathWorldObject) == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::RangeMathEnabled) == 0)
	{
		const GameValue X = Behavior::WorldObjectGetX(Runtime, Runtime.Field(Self, FieldId::RangeMathWorldObject));
		RangeMathLogic::CenterOn(
			Runtime, Self, X, WorldObjectLogic::GetY(Runtime, Runtime.Field(Self, FieldId::RangeMathWorldObject)));
		return;
	}

	const GameValue X2 = Behavior::WorldObjectGetX(Runtime, Runtime.Field(Self, FieldId::RangeMathWorldObject));
	const GameValue Y = WorldObjectLogic::GetY(Runtime, Runtime.Field(Self, FieldId::RangeMathWorldObject));
	GameValue X3 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
	GameValue Y2 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);

	if (IntMath::And(Runtime.Field(Self, FieldId::RangeMathOrigin), 1) != 0)
	{
		X3 = IntMath::Subtract(X2,
			IntMath::ShiftRight(Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsWidth), 1));
	}

	if (IntMath::And(Runtime.Field(Self, FieldId::RangeMathOrigin), 2) != 0)
	{
		Y2 = IntMath::Subtract(Y,
			IntMath::ShiftRight(
				Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsHeight), 1));
	}

	GameValue X4 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX);
	GameValue Y3 = Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY);

	if (Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX) == X3 &&
		Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY) == Y2)
	{
		return;
	}

	if (Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX) != X3)
	{
		if (Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX) > X3)
		{
			const GameValue AdjustedX = IntMath::Subtract(0,
				std::min<GameValue>(8,
					std::max<GameValue>(1,
						IntMath::ShiftRight(
							Runtime.AbsoluteInt(IntMath::Subtract(
								X3, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX))),
							2))));
			X4 = AdjustedX;
		}
		else
		{
			X4 = std::min<GameValue>(8,
				std::max<GameValue>(1,
					IntMath::ShiftRight(
						Runtime.AbsoluteInt(IntMath::Subtract(
							X3, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX))),
						2)));
		}
	}

	if (Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY) != Y2)
	{
		if (Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY) > Y2)
		{
			const GameValue AdjustedY = IntMath::Subtract(0,
				std::min<GameValue>(8,
					std::max<GameValue>(1,
						IntMath::ShiftRight(
							Runtime.AbsoluteInt(IntMath::Subtract(
								Y2, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY))),
							2))));
			Y3 = AdjustedY;
		}
		else
		{
			Y3 = std::min<GameValue>(8,
				std::max<GameValue>(1,
					IntMath::ShiftRight(
						Runtime.AbsoluteInt(IntMath::Subtract(
							Y2, Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY))),
						2)));
		}
	}

	const GameValue AdjustedX2 =
		IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsX), X4);
	RangeMathLogic::ClampPosition(Runtime,
		Self,
		AdjustedX2,
		IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::RangeMathBounds), FieldId::BoundsY), Y3));
}
