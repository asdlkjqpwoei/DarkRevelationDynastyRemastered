#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void HudPainterLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
}

bool HudPainterLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(GameLoopLogic::ClearPauseOverlayVisible(Runtime, GameLoopLogic::Instance(Runtime), 0));
	return false;
}

void HudPainterLogic::InitializeHudPainter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool HudPainterLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void HudPainterLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void InterfaceImagesLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Player = CombatLogic::GetPlayer(Runtime, Runtime.Field(Self, FieldId::InterfaceImagesCombat));
	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Self, FieldId::InterfaceImagesHudFrame), 0, 0, 0);

	if (Runtime.Field(Self, FieldId::InterfaceImagesHitFlashTicks) > 0)
	{
		if (Runtime.Remainder(Runtime.Field(Self, FieldId::InterfaceImagesHitFlashTicks), 2) == 0)
		{
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(Self, FieldId::InterfaceImagesRightButton),
				LayoutRules::InterfaceImagesDrawImageX,
				LayoutRules::InterfaceImagesDrawImageY,
				33);
		}
		else
		{
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(Self, FieldId::InterfaceImagesLeftButton),
				LayoutRules::InterfaceImagesDrawImageX,
				LayoutRules::InterfaceImagesDrawImageY,
				33);
		}

		Runtime.SetField(Self,
			FieldId::InterfaceImagesHitFlashTicks,
			IntMath::Subtract(Runtime.Field(Self, FieldId::InterfaceImagesHitFlashTicks), 1));
	}
	else
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(Self, FieldId::InterfaceImagesLeftButton),
			LayoutRules::InterfaceImagesDrawImageX,
			LayoutRules::InterfaceImagesDrawImageY,
			33);
	}

	const GameValue Health = HeroActorLogic::Health(Runtime, Player);
	const GameValue ScaleRatio =
		TextLayoutLogic::ScaleRatio(Runtime, Health, HeroActorLogic::MaxHealth(Runtime, Player), 89);
	const GameValue Mana = HeroActorLogic::Mana(Runtime, Player);
	const GameValue ScaleRatio2 =
		TextLayoutLogic::ScaleRatio(Runtime, Mana, HeroActorLogic::MaxMana(Runtime, Player), 89);
	const GameValue Experience = SaveGameLogic::Experience(Runtime);
	const GameValue ScaleRatio3 = TextLayoutLogic::ScaleRatio(
		Runtime, Experience, HeroStatsLogic::GetExperienceThreshold(Runtime, SaveGameLogic::CurrentHero(Runtime)), 88);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText),
		LayoutRules::InterfaceImagesDrawImageXStep2,
		LayoutRules::InterfaceImagesDrawImageYStep2,
		36);
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::InterfaceImagesDraw4X,
		Runtime.NumberText(HeroActorLogic::CollisionExtent(Runtime, Player)),
		LayoutRules::InterfaceImagesDraw4OriginX,
		LayoutRules::InterfaceImagesDraw4OriginY,
		LayoutRules::InterfaceImagesDraw4Width);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::InterfaceImagesDrawSetClipX,
		LayoutRules::InterfaceImagesDrawSetClipY,
		ScaleRatio,
		LayoutRules::InterfaceImagesDrawSetClipHeight);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::InterfaceImagesHudIcon),
		LayoutRules::InterfaceImagesDrawImageXStep3,
		LayoutRules::InterfaceImagesDrawImageYStep3,
		0);
	const GameValue Index = Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 89);
	const GameValue HudMask = Runtime.Field(Self, FieldId::InterfaceImagesHudMask);
	DrawingContextLogic::DrawImage(
		Runtime, Context, HudMask, IntMath::Add(Index, 44), LayoutRules::InterfaceImagesDrawImageYStep3, 0);
	const GameValue HudMask2 = Runtime.Field(Self, FieldId::InterfaceImagesHudMask);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudMask2,
		IntMath::Subtract(IntMath::Add(Index, 44), 89),
		LayoutRules::InterfaceImagesDrawImageYStep3,
		0);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::InterfaceImagesDrawSetClipX,
		LayoutRules::InterfaceImagesDrawSetClipYStep2,
		ScaleRatio2,
		LayoutRules::InterfaceImagesDrawSetClipHeightStep2);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::InterfaceImagesClassIcon),
		LayoutRules::InterfaceImagesDrawImageXStep3,
		LayoutRules::InterfaceImagesDrawImageYStep4,
		0);
	const GameValue HudMask3 = Runtime.Field(Self, FieldId::InterfaceImagesHudMask);
	DrawingContextLogic::DrawImage(
		Runtime, Context, HudMask3, IntMath::Add(Index, 44), LayoutRules::InterfaceImagesDrawImageYStep4, 0);
	const GameValue HudMask4 = Runtime.Field(Self, FieldId::InterfaceImagesHudMask);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		HudMask4,
		IntMath::Subtract(IntMath::Add(Index, 44), 89),
		LayoutRules::InterfaceImagesDrawImageYStep4,
		0);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::InterfaceImagesDrawSetClipXStep2,
		LayoutRules::InterfaceImagesDrawSetClipYStep3,
		ScaleRatio3,
		LayoutRules::InterfaceImagesDrawSetClipHeightStep3);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::InterfaceImagesHudOverlay),
		LayoutRules::InterfaceImagesDrawImageXStep4,
		LayoutRules::InterfaceImagesDrawImageYStep5,
		0);
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	const GameValue Index2 =
		IntMath::Subtract(Runtime.BitmapWidth(Runtime.Field(Self, FieldId::InterfaceImagesHudFrame)), 40);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons),
		0,
		0,
		16,
		16,
		0,
		Index2,
		LayoutRules::InterfaceImagesDrawRegionY,
		36);
	const GameValue Index3 = IntMath::Add(Index2, 16);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::InterfaceImagesDrawLabel));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::InterfaceImagesDraw4X,
		Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.NumberText(SaveGameLogic::ItemCount(Runtime, 0)))),
		Index3,
		LayoutRules::InterfaceImagesDraw4OriginYStep2,
		LayoutRules::InterfaceImagesDraw4Width);
}

void InterfaceImagesLogic::Draw2(Engine& Runtime, GameValue Context)
{
	Frame Scope(Runtime, Kind::InterfaceImages, __FUNCTION__);

	GameValue Index = 2;

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue SkillDefinition = HeroStatsLogic::SkillAt(Runtime, SaveGameLogic::CurrentHero(Runtime), Index2);

		if (SkillDefinition != 0)
		{
			SkillDefinitionLogic::Draw2(
				Runtime, SkillDefinition, Context, IntMath::Add(Index, 2), LayoutRules::InterfaceImagesDraw22Y, 0);
			const GameValue Mana = HeroStatsLogic::GetMana(Runtime, SaveGameLogic::CurrentHero(Runtime));

			if (Mana < SkillDefinitionLogic::ManaCost(Runtime, SkillDefinition))
			{
				const GameValue SkillMask =
					Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillMask);
				DrawingContextLogic::DrawImage(
					Runtime, Context, SkillMask, IntMath::Add(Index, 2), LayoutRules::InterfaceImagesDraw2ImageY, 20);
			}

			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinSkillForeground),
				Index,
				LayoutRules::InterfaceImagesDraw2ImageYStep2,
				20);

			Runtime.DrawKey(Context, Runtime.SkillHint(Index2), Index + 10, LayoutRules::InterfaceImagesDraw24OriginY);
		}

		Index = IntMath::Add(Index, 22);
	}
}

void InterfaceImagesLogic::Draw3(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceImagesLogic::Draw(Runtime, Self, Context);
	InterfaceImagesLogic::Draw2(Runtime, Context);
}

GameValue InterfaceImagesLogic::GetCombat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::InterfaceImagesCombat);
}

void InterfaceImagesLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InterfaceImages, __FUNCTION__);

	Runtime.SetStatic(Kind::InterfaceImages,
		Shared::InterfaceImagesClassIcons,
		Runtime.LoadTable(GameTables::InterfaceImagesClassIcons));
}

void InterfaceImagesLogic::InitializeInterfaceImages(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::InterfaceImagesCombat, Combat);

	try
	{
		Runtime.SetField(Self,
			FieldId::InterfaceImagesHudFrame,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi001Png)));
		Runtime.SetField(Self,
			FieldId::InterfaceImagesHudIcon,
			Runtime.At(Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinClassImages), 0));
		const GameValue ClassImages =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinClassImages);
		const GameValue ClassIcons = Runtime.Static(Kind::InterfaceImages, Shared::InterfaceImagesClassIcons);
		Runtime.SetField(Self,
			FieldId::InterfaceImagesClassIcon,
			Runtime.At(ClassImages,
				Runtime.At(ClassIcons, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)))));
		Runtime.SetField(Self,
			FieldId::InterfaceImagesHudOverlay,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi009Png)));
		Runtime.SetField(Self,
			FieldId::InterfaceImagesHudMask,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMaskUi006Png)));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgUiUiFace));
		const GameValue TextBuilder2 = Runtime.AppendNumber(
			TextBuilder, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)));
		Runtime.SetField(Self,
			FieldId::InterfaceImagesLeftButton,
			GameLoopLogic::LoadBitmapResource(
				Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathPng)))));
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(ResourceNames::PathResImgUiUiFace));
		const GameValue TextBuilder4 = Runtime.AppendNumber(
			TextBuilder3, HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)));
		Runtime.SetField(Self,
			FieldId::InterfaceImagesRightButton,
			GameLoopLogic::LoadBitmapResource(Runtime,
				Runtime.FinishText(Runtime.AppendText(TextBuilder4, Runtime.Intern(ResourceNames::PathPng2)))));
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

void InterfaceImagesLogic::Refresh(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void InterfaceImagesLogic::ReleaseImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::InterfaceImagesHudFrame, 0);
	Runtime.SetField(Self, FieldId::InterfaceImagesHudIcon, 0);
	Runtime.SetField(Self, FieldId::InterfaceImagesClassIcon, 0);
	Runtime.SetField(Self, FieldId::InterfaceImagesHudOverlay, 0);
	Runtime.SetField(Self, FieldId::InterfaceImagesLeftButton, 0);
	Runtime.SetField(Self, FieldId::InterfaceImagesRightButton, 0);
}

void InterfaceImagesLogic::StartHitFlash(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::InterfaceImagesHitFlashTicks, CombatRules::InterfaceImagesStartHitFlashHitFlashTicks);
}

void InterfaceSkinLogic::Draw10(Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue Text = Runtime.NumberText(SaveGameLogic::Gold(Runtime));
	static_cast<void>(Runtime.TextLength(Text));
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance),
			FieldId::InterfaceSkinSecondaryBackground),
		X,
		Y,
		40);
	const GameValue AdjustedX = IntMath::Add(X, LayoutRules::InterfaceSkinDraw10XOffset);
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::InterfaceSkinDraw104X,
		Text,
		AdjustedX,
		Y,
		LayoutRules::InterfaceSkinDraw104Width);
}

void InterfaceSkinLogic::Draw11(Engine& Runtime, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinConfirmButton),
		0,
		Y,
		36);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinBackButton),
		X,
		Y,
		40);
}

void InterfaceSkinLogic::Draw12(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	DrawingContextLogic::Translate(Runtime, Context, X, Y);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinCursor),
		0,
		0,
		9,
		9,
		0,
		0,
		0,
		20);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinCursor),
		9,
		0,
		9,
		9,
		0,
		OriginX,
		0,
		24);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinCursor),
		0,
		9,
		9,
		9,
		0,
		0,
		OriginY,
		36);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinCursor),
		9,
		9,
		9,
		9,
		0,
		OriginX,
		OriginY,
		40);
	const GameValue AdjustedX = IntMath::Subtract(0, X);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedX, IntMath::Subtract(0, Y));
}

void InterfaceSkinLogic::Draw13(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	DrawingContextLogic::Translate(Runtime, Context, X, Y);
	GameValue Index = IntMath::Subtract(OriginX, 1);
	GameValue Index2 = IntMath::Subtract(OriginY, 1);

	for (GameValue Index3 = 0;
		Index3 < Runtime.Length(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinMenuColors));
		Index3 = IntMath::Add(Index3, 1))
	{
		DrawingContextLogic::SetColor(
			Runtime, Context, Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinMenuColors), Index3));
		DrawingContextLogic::DrawRectangle(Runtime, Context, Index3, Index3, Index, Index2);
		Index = IntMath::Add(Index, -2);
		Index2 = IntMath::Add(Index2, -2);
	}

	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFour),
		0,
		0,
		20);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFour),
		2,
		OriginX,
		0,
		24);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFour),
		1,
		0,
		OriginY,
		36);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFour),
		3,
		OriginX,
		OriginY,
		40);
	const GameValue AdjustedX = IntMath::Subtract(0, X);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedX, IntMath::Subtract(0, Y));
}

void InterfaceSkinLogic::Draw14(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue DrawMode, GameValue)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue StringLength = Runtime.TextLength(X);

	GameValue Amount = IntMath::Subtract(Y, IntMath::ShiftRight(IntMath::Multiply(StringLength, 13), 1));
	const GameValue DeltaDrawMode = IntMath::Subtract(DrawMode, 6);

	for (GameValue Index = 0; Index < StringLength; Index = IntMath::Add(Index, 1))
	{
		const GameValue HashtableL = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinHashtable);
		const GameValue CachedResource =
			Runtime.LookupEntry(HashtableL, Runtime.Substring(X, Index, IntMath::Add(Index, 1)));
		Runtime.Check(CachedResource, Kind::Byte);

		if (CachedResource != 0)
		{
			const GameValue ByteByteValue = Runtime.UnboxByte(CachedResource);
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinWords);
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				Instance,
				IntMath::Multiply(ByteByteValue, 13),
				0,
				13,
				13,
				0,
				Amount,
				DeltaDrawMode,
				0);
		}

		Amount = IntMath::Add(Amount, 13);
	}
}

void InterfaceSkinLogic::Draw2(Engine& Runtime, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue Instance = Runtime.Field(
		Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinChatIcon);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Instance,
		IntMath::Multiply(
			IntMath::ShiftRight(Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 12), 2),
			20),
		0,
		20,
		20,
		0,
		X,
		Y,
		33);
}

void InterfaceSkinLogic::Draw3(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue Remainder = Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), OriginY);
	const GameValue ScaledOriginY = IntMath::ShiftRight(OriginY, 1);

	switch (int(OriginX))
	{
		case 0:
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFive);
			const GameValue Matches = Remainder >= ScaledOriginY;
			const GameValue Draw3Part = 5;
			const GameValue Draw3Part2 = Matches == 0 ? 4 : 0;
			DrawingContextLogic::DrawTransformedImage(
				Runtime, Context, Instance, Draw3Part, IntMath::Add(X, Draw3Part2), Y, 6);
			return;
		}
		case 1:
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFive);
			const GameValue Matches = Remainder >= ScaledOriginY;
			const GameValue Draw3Part = 1;
			const GameValue Draw3Part2 = Matches == 0 ? 4 : 0;
			DrawingContextLogic::DrawTransformedImage(
				Runtime, Context, Instance, Draw3Part, X, IntMath::Add(Y, Draw3Part2), 17);
			return;
		}
		case 2:
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFive);
			const GameValue Matches = Remainder >= ScaledOriginY;
			const GameValue Draw3Part = 6;
			const GameValue Draw3Part2 = Matches == 0 ? 4 : 0;
			DrawingContextLogic::DrawTransformedImage(
				Runtime, Context, Instance, Draw3Part, IntMath::Subtract(X, Draw3Part2), Y, 10);
			return;
		}
		case 3:
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFive);
			const GameValue Draw3Part = Remainder < ScaledOriginY ? 4 : 0;
			DrawingContextLogic::DrawImage(Runtime, Context, Instance, X, IntMath::Subtract(Y, Draw3Part), 33);
			return;
		}
		default:
		{
			return;
		}
	}
}

void InterfaceSkinLogic::Draw4(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY, GameValue Width)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue IconRegionEntry =
		Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 0);
	DrawingContextLogic::Translate(Runtime, Context, OriginX, OriginY);
	const GameValue StringLength = Runtime.TextLength(Y);

	const GameValue Index = IntMath::Multiply(StringLength, IconRegionEntry);
	GameValue Total = 0;
	GameValue Draw4Part = 0;

	if (IntMath::And(Width, 1) != 0)
	{
		Total = IntMath::Subtract(0, IntMath::ShiftRight(Index, 1));
	}
	else
	{
		if (IntMath::And(Width, 8) != 0)
		{
			Total = IntMath::Subtract(0, Index);
		}
	}

	if (IntMath::And(Width, 2) != 0)
	{
		Draw4Part = IntMath::Subtract(0,
			IntMath::ShiftRight(
				Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 1),
				1));
	}
	else
	{
		if (IntMath::And(Width, 32) != 0)
		{
			Draw4Part = IntMath::Subtract(
				0, Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 1));
		}
	}

	GameValue Index2 = 0;

	GameValue Draw4Part2 = 0;

	while (Index2 < StringLength)
	{
		const GameValue StringCharAt = Runtime.CharacterAt(Y, Index2);

		switch (int(StringCharAt))
		{
			case 35:
			{
				Draw4Part2 = 11;
				break;
			}
			case 37:
			{
				Draw4Part2 = 16;
				break;
			}
			case 42:
			{
				Draw4Part2 = 12;
				break;
			}
			case 43:
			{
				Draw4Part2 = 13;
				break;
			}
			case 45:
			{
				Draw4Part2 = 14;
				break;
			}
			case 47:
			{
				Draw4Part2 = 10;
				break;
			}
			case 120:
			{
				Draw4Part2 = 15;
				break;
			}
			default:
			{
				Draw4Part2 = IntMath::Subtract(StringCharAt, 48);
				break;
			}
		}

		const GameValue Draw4Entry =
			Runtime.At(Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance),
						   FieldId::InterfaceSkinMenuIcons),
				X);
		const GameValue IconRegionEntry2 = IntMath::Multiply(Draw4Part2,
			Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 0));
		const GameValue IconRegionEntry3 =
			Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 0);
		DrawingContextLogic::DrawRegion(Runtime,
			Context,
			Draw4Entry,
			IconRegionEntry2,
			0,
			IconRegionEntry3,
			Runtime.At(Runtime.At(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions), X), 1),
			0,
			Total,
			Draw4Part,
			20);
		Total = IntMath::Add(Total, IconRegionEntry);
		Index2 = IntMath::Add(Index2, 1);
	}

	const GameValue DeltaOriginX = IntMath::Subtract(0, OriginX);
	DrawingContextLogic::Translate(Runtime, Context, DeltaOriginX, IntMath::Subtract(0, OriginY));
}

void InterfaceSkinLogic::Draw5(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	const GameValue ImageHeight = Runtime.BitmapHeight(Runtime.Field(
		Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinBorderNine));
	const GameValue ScaledOriginX = IntMath::ShiftRight(OriginX, 1);
	GameValue Index = 0;
	DrawingContextLogic::Translate(Runtime, Context, X, Y);
	DrawingContextLogic::SetClip(Runtime, Context, 0, 0, OriginX, OriginY);

	while (Index < OriginY)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinBorderNine),
			ScaledOriginX,
			Index,
			24);
		DrawingContextLogic::DrawTransformedImage(Runtime,
			Context,
			Runtime.Field(
				Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinBorderNine),
			2,
			ScaledOriginX,
			Index,
			0);
		Index = IntMath::Add(Index, ImageHeight);
	}

	const GameValue AdjustedX = IntMath::Subtract(0, X);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedX, IntMath::Subtract(0, Y));
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

void InterfaceSkinLogic::Draw6(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb1C0201);
	DrawingContextLogic::FillRectangle(Runtime, Context, X, Y, OriginX, OriginY);
	InterfaceSkinLogic::Draw13(Runtime, Context, X, Y, OriginX, OriginY);
}

void InterfaceSkinLogic::Draw7(
	Engine& Runtime, GameValue Context, GameValue, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	InterfaceSkinLogic::Draw8(Runtime, Context, 0, 0, Y, OriginX, OriginY);
}

void InterfaceSkinLogic::Draw8(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY, GameValue Width)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	GameValue Index = 0;
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime, Context, Y, OriginX, OriginY, Width);

	while (Index < Width)
	{
		const GameValue Draw8Entry =
			Runtime.At(Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance),
						   FieldId::InterfaceSkinMenuFrames),
				X);
		DrawingContextLogic::DrawImage(Runtime, Context, Draw8Entry, Y, IntMath::Add(OriginX, Index), 20);
		Index = IntMath::Add(Index, 16);
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

void InterfaceSkinLogic::Draw9(
	Engine& Runtime, GameValue Context, GameValue X, GameValue Y, GameValue OriginX, GameValue OriginY)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue AdjustedX = IntMath::Add(X, LayoutRules::InterfaceSkinDraw9XOffset);
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::InterfaceSkinDraw9YOffset);
	const GameValue DeltaOriginX = IntMath::Subtract(OriginX, LayoutRules::InterfaceSkinDraw9OriginXOffset);
	InterfaceSkinLogic::Draw8(Runtime,
		Context,
		0,
		AdjustedX,
		AdjustedY,
		DeltaOriginX,
		IntMath::Subtract(OriginY, LayoutRules::InterfaceSkinDraw9OriginYOffset));
	InterfaceSkinLogic::Draw13(Runtime, Context, X, Y, OriginX, OriginY);
}

GameValue InterfaceSkinLogic::GetInstance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	return Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
}

void InterfaceSkinLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue InterfaceSkin = Runtime.New(Kind::InterfaceSkin);
	InterfaceSkinLogic::InitializeInterfaceSkin(Runtime, InterfaceSkin);
	Runtime.SetStatic(Kind::InterfaceSkin, Shared::InterfaceSkinInstance, InterfaceSkin);
	Runtime.SetStatic(
		Kind::InterfaceSkin, Shared::InterfaceSkinIconRegions, Runtime.LoadTable(GameTables::InterfaceSkinIconRegions));
	Runtime.SetStatic(
		Kind::InterfaceSkin, Shared::InterfaceSkinMenuColors, Runtime.LoadTable(GameTables::InterfaceSkinMenuColors));
	const GameValue Hashtable = Runtime.New(Kind::Hashtable);
	Runtime.ClearCollection(Hashtable);
	Runtime.SetStatic(Kind::InterfaceSkin, Shared::InterfaceSkinHashtable, Hashtable);
	const GameValue Text = Runtime.Intern(GameMessages::InterfaceSkinInitializeLabel);
	GameValue Index = 0;

	while (Index < Runtime.TextLength(Text))
	{
		const GameValue HashtableL = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinHashtable);
		const GameValue Substring = Runtime.Substring(Text, Index, IntMath::Add(Index, 1));
		const GameValue Byte = Runtime.New(Kind::Byte);
		Runtime.BoxInteger(Byte, Index);
		static_cast<void>(Runtime.PutEntry(HashtableL, Substring, Byte));
		Index = int8_t(IntMath::Add(Index, 1));
	}
}

void InterfaceSkinLogic::InitializeInterfaceSkin(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void InterfaceSkinLogic::LoadImages(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InterfaceSkin, __FUNCTION__);

	const GameValue Instance = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance,
		FieldId::InterfaceSkinWords,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiWordPng)));
	const GameValue Instance2 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance2,
		FieldId::InterfaceSkinBorderFive,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang5Png)));
	const GameValue Instance3 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance3,
		FieldId::InterfaceSkinBorderOrnament,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang5WenshiPng)));
	const GameValue Instance4 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance4,
		FieldId::InterfaceSkinBorderThree,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang3Png)));
	const GameValue Instance5 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance5,
		FieldId::InterfaceSkinBorderOne,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang1Png)));
	const GameValue Instance6 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance6,
		FieldId::InterfaceSkinDefaultBorder,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuangPng)));
	const GameValue Instance7 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance7,
		FieldId::InterfaceSkinBorderNine,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang9Png)));
	const GameValue Instance8 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance8,
		FieldId::InterfaceSkinBorderEighteen,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiBiankuang18Png)));
	const GameValue Instance9 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance9,
		FieldId::InterfaceSkinPrimaryBackground,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiJiemian01Png)));
	const GameValue Instance10 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance10,
		FieldId::InterfaceSkinSecondaryBackground,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiJiemian02Png)));
	const GameValue Instance11 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance11,
		FieldId::InterfaceSkinEquipmentIcons,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiEquipIconPng)));
	const GameValue Instance12 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance12,
		FieldId::InterfaceSkinTypeIcons,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiTubiao0Png)));
	const GameValue Instance13 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance13,
		FieldId::InterfaceSkinItemIcons,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiPropsIconPng)));
	const GameValue Instance14 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance14,
		FieldId::InterfaceSkinSkillIcons,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiSkillIconPng)));
	const GameValue Instance15 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance15,
		FieldId::InterfaceSkinSkillMask,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMaskUiSkillMaskPng)));
	const GameValue Instance16 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance16,
		FieldId::InterfaceSkinSkillForeground,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiSkillForePng)));
	const GameValue Instance17 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance17,
		FieldId::InterfaceSkinCursor,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiCursorPng)));
	const GameValue Instance18 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance18,
		FieldId::InterfaceSkinMenuOne,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiCaidan01Png)));
	const GameValue Instance19 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance19,
		FieldId::InterfaceSkinMenuTwo,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiCaidan02Png)));
	const GameValue Instance20 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance20, FieldId::InterfaceSkinMenuFrames, Runtime.Array(Kind::ArrayOfObject, 2));
	const GameValue Instance35 = Runtime.Field(
		Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFrames);
	Runtime.SetAt(Instance35,
		0,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMaskUiCaidan0Png)));
	const GameValue Instance36 = Runtime.Field(
		Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuFrames);
	Runtime.SetAt(Instance36,
		1,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMaskUiCaidan1Png)));
	const GameValue Instance21 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance21,
		FieldId::InterfaceSkinMenuFour,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiCaidan04Png)));
	const GameValue Instance22 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance22,
		FieldId::InterfaceSkinMenuFive,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiCaidan05Png)));
	const GameValue Instance23 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance23,
		FieldId::InterfaceSkinChatIcon,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiChatIconPng)));
	const GameValue Instance25 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance25,
		FieldId::InterfaceSkinLevelText,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiLvPng)));
	const GameValue Instance26 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance26,
		FieldId::InterfaceSkinMissText,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiMissPng)));
	const GameValue Instance27 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance27,
		FieldId::InterfaceSkinEquippedArrow,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiEquipedArrowPng)));
	const GameValue Instance28 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance28,
		FieldId::InterfaceSkinAttributeLabels,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiAttribWordPng)));
	const GameValue LoadImagesCells = Runtime.LoadTable(GameTables::InterfaceSkinLoadImagesCells);

	const GameValue Instance29 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance29,
		FieldId::InterfaceSkinClassImages,
		Runtime.Array(Kind::ArrayOfObject, Runtime.Length(LoadImagesCells)));

	for (GameValue NumberIndex = 0; NumberIndex < Runtime.Length(LoadImagesCells);
		NumberIndex = IntMath::Add(NumberIndex, 1))
	{
		const GameValue Instance37 = Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinClassImages);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgUiUi00));
		const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder, Runtime.At(LoadImagesCells, NumberIndex));
		Runtime.SetAt(Instance37,
			NumberIndex,
			GameLoopLogic::LoadBitmapResource(
				Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathPng)))));
	}

	const GameValue Instance30 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance30, FieldId::InterfaceSkinMenuIcons, Runtime.Array(Kind::ArrayOfObject, 5));

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance),
					   FieldId::InterfaceSkinMenuIcons));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Instance38 = Runtime.Field(
			Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance), FieldId::InterfaceSkinMenuIcons);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgUiUiShuzi)), RowIndex);
		Runtime.SetAt(Instance38,
			RowIndex,
			GameLoopLogic::LoadBitmapResource(
				Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathPng)))));
	}

	const GameValue Instance31 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance31,
		FieldId::InterfaceSkinConfirmButton,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiOkPng)));
	const GameValue Instance32 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance32,
		FieldId::InterfaceSkinBackButton,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiBkPng)));
	const GameValue Instance33 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance33,
		FieldId::InterfaceSkinSystemIcon,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiSysPng)));
	static_cast<void>(GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiFucPng)));
	const GameValue Instance34 = Runtime.Static(Kind::InterfaceSkin, Shared::InterfaceSkinInstance);
	Runtime.SetField(Instance34,
		FieldId::InterfaceSkinHeroNames,
		GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiHeroNamePng)));
}

void InventoryImagesLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);

	if (Runtime.Field(Self, FieldId::InventoryImagesCombatActor) != 0)
	{
		if (WorldObjectLogic::IsActive(Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor)) == 0)
		{
			Runtime.SetField(Self, FieldId::InventoryImagesCombatActor, 0);
		}
		else
		{
			if (Runtime.Field(Self, FieldId::InventoryImagesActorIndex) <= 0)
			{
				Runtime.SetField(Self, FieldId::InventoryImagesCombatActor, 0);
			}
			else
			{
				Runtime.SetField(Self,
					FieldId::InventoryImagesActorIndex,
					IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryImagesActorIndex), 1));
				const GameValue CombatActor2 =
					ActorOwnerLogic::GetHealth(Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor));
				const GameValue CombatActor = TextLayoutLogic::ScaleRatio(Runtime,
					CombatActor2,
					CombatActorLogic::MaxHealth(Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor)),
					83);
				DrawingContextLogic::DrawImage(Runtime,
					Context,
					Runtime.Field(Self, FieldId::InventoryImagesPrimaryFrame),
					ScreenWidth,
					LayoutRules::InventoryImagesDrawImageY,
					24);
				const GameValue LevelText =
					Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText);
				DrawingContextLogic::DrawImage(Runtime,
					Context,
					LevelText,
					IntMath::Subtract(ScreenWidth, LayoutRules::InventoryImagesDrawScreenWidthOffset),
					LayoutRules::InventoryImagesDrawImageYStep2,
					36);
				const GameValue Text = Runtime.NumberText(ActorOwnerLogic::CollisionExtent(
					Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor)));
				InterfaceSkinLogic::Draw4(Runtime,
					Context,
					LayoutRules::InventoryImagesDraw4X,
					Text,
					IntMath::Add(IntMath::Subtract(ScreenWidth, LayoutRules::InventoryImagesDrawScreenWidthOffset), 18),
					LayoutRules::InventoryImagesDraw4OriginY,
					LayoutRules::InventoryImagesDraw4Width);
				const GameValue Index =
					IntMath::Add(ScreenWidth, LayoutRules::InventoryImagesDrawScreenWidthOffsetStep2);
				const GameValue AdjustedTextLayoutValue = IntMath::Subtract(83, CombatActor);
				const GameValue Index2 = IntMath::Add(Index, AdjustedTextLayoutValue);
				DrawingContextLogic::DrawRegion(Runtime,
					Context,
					Runtime.Field(Self, FieldId::InventoryImagesSecondaryFrame),
					AdjustedTextLayoutValue,
					0,
					CombatActor,
					7,
					0,
					Index2,
					LayoutRules::InventoryImagesDrawRegionY,
					0);
				DrawingContextLogic::SetColor(Runtime, Context, -559537);
				const GameValue ActorY = Runtime.Field(Self, FieldId::InventoryImagesActorY);
				const GameValue AdjustedActorY =
					IntMath::Subtract(ActorY, Runtime.Field(Self, FieldId::InventoryImagesActorX));
				DrawingContextLogic::FillRectangle(Runtime,
					Context,
					IntMath::Subtract(Index2, AdjustedActorY),
					LayoutRules::InventoryImagesDrawFillRectangleY,
					AdjustedActorY,
					LayoutRules::InventoryImagesDrawFillRectangleHeight);
				const GameValue ActorX = Runtime.Field(Self, FieldId::InventoryImagesActorX);
				Runtime.SetField(Self,
					FieldId::InventoryImagesActorY,
					std::max<GameValue>(
						ActorX, IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryImagesActorY), 1)));
				const GameValue DigitOffsets =
					Runtime.Static(Kind::InventoryImages, Shared::InventoryImagesDigitOffsets);
				DrawingContextLogic::SetColor(Runtime,
					Context,
					Runtime.At(DigitOffsets,
						CombatActorLogic::ActorDefinitionIndex(
							Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor))));
				const GameValue CombatActor3 =
					CombatActorLogic::DisplayName(Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor));
				DrawingContextLogic::DrawString(Runtime,
					Context,
					CombatActor3,
					IntMath::Subtract(ScreenWidth, LayoutRules::InventoryImagesDrawScreenWidthOffsetStep3),
					LayoutRules::InventoryImagesDrawStringY,
					40);
				const GameValue Index3 =
					IntMath::Subtract(ScreenWidth, LayoutRules::InventoryImagesDrawScreenWidthOffsetStep4);
				const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
				DrawingContextLogic::SetClip(Runtime,
					Context,
					IntMath::Subtract(Index3, 10),
					LayoutRules::InventoryImagesDrawSetClipY,
					LayoutRules::InventoryImagesDrawSetClipWidth,
					LayoutRules::InventoryImagesDrawSetClipHeight);
				const GameValue CombatActorF = Runtime.Field(Self, FieldId::InventoryImagesCombatActor);
				const GameValue Instance = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorBaseValues);
				AnimatedObjectLogic::Draw2(Runtime,
					CombatActorF,
					Context,
					Runtime.At(Instance,
						CombatActorLogic::GetActorIndex(
							Runtime, Runtime.Field(Self, FieldId::InventoryImagesCombatActor))),
					0,
					Index3,
					LayoutRules::InventoryImagesDraw2OriginY);
				DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
			}
		}
	}

	const GameValue CombatCurrentEnemy =
		Behavior::CombatCurrentEnemy(Runtime, InterfaceImagesLogic::GetCombat(Runtime, Self));

	if (CombatCurrentEnemy != 0)
	{
		const GameValue Index = IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 22);
		DrawingContextLogic::DrawImage(
			Runtime, Context, Runtime.Field(Self, FieldId::InventoryImagesPrimaryHighlight), 0, Index, 36);
		const GameValue LevelText =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText);
		DrawingContextLogic::DrawImage(
			Runtime, Context, LevelText, LayoutRules::InventoryImagesDrawImageX, IntMath::Subtract(Index, 15), 36);
		const GameValue Text = Runtime.NumberText(ActorOwnerLogic::CollisionExtent(Runtime, CombatCurrentEnemy));
		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::InventoryImagesDraw4X,
			Text,
			LayoutRules::InventoryImagesDraw4OriginX,
			IntMath::Subtract(Index, 15),
			LayoutRules::InventoryImagesDraw4Width);
		const GameValue CombatActor2 = ActorOwnerLogic::GetHealth(Runtime, CombatCurrentEnemy);
		const GameValue CombatActor = TextLayoutLogic::ScaleRatio(
			Runtime, CombatActor2, CombatActorLogic::MaxHealth(Runtime, CombatCurrentEnemy), 185);
		const GameValue SecondaryHighlight = Runtime.Field(Self, FieldId::InventoryImagesSecondaryHighlight);
		DrawingContextLogic::DrawRegion(Runtime,
			Context,
			SecondaryHighlight,
			0,
			0,
			CombatActor,
			7,
			0,
			LayoutRules::InventoryImagesDrawRegionX,
			IntMath::Subtract(Index, 12),
			0);
		DrawingContextLogic::SetColor(Runtime, Context, -559537);
		const GameValue CurrentValue = Runtime.Field(Self, FieldId::InventoryImagesCurrentValue);
		const GameValue AdjustedCurrentValue =
			IntMath::Subtract(CurrentValue, Runtime.Field(Self, FieldId::InventoryImagesPreviousValue));
		const GameValue AdjustedTextLayoutValue = IntMath::Add(CombatActor, 43);
		DrawingContextLogic::FillRectangle(Runtime,
			Context,
			AdjustedTextLayoutValue,
			IntMath::Subtract(Index, 12),
			AdjustedCurrentValue,
			LayoutRules::InventoryImagesDrawFillRectangleHeight);
		const GameValue PreviousValue = Runtime.Field(Self, FieldId::InventoryImagesPreviousValue);
		Runtime.SetField(Self,
			FieldId::InventoryImagesCurrentValue,
			std::max<GameValue>(
				PreviousValue, IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryImagesCurrentValue), 1)));
		const GameValue DigitOffsets = Runtime.Static(Kind::InventoryImages, Shared::InventoryImagesDigitOffsets);
		DrawingContextLogic::SetColor(Runtime,
			Context,
			Runtime.At(DigitOffsets, CombatActorLogic::ActorDefinitionIndex(Runtime, CombatCurrentEnemy)));
		const GameValue CombatActor3 = CombatActorLogic::DisplayName(Runtime, CombatCurrentEnemy);
		DrawingContextLogic::DrawString(
			Runtime, Context, CombatActor3, LayoutRules::InventoryImagesDrawStringX, IntMath::Subtract(Index, 12), 36);
		const GameValue Index2 = IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 22), 5);
		const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
		DrawingContextLogic::SetClip(Runtime,
			Context,
			LayoutRules::InventoryImagesDrawSetClipX,
			IntMath::Subtract(Index2, 48),
			LayoutRules::InventoryImagesDrawSetClipWidthStep2,
			LayoutRules::InventoryImagesDrawSetClipHeightStep2);
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorBaseValues);
		AnimatedObjectLogic::Draw2(Runtime,
			CombatCurrentEnemy,
			Context,
			Runtime.At(Instance, CombatActorLogic::GetActorIndex(Runtime, CombatCurrentEnemy)),
			0,
			LayoutRules::InventoryImagesDraw2OriginX,
			Index2);
		DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	}

	const GameValue Index4 = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 2);

	if (Runtime.Field(Self, FieldId::InventoryImagesDisplayTicks) > 0 &&
		Runtime.Field(Self, FieldId::InventoryImagesActorValue) > 1)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			Runtime.Field(Self, FieldId::InventoryImagesComboText),
			Index4,
			LayoutRules::InventoryImagesDrawImageYStep3,
			40);
		GameValue Index = IntMath::Add(Index4, -46);

		if (Runtime.Field(Self, FieldId::InventoryImagesActorVisible) != 0)
		{
			Runtime.SetField(Self, FieldId::InventoryImagesActorVisible, 0);
			Index = IntMath::Add(Index, -2);
		}

		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::InventoryImagesDraw4XStep2,
			Runtime.NumberText(Runtime.Field(Self, FieldId::InventoryImagesActorValue)),
			Index,
			LayoutRules::InventoryImagesDraw4OriginYStep2,
			LayoutRules::InventoryImagesDraw4WidthStep2);
	}

	InterfaceImagesLogic::Draw(Runtime, Self, Context);
	GameValue Index5 = 73;

	for (GameValue VectorKIndex = 0;
		VectorKIndex < Runtime.Length(Runtime.Field(Self, FieldId::InventoryImagesEntries));
		VectorKIndex = IntMath::Add(VectorKIndex, 1))
	{
		const GameValue EntrieEntry = Runtime.At(Runtime.Field(Self, FieldId::InventoryImagesEntries), VectorKIndex);
		Runtime.Check(EntrieEntry, Kind::Companion);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
		DrawingContextLogic::FillRectangle(Runtime,
			Context,
			LayoutRules::InventoryImagesDrawFillRectangleX,
			Index5,
			LayoutRules::InventoryImagesDrawFillRectangleWidth,
			LayoutRules::InventoryImagesDrawFillRectangleHeightStep2);
		DrawingContextLogic::SetColor(Runtime, Context, -3670016);
		const GameValue AdjustedIndex = IntMath::Add(Index5, 1);
		const GameValue CombatActor2 = ActorOwnerLogic::GetHealth(Runtime, EntrieEntry);
		DrawingContextLogic::FillRectangle(Runtime,
			Context,
			LayoutRules::InventoryImagesDrawFillRectangleXStep2,
			AdjustedIndex,
			TextLayoutLogic::ScaleRatio(Runtime, CombatActor2, Behavior::ActorOwnerMaxHealth(Runtime, EntrieEntry), 30),
			LayoutRules::InventoryImagesDrawFillRectangleHeightStep3);
		Index5 = IntMath::Add(Index5, 24);
	}

	InterfaceImagesLogic::Draw2(Runtime, Context);
}

void InventoryImagesLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::InventoryImages, __FUNCTION__);

	Runtime.SetStatic(Kind::InventoryImages,
		Shared::InventoryImagesDigitOffsets,
		Runtime.LoadTable(GameTables::InventoryImagesDigitOffsets));
}

void InventoryImagesLogic::InitializeInventoryImages(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceImagesLogic::InitializeInterfaceImages(Runtime, Self, Combat);

	try
	{
		Runtime.SetField(Self,
			FieldId::InventoryImagesPrimaryFrame,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi007Png)));
		Runtime.SetField(Self,
			FieldId::InventoryImagesSecondaryFrame,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi008Png)));
		Runtime.SetField(Self,
			FieldId::InventoryImagesComboText,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiLianjiPng)));
		Runtime.SetField(Self,
			FieldId::InventoryImagesPrimaryHighlight,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi007BPng)));
		Runtime.SetField(Self,
			FieldId::InventoryImagesSecondaryHighlight,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUi008BPng)));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
	}

	Runtime.SetField(Self, FieldId::InventoryImagesEntries, CombatLogic::GetActors(Runtime, Combat));
}

void InventoryImagesLogic::Refresh(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::InventoryImagesDisplayTicks,
		std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::InventoryImagesDisplayTicks), 1)));
}

void InventoryImagesLogic::ReleaseImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceImagesLogic::ReleaseImages(Runtime, Self);
	Runtime.SetField(Self, FieldId::InventoryImagesPrimaryFrame, 0);
	Runtime.SetField(Self, FieldId::InventoryImagesSecondaryFrame, 0);
	Runtime.SetField(Self, FieldId::InventoryImagesPrimaryHighlight, 0);
	Runtime.SetField(Self, FieldId::InventoryImagesSecondaryHighlight, 0);
}

void InventoryImagesLogic::ShowActor(Engine& Runtime, GameValue Self, GameValue CombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (CombatActorLogic::HasSpecialName(Runtime, CombatActor) == 0)
	{
		Runtime.SetField(Self, FieldId::InventoryImagesActorIndex, 60);
		Runtime.SetField(Self, FieldId::InventoryImagesCombatActor, CombatActor);
		const GameValue Health = ActorOwnerLogic::GetHealth(Runtime, CombatActor);
		Runtime.SetField(Self,
			FieldId::InventoryImagesActorX,
			TextLayoutLogic::ScaleRatio(Runtime, Health, CombatActorLogic::MaxHealth(Runtime, CombatActor), 83));
		const GameValue PortraitIndex = CombatActorLogic::GetPortraitIndex(Runtime, CombatActor);
		Runtime.SetField(Self,
			FieldId::InventoryImagesActorY,
			TextLayoutLogic::ScaleRatio(Runtime, PortraitIndex, CombatActorLogic::MaxHealth(Runtime, CombatActor), 83));
		CombatActorLogic::RefreshStats(Runtime, CombatActor);
	}
	else
	{
		const GameValue Health = ActorOwnerLogic::GetHealth(Runtime, CombatActor);
		Runtime.SetField(Self,
			FieldId::InventoryImagesPreviousValue,
			TextLayoutLogic::ScaleRatio(Runtime, Health, CombatActorLogic::MaxHealth(Runtime, CombatActor), 185));
		const GameValue PortraitIndex = CombatActorLogic::GetPortraitIndex(Runtime, CombatActor);
		Runtime.SetField(Self,
			FieldId::InventoryImagesCurrentValue,
			TextLayoutLogic::ScaleRatio(
				Runtime, PortraitIndex, CombatActorLogic::MaxHealth(Runtime, CombatActor), 185));
	}

	if (Runtime.Field(Self, FieldId::InventoryImagesDisplayTicks) > 0)
	{
		Runtime.SetField(Self,
			FieldId::InventoryImagesActorValue,
			IntMath::Add(Runtime.Field(Self, FieldId::InventoryImagesActorValue), 1));
	}
	else
	{
		Runtime.SetField(Self, FieldId::InventoryImagesActorValue, 1);
	}

	Runtime.SetField(Self, FieldId::InventoryImagesDisplayTicks, CombatRules::InventoryImagesShowActorDisplayTicks);
	Runtime.SetField(Self, FieldId::InventoryImagesActorVisible, 1);
}

void MapImagesLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapPanel = Runtime.Field(Self, FieldId::MapImagesMapPanel);
	const GameValue MapWidth = Runtime.Field(Self, FieldId::MapImagesMapWidth);
	const GameValue AdjustedMapWidth = IntMath::Subtract(
		MapWidth, WorldMapSceneLogic::GetMapX(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene)));
	const GameValue MapHeight =
		IntMath::Subtract(Runtime.Field(Self, FieldId::MapImagesMapHeight), LayoutRules::MapImagesDrawMapHeightOffset);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		MapPanel,
		AdjustedMapWidth,
		IntMath::Subtract(
			MapHeight, WorldMapSceneLogic::GetMapY(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene))),
		20);
}

GameValue MapImagesLogic::GetMapHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MapImagesMapHeight);
}

GameValue MapImagesLogic::GetMapWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MapImagesMapWidth);
}

void MapImagesLogic::InitializeEmptyMapImages(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void MapImagesLogic::InitializeMapImages(
	Engine& Runtime, GameValue Self, GameValue WorldMapScene, GameValue MapWidth, GameValue MapHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MapImagesWorldMapScene, WorldMapScene);
	Runtime.SetField(Self, FieldId::MapImagesMapWidth, MapWidth);
	Runtime.SetField(Self, FieldId::MapImagesMapHeight, MapHeight);

	try
	{
		Runtime.SetField(Self,
			FieldId::MapImagesMapPanel,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiMapYmbPng)));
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

void MapImagesLogic::SelectStage(Engine& Runtime, GameValue Self, GameValue MapIndex, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapWidth = IntMath::Add(Runtime.Field(Self, FieldId::MapImagesMapWidth), MapIndex);
	GameValue Total = IntMath::Add(Runtime.Field(Self, FieldId::MapImagesMapHeight), StageIndex);
	GameValue MapWidth2 = MapWidth;

	if (MapWidth < 8)
	{
		MapWidth2 = 0;
	}

	if (Total < 8)
	{
		Total = 0;
	}

	if (MapWidth2 >
		IntMath::Subtract(
			WorldMapSceneLogic::ImageWidth(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene)), 8))
	{
		MapWidth2 = IntMath::Subtract(
			WorldMapSceneLogic::ImageWidth(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene)), 8);
	}

	if (Total > IntMath::Subtract(
					WorldMapSceneLogic::ImageHeight(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene)), 8))
	{
		Total = IntMath::Subtract(
			WorldMapSceneLogic::ImageHeight(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene)), 8);
	}

	Runtime.SetField(Self, FieldId::MapImagesMapWidth, MapWidth2);
	Runtime.SetField(Self, FieldId::MapImagesMapHeight, Total);
	WorldMapSceneLogic::SetViewport(Runtime, Runtime.Field(Self, FieldId::MapImagesWorldMapScene), MapWidth2, Total);
}

void NineSliceLogic::Advance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::NineSliceFrame)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::NineSliceLastFrame) < 16)
			{
				Runtime.SetField(Self,
					FieldId::NineSliceLastFrame,
					IntMath::Add(Runtime.Field(Self, FieldId::NineSliceLastFrame), 2));
				return;
			}

			Runtime.SetField(Self, FieldId::NineSliceFrame, 1);
			return;
		}
		case 1:
		{
			const GameValue CurrentStep = Runtime.Field(Self, FieldId::NineSliceCurrentStep);

			if (CurrentStep < Runtime.Field(Self, FieldId::NineSliceFirstFrame))
			{
				Runtime.SetField(Self,
					FieldId::NineSliceCurrentStep,
					IntMath::Add(Runtime.Field(Self, FieldId::NineSliceCurrentStep), 1));
				const GameValue FrameTicks = IntMath::Add(Runtime.Field(Self, FieldId::NineSliceFrameTicks), 1);
				Runtime.SetField(Self,
					FieldId::NineSliceFrameTicks,
					Runtime.Remainder(FrameTicks, Runtime.Length(Runtime.Field(Self, FieldId::NineSliceFrames))));
				return;
			}

			Runtime.SetField(Self, FieldId::NineSliceFrame, 2);
			Runtime.SetField(Self, FieldId::NineSliceLastFrame, -16);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::NineSliceLastFrame) < 0)
			{
				Runtime.SetField(Self,
					FieldId::NineSliceLastFrame,
					IntMath::Add(Runtime.Field(Self, FieldId::NineSliceLastFrame), 2));
				return;
			}

			Runtime.SetField(Self, FieldId::NineSliceFrame, 3);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue NineSliceLogic::GetFrame(Engine& Runtime, GameValue NineSlice)
{
	Frame Scope(Runtime, Kind::NineSlice, __FUNCTION__);

	return Runtime.Field(NineSlice, FieldId::NineSliceFrame);
}

void NineSliceLogic::InitializeNineSlice(Engine& Runtime,
	GameValue Self,
	GameValue SpriteImage,
	GameValue ImageList,
	GameValue InSpriteImage,
	GameValue FrameTicks,
	GameValue FirstFrame)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::NineSliceBackground, SpriteImage);
	Runtime.SetField(Self, FieldId::NineSliceFrames, ImageList);
	Runtime.SetField(Self, FieldId::NineSliceForeground, InSpriteImage);
	Runtime.SetField(Self, FieldId::NineSliceFrameTicks, FrameTicks);
	Runtime.SetField(Self, FieldId::NineSliceFirstFrame, FirstFrame);
}

void NineSliceLogic::Render(Engine& Runtime, GameValue Self, GameValue Canvas, GameValue Left, GameValue Top)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int FrameNumber = int(Runtime.Field(Self, FieldId::NineSliceFrame));

	if (FrameNumber == 2 || FrameNumber == 3)
	{
		const GameValue Foreground = Runtime.Field(Self, FieldId::NineSliceForeground);
		Runtime.DrawImage(
			Canvas, Foreground, Left, IntMath::Add(Top, Runtime.Field(Self, FieldId::NineSliceLastFrame)), 3);
		return;
	}

	switch (FrameNumber)
	{
		case 0:
		{
			const GameValue Background = Runtime.Field(Self, FieldId::NineSliceBackground);
			Runtime.DrawImage(
				Canvas, Background, Left, IntMath::Add(Top, Runtime.Field(Self, FieldId::NineSliceLastFrame)), 3);
			return;
		}
		case 1:
		{
			const GameValue Frames = Runtime.Field(Self, FieldId::NineSliceFrames);
			Runtime.DrawImage(
				Canvas, Runtime.At(Frames, Runtime.Field(Self, FieldId::NineSliceFrameTicks)), Left, Top, 3);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool ProgressPainterLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Runtime.Field(Self, FieldId::ProgressPainterMaximum));
	const GameValue Caption = Runtime.Field(Self, FieldId::ProgressPainterCaption);
	const GameValue AdjustedRangeMath = IntMath::Subtract(0, RangeMathLogic::GetX(Runtime, RangeMath));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Caption,
		AdjustedRangeMath,
		IntMath::Subtract(0, RangeMathLogic::GetY(Runtime, RangeMath)),
		17);
	const GameValue Current = IntMath::Subtract(Runtime.Field(Self, FieldId::ProgressPainterCurrent), 1);
	Runtime.SetField(Self, FieldId::ProgressPainterCurrent, Current);
	return Current <= 0;
}

void ProgressPainterLogic::InitializeProgressPainter(Engine& Runtime, GameValue Self, GameValue Text, GameValue Maximum)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ProgressPainterMaximum, RenderColors::White);
	Runtime.SetField(Self, FieldId::ProgressPainterCurrent, 32);
	Runtime.SetField(Self, FieldId::ProgressPainterMaximum, Maximum);
	Runtime.SetField(Self, FieldId::ProgressPainterCaption, Text);
}
