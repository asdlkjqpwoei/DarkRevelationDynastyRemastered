#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue DrawingContextLogic::CaptureClip(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return DrawingContextLogic::GetClip(Runtime, Self, 0);
}

GameValue DrawingContextLogic::ClipHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipHeight(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

GameValue DrawingContextLogic::ClipWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipWidth(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

GameValue DrawingContextLogic::ClipX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipX(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

GameValue DrawingContextLogic::ClipY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.ClipY(Runtime.Field(Self, FieldId::DrawingContextGraphics));
}

void DrawingContextLogic::DrawArc(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawArc(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height, 0, 360);
}

void DrawingContextLogic::DrawCharacter(
	Engine& Runtime, GameValue Self, GameValue Character, GameValue X, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawLetter(Runtime.Field(Self, FieldId::DrawingContextGraphics), Character, ScreenX, ScreenY, 0);
}

void DrawingContextLogic::DrawImage(
	Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue X, GameValue Y, GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawImage(Runtime.Field(Self, FieldId::DrawingContextGraphics), SpriteImage, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawLine(
	Engine& Runtime, GameValue Self, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(StartX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(StartY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue ScreenX2 = IntMath::Add(EndX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY2 = IntMath::Add(EndY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, ScreenX2, ScreenY2);
}

void DrawingContextLogic::DrawPixels(Engine& Runtime,
	GameValue Self,
	GameValue DrawPixelsData,
	GameValue,
	GameValue OriginX,
	GameValue,
	GameValue OriginY,
	GameValue Width,
	GameValue Height,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(0, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(OriginY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawPixels(Runtime.Field(Self, FieldId::DrawingContextGraphics),
		DrawPixelsData,
		0,
		OriginX,
		ScreenX,
		ScreenY,
		Width,
		Height,
		1);
}

void DrawingContextLogic::DrawRectangle(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawRectangle(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height);
}

void DrawingContextLogic::DrawRegion(Engine& Runtime,
	GameValue Self,
	GameValue SpriteImage,
	GameValue SourceX,
	GameValue SourceY,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue X,
	GameValue Y,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	// The atlas rectangle selects source texels. Only the viewport may clip a moving part.
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.DrawRegion(Runtime.Field(Self, FieldId::DrawingContextGraphics),
		SpriteImage,
		SourceX,
		SourceY,
		Width,
		Height,
		Transform,
		ScreenX,
		ScreenY,
		Anchor);
}

void DrawingContextLogic::DrawString(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue X, GameValue Y, GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));

	if (IntMath::And(Anchor, 2) != 0)
	{
		Anchor = IntMath::Or(IntMath::And(Anchor, -3), 16);
		ScreenY = IntMath::Subtract(ScreenY,
			IntMath::ShiftRight(
				Runtime.FontHeight(Runtime.BrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics))), 1));
	}

	Runtime.DrawTextLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), Text, ScreenX, ScreenY, Anchor);
}

void DrawingContextLogic::DrawStyledText(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue OutlineColor,
	GameValue TextColor,
	GameValue X,
	GameValue Y,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Anchor2 = Anchor;

	const GameValue DefaultFont = Runtime.Static(Kind::DrawingContext, Shared::DrawingContextDefaultFont);
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue Font = Runtime.BrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	Runtime.SetBrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics), DefaultFont);

	if (IntMath::And(Anchor2, 2) != 0)
	{
		Anchor2 = IntMath::Or(IntMath::And(Anchor2, -3), 16);
		ScreenY = IntMath::Subtract(ScreenY, IntMath::ShiftRight(Runtime.FontHeight(DefaultFont), 1));
	}

	Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), OutlineColor);
	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.DrawTextLine(Graphics, Text, IntMath::Subtract(ScreenX, 1), ScreenY, Anchor2);
	const GameValue Graphics2 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.DrawTextLine(Graphics2, Text, IntMath::Add(ScreenX, 1), ScreenY, Anchor2);
	const GameValue Graphics3 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.DrawTextLine(Graphics3, Text, ScreenX, IntMath::Subtract(ScreenY, 1), Anchor2);
	const GameValue Graphics4 = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.DrawTextLine(Graphics4, Text, ScreenX, IntMath::Add(ScreenY, 1), Anchor2);
	Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), TextColor);
	Runtime.DrawTextLine(Runtime.Field(Self, FieldId::DrawingContextGraphics), Text, ScreenX, ScreenY, Anchor2);
	Runtime.SetBrushFont(Runtime.Field(Self, FieldId::DrawingContextGraphics), Font);
}

void DrawingContextLogic::DrawTransformedImage(Engine& Runtime,
	GameValue Self,
	GameValue SpriteImage,
	GameValue Transform,
	GameValue X,
	GameValue Y,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageWidth = Runtime.BitmapWidth(SpriteImage);
	DrawingContextLogic::DrawRegion(
		Runtime, Self, SpriteImage, 0, 0, ImageWidth, Runtime.BitmapHeight(SpriteImage), Transform, X, Y, Anchor);
}

void DrawingContextLogic::FillArc(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.FillEllipse(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height, 0, 360);
}

void DrawingContextLogic::FillRectangle(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ScreenY = IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	Runtime.FillRectangle(Runtime.Field(Self, FieldId::DrawingContextGraphics), ScreenX, ScreenY, Width, Height);
}

GameValue DrawingContextLogic::GetClip(Engine& Runtime, GameValue Self, GameValue IncomingBounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bounds = Runtime.New(Kind::Bounds);
	const GameValue ClipX = Runtime.ClipX(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	const GameValue ScreenX = IntMath::Subtract(ClipX, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	const GameValue ClipY = Runtime.ClipY(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	const GameValue ScreenY = IntMath::Subtract(ClipY, Runtime.Field(Self, FieldId::DrawingContextOffsetY));
	const GameValue ClipWidth = Runtime.ClipWidth(Runtime.Field(Self, FieldId::DrawingContextGraphics));
	BoundsLogic::InitializeBounds(Runtime,
		Bounds,
		ScreenX,
		ScreenY,
		ClipWidth,
		Runtime.ClipHeight(Runtime.Field(Self, FieldId::DrawingContextGraphics)));
	return Bounds;
}

GameValue DrawingContextLogic::GetFont(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	return Runtime.Static(Kind::DrawingContext, Shared::DrawingContextDefaultFont);
}

GameValue DrawingContextLogic::GetGraphics(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::DrawingContextGraphics);
}

void DrawingContextLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.SetStatic(Kind::DrawingContext, Shared::DrawingContextInitialized, 0);
	Runtime.SetStatic(Kind::DrawingContext, Shared::DrawingContextDefaultFont, Runtime.SelectFont(0, 0, 8));
}

void DrawingContextLogic::InitializeDrawingContext(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::DrawingContextGraphics, Canvas);
	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.Static(Kind::DrawingContext, Shared::DrawingContextDefaultFont));
}

void DrawingContextLogic::IntersectClip(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	Runtime.IntersectClip(
		Graphics, ScreenX, IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY)), Width, Height);
}

void DrawingContextLogic::RestoreClip(Engine& Runtime, GameValue Self, GameValue Bounds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue X = Runtime.Field(Bounds, FieldId::BoundsX);
	const GameValue Y = Runtime.Field(Bounds, FieldId::BoundsY);
	const GameValue Width = Runtime.Field(Bounds, FieldId::BoundsWidth);
	DrawingContextLogic::SetClip(Runtime, Self, X, Y, Width, Runtime.Field(Bounds, FieldId::BoundsHeight));
}

void DrawingContextLogic::SetClip(
	Engine& Runtime, GameValue Self, GameValue X, GameValue Y, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Graphics = Runtime.Field(Self, FieldId::DrawingContextGraphics);
	const GameValue ScreenX = IntMath::Add(X, Runtime.Field(Self, FieldId::DrawingContextOffsetX));
	Runtime.SetClip(
		Graphics, ScreenX, IntMath::Add(Y, Runtime.Field(Self, FieldId::DrawingContextOffsetY)), Width, Height);
}

void DrawingContextLogic::SetColor(Engine& Runtime, GameValue Self, GameValue Color)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetBrushColor(Runtime.Field(Self, FieldId::DrawingContextGraphics), Color);
}

void DrawingContextLogic::SetRgb(Engine& Runtime, GameValue Self, GameValue Red, GameValue Green, GameValue Blue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetBrushRgb(Runtime.Field(Self, FieldId::DrawingContextGraphics), Red, Green, Blue);
}

void DrawingContextLogic::Translate(Engine& Runtime, GameValue Self, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::DrawingContextOffsetX,
		IntMath::Add(Runtime.Field(Self, FieldId::DrawingContextOffsetX), DeltaX));
	Runtime.SetField(Self,
		FieldId::DrawingContextOffsetY,
		IntMath::Add(Runtime.Field(Self, FieldId::DrawingContextOffsetY), DeltaY));
}

void ResourceCacheLogic::Clear(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	Runtime.ClearCollection(Runtime.Field(
		Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance), FieldId::ResourceCacheImages));
}

void ResourceCacheLogic::Evict(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	static_cast<void>(Runtime.RemoveEntry(
		Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance), FieldId::ResourceCacheImages),
		Text));
}

GameValue ResourceCacheLogic::FindStoryById(Engine& Runtime, GameValue LoadStoryData2Input)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue Text = Runtime.NumberText(LoadStoryData2Input);
	const GameValue CachedResource =
		Runtime.LookupEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								FieldId::ResourceCacheStories),
			Text);
	Runtime.Check(CachedResource, Kind::StoryData);
	return CachedResource;
}

GameValue ResourceCacheLogic::GetImage(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	static_cast<void>(
		Runtime.AppendText(TextBuffer, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheImagePath)));
	static_cast<void>(Runtime.AppendText(TextBuffer, Text));

	try
	{
		const GameValue LoadBitmapResource = GameLoopLogic::LoadBitmapResource(Runtime, Runtime.FinishText(TextBuffer));
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::ResourceCacheGetImageLabel));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.FinishText(TextBuffer))));
		return LoadBitmapResource;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::ResourceCacheGetImageLabel2));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.FinishText(TextBuffer))));
		return 0;
	}
}

GameValue ResourceCacheLogic::GetMapLayer(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	static_cast<void>(
		Runtime.AppendText(TextBuffer, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheMapPath)));
	static_cast<void>(Runtime.AppendText(TextBuffer, Text));

	try
	{
		return MapLayerLogic::LoadMapLayerResource(Runtime, Runtime.FinishText(TextBuffer));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::ResourceCacheGetMapLayerLabel));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.FinishText(TextBuffer))));
		return 0;
	}
}

GameValue ResourceCacheLogic::GetScriptResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	static_cast<void>(
		Runtime.AppendText(TextBuffer, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheScriptPath)));
	static_cast<void>(Runtime.AppendText(TextBuffer, Text));
	static_cast<void>(Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDat)));

	try
	{
		return ScriptResourceLogic::LoadScriptResource(Runtime, Runtime.FinishText(TextBuffer));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::ResourceCacheGetScriptResourceLabel));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.FinishText(TextBuffer))));
		return 0;
	}
}

GameValue ResourceCacheLogic::GetSpriteResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	static_cast<void>(
		Runtime.AppendText(TextBuffer, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheSpritePath)));
	static_cast<void>(Runtime.AppendText(TextBuffer, Text));
	static_cast<void>(Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDat)));

	try
	{
		return SpriteResourceLogic::LoadSpriteResource(Runtime, Runtime.FinishText(TextBuffer));
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

GameValue ResourceCacheLogic::GetTileResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	static_cast<void>(
		Runtime.AppendText(TextBuffer, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheTilePath)));
	static_cast<void>(Runtime.AppendText(TextBuffer, Text));
	static_cast<void>(Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDat)));

	try
	{
		return TileResourceLogic::LoadTileResource(Runtime, Runtime.FinishText(TextBuffer));
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

void ResourceCacheLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	Runtime.SetStatic(Kind::ResourceCache, Shared::ResourceCacheImagePath, Runtime.Intern(ResourceNames::PathResImg));
	Runtime.SetStatic(Kind::ResourceCache, Shared::ResourceCacheTilePath, Runtime.Intern(ResourceNames::PathResTile));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheSpritePath, Runtime.Intern(ResourceNames::PathResAnimation));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheMapPath, Runtime.Intern(ResourceNames::PathResBackground));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheScriptPath, Runtime.Intern(ResourceNames::PathResStage));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheTileDirectory, Runtime.Intern(ResourceNames::PathResTileDat));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheScriptDirectory, Runtime.Intern(ResourceNames::PathResStageDat));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheSpriteDirectory, Runtime.Intern(ResourceNames::PathResAnimationDat));
	Runtime.SetStatic(
		Kind::ResourceCache, Shared::ResourceCacheStoryDirectory, Runtime.Intern(ResourceNames::PathResInterludeDat));
	const GameValue ResourceCache = Runtime.New(Kind::ResourceCache);
	ResourceCacheLogic::InitializeResourceCache(Runtime, ResourceCache);
	Runtime.SetStatic(Kind::ResourceCache, Shared::ResourceCacheInstance, ResourceCache);
}

void ResourceCacheLogic::InitializeResourceCache(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Hashtable = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable);
	Runtime.SetField(Self, FieldId::ResourceCacheImages, Hashtable);
	const GameValue Hashtable2 = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable2);
	Runtime.SetField(Self, FieldId::ResourceCacheTiles, Hashtable2);
	const GameValue Hashtable3 = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable3);
	Runtime.SetField(Self, FieldId::ResourceCacheSprites, Hashtable3);
	const GameValue Hashtable4 = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable4);
	Runtime.SetField(Self, FieldId::ResourceCacheScripts, Hashtable4);
	const GameValue Hashtable5 = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable5);
	Runtime.SetField(Self, FieldId::ResourceCacheStories, Hashtable5);
}

GameValue ResourceCacheLogic::LoadImageResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	if (Runtime.HasKey(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
						   FieldId::ResourceCacheImages),
			Text) != 0)
	{
		const GameValue CachedResource =
			Runtime.LookupEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
									FieldId::ResourceCacheImages),
				Text);
		Runtime.Check(CachedResource, Kind::Image);
		return CachedResource;
	}

	const GameValue SpriteImage = ResourceCacheLogic::GetImage(Runtime, Text);
	static_cast<void>(Runtime.PutEntry(
		Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance), FieldId::ResourceCacheImages),
		Text,
		SpriteImage));
	return SpriteImage;
}

GameValue ResourceCacheLogic::LoadScriptResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue CachedResource =
		Runtime.LookupEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								FieldId::ResourceCacheScripts),
			Text);
	Runtime.Check(CachedResource, Kind::ScriptResource);
	GameValue CachedResource2 = CachedResource;

	if (CachedResource == 0)
	{
		CachedResource2 = ResourceCacheLogic::GetScriptResource(Runtime, Text);
		static_cast<void>(
			Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								 FieldId::ResourceCacheScripts),
				Text,
				CachedResource2));
	}

	return CachedResource2;
}

void ResourceCacheLogic::LoadScripts(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	const GameValue ResourceOwner = Runtime.New(Kind::Class);
	Runtime.AttachStream(InputStream,
		Runtime.OpenResource(ResourceOwner, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheScriptDirectory)));

	try
	{
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
		{
			const GameValue DecodedUTF = Runtime.ReadModifiedUtf(InputStream);
			const GameValue Record = ScriptResourceLogic::ReadRecord(Runtime, DecodedUTF, InputStream);
			static_cast<void>(
				Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
									 FieldId::ResourceCacheScripts),
					DecodedUTF,
					Record));
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::ResourceCacheLoadScriptsLabel));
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

			return;
		}

		Runtime.Raise(CaughtException);
	}
}

GameValue ResourceCacheLogic::LoadSpriteResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue CachedResource =
		Runtime.LookupEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								FieldId::ResourceCacheSprites),
			Text);
	Runtime.Check(CachedResource, Kind::SpriteResource);
	GameValue CachedResource2 = CachedResource;

	if (CachedResource == 0)
	{
		CachedResource2 = ResourceCacheLogic::GetSpriteResource(Runtime, Text);
		static_cast<void>(
			Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								 FieldId::ResourceCacheSprites),
				Text,
				CachedResource2));
	}

	return CachedResource2;
}

void ResourceCacheLogic::LoadSprites(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	const GameValue ResourceOwner = Runtime.New(Kind::Class);
	Runtime.AttachStream(InputStream,
		Runtime.OpenResource(ResourceOwner, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheSpriteDirectory)));

	try
	{
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
		{
			const GameValue DecodedUTF = Runtime.ReadModifiedUtf(InputStream);
			const GameValue Record = SpriteResourceLogic::ReadRecord(Runtime, DecodedUTF, InputStream);
			static_cast<void>(
				Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
									 FieldId::ResourceCacheSprites),
					DecodedUTF,
					Record));
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::ResourceCacheLoadSpritesLabel));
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

			return;
		}

		Runtime.Raise(CaughtException);
	}
}

void ResourceCacheLogic::LoadStoryData(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	const GameValue ResourceOwner = Runtime.New(Kind::Class);
	Runtime.AttachStream(InputStream,
		Runtime.OpenResource(ResourceOwner, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheStoryDirectory)));

	try
	{
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
		{
			const GameValue DecodedUTF = Runtime.ReadModifiedUtf(InputStream);
			const GameValue HashtableN = Runtime.Field(
				Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance), FieldId::ResourceCacheStories);
			const GameValue StoryData = Runtime.New(Kind::StoryData);
			StoryDataLogic::InitializeStoryData(Runtime, StoryData, DecodedUTF, InputStream);
			static_cast<void>(Runtime.PutEntry(HashtableN, DecodedUTF, StoryData));
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::ResourceCacheLoadStoryDataLabel));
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

			return;
		}

		Runtime.Raise(CaughtException);
	}
}

GameValue ResourceCacheLogic::LoadTileResource(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue CachedResource = Runtime.LookupEntry(
		Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance), FieldId::ResourceCacheTiles),
		Text);
	Runtime.Check(CachedResource, Kind::TileResource);
	GameValue CachedResource2 = CachedResource;

	if (CachedResource == 0)
	{
		CachedResource2 = ResourceCacheLogic::GetTileResource(Runtime, Text);
		static_cast<void>(
			Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
								 FieldId::ResourceCacheTiles),
				Text,
				CachedResource2));
	}

	return CachedResource2;
}

void ResourceCacheLogic::LoadTiles(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ResourceCache, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	const GameValue ResourceOwner = Runtime.New(Kind::Class);
	Runtime.AttachStream(InputStream,
		Runtime.OpenResource(ResourceOwner, Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheTileDirectory)));

	try
	{
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
		{
			const GameValue DecodedUTF = Runtime.ReadModifiedUtf(InputStream);
			const GameValue Record = TileResourceLogic::ReadRecord(Runtime, DecodedUTF, InputStream);
			static_cast<void>(
				Runtime.PutEntry(Runtime.Field(Runtime.Static(Kind::ResourceCache, Shared::ResourceCacheInstance),
									 FieldId::ResourceCacheTiles),
					DecodedUTF,
					Record));
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::ResourceCacheLoadTilesLabel));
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

			return;
		}

		Runtime.Raise(CaughtException);
	}
}

GameValue TextLayoutLogic::AbsoluteValue(Engine& Runtime, GameValue SignedAmount)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (SignedAmount < 0)
	{
		return IntMath::Subtract(0, SignedAmount);
	}

	return SignedAmount;
}

GameValue TextLayoutLogic::ClampValue(Engine& Runtime, GameValue Amount, GameValue Minimum, GameValue Maximum)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (Maximum < 0)
	{
		Minimum = Maximum;
		Maximum = 0;
	}

	if (Amount > Maximum)
	{
		return Maximum;
	}

	if (Amount < Minimum)
	{
		return Minimum;
	}

	return Amount;
}

GameValue TextLayoutLogic::Cosine(Engine& Runtime, GameValue Angle)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	return TextLayoutLogic::Sine(Runtime, IntMath::Add(Angle, 90));
}

GameValue TextLayoutLogic::DirectionAngle(
	Engine& Runtime, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	const GameValue AdjustedEndX = IntMath::Subtract(EndX, StartX);
	const GameValue AdjustedEndY = IntMath::Subtract(EndY, StartY);

	if ((AdjustedEndX >= 0) && (AdjustedEndY > 0))
	{
		if (AdjustedEndX < AdjustedEndY)
		{
			return IntMath::Subtract(90, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndX, AdjustedEndY));
		}

		if (AdjustedEndX > AdjustedEndY)
		{
			return TextLayoutLogic::LookupAngle(Runtime, AdjustedEndY, AdjustedEndX);
		}

		if (AdjustedEndX != AdjustedEndY)
		{
			return 90;
		}

		return 45;
	}

	if ((AdjustedEndX < 0) && (AdjustedEndY >= 0))
	{
		if (TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX) < AdjustedEndY)
		{
			return IntMath::Add(90, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndX, AdjustedEndY));
		}

		if (TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX) > AdjustedEndY)
		{
			return IntMath::Subtract(180, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndY, AdjustedEndX));
		}

		if (TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX) == AdjustedEndY)
		{
			return 135;
		}

		return 180;
	}

	if ((AdjustedEndX <= 0) && (AdjustedEndY < 0))
	{
		const GameValue AbsoluteValue = TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX);

		if (AbsoluteValue < TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndY))
		{
			return IntMath::Subtract(270, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndX, AdjustedEndY));
		}

		const GameValue AbsoluteValue2 = TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX);

		if (AbsoluteValue2 > TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndY))
		{
			return IntMath::Add(180, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndY, AdjustedEndX));
		}

		const GameValue AbsoluteValue3 = TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndX);

		if (AbsoluteValue3 == TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndY))
		{
			return 225;
		}

		return 270;
	}

	if (AdjustedEndX <= 0)
	{
		return 0;
	}

	if (AdjustedEndY >= 0)
	{
		return 0;
	}

	if (AdjustedEndX < TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndY))
	{
		return IntMath::Add(270, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndX, AdjustedEndY));
	}

	if (AdjustedEndX > TextLayoutLogic::AbsoluteValue(Runtime, AdjustedEndY))
	{
		return IntMath::Subtract(360, TextLayoutLogic::LookupAngle(Runtime, AdjustedEndY, AdjustedEndX));
	}

	return 315;
}

void TextLayoutLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	const GameValue Random = Runtime.New(Kind::Random);
	Runtime.SeedRandom(Random);
	Runtime.SetStatic(Kind::TextLayout, Shared::TextLayoutRandom, Random);
	Runtime.SetStatic(
		Kind::TextLayout, Shared::TextLayoutSineTable, Runtime.LoadTable(GameTables::TextLayoutSineTable));
	Runtime.SetStatic(
		Kind::TextLayout, Shared::TextLayoutAngleTable, Runtime.LoadTable(GameTables::TextLayoutAngleTable));
}

void TextLayoutLogic::InitializeTextLayout(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue TextLayoutLogic::LookupAngle(Engine& Runtime, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	const GameValue ScaledDeltaX = IntMath::ShiftLeft(TextLayoutLogic::AbsoluteValue(Runtime, DeltaX), 10);
	const GameValue AbsoluteValue = Runtime.Divide(ScaledDeltaX, TextLayoutLogic::AbsoluteValue(Runtime, DeltaY));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Static(Kind::TextLayout, Shared::TextLayoutAngleTable));
		Index = IntMath::Add(Index, 1))
	{
		if (AbsoluteValue <= Runtime.At(Runtime.Static(Kind::TextLayout, Shared::TextLayoutAngleTable), Index))
		{
			return Index;
		}
	}

	return 0;
}

GameValue TextLayoutLogic::Maximum(Engine& Runtime, GameValue Left, GameValue Right)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (Left < Right)
	{
		return Right;
	}

	return Left;
}

GameValue TextLayoutLogic::Minimum(Engine& Runtime, GameValue Left, GameValue Right)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (Left < Right)
	{
		return Left;
	}

	return Right;
}

GameValue TextLayoutLogic::RandomBelow(Engine& Runtime, GameValue ExclusiveLimit)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (ExclusiveLimit == 0)
	{
		return 0;
	}

	return TextLayoutLogic::AbsoluteValue(Runtime,
		Runtime.Remainder(
			Runtime.NextRandomInt(Runtime.Static(Kind::TextLayout, Shared::TextLayoutRandom)), ExclusiveLimit));
}

GameValue TextLayoutLogic::RandomInRange(Engine& Runtime, GameValue Minimum, GameValue Maximum)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	return IntMath::Add(
		Minimum, TextLayoutLogic::RandomBelow(Runtime, IntMath::Add(IntMath::Subtract(Maximum, Minimum), 1)));
}

GameValue TextLayoutLogic::ScaleRatio(Engine& Runtime, GameValue Numerator, GameValue Scale, GameValue Denominator)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	if (Numerator == 0)
	{
		return 0;
	}

	if (Scale == 0)
	{
		return 0;
	}

	if (Denominator == 0)
	{
		return 0;
	}

	if (Numerator == Scale)
	{
		return Denominator;
	}

	return Runtime.Divide(IntMath::Multiply(Numerator, Denominator), Scale);
}

GameValue TextLayoutLogic::Sine(Engine& Runtime, GameValue Angle)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	const GameValue Remainder = Runtime.Remainder(Angle, 360);
	GameValue Index = Remainder;

	if (Remainder < 0)
	{
		Index = IntMath::Add(Remainder, 360);
	}

	if (Index <= 90)
	{
		return Runtime.At(Runtime.Static(Kind::TextLayout, Shared::TextLayoutSineTable), Index);
	}

	if (Index <= 180)
	{
		const GameValue SineTable2 = Runtime.Static(Kind::TextLayout, Shared::TextLayoutSineTable);
		return Runtime.At(SineTable2, IntMath::Subtract(180, Index));
	}

	if (Index <= 270)
	{
		const GameValue SineTable2 = Runtime.Static(Kind::TextLayout, Shared::TextLayoutSineTable);
		return IntMath::Subtract(0, Runtime.At(SineTable2, IntMath::Subtract(Index, 180)));
	}

	const GameValue SineTable = Runtime.Static(Kind::TextLayout, Shared::TextLayoutSineTable);
	return IntMath::Subtract(0, Runtime.At(SineTable, IntMath::Subtract(360, Index)));
}

GameValue TextLayoutLogic::WrapText(Engine& Runtime, GameValue Text, GameValue LineWidth)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	return TextLayoutLogic::WrapWithFont(Runtime, Text, KeyMapLogic::GetFont(Runtime), LineWidth);
}

GameValue TextLayoutLogic::WrapWithFont(Engine& Runtime, GameValue Text, GameValue Font, GameValue LineWidth)
{
	Frame Scope(Runtime, Kind::TextLayout, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	const GameValue StringLength = Runtime.TextLength(Text);
	GameValue Total = 0;
	GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	for (GameValue Index = 0; Index < StringLength; Index = IntMath::Add(Index, 1))
	{
		const GameValue StringCharAt = Runtime.CharacterAt(Text, Index);
		const GameValue FontCharWidth = Runtime.CharacterWidth(Font, StringCharAt);

		switch (int(StringCharAt))
		{
			case 124:
			{
				Index = IntMath::Add(Index, 1);

				if (Runtime.CharacterAt(Text, Index) == 114)
				{
					Total = 0;
					Runtime.AppendElement(Collection, Runtime.FinishText(TextBuffer));
					TextBuffer = Runtime.New(Kind::StringBuffer);
				}

				break;
			}
			default:
			{
				if (IntMath::Add(Total, FontCharWidth) >= LineWidth)
				{
					Total = 0;
					Runtime.AppendElement(Collection, Runtime.FinishText(TextBuffer));
					TextBuffer = Runtime.New(Kind::StringBuffer);
				}

				static_cast<void>(Runtime.AppendCharacter(TextBuffer, StringCharAt));
				Total = IntMath::Add(Total, FontCharWidth);
				break;
			}
		}
	}

	Runtime.AppendElement(Collection, Runtime.FinishText(TextBuffer));
	const GameValue WrapWithFontRows = Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Collection));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(WrapWithFontRows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue CollectionEntry = Runtime.At(Collection, RowIndex);
		Runtime.Check(CollectionEntry, Kind::String);
		Runtime.SetAt(WrapWithFontRows, RowIndex, CollectionEntry);
	}

	return WrapWithFontRows;
}
