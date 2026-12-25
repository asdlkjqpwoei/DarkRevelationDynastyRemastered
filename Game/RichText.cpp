#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void CaptionRowLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CaptionRowItem) == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, Runtime.Field(Self, FieldId::CaptionRowColor));
	const GameValue MeasureHeight = CaptionRowLogic::MeasureHeight(Runtime, Self);
	const GameValue TotalDrawMode = IntMath::Add(IntMath::ShiftRight(DrawMode, 1), 0);
	const GameValue Text = Runtime.Field(Self, FieldId::CaptionRowText);
	DrawingContextLogic::DrawString(Runtime, Context, Text, TotalDrawMode, IntMath::Add(Y, MeasureHeight), 33);
}

void CaptionRowLogic::InitializeCaptionRow(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::CaptionRowItem, Item);
	const GameValue Matches =
		Behavior::ItemCanUpgrade(Runtime, Item) != 0 ? RenderColors::Rgb3085DF : RenderColors::White;
	Runtime.SetField(Self, FieldId::CaptionRowColor, Matches);
	Runtime.SetField(Self,
		FieldId::CaptionRowText,
		Behavior::ItemStatDescription(Runtime, Runtime.Field(Self, FieldId::CaptionRowItem)));
	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	Runtime.SetField(
		Self, FieldId::CaptionRowWidth, Runtime.MeasureText(Font, Runtime.Field(Self, FieldId::CaptionRowText)));
}

GameValue CaptionRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return std::max<GameValue>(20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
}

GameValue CaptionRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::CaptionRowWidth);
}

void ColoredRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedY = IntMath::Add(IntMath::Add(Y, ColoredRowLogic::MeasureHeight(Runtime, Self)), -1);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.Field(Self, FieldId::ColoredRowText),
		LayoutRules::ColoredRowDrawStringX,
		AdjustedY,
		36);
	const GameValue Width = Runtime.Field(Self, FieldId::ColoredRowWidth);

	if (Width == Runtime.Field(Self, FieldId::ColoredRowTextColor))
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbC8C8C8);
	}
	else
	{
		const GameValue Width3 = Runtime.Field(Self, FieldId::ColoredRowWidth);

		if (Width3 > Runtime.Field(Self, FieldId::ColoredRowTextColor))
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Green);
		}
		else
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
		}
	}

	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	const GameValue FontStringWidth =
		Runtime.MeasureText(Font, Runtime.NumberText(Runtime.Field(Self, FieldId::ColoredRowTextColor)));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.NumberText(Runtime.Field(Self, FieldId::ColoredRowTextColor)),
		LayoutRules::ColoredRowDrawStringXStep2,
		AdjustedY,
		36);
	const GameValue AdjustedFontStringWidth =
		IntMath::Add(IntMath::Add(FontStringWidth, LayoutRules::ColoredRowDrawFontStringWidthOffset), 2);
	const GameValue Width2 = Runtime.Field(Self, FieldId::ColoredRowWidth);

	if (Width2 != Runtime.Field(Self, FieldId::ColoredRowTextColor))
	{
		const GameValue Width3 = Runtime.Field(Self, FieldId::ColoredRowWidth);

		if (Width3 > Runtime.Field(Self, FieldId::ColoredRowTextColor))
		{
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinEquippedArrow),
				0,
				0,
				20,
				20,
				0,
				AdjustedFontStringWidth,
				AdjustedY,
				36);
		}
		else
		{
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinEquippedArrow),
				20,
				0,
				20,
				20,
				0,
				AdjustedFontStringWidth,
				AdjustedY,
				36);
		}
	}

	const GameValue TotalAdjustedFontStringWidth =
		IntMath::Add(AdjustedFontStringWidth, LayoutRules::ColoredRowDrawAdjustedFontStringWidthOffset);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.NumberText(Runtime.Field(Self, FieldId::ColoredRowWidth)),
		TotalAdjustedFontStringWidth,
		AdjustedY,
		36);
}

void ColoredRowLogic::InitializeColoredRow(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue TextColor, GameValue Width)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::ColoredRowText, Text);
	Runtime.SetField(Self, FieldId::ColoredRowTextColor, TextColor);
	Runtime.SetField(Self, FieldId::ColoredRowWidth, Width);
}

GameValue ColoredRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return std::max<GameValue>(IntMath::Add(Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)), 2), 20);
}

void CombatLabelLogic::InitializeCombatLabel(Engine& Runtime,
	GameValue Self,
	GameValue BattleUnit,
	GameValue OffsetY,
	GameValue ElapsedTicks,
	GameValue Duration,
	GameValue OffsetX,
	GameValue DurationTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::InitializeActorEffect(
		Runtime, Self, BattleUnit, 26, OffsetY, ElapsedTicks, Duration, DurationTicks);
	Runtime.SetField(Self, FieldId::CombatLabelOffsetY, OffsetY);
	Runtime.SetField(Self, FieldId::CombatLabelElapsedTicks, ElapsedTicks);
	Runtime.SetField(Self, FieldId::CombatLabelDuration, Duration);
	Runtime.SetField(Self, FieldId::CombatLabelOffsetX, OffsetX);
	BattleEffectLogic::SetEffectValue(Runtime, Self, 4);
	BattleObjectLogic::SetHitExtents(Runtime, Self, 24, 24, 12);
	BattleObjectLogic::EnableSpecialRendering(Runtime, Self, 1);
	ActorEffectLogic::CollectUnits(Runtime, Self);
}

void CombatLabelLogic::OnHit(Engine& Runtime, GameValue Self, GameValue Target, GameValue Damage, GameValue Critical)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::OnHit(Runtime, Self, Target, Damage, Critical);
	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void CombatLabelLogic::OnTargetHit(Engine& Runtime, GameValue Self, GameValue BattleUnit)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorEffectLogic::OnTargetHit(Runtime, Self, BattleUnit);
	Behavior::WorldObjectSetActive(Runtime, Self, 0);
}

void CombatLabelLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::CombatLabelTextOffset, IntMath::Add(Runtime.Field(Self, FieldId::CombatLabelTextOffset), 4));
	const GameValue OffsetY = Runtime.Field(Self, FieldId::CombatLabelOffsetY);
	const GameValue TextOffset = Runtime.Field(Self, FieldId::CombatLabelTextOffset);
	const GameValue AdjustedOffsetY = IntMath::Add(OffsetY,
		IntMath::ShiftRight(IntMath::Multiply(TextOffset,
								TextLayoutLogic::Cosine(Runtime, Runtime.Field(Self, FieldId::CombatLabelOffsetX))),
			10));
	const GameValue ElapsedTicks = Runtime.Field(Self, FieldId::CombatLabelElapsedTicks);
	const GameValue Duration = Runtime.Field(Self, FieldId::CombatLabelDuration);
	const GameValue TextOffset2 = Runtime.Field(Self, FieldId::CombatLabelTextOffset);
	Behavior::BattleObjectSetPosition(Runtime,
		Self,
		AdjustedOffsetY,
		ElapsedTicks,
		IntMath::Add(Duration,
			IntMath::ShiftRight(IntMath::Multiply(TextOffset2,
									TextLayoutLogic::Sine(Runtime, Runtime.Field(Self, FieldId::CombatLabelOffsetX))),
				10)));
	const GameValue HitBounds = BattleObjectLogic::CreateHitBounds2(Runtime,
		Self,
		-12,
		-12,
		-6,
		CombatRules::CombatLabelOnTickHitWidth,
		CombatRules::CombatLabelOnTickHitHeight,
		12);
	BattleObjectLogic::AttackBounds(Runtime,
		Self,
		HitBounds,
		0,
		ActorEffectLogic::AttackPower(Runtime, Self),
		CombatRules::CombatLabelOnTickHitWidthStep2,
		CombatRules::CombatLabelOnTickHitHeightStep2);
}

void FontRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::FontRowItem) == 0)
	{
		return;
	}

	const GameValue MeasureHeight = FontRowLogic::MeasureHeight(Runtime, Self);
	const GameValue Width = IntMath::Add(
		IntMath::ShiftRight(IntMath::Subtract(DrawMode, Runtime.Field(Self, FieldId::FontRowWidth)), 1), 0);
	const GameValue AdjustedY = IntMath::Add(Y, MeasureHeight);
	Behavior::ItemDraw3(Runtime, Runtime.Field(Self, FieldId::FontRowItem), Context, Width, AdjustedY, 36);
	const GameValue Item = Runtime.Field(Self, FieldId::FontRowItem);
	const GameValue AdjustedSum = IntMath::Add(Width, 1);
	Behavior::ItemDraw2(Runtime, Item, Context, AdjustedSum, IntMath::Subtract(AdjustedY, 1), 36);
	DrawingContextLogic::SetColor(
		Runtime, Context, Behavior::ItemNameColor(Runtime, Runtime.Field(Self, FieldId::FontRowItem)));
	const GameValue Text = Runtime.Field(Self, FieldId::FontRowText);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, IntMath::Add(Width, LayoutRules::FontRowDrawWidthOffset), AdjustedY, 36);
}

void FontRowLogic::InitializeFontRow(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::FontRowItem, Item);
	Runtime.SetField(Self, FieldId::FontRowText, Behavior::ItemDisplayName(Runtime, Item));
	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	Runtime.SetField(Self, FieldId::FontRowWidth, Runtime.MeasureText(Font, Runtime.Field(Self, FieldId::FontRowText)));
	Runtime.SetField(Self, FieldId::FontRowWidth, IntMath::Add(Runtime.Field(Self, FieldId::FontRowWidth), 20));
}

GameValue FontRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return std::max<GameValue>(20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
}

GameValue FontRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::FontRowWidth);
}

void FractionRowLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Maximum =
		TextLayoutLogic::Maximum(Runtime, 20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	const GameValue ScaledDrawMode = IntMath::ShiftRight(DrawMode, 1);
	const GameValue AdjustedY = IntMath::Add(Y, Maximum);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbFED677);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::FractionRowCaption));
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::FractionRowDrawLabel));
	const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);
	const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2,
		HeroStatsLogic::GetStatAt(Runtime, CurrentHero, Runtime.Field(Self, FieldId::FractionRowLineHeight)));
	const GameValue TextBuilder4 = Runtime.AppendText(TextBuilder3, Runtime.Intern(ResourceNames::Path));
	const GameValue SkillCounts = Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts);
	const GameValue TextBuilder5 = Runtime.AppendNumber(
		TextBuilder4, Runtime.At(SkillCounts, Runtime.Field(Self, FieldId::FractionRowLineHeight)));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.FinishText(Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::FractionRowDrawLabel2))),
		ScaledDrawMode,
		AdjustedY,
		33);
	GameValue Total = IntMath::Add(AdjustedY, Maximum);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::FractionRowDigits));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue CurrentHero2 = SaveGameLogic::CurrentHero(Runtime);

		if (HeroStatsLogic::IsUnlocked(
				Runtime, CurrentHero2, Runtime.Field(Self, FieldId::FractionRowLineHeight), Index) != 0)
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb83FE77);
		}
		else
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb808080);
		}

		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSpecialNames);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::FractionRowDigits), Index)),
			ScaledDrawMode,
			Total,
			33);
		Total = IntMath::Add(Total, Maximum);
	}
}

void FractionRowLogic::InitializeFractionRow(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::FractionRowLineHeight, Behavior::ItemSkillIndex(Runtime, Item));
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRewardNames);
	Runtime.SetField(Self, FieldId::FractionRowCaption, Runtime.At(Instance, Behavior::ItemItemType(Runtime, Item)));
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextInitialRows);
	Runtime.SetField(
		Self, FieldId::FractionRowDigits, Runtime.At(Instance2, Runtime.Field(Self, FieldId::FractionRowLineHeight)));
}

GameValue FractionRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Maximum =
		TextLayoutLogic::Maximum(Runtime, 20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	return IntMath::Multiply(Maximum, IntMath::Add(Runtime.Length(Runtime.Field(Self, FieldId::FractionRowDigits)), 1));
}

void HighlightRowLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	const GameValue AdjustedY = IntMath::Add(Y, LayoutRules::HighlightRowDrawYOffset);
	const GameValue DeltaDrawMode = IntMath::Subtract(DrawMode, 6);
	DrawingContextLogic::FillRectangle(Runtime,
		Context,
		LayoutRules::HighlightRowDrawFillRectangleX,
		AdjustedY,
		DeltaDrawMode,
		LayoutRules::HighlightRowDrawFillRectangleHeight);
}

void HighlightRowLogic::InitializeHighlightRow(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
}

GameValue HighlightRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 6;
}

void IconRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillDefinition = Runtime.Field(Self, FieldId::IconRowSkillDefinition);

	if (SkillDefinitionLogic::MeetsLevelRequirement(
			Runtime, SkillDefinition, HeroStatsLogic::CurrentLevelByte(Runtime)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	DrawingContextLogic::DrawString(Runtime,
		Context,
		SkillDefinitionLogic::LevelRequirement(Runtime, Runtime.Field(Self, FieldId::IconRowSkillDefinition)),
		0,
		Y,
		20);

	if (SkillDefinitionLogic::HasSecondFlag(Runtime, Runtime.Field(Self, FieldId::IconRowSkillDefinition)) != 0)
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(TextBuffer,
			Runtime.Divide(
				SkillDefinitionLogic::ManaCost(Runtime, Runtime.Field(Self, FieldId::IconRowSkillDefinition)), 100));
		const GameValue BonusDescriptions = Runtime.Static(Kind::HeroStats, Shared::HeroStatsBonusDescriptions);
		const GameValue Text = Runtime.FinishText(Runtime.AppendText(
			TextBuilder, Runtime.At(Runtime.At(BonusDescriptions, SaveGameLogic::CurrentClass(Runtime)), 1)));
		DrawingContextLogic::DrawString(
			Runtime, Context, Text, IntMath::Subtract(IntMath::Add(DrawMode, 0), 16), Y, 24);
	}

	if (SkillDefinitionLogic::MeetsPrerequisite(Runtime, Runtime.Field(Self, FieldId::IconRowSkillDefinition)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	const GameValue PrerequisiteText =
		SkillDefinitionLogic::PrerequisiteText(Runtime, Runtime.Field(Self, FieldId::IconRowSkillDefinition));
	DrawingContextLogic::DrawString(
		Runtime, Context, PrerequisiteText, 0, IntMath::Add(Y, LayoutRules::IconRowDrawYOffset), 20);
}

void IconRowLogic::InitializeIconRow(Engine& Runtime, GameValue Self, GameValue SkillDefinition)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::IconRowSkillDefinition, SkillDefinition);
}

GameValue IconRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 40;
}

void LabelRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue DrawContext, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void LabelRowLogic::InitializeLabelRow(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue LabelRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue LabelRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void ObjectLabelLogic::InitializeObjectLabel(Engine& Runtime,
	GameValue Self,
	GameValue RoomIndex,
	GameValue EntryIndex,
	GameValue MapX,
	GameValue MapY,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ObjectLabelVisible, 1);
	Runtime.SetField(Self, FieldId::ObjectLabelRoomIndex, RoomIndex);
	Runtime.SetField(Self, FieldId::ObjectLabelEntryIndex, EntryIndex);
	Runtime.SetField(Self, FieldId::ObjectLabelMapX, MapX);
	Runtime.SetField(Self, FieldId::ObjectLabelMapY, MapY);
	Runtime.SetField(Self, FieldId::ObjectLabelActive, Enabled);
}

bool ObjectLabelLogic::IsVisible(Engine& Runtime, GameValue Self, GameValue BattleObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (WorldObjectLogic::GetVerticalOffset(Runtime, BattleObject) < 0)
	{
		return false;
	}

	const GameValue X = WorldObjectLogic::GetX2(Runtime, BattleObject);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, BattleObject);

	if (TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Runtime.Field(Self, FieldId::ObjectLabelMapX), X)) >
		24)
	{
		return false;
	}

	return TextLayoutLogic::AbsoluteValue(
			   Runtime, IntMath::Subtract(Runtime.Field(Self, FieldId::ObjectLabelMapY), Y)) <= 12;
}

void RichTextLogic::AdvanceText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RichTextRevealColumn, Runtime.Field(Self, FieldId::RichTextVisibleCharacters));
	const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);
	Runtime.SetField(Self,
		FieldId::RichTextCurrentLine,
		Runtime.Length(Runtime.At(Characters, Runtime.Field(Self, FieldId::RichTextRevealColumn))));
}

void RichTextLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue X, GameValue Y)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);

	if (Runtime.Field(Self, FieldId::RichTextCharacters) != 0)
	{
		const GameValue TextLength = Runtime.Field(Self, FieldId::RichTextTextLength);
		DrawingContextLogic::IntersectClip(
			Runtime, Context, X, Y, TextLength, Runtime.Field(Self, FieldId::RichTextLineCount));
		const GameValue Font = DrawingContextLogic::GetFont(Runtime);
		GameValue Total = X;
		GameValue DrawPart = 0;
		const GameValue Bits = IntMath::And(Runtime.Field(Self, FieldId::RichTextAnchor), 1) != 0;
		GameValue Index = Runtime.Field(Self, FieldId::RichTextLayoutWidth);

		GameValue Count = 0;

		while (Index <= Runtime.Field(Self, FieldId::RichTextRevealColumn))
		{
			if (Index < Runtime.Field(Self, FieldId::RichTextRevealColumn))
			{
				Count = Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::RichTextCharacters), Index));
			}
			else
			{
				Count = Runtime.Field(Self, FieldId::RichTextCurrentLine);
			}

			if (Bits != 0)
			{
				const GameValue TextLength2 = Runtime.Field(Self, FieldId::RichTextTextLength);
				DrawPart = IntMath::ShiftRight(
					IntMath::Subtract(TextLength2, Runtime.At(Runtime.Field(Self, FieldId::RichTextLineWidths), Index)),
					1);
			}

			for (GameValue Index2 = 0; Index2 < Count; Index2 = IntMath::Add(Index2, 1))
			{
				DrawingContextLogic::SetColor(Runtime,
					Context,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::RichTextGlyphPositions), Index), Index2));
				const GameValue CharacterEntry =
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::RichTextCharacters), Index), Index2);
				DrawingContextLogic::DrawCharacter(
					Runtime, Context, CharacterEntry, IntMath::Add(Total, DrawPart), Y, 0);
				Total = IntMath::Add(Total,
					Runtime.CharacterWidth(
						Font, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::RichTextCharacters), Index), Index2)));
			}

			Total = X;
			Y = IntMath::Add(Y, Runtime.FontHeight(Font));
			Index = IntMath::Add(Index, 1);
		}
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
}

void RichTextLogic::InitializeRichText(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	RichTextLogic::InitializeRichTextFromText(Runtime, Self, Text, RenderColors::White, SpawnX, Elevation);
}

void RichTextLogic::InitializeRichTextFromText(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue, GameValue SpawnX, GameValue Elevation)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	RichTextLogic::SetText(Runtime, Self, Text, RenderColors::White, SpawnX, Elevation);
}

bool RichTextLogic::IsPageComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RevealColumn = Runtime.Field(Self, FieldId::RichTextRevealColumn);

	if (RevealColumn < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters)), 1))
	{
		return false;
	}

	const GameValue CurrentLine = Runtime.Field(Self, FieldId::RichTextCurrentLine);
	const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);
	return CurrentLine >= Runtime.Length(Runtime.At(Characters, Runtime.Field(Self, FieldId::RichTextRevealColumn)));
}

bool RichTextLogic::IsTextComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RevealColumn = Runtime.Field(Self, FieldId::RichTextRevealColumn);

	if (RevealColumn < Runtime.Field(Self, FieldId::RichTextVisibleCharacters))
	{
		return false;
	}

	const GameValue CurrentLine = Runtime.Field(Self, FieldId::RichTextCurrentLine);
	const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);
	return CurrentLine >= Runtime.Length(Runtime.At(Characters, Runtime.Field(Self, FieldId::RichTextRevealColumn)));
}

void RichTextLogic::LayoutLines(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::RichTextRevealColumn,
		IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters)), 1));
	const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);
	Runtime.SetField(Self,
		FieldId::RichTextCurrentLine,
		Runtime.Length(Runtime.At(Characters, Runtime.Field(Self, FieldId::RichTextRevealColumn))));
	const GameValue LineCount = Runtime.Field(Self, FieldId::RichTextLineCount);
	const GameValue Font = Runtime.Divide(LineCount, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	Runtime.SetField(Self,
		FieldId::RichTextLayoutWidth,
		IntMath::Multiply(
			Runtime.Divide(Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters)), Font), Font));
	Runtime.SetField(Self, FieldId::RichTextVisibleCharacters, Runtime.Field(Self, FieldId::RichTextRevealColumn));
}

void RichTextLogic::ResetPage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentLine = Runtime.Field(Self, FieldId::RichTextCurrentLine);
	const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);

	if (CurrentLine < Runtime.Length(Runtime.At(Characters, Runtime.Field(Self, FieldId::RichTextRevealColumn))))
	{
		Runtime.SetField(
			Self, FieldId::RichTextCurrentLine, IntMath::Add(Runtime.Field(Self, FieldId::RichTextCurrentLine), 1));
		return;
	}

	const GameValue RevealColumn = Runtime.Field(Self, FieldId::RichTextRevealColumn);

	if (RevealColumn >= Runtime.Field(Self, FieldId::RichTextVisibleCharacters))
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::RichTextRevealColumn, IntMath::Add(Runtime.Field(Self, FieldId::RichTextRevealColumn), 1));
	Runtime.SetField(Self, FieldId::RichTextCurrentLine, 0);
}

void RichTextLogic::SetAnchor(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RichTextAnchor, 17);
}

void RichTextLogic::SetText(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue SetTextInput, GameValue TextLength, GameValue LineCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::RichTextTextLength, TextLength);
	Runtime.SetField(Self, FieldId::RichTextLineCount, LineCount);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);

	GameValue Collection3 = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection3);
	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	const GameValue StringToCharArray = Runtime.Characters(Text);
	const GameValue TextRun = Runtime.New(Kind::TextRun);
	TextRunLogic::InitializeTextRun(Runtime, TextRun, 0, Runtime.FontHeight(Font));
	const GameValue Count = Runtime.Length(StringToCharArray);
	GameValue StringToCharArrayIndex = 0;
	GameValue SetTextInput2 = SetTextInput;
	GameValue Total = 0;
	GameValue Matches = 0;

	while (StringToCharArrayIndex < Count)
	{
		switch (int(Runtime.At(StringToCharArray, StringToCharArrayIndex)))
		{
			case 124:
			{
				if (Matches != 0)
				{
					Matches = 0;
				}
				else
				{
					StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);

					if (StringToCharArrayIndex < Count)
					{
						if (Runtime.At(StringToCharArray, StringToCharArrayIndex) != 99)
						{
							if (Runtime.At(StringToCharArray, StringToCharArrayIndex) != 114)
							{
								continue;
							}

							StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);
							Total = 0;
							const GameValue TextHeight = Runtime.Field(TextRun, FieldId::TextRunTextHeight);
							Runtime.SetField(TextRun,
								FieldId::TextRunTextHeight,
								IntMath::Add(TextHeight, Runtime.FontHeight(Font)));
							Runtime.AppendElement(Collection, Collection3);
							Collection3 = Runtime.New(Kind::Vector);
							Runtime.ClearCollection(Collection3);
							continue;
						}

						Matches = 1;
						StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);
						const GameValue MathMin = std::min<GameValue>(Count, IntMath::Add(StringToCharArrayIndex, 6));
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						while (StringToCharArrayIndex < MathMin)
						{
							static_cast<void>(Runtime.AppendCharacter(
								TextBuffer, Runtime.At(StringToCharArray, StringToCharArrayIndex)));
							StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);
						}

						try
						{
							SetTextInput2 = Runtime.ParseInteger(Runtime.FinishText(TextBuffer), 16);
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

						continue;
					}
				}

				break;
			}
			default:
			{
				if (IntMath::Add(
						Total, Runtime.CharacterWidth(Font, Runtime.At(StringToCharArray, StringToCharArrayIndex))) >
					TextLength)
				{
					Total = 0;
					const GameValue TextHeight = Runtime.Field(TextRun, FieldId::TextRunTextHeight);
					Runtime.SetField(
						TextRun, FieldId::TextRunTextHeight, IntMath::Add(TextHeight, Runtime.FontHeight(Font)));
					Runtime.AppendElement(Collection, Collection3);
					Collection3 = Runtime.New(Kind::Vector);
					Runtime.ClearCollection(Collection3);
				}

				const GameValue SetTextCells = Runtime.Array(Kind::ArrayOfInt, 2);
				Runtime.SetAt(SetTextCells, 0, Runtime.At(StringToCharArray, StringToCharArrayIndex));
				const GameValue Matches2 = Matches == 0;
				const GameValue Index = 1;
				const GameValue SetTextStep = Matches2 == 0 ? SetTextInput2 : SetTextInput;
				Runtime.SetAt(SetTextCells, Index, SetTextStep);
				Runtime.AppendElement(Collection3, SetTextCells);
				Total = IntMath::Add(
					Total, Runtime.CharacterWidth(Font, Runtime.At(StringToCharArray, StringToCharArrayIndex)));
				Runtime.SetField(TextRun,
					FieldId::TextRunTextWidth,
					std::max<GameValue>(Runtime.Field(TextRun, FieldId::TextRunTextWidth), Total));
				StringToCharArrayIndex = IntMath::Add(StringToCharArrayIndex, 1);
				break;
			}
		}
	}

	Runtime.AppendElement(Collection, Collection3);
	GameValue SetTextSelection = 0;
	const GameValue VectorSize = Runtime.Length(Collection);
	Runtime.SetField(Self, FieldId::RichTextCharacters, Runtime.Array(Kind::ArrayOfObject, VectorSize));
	Runtime.SetField(Self, FieldId::RichTextGlyphPositions, Runtime.Array(Kind::ArrayOfObject, VectorSize));
	Runtime.SetField(Self, FieldId::RichTextLineWidths, Runtime.Array(Kind::ArrayOfShort, VectorSize));

	for (GameValue Index2 = 0; Index2 < VectorSize; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Collection2Entry = Runtime.At(Collection, Index2);
		Runtime.Check(Collection2Entry, Kind::Vector);
		SetTextSelection = Collection2Entry;
		const GameValue VectorSize2 = Runtime.Length(Collection2Entry);
		const GameValue Characters = Runtime.Field(Self, FieldId::RichTextCharacters);
		Runtime.SetAt(Characters, Index2, Runtime.Array(Kind::ArrayOfChar, VectorSize2));
		const GameValue GlyphPositions = Runtime.Field(Self, FieldId::RichTextGlyphPositions);
		Runtime.SetAt(GlyphPositions, Index2, Runtime.Array(Kind::ArrayOfInt, VectorSize2));

		for (GameValue Index = 0; Index < VectorSize2; Index = IntMath::Add(Index, 1))
		{
			const GameValue SetTextSelectionEntry = Runtime.At(SetTextSelection, Index);
			Runtime.Check(SetTextSelectionEntry, Kind::ArrayOfInt);

			const GameValue CharacterEntry = Runtime.At(Runtime.Field(Self, FieldId::RichTextCharacters), Index2);
			Runtime.SetAt(CharacterEntry, Index, uint16_t(uint16_t(Runtime.At(SetTextSelectionEntry, 0))));
			const GameValue GlyphPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::RichTextGlyphPositions), Index2);
			Runtime.SetAt(GlyphPositionEntry, Index, Runtime.At(SetTextSelectionEntry, 1));
			const GameValue LineWidths = Runtime.Field(Self, FieldId::RichTextLineWidths);
			const GameValue LineWidthEntry = Runtime.At(LineWidths, Index2);
			const GameValue Font2 = DrawingContextLogic::GetFont(Runtime);
			Runtime.SetAt(LineWidths,
				Index2,
				int16_t(int16_t(IntMath::Add(LineWidthEntry,
					Runtime.CharacterWidth(Font2,
						Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::RichTextCharacters), Index2), Index))))));
		}
	}

	Runtime.ClearCollection(Collection);
	Runtime.ClearCollection(SetTextSelection);
	Runtime.SetField(Self, FieldId::RichTextCurrentLine, 0);
	Runtime.SetField(Self, FieldId::RichTextLayoutWidth, 0);
	Runtime.SetField(Self, FieldId::RichTextRevealColumn, Runtime.Field(Self, FieldId::RichTextLayoutWidth));
	const GameValue ScaledLineCount = Runtime.Divide(LineCount, Runtime.FontHeight(Font));
	const GameValue Characters2 =
		IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters)), 1);
	Runtime.SetField(Self,
		FieldId::RichTextVisibleCharacters,
		std::min<GameValue>(Characters2,
			IntMath::Subtract(IntMath::Add(Runtime.Field(Self, FieldId::RichTextLayoutWidth), ScaledLineCount), 1)));
}

GameValue RichTextLogic::TextHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters));
	return IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
}

void RichTextLogic::UpdateLineHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LineCount = Runtime.Field(Self, FieldId::RichTextLineCount);
	const GameValue Font = Runtime.Divide(LineCount, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	Runtime.SetField(
		Self, FieldId::RichTextLayoutWidth, IntMath::Add(Runtime.Field(Self, FieldId::RichTextLayoutWidth), Font));
	Runtime.SetField(Self, FieldId::RichTextRevealColumn, Runtime.Field(Self, FieldId::RichTextLayoutWidth));
	Runtime.SetField(Self, FieldId::RichTextCurrentLine, 0);
	const GameValue Characters = IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::RichTextCharacters)), 1);
	Runtime.SetField(Self,
		FieldId::RichTextVisibleCharacters,
		std::min<GameValue>(
			Characters, IntMath::Subtract(IntMath::Add(Runtime.Field(Self, FieldId::RichTextLayoutWidth), Font), 1)));
}

void RichTextRowLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, Runtime.Field(Self, FieldId::RichTextRowLineHeight));
	const GameValue TotalDrawMode = IntMath::Add(0, IntMath::ShiftRight(DrawMode, 1));

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::RichTextRowLines));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Runtime.Field(Self, FieldId::RichTextRowLines), DrawPart),
			TotalDrawMode,
			Y,
			17);
		Y = IntMath::Add(Y, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}
}

void RichTextRowLogic::InitializeRichTextRow(Engine& Runtime, GameValue Self, GameValue Text, GameValue LineHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self,
		FieldId::RichTextRowLines,
		TextLayoutLogic::WrapText(Runtime, Text, LayoutRules::RichTextRowWrapTextLineWidth));
	Runtime.SetField(Self, FieldId::RichTextRowLineHeight, LineHeight);
}

GameValue RichTextRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::RichTextRowLines));
	return IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
}

void StyledRowLogic::Draw(
	Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::StyledRowColor) < 0)
	{
		return;
	}

	const GameValue MeasureHeight = StyledRowLogic::MeasureHeight(Runtime, Self);
	const GameValue Width = IntMath::Add(
		IntMath::ShiftRight(IntMath::Subtract(DrawMode, Runtime.Field(Self, FieldId::StyledRowWidth)), 1), 0);
	const GameValue AdjustedY = IntMath::Add(Y, MeasureHeight);
	DrawingContextLogic::SetColor(
		Runtime, Context, ConsumableLogic::EffectForType(Runtime, Runtime.Field(Self, FieldId::StyledRowColor)));
	const GameValue ItemIcons =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinItemIcons);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		ItemIcons,
		IntMath::ShiftLeft(Runtime.Field(Self, FieldId::StyledRowColor), 4),
		0,
		16,
		16,
		0,
		Width,
		AdjustedY,
		36);
	const GameValue Text = Runtime.Field(Self, FieldId::StyledRowText);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, IntMath::Add(Width, LayoutRules::StyledRowDrawWidthOffset), AdjustedY, 36);
}

void StyledRowLogic::InitializeStyledRow(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::StyledRowColor, Index);
	Runtime.SetField(
		Self, FieldId::StyledRowText, Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), Index));
	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	Runtime.SetField(Self,
		FieldId::StyledRowWidth,
		IntMath::Add(Runtime.MeasureText(Font, Runtime.Field(Self, FieldId::StyledRowText)), 20));
}

GameValue StyledRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return std::max<GameValue>(20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
}

GameValue StyledRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::StyledRowWidth);
}

void TextPainterLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TextPainterPositioned) == 0)
	{
		return;
	}

	const GameValue X = RangeMathLogic::GetX(Runtime, RangeMath);
	const GameValue Y = RangeMathLogic::GetY(Runtime, RangeMath);
	DrawingContextLogic::SetColor(Runtime, Context, -1);

	if (Runtime.Field(Self, FieldId::TextPainterGlyphCount) < 12)
	{
		Runtime.SetField(
			Self, FieldId::TextPainterGlyphCount, IntMath::Add(Runtime.Field(Self, FieldId::TextPainterGlyphCount), 1));
	}

	GameValue Index = 0;

	for (GameValue Index2 = 0; Index2 < Runtime.Field(Self, FieldId::TextPainterGlyphCount);
		Index2 = IntMath::Add(Index2, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2) > 0)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::TextPainterVisibleGlyphs), Index2) != 0)
			{
				const GameValue OriginX2 = Runtime.Field(Self, FieldId::TextPainterOriginX);
				const GameValue AdjustedOriginX2 = IntMath::Subtract(
					IntMath::Subtract(OriginX2,
						IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2), 1)),
					X);
				const GameValue OriginY2 = Runtime.Field(Self, FieldId::TextPainterOriginY);
				const GameValue AdjustedOriginY2 = IntMath::Subtract(
					IntMath::Subtract(OriginY2,
						IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2), 1)),
					Y);
				const GameValue GlyphYEntry = Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2);
				DrawingContextLogic::DrawArc(Runtime,
					Context,
					AdjustedOriginX2,
					AdjustedOriginY2,
					GlyphYEntry,
					Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2),
					0,
					360);
			}
			else
			{
				const GameValue ScaledIndex =
					IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2), 2);
				const GameValue GlyphYEntry = Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index2);
				const GameValue OriginX2 = Runtime.Field(Self, FieldId::TextPainterOriginX);
				const GameValue AdjustedOriginX2 = IntMath::Subtract(
					IntMath::Add(OriginX2,
						IntMath::ShiftRight(
							IntMath::Multiply(GlyphYEntry,
								TextLayoutLogic::Cosine(
									Runtime, Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphX), Index2))),
							10)),
					X);
				const GameValue OriginY2 = Runtime.Field(Self, FieldId::TextPainterOriginY);
				const GameValue AdjustedOriginY2 = IntMath::Subtract(
					IntMath::Add(OriginY2,
						IntMath::ShiftRight(
							IntMath::Multiply(GlyphYEntry,
								TextLayoutLogic::Sine(
									Runtime, Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphX), Index2))),
							10)),
					Y);
				const GameValue DrawPart = IntMath::Add(GlyphYEntry, ScaledIndex);
				const GameValue OriginX = Runtime.Field(Self, FieldId::TextPainterOriginX);
				const GameValue AdjustedOriginX = IntMath::Subtract(
					IntMath::Add(OriginX,
						IntMath::ShiftRight(
							IntMath::Multiply(DrawPart,
								TextLayoutLogic::Cosine(
									Runtime, Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphX), Index2))),
							10)),
					X);
				const GameValue OriginY = Runtime.Field(Self, FieldId::TextPainterOriginY);
				const GameValue AdjustedOriginY = IntMath::Subtract(
					IntMath::Add(OriginY,
						IntMath::ShiftRight(
							IntMath::Multiply(DrawPart,
								TextLayoutLogic::Sine(
									Runtime, Runtime.At(Runtime.Field(Self, FieldId::TextPainterGlyphX), Index2))),
							10)),
					Y);
				DrawingContextLogic::DrawLine(
					Runtime, Context, AdjustedOriginX2, AdjustedOriginY2, AdjustedOriginX, AdjustedOriginY);
			}

			const GameValue GlyphY = Runtime.Field(Self, FieldId::TextPainterGlyphY);
			Runtime.SetAt(GlyphY, Index2, IntMath::Subtract(Runtime.At(GlyphY, Index2), 30));
			Index = IntMath::Add(Index, 1);
		}
	}

	static_cast<void>(Runtime.Static(Kind::System, Shared::SystemPrintStreamOut));

	if (Index > 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::TextPainterPositioned, 0);
}

void TextPainterLogic::InitializeTextPainter(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::TextPainterGlyphX, Runtime.Array(Kind::ArrayOfInt, 12));
	Runtime.SetField(Self, FieldId::TextPainterGlyphY, Runtime.Array(Kind::ArrayOfInt, 12));
	Runtime.SetField(Self, FieldId::TextPainterVisibleGlyphs, Runtime.Array(Kind::ArrayOfBool, 12));

	for (GameValue Index = 0; Index < 12; Index = IntMath::Add(Index, 1))
	{
		if (Runtime.Remainder(Index, 4) == 0)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::TextPainterVisibleGlyphs), Index, int8_t(1));
		}
		else
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::TextPainterVisibleGlyphs), Index, int8_t(0));
		}
	}
}

void TextPainterLogic::SetPosition(Engine& Runtime, GameValue Self, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::TextPainterOriginX, WorldX);
	Runtime.SetField(Self, FieldId::TextPainterOriginY, WorldY);
	Runtime.SetField(Self, FieldId::TextPainterGlyphCount, 0);

	for (GameValue Index = 0; Index < 12; Index = IntMath::Add(Index, 1))
	{
		const GameValue GlyphX = Runtime.Field(Self, FieldId::TextPainterGlyphX);
		Runtime.SetAt(GlyphX, Index, TextLayoutLogic::RandomBelow(Runtime, RandomRules::TextPainterSetPositionChoices));
		Runtime.SetAt(Runtime.Field(Self, FieldId::TextPainterGlyphY), Index, 120);
	}

	Runtime.SetField(Self, FieldId::TextPainterPositioned, 1);
}

GameValue TextPanelLogic::CreateTextPanel(Engine& Runtime, GameValue MovementTarget, GameValue TextPanelIndex)
{
	Frame Scope(Runtime, Kind::TextPanel, __FUNCTION__);

	const GameValue TextPanel = Runtime.New(Kind::TextPanel);
	TextPanelLogic::InitializeTextPanel(Runtime, TextPanel, MovementTarget, TextPanelIndex);
	return TextPanel;
}

void TextPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));

	const int DisplayMode = int(Runtime.Field(Self, FieldId::TextPanelDisplayMode));

	if (DisplayMode == 0 || DisplayMode == 1)
	{
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			SceneLogic::Backdrop(Runtime, Runtime.Field(Self, FieldId::TextPanelMovementTarget)),
			0,
			0,
			0);
		const GameValue LineOffsets = Runtime.Field(Self, FieldId::TextPanelLineOffsets);
		const GameValue FirstLine = Runtime.Field(Self, FieldId::TextPanelFirstLine);
		const GameValue FirstLine2 = Runtime.Field(Self, FieldId::TextPanelFirstLine);
		DrawingContextLogic::DrawPixels(Runtime,
			Context,
			LineOffsets,
			0,
			FirstLine,
			0,
			0,
			FirstLine2,
			Runtime.Field(Self, FieldId::TextPanelLastLine),
			1);
		return;
	}

	return;
}

void TextPanelLogic::InitializeTextPanel(Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue TextWidth)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	Runtime.SetField(Self, FieldId::TextPanelMovementTarget, MovementTarget);
	Runtime.SetField(Self, FieldId::TextPanelTextWidth, TextWidth);
	Runtime.SetField(Self,
		FieldId::TextPanelFirstLine,
		PanelLogic::GetWidth(Runtime, Runtime.Field(Self, FieldId::TextPanelMovementTarget)));
	Runtime.SetField(Self,
		FieldId::TextPanelLastLine,
		PanelLogic::GetHeight(Runtime, Runtime.Field(Self, FieldId::TextPanelMovementTarget)));
	const GameValue FirstLine = Runtime.Field(Self, FieldId::TextPanelFirstLine);
	Runtime.SetField(Self,
		FieldId::TextPanelLineOffsets,
		Runtime.Array(Kind::ArrayOfInt, IntMath::Multiply(FirstLine, Runtime.Field(Self, FieldId::TextPanelLastLine))));
}

void TextPanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::TextPanelDisplayMode)))
	{
		case 0:
		{
			Runtime.SetField(Self,
				FieldId::TextPanelRevealTicks,
				std::min<GameValue>(255, IntMath::Add(Runtime.Field(Self, FieldId::TextPanelRevealTicks), 32)));

			if (Runtime.Field(Self, FieldId::TextPanelRevealTicks) < 255)
			{
				GameValue Index = 0;

				while (Index < Runtime.Length(Runtime.Field(Self, FieldId::TextPanelLineOffsets)))
				{
					const GameValue LineOffsets = Runtime.Field(Self, FieldId::TextPanelLineOffsets);
					Runtime.SetAt(
						LineOffsets, Index, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::TextPanelRevealTicks), 24));
					Index = IntMath::Add(Index, 1);
				}

				return;
			}

			const GameValue MovementTargetA = Runtime.Field(Self, FieldId::TextPanelMovementTarget);
			MovementTargetLogic::CreateMapObject2(
				Runtime, MovementTargetA, Runtime.Field(Self, FieldId::TextPanelTextWidth));
			SceneLogic::DrawInitialFrame(Runtime, Runtime.Field(Self, FieldId::TextPanelMovementTarget));
			Runtime.SetField(Self, FieldId::TextPanelDisplayMode, 1);
			return;
		}
		case 1:
		{
			Runtime.SetField(Self,
				FieldId::TextPanelRevealTicks,
				std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::TextPanelRevealTicks), 32)));

			if (Runtime.Field(Self, FieldId::TextPanelRevealTicks) <= 0)
			{
				Behavior::PanelClose(Runtime, Self);
				return;
			}

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::TextPanelLineOffsets));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue LineOffsets = Runtime.Field(Self, FieldId::TextPanelLineOffsets);
				Runtime.SetAt(
					LineOffsets, Index, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::TextPanelRevealTicks), 24));
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void TextRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TextRowItem) == 0)
	{
		return;
	}

	if ((Runtime.IsEmpty(Runtime.Field(Self, FieldId::TextRowRuns)) != 0) &&
		(Runtime.IsEmpty(Runtime.Field(Self, FieldId::TextRowWidths)) != 0))
	{
		return;
	}

	const GameValue Maximum =
		TextLayoutLogic::Maximum(Runtime, 20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	GameValue Total = IntMath::Add(Y, Maximum);
	const GameValue TotalDrawMode = IntMath::Add(IntMath::ShiftRight(DrawMode, 1), 0);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb3085DF);

	for (GameValue VectorBIndex = 0; VectorBIndex < Runtime.Length(Runtime.Field(Self, FieldId::TextRowRuns));
		VectorBIndex = IntMath::Add(VectorBIndex, 1))
	{
		const GameValue RunEntry = Runtime.At(Runtime.Field(Self, FieldId::TextRowRuns), VectorBIndex);
		Runtime.Check(RunEntry, Kind::String);
		DrawingContextLogic::DrawString(Runtime, Context, RunEntry, TotalDrawMode, Total, 33);
		Total = IntMath::Add(Total, Maximum);
	}

	const GameValue CurrentHero = SaveGameLogic::CurrentHero(Runtime);

	if (HeroStatsLogic::CanLearnSkill(Runtime, CurrentHero, Runtime.Field(Self, FieldId::TextRowRowHeight)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb83FE77);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb808080);
	}

	for (GameValue VectorCIndex = 0; VectorCIndex < Runtime.Length(Runtime.Field(Self, FieldId::TextRowWidths));
		VectorCIndex = IntMath::Add(VectorCIndex, 1))
	{
		const GameValue RunEntry = Runtime.At(Runtime.Field(Self, FieldId::TextRowWidths), VectorCIndex);
		Runtime.Check(RunEntry, Kind::String);
		DrawingContextLogic::DrawString(Runtime, Context, RunEntry, TotalDrawMode, Total, 33);
		Total = IntMath::Add(Total, Maximum);
	}
}

void TextRowLogic::InitializeTextRow(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::TextRowItem, Item);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);
	Runtime.SetField(Self, FieldId::TextRowRuns, Collection);
	const GameValue Collection2 = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection2, 8);
	Runtime.SetField(Self, FieldId::TextRowWidths, Collection2);

	for (GameValue Index = 0; Index < Behavior::ItemModifierCount(Runtime, Item); Index = IntMath::Add(Index, 1))
	{
		const GameValue Text =
			ObjectListLogic::DescribeItem(Runtime, Behavior::ItemModifierAt(Runtime, Item, Index), Item);
		const GameValue RowWidth = Runtime.Field(Self, FieldId::TextRowRowWidth);
		Runtime.SetField(Self,
			FieldId::TextRowRowWidth,
			TextLayoutLogic::Maximum(
				Runtime, RowWidth, Runtime.MeasureText(DrawingContextLogic::GetFont(Runtime), Text)));
		Runtime.AppendElement(Runtime.Field(Self, FieldId::TextRowRuns), Text);
	}

	Runtime.SetField(Self, FieldId::TextRowRowHeight, Behavior::ItemSkillIndex(Runtime, Item));

	if (Runtime.Field(Self, FieldId::TextRowRowHeight) < 0)
	{
		return;
	}

	GameValue Index2 = 0;

	while (true)
	{
		const GameValue ObjectTablesBi =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextObjectLists);

		if (Index2 >= Runtime.Length(Runtime.At(ObjectTablesBi, Runtime.Field(Self, FieldId::TextRowRowHeight))))
		{
			break;
		}
		else
		{
			const GameValue ObjectTablesBi2 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextObjectLists);
			const GameValue RowHeightEntry =
				Runtime.At(Runtime.At(ObjectTablesBi2, Runtime.Field(Self, FieldId::TextRowRowHeight)), Index2);
			const GameValue Text =
				ObjectListLogic::DescribeItem(Runtime, RowHeightEntry, Runtime.Field(Self, FieldId::TextRowItem));
			const GameValue RowWidth = Runtime.Field(Self, FieldId::TextRowRowWidth);
			Runtime.SetField(Self,
				FieldId::TextRowRowWidth,
				TextLayoutLogic::Maximum(
					Runtime, RowWidth, Runtime.MeasureText(DrawingContextLogic::GetFont(Runtime), Text)));
			Runtime.AppendElement(Runtime.Field(Self, FieldId::TextRowWidths), Text);
			Index2 = IntMath::Add(Index2, 1);
		}
	}
}

GameValue TextRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Maximum =
		TextLayoutLogic::Maximum(Runtime, 20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	const GameValue VectorSize = Runtime.Length(Runtime.Field(Self, FieldId::TextRowRuns));
	return IntMath::Multiply(
		Maximum, IntMath::Add(VectorSize, Runtime.Length(Runtime.Field(Self, FieldId::TextRowWidths))));
}

GameValue TextRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::TextRowRowWidth);
}

void TextRunLogic::InitializeTextRun(Engine& Runtime, GameValue Self, GameValue, GameValue TextHeight)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::TextRunTextWidth, 0);
	Runtime.SetField(Self, FieldId::TextRunTextHeight, TextHeight);
}

void TextRunLogic::InitializeTextRunDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	TextRunLogic::InitializeTextRun(Runtime, Self, 0, 0);
}

void ValueRowLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue, GameValue Y, GameValue DrawMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::ValueRowItem) == 0)
	{
		return;
	}

	const GameValue LargerOperand = std::max<GameValue>(20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	const GameValue ScaledDrawMode = IntMath::ShiftRight(DrawMode, 1);
	const GameValue AdjustedY = IntMath::Add(Y, LargerOperand);
	const GameValue AdjustedScaledValue = IntMath::Add(ScaledDrawMode, 0);
	const GameValue Item = Runtime.Field(Self, FieldId::ValueRowItem);

	if (Behavior::ItemMatchesClass(
			Runtime, Item, HeroStatsLogic::CurrentClass(Runtime, SaveGameLogic::CurrentHero(Runtime))) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Field(Self, FieldId::ValueRowLabel), AdjustedScaledValue, AdjustedY, 33);
	const GameValue AdjustedY2 = IntMath::Add(AdjustedY, LargerOperand);
	const GameValue Item2 = Runtime.Field(Self, FieldId::ValueRowItem);

	if (Behavior::ItemMeetsLevelRequirement(Runtime, Item2, HeroStatsLogic::CurrentLevelByte(Runtime)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
	}

	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Field(Self, FieldId::ValueRowValueText), AdjustedScaledValue, AdjustedY2, 33);
}

void ValueRowLogic::InitializeValueRow(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	LabelRowLogic::InitializeLabelRow(Runtime, Self);
	Runtime.SetField(Self, FieldId::ValueRowItem, Item);
	Runtime.SetField(Self,
		FieldId::ValueRowLabel,
		Behavior::ItemTypeDescription(Runtime, Runtime.Field(Self, FieldId::ValueRowItem)));
	Runtime.SetField(Self,
		FieldId::ValueRowValueText,
		Behavior::ItemLevelDescription(Runtime, Runtime.Field(Self, FieldId::ValueRowItem)));
	const GameValue Font = DrawingContextLogic::GetFont(Runtime);
	const GameValue FontStringWidth = Runtime.MeasureText(Font, Runtime.Field(Self, FieldId::ValueRowLabel));
	const GameValue Font2 = DrawingContextLogic::GetFont(Runtime);
	Runtime.SetField(Self,
		FieldId::ValueRowWidth,
		TextLayoutLogic::Maximum(
			Runtime, FontStringWidth, Runtime.MeasureText(Font2, Runtime.Field(Self, FieldId::ValueRowValueText))));
}

GameValue ValueRowLogic::MeasureHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::ShiftLeft(std::max<GameValue>(20, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime))), 1);
}

GameValue ValueRowLogic::MeasureWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::ValueRowWidth);
}
