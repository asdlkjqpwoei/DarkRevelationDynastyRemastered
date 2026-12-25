#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue NamedResourceLogic::GetName(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::NamedResourceName);
}

void NamedResourceLogic::InitializeNamedResource(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::NamedResourceName, Text);
}

void ResourceMapLogic::InitializeResourceMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.ClearCollection(Runtime.New(Kind::Hashtable));
}

void ScriptResourceLogic::InitializeScriptResource(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	NamedResourceLogic::InitializeNamedResource(Runtime, Self, Text);
}

GameValue ScriptResourceLogic::LoadScriptResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::ScriptResource, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(InputStream, Runtime.OpenResource(Runtime.New(Kind::Class), Path));

	GameValue Record = 0;
	try
	{
		Record = ScriptResourceLogic::ReadRecord(Runtime, Path, InputStream);
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			try
			{
				Runtime.LogException(CaughtException);
			}

			catch (const Fault& Error)
			{
				const GameValue CaughtException2 = Error.ExceptionHandle;

				Runtime.Raise(CaughtException2);
			}

			return 0;
		}

		Runtime.Raise(CaughtException);
	}

	return Record;
}

GameValue ScriptResourceLogic::ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream)
{
	Frame Scope(Runtime, Kind::ScriptResource, __FUNCTION__);

	const GameValue ScriptResource = Runtime.New(Kind::ScriptResource);
	ScriptResourceLogic::InitializeScriptResource(Runtime, ScriptResource, Text);
	Runtime.SetField(ScriptResource, FieldId::ScriptResourceResourceName, Runtime.ReadModifiedUtf(DataInputStream));
	const GameValue DecodedByte = Runtime.ReadByte(DataInputStream);
	Runtime.SetField(ScriptResource, FieldId::ScriptResourceLabels, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(ScriptResource, FieldId::ScriptResourceTextRows, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventTypes, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventPositions, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventValues, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventModes, Runtime.Array(Kind::ArrayOfObject, DecodedByte));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventFlags, Runtime.Array(Kind::ArrayOfObject, DecodedByte));

	for (GameValue Index = 0; Index < DecodedByte; Index = IntMath::Add(Index, 1))
	{
		const GameValue Labels = Runtime.Field(ScriptResource, FieldId::ScriptResourceLabels);
		Runtime.SetAt(Labels, Index, Runtime.ReadModifiedUtf(DataInputStream));
		const GameValue DecodedShort = Runtime.ReadShort(DataInputStream);
		const GameValue TextRows = Runtime.Field(ScriptResource, FieldId::ScriptResourceTextRows);
		Runtime.SetAt(TextRows, Index, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
		const GameValue EventTypes = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventTypes);
		Runtime.SetAt(EventTypes, Index, Runtime.Array(Kind::ArrayOfByte, DecodedShort));
		const GameValue EventPositions = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventPositions);
		Runtime.SetAt(EventPositions, Index, Runtime.Array(Kind::ArrayOfShort, DecodedShort));
		const GameValue EventValues = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventValues);
		Runtime.SetAt(EventValues, Index, Runtime.Array(Kind::ArrayOfShort, DecodedShort));
		const GameValue EventModes = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventModes);
		Runtime.SetAt(EventModes, Index, Runtime.Array(Kind::ArrayOfByte, DecodedShort));
		const GameValue EventFlags = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventFlags);
		Runtime.SetAt(EventFlags, Index, Runtime.Array(Kind::ArrayOfByte, DecodedShort));

		for (GameValue Index2 = 0; Index2 < DecodedShort; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue TextRowEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceTextRows), Index);
			Runtime.SetAt(TextRowEntry, Index2, Runtime.ReadModifiedUtf(DataInputStream));
			const GameValue EventTypeEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventTypes), Index);
			Runtime.SetAt(EventTypeEntry, Index2, int8_t(Runtime.ReadByte(DataInputStream)));
			const GameValue EventPositionEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventPositions), Index);
			Runtime.SetAt(EventPositionEntry, Index2, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue EventValueEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventValues), Index);
			Runtime.SetAt(EventValueEntry, Index2, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue EventModeEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventModes), Index);
			Runtime.SetAt(EventModeEntry, Index2, int8_t(Runtime.ReadByte(DataInputStream)));
			const GameValue EventFlagEntry =
				Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventFlags), Index);
			Runtime.SetAt(EventFlagEntry, Index2, int8_t(Runtime.ReadByte(DataInputStream)));
		}
	}

	const GameValue DecodedShort2 = Runtime.ReadShort(DataInputStream);
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventNames, Runtime.Array(Kind::ArrayOfObject, DecodedShort2));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEventRanges, Runtime.Matrix(Kind::ArrayOfShort, {DecodedShort2, 4}));
	Runtime.SetField(
		ScriptResource, FieldId::ScriptResourceEnabledEvents, Runtime.Array(Kind::ArrayOfBool, DecodedShort2));

	for (GameValue Index3 = 0; Index3 < DecodedShort2; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue EventNames = Runtime.Field(ScriptResource, FieldId::ScriptResourceEventNames);
		Runtime.SetAt(EventNames, Index3, Runtime.ReadModifiedUtf(DataInputStream));
		const GameValue EnabledEvents = Runtime.Field(ScriptResource, FieldId::ScriptResourceEnabledEvents);
		Runtime.SetAt(EnabledEvents, Index3, int8_t(Runtime.ReadBoolean(DataInputStream)));
		const GameValue EventRangeEntry =
			Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventRanges), Index3);
		Runtime.SetAt(EventRangeEntry, 0, int16_t(Runtime.ReadShort(DataInputStream)));
		const GameValue EventRangeEntry2 =
			Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventRanges), Index3);
		Runtime.SetAt(EventRangeEntry2, 1, int16_t(Runtime.ReadShort(DataInputStream)));
		const GameValue EventRangeEntry3 =
			Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventRanges), Index3);
		Runtime.SetAt(EventRangeEntry3, 2, int16_t(Runtime.ReadShort(DataInputStream)));
		const GameValue EventRangeEntry4 =
			Runtime.At(Runtime.Field(ScriptResource, FieldId::ScriptResourceEventRanges), Index3);
		Runtime.SetAt(EventRangeEntry4, 3, int16_t(Runtime.ReadShort(DataInputStream)));
	}

	return ScriptResource;
}

void SpriteResourceLogic::InitializeSpriteResource(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	NamedResourceLogic::InitializeNamedResource(Runtime, Self, Text);
}

GameValue SpriteResourceLogic::LoadSpriteResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::SpriteResource, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(InputStream, Runtime.OpenResource(Runtime.New(Kind::Class), Path));

	GameValue Record = 0;
	try
	{
		Record = SpriteResourceLogic::ReadRecord(Runtime, Path, InputStream);
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			try
			{
				Runtime.LogException(CaughtException);
			}

			catch (const Fault& Error)
			{
				const GameValue CaughtException2 = Error.ExceptionHandle;

				Runtime.Raise(CaughtException2);
			}

			return 0;
		}

		Runtime.Raise(CaughtException);
	}

	return Record;
}

GameValue SpriteResourceLogic::ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream)
{
	Frame Scope(Runtime, Kind::SpriteResource, __FUNCTION__);

	const GameValue SpriteResource = Runtime.New(Kind::SpriteResource);
	SpriteResourceLogic::InitializeSpriteResource(Runtime, SpriteResource, Text);
	GameValue DecodedUnsignedByte = Runtime.ReadUnsignedByte(DataInputStream);
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceImageNames, Runtime.Array(Kind::ArrayOfObject, DecodedUnsignedByte));

	while (true)
	{
		DecodedUnsignedByte = IntMath::Add(DecodedUnsignedByte, -1);

		if (DecodedUnsignedByte >= 0)
		{
			const GameValue ImageNames = Runtime.Field(SpriteResource, FieldId::SpriteResourceImageNames);
			Runtime.SetAt(ImageNames, DecodedUnsignedByte, Runtime.ReadModifiedUtf(DataInputStream));
		}
		else
		{
			break;
		}
	}

	GameValue DecodedShort = Runtime.ReadShort(DataInputStream);
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceFrameParts, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceSourceRegions, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceSpriteOffsets, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceFrameBounds, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceTransforms, Runtime.Array(Kind::ArrayOfObject, DecodedShort));

	while (true)
	{
		DecodedShort = IntMath::Add(DecodedShort, -1);

		if (DecodedShort < 0)
		{
			break;
		}

		const GameValue DecodedShort2 = Runtime.ReadShort(DataInputStream);
		const GameValue FrameParts = Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameParts);
		Runtime.SetAt(FrameParts, DecodedShort, Runtime.Array(Kind::ArrayOfByte, DecodedShort2));
		const GameValue SourceRegions = Runtime.Field(SpriteResource, FieldId::SpriteResourceSourceRegions);
		Runtime.SetAt(SourceRegions, DecodedShort, Runtime.Array(Kind::ArrayOfShort, DecodedShort2));
		const GameValue SpriteOffsets = Runtime.Field(SpriteResource, FieldId::SpriteResourceSpriteOffsets);
		Runtime.SetAt(SpriteOffsets, DecodedShort, Runtime.Array(Kind::ArrayOfShort, DecodedShort2));
		const GameValue FrameBounds = Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameBounds);
		Runtime.SetAt(FrameBounds, DecodedShort, Runtime.Array(Kind::ArrayOfShort, DecodedShort2));
		const GameValue Transforms = Runtime.Field(SpriteResource, FieldId::SpriteResourceTransforms);
		Runtime.SetAt(Transforms, DecodedShort, Runtime.Array(Kind::ArrayOfByte, DecodedShort2));
		GameValue Index = DecodedShort2;

		while (true)
		{
			Index = IntMath::Add(Index, -1);

			if (Index >= 0)
			{
				const GameValue FramePartEntry =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameParts), DecodedShort);
				Runtime.SetAt(FramePartEntry, Index, int8_t(Runtime.ReadByte(DataInputStream)));
				const GameValue SourceRegionEntry =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceSourceRegions), DecodedShort);
				Runtime.SetAt(SourceRegionEntry, Index, int16_t(Runtime.ReadShort(DataInputStream)));
				const GameValue SpriteOffsetEntry =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceSpriteOffsets), DecodedShort);
				Runtime.SetAt(SpriteOffsetEntry, Index, int16_t(Runtime.ReadShort(DataInputStream)));
				const GameValue FrameBoundEntry =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameBounds), DecodedShort);
				Runtime.SetAt(FrameBoundEntry, Index, int16_t(Runtime.ReadShort(DataInputStream)));
				const GameValue TransformEntry =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceTransforms), DecodedShort);
				Runtime.SetAt(TransformEntry, Index, int8_t(Runtime.ReadByte(DataInputStream)));
			}
			else
			{
				break;
			}
		}

		GameValue DecodedByte = Runtime.ReadByte(DataInputStream);

		while (true)
		{
			DecodedByte = IntMath::Add(DecodedByte, -1);

			if (DecodedByte < 0)
			{
				break;
			}
			else
			{
				static_cast<void>(Runtime.ReadShort(DataInputStream));
				static_cast<void>(Runtime.ReadShort(DataInputStream));
				static_cast<void>(Runtime.ReadShort(DataInputStream));
				static_cast<void>(Runtime.ReadShort(DataInputStream));
				static_cast<void>(Runtime.ReadShort(DataInputStream));
			}
		}
	}

	const GameValue DecodedByte2 = Runtime.ReadByte(DataInputStream);
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceActionFrames, Runtime.Array(Kind::ArrayOfObject, DecodedByte2));
	Runtime.SetField(
		SpriteResource, FieldId::SpriteResourceFrameDurations, Runtime.Array(Kind::ArrayOfObject, DecodedByte2));
	GameValue Index2 = DecodedByte2;

	while (true)
	{
		Index2 = IntMath::Add(Index2, -1);

		if (Index2 < 0)
		{
			break;
		}

		GameValue DecodedUnsignedByte2 = Runtime.ReadUnsignedByte(DataInputStream);
		const GameValue ActionFrames = Runtime.Field(SpriteResource, FieldId::SpriteResourceActionFrames);
		Runtime.SetAt(ActionFrames, Index2, Runtime.Array(Kind::ArrayOfShort, DecodedUnsignedByte2));
		const GameValue FrameDurations = Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameDurations);
		Runtime.SetAt(FrameDurations, Index2, Runtime.Array(Kind::ArrayOfShort, DecodedUnsignedByte2));

		while (true)
		{
			DecodedUnsignedByte2 = IntMath::Add(DecodedUnsignedByte2, -1);

			if (DecodedUnsignedByte2 < 0)
			{
				break;
			}
			else
			{
				const GameValue ActionFrame =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceActionFrames), Index2);
				Runtime.SetAt(
					ActionFrame, DecodedUnsignedByte2, int16_t(int16_t(Runtime.ReadUnsignedByte(DataInputStream))));
				const GameValue FrameDuration =
					Runtime.At(Runtime.Field(SpriteResource, FieldId::SpriteResourceFrameDurations), Index2);
				Runtime.SetAt(
					FrameDuration, DecodedUnsignedByte2, int16_t(int16_t(Runtime.ReadUnsignedByte(DataInputStream))));
			}
		}
	}

	return SpriteResource;
}

void TileResourceLogic::InitializeTileResource(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	NamedResourceLogic::InitializeNamedResource(Runtime, Self, Text);
}

GameValue TileResourceLogic::LoadTileResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::TileResource, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(InputStream, Runtime.OpenResource(Runtime.New(Kind::Class), Path));

	GameValue Record = 0;
	try
	{
		Record = TileResourceLogic::ReadRecord(Runtime, Path, InputStream);
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			try
			{
				Runtime.LogException(CaughtException);
			}

			catch (const Fault& Error)
			{
				const GameValue CaughtException2 = Error.ExceptionHandle;

				Runtime.Raise(CaughtException2);
			}

			return 0;
		}

		Runtime.Raise(CaughtException);
	}

	return Record;
}

GameValue TileResourceLogic::ReadRecord(Engine& Runtime, GameValue Text, GameValue DataInputStream)
{
	Frame Scope(Runtime, Kind::TileResource, __FUNCTION__);

	const GameValue TileResource = Runtime.New(Kind::TileResource);
	TileResourceLogic::InitializeTileResource(Runtime, TileResource, Text);
	Runtime.SetField(TileResource, FieldId::TileResourceImageName, Runtime.ReadModifiedUtf(DataInputStream));
	GameValue DecodedShort = Runtime.ReadShort(DataInputStream);
	Runtime.SetField(TileResource, FieldId::TileResourceSourceX, Runtime.Array(Kind::ArrayOfShort, DecodedShort));
	Runtime.SetField(TileResource, FieldId::TileResourceSourceY, Runtime.Array(Kind::ArrayOfShort, DecodedShort));
	Runtime.SetField(TileResource, FieldId::TileResourceWidths, Runtime.Array(Kind::ArrayOfShort, DecodedShort));
	Runtime.SetField(TileResource, FieldId::TileResourceHeights, Runtime.Array(Kind::ArrayOfShort, DecodedShort));

	while (true)
	{
		DecodedShort = IntMath::Add(DecodedShort, -1);

		if (DecodedShort >= 0)
		{
			const GameValue SourceX = Runtime.Field(TileResource, FieldId::TileResourceSourceX);
			Runtime.SetAt(SourceX, DecodedShort, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue SourceY = Runtime.Field(TileResource, FieldId::TileResourceSourceY);
			Runtime.SetAt(SourceY, DecodedShort, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue Widths = Runtime.Field(TileResource, FieldId::TileResourceWidths);
			Runtime.SetAt(Widths, DecodedShort, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue Heights = Runtime.Field(TileResource, FieldId::TileResourceHeights);
			Runtime.SetAt(Heights, DecodedShort, int16_t(Runtime.ReadShort(DataInputStream)));
		}
		else
		{
			break;
		}
	}

	return TileResource;
}
