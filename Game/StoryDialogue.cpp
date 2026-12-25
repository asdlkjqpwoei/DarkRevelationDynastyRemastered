#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void DialoguePanelLogic::Cancel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void DialoguePanelLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

void DialoguePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LineCount = IntMath::Add(Runtime.Field(Self, FieldId::DialoguePanelLineCount), 12);
	const GameValue AdjustedSum =
		IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 4), LineCount);
	InterfaceSkinLogic::Draw9(Runtime,
		Context,
		LayoutRules::DialoguePanelDraw9X,
		AdjustedSum,
		IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 8),
		LineCount);

	if (Runtime.Field(Self, FieldId::DialoguePanelAnimatedObject) != 0)
	{
		const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
		const GameValue AdjustedSum2 = IntMath::Subtract(IntMath::Add(AdjustedSum, 2), 48);
		const GameValue DeltaScreenWidth = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 12);
		DrawingContextLogic::SetClip(Runtime,
			Context,
			LayoutRules::DialoguePanelDrawSetClipX,
			AdjustedSum2,
			DeltaScreenWidth,
			IntMath::Add(IntMath::Subtract(LineCount, 4), 48));

		if (Runtime.Field(Self, FieldId::DialoguePanelResponse) != 0)
		{
			const GameValue AnimatedObjectF = Runtime.Field(Self, FieldId::DialoguePanelAnimatedObject);
			const GameValue PortraitIndices = Runtime.Static(Kind::GameText, Shared::GameTextPortraitIndices);
			const GameValue PortraitIndexEntry =
				Runtime.At(PortraitIndices, Runtime.Field(Self, FieldId::DialoguePanelPortraitIndex));
			const GameValue DeltaScreenWidth2 = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 36);
			AnimatedObjectLogic::Draw2(Runtime,
				AnimatedObjectF,
				Context,
				PortraitIndexEntry,
				LayoutRules::DialoguePanelDraw2Y,
				DeltaScreenWidth2,
				IntMath::Subtract(IntMath::Add(AdjustedSum, LineCount), 2));
			DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);

			if (RichTextLogic::IsTextComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0 ||
				RichTextLogic::IsPageComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0)
			{
				Runtime.DrawKey(Context,
					Runtime.Hint(GameMessages::ChoiceConfirm),
					LayoutRules::DialoguePanelDraw4OriginX,
					AdjustedSum - 7);
			}

			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::DialoguePanelMessage));
			const GameValue Text2 = Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentStatDescriptionLabel)));
			const GameValue DeltaScreenWidth3 =
				IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 4), 70);
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				Text2,
				0,
				RenderColors::White,
				DeltaScreenWidth3,
				IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), LineCount),
				40);
		}
		else
		{
			const GameValue AnimatedObjectF = Runtime.Field(Self, FieldId::DialoguePanelAnimatedObject);
			const GameValue PortraitIndices = Runtime.Static(Kind::GameText, Shared::GameTextPortraitIndices);
			const GameValue PortraitIndexEntry =
				Runtime.At(PortraitIndices, Runtime.Field(Self, FieldId::DialoguePanelPortraitIndex));
			AnimatedObjectLogic::Draw2(Runtime,
				AnimatedObjectF,
				Context,
				PortraitIndexEntry,
				0,
				LayoutRules::DialoguePanelDraw2OriginX,
				IntMath::Subtract(IntMath::Add(AdjustedSum, LineCount), 2));
			DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);

			if (RichTextLogic::IsTextComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0 ||
				RichTextLogic::IsPageComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0)
			{
				Runtime.DrawKey(Context,
					Runtime.Hint(GameMessages::ChoiceConfirm),
					GameLoopLogic::ScreenWidth(Runtime) - LayoutRules::DialoguePanelDraw4OriginX,
					AdjustedSum - 7);
			}

			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::DialoguePanelMessage));
			const GameValue Text2 = Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::EquipmentStatDescriptionLabel)));
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				Text2,
				0,
				RenderColors::White,
				LayoutRules::DialoguePanelDrawStyledTextX,
				IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), LineCount),
				36);
		}
	}

	const GameValue LineIndex = IntMath::Add(Runtime.Field(Self, FieldId::DialoguePanelLineIndex), 16);
	const GameValue LineCount2 = IntMath::Add(Runtime.Field(Self, FieldId::DialoguePanelLineCount), 16);

	GameValue Total = 0;
	GameValue Total2 = 0;

	if (Runtime.Field(Self, FieldId::DialoguePanelResponse) == 0)
	{
		Total = IntMath::Add(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), LineIndex), 6);
		Total2 = IntMath::Add(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), LineCount2), 6);
	}
	else
	{
		Total = 16;
		Total2 = IntMath::Add(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), LineCount2), 6);
	}

	RichTextLogic::Draw(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText), Context, Total, Total2);
}

bool DialoguePanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		if (Runtime.Field(Self, FieldId::DialoguePanelKeyMode) != 1)
		{
			return true;
		}

		if (RichTextLogic::IsPageComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0)
		{
			Behavior::DialoguePanelConfirm(Runtime, Self);
			return true;
		}

		if (RichTextLogic::IsTextComplete(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText)) != 0)
		{
			RichTextLogic::UpdateLineHeight(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText));
			return true;
		}

		RichTextLogic::AdvanceText(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText));
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::DialoguePanelCancel(Runtime, Self);
		return true;
	}
	else
	{
		return true;
	}
}

void DialoguePanelLogic::InitializeDialoguePanel(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue Text2, GameValue Code, GameValue DialoguePanelIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::InitializeActionPanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::DialoguePanelKeyMode, 0);
	Runtime.SetField(Self, FieldId::DialoguePanelResponse, 0);
	Runtime.SetField(Self, FieldId::DialoguePanelPortraitIndex, -1);
	Runtime.SetField(Self, FieldId::DialoguePanelResponse, Code);
	Runtime.SetField(Self,
		FieldId::DialoguePanelLineIndex,
		IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 70), 16));
	Runtime.SetField(Self,
		FieldId::DialoguePanelLineCount,
		IntMath::ShiftLeft(Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)), 1));
	const GameValue RichText = Runtime.New(Kind::RichText);
	const GameValue LineIndex = Runtime.Field(Self, FieldId::DialoguePanelLineIndex);
	RichTextLogic::InitializeRichTextFromText(
		Runtime, RichText, Text, RenderColors::White, LineIndex, Runtime.Field(Self, FieldId::DialoguePanelLineCount));
	Runtime.SetField(Self, FieldId::DialoguePanelRichText, RichText);
	Runtime.SetField(Self, FieldId::DialoguePanelMessage, Text2);
	DialoguePanelLogic::SetPortrait(Runtime, Self, DialoguePanelIndex);
}

void DialoguePanelLogic::SetDialogue(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RichTextC = Runtime.Field(Self, FieldId::DialoguePanelRichText);
	const GameValue LineIndex = Runtime.Field(Self, FieldId::DialoguePanelLineIndex);
	RichTextLogic::SetText(
		Runtime, RichTextC, Text, 16777215, LineIndex, Runtime.Field(Self, FieldId::DialoguePanelLineCount));
}

void DialoguePanelLogic::SetMessage(Engine& Runtime, GameValue Self, GameValue StringG)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::DialoguePanelMessage, StringG);
}

void DialoguePanelLogic::SetPortrait(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index >= 0)
	{
		Runtime.SetField(Self, FieldId::DialoguePanelPortraitIndex, Index);
		const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
		AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
			AnimatedObject,
			Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextPortraitNames), Index),
			0,
			0,
			0);
		Runtime.SetField(Self, FieldId::DialoguePanelAnimatedObject, AnimatedObject);
		Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::DialoguePanelAnimatedObject));
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::DialoguePanelSetPortraitLabel));
		Runtime.LogGameError(PrintStreamOut,
			Runtime.FinishText(
				Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::DialoguePanelPortraitIndex))));
	}
	else
	{
		if (Index != -1)
		{
			return;
		}

		const GameValue Sum = IntMath::Add(SaveGameLogic::CurrentClass(Runtime), 16);
		Runtime.SetField(Self, FieldId::DialoguePanelPortraitIndex, Sum);
		const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
		AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
			AnimatedObject,
			Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextPortraitNames), Sum),
			0,
			0,
			0);
		Runtime.SetField(Self, FieldId::DialoguePanelAnimatedObject, AnimatedObject);
		Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::DialoguePanelAnimatedObject));
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::DialoguePanelSetPortraitLabel));
		Runtime.LogGameError(PrintStreamOut,
			Runtime.FinishText(
				Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::DialoguePanelPortraitIndex))));
		return;
	}
}

void DialoguePanelLogic::SetResponse(Engine& Runtime, GameValue Self, GameValue SetResponseCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::DialoguePanelResponse, SetResponseCode);
}

void DialoguePanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::DialoguePanelKeyMode)))
	{
		case 0:
		{
			Runtime.SetField(Self, FieldId::DialoguePanelKeyMode, 1);
			return;
		}
		case 1:
		{
			RichTextLogic::ResetPage(Runtime, Runtime.Field(Self, FieldId::DialoguePanelRichText));
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameTextLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameText, __FUNCTION__);

	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextConfirmationText, Runtime.LoadTable(GameTables::GameTextConfirmationText));
	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextEquipmentLabels, Runtime.LoadTable(GameTables::GameTextEquipmentLabels));
	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextEquipmentDefaults, Runtime.LoadTable(GameTables::GameTextEquipmentDefaults));
	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextAttributeDefaults, Runtime.LoadTable(GameTables::GameTextAttributeDefaults));
	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextPortraitNames, Runtime.LoadTable(GameTables::GameTextPortraitNames));
	Runtime.SetStatic(
		Kind::GameText, Shared::GameTextPortraitIndices, Runtime.LoadTable(GameTables::GameTextPortraitIndices));
	Runtime.SetStatic(Kind::GameText, Shared::GameTextTextRows, Runtime.LoadTable(GameTables::GameTextTextRows));
	Runtime.SetStatic(Kind::GameText, Shared::GameTextSkillCounts, Runtime.LoadTable(GameTables::GameTextSkillCounts));
	const GameValue GameText = Runtime.New(Kind::GameText);
	GameTextLogic::InitializeGameText(Runtime, GameText);
	Runtime.SetStatic(Kind::GameText, Shared::GameTextInstance, GameText);
}

void GameTextLogic::InitializeGameText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameTextLogic::InitializeTables(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InitializeTablesRows = Runtime.Array(Kind::ArrayOfObject, 27);
	Runtime.SetField(Self, FieldId::GameTextObjectLists, Runtime.Array(Kind::ArrayOfObject, 27));
	Runtime.SetField(Self, FieldId::GameTextInitialRows, Runtime.Array(Kind::ArrayOfObject, 27));
	Runtime.SetField(Self,
		FieldId::GameTextBaseSkillModifiers,
		Runtime.Array(Kind::ArrayOfByte, Runtime.Length(Runtime.Field(Self, FieldId::GameTextRewardNames))));

	for (GameValue Index = 0; Index < 27; Index = IntMath::Add(Index, 1))
	{
		const GameValue InitialRows = Runtime.Field(Self, FieldId::GameTextInitialRows);
		Runtime.SetAt(InitialRows,
			Index,
			Runtime.Array(
				Kind::ArrayOfByte, Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts), Index)));
		const GameValue Collection = Runtime.New(Kind::Vector);
		Runtime.InitializeList(Collection, 8);
		Runtime.SetAt(InitializeTablesRows, Index, Collection);
	}

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameTextRewardNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue RewardSkillEntry = Runtime.At(Runtime.Field(Self, FieldId::GameTextRewardSkills), RowIndex);

		if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameTextModifierTypes), RowIndex), 5) >= 0)
		{
			const GameValue Row = Runtime.At(InitializeTablesRows, RewardSkillEntry);
			const GameValue ObjectList = Runtime.New(Kind::ObjectList);
			const GameValue ModifierTypeEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameTextModifierTypes), RowIndex), 5);
			ObjectListLogic::InitializeObjectList(Runtime,
				ObjectList,
				ModifierTypeEntry,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameTextModifierValues), RowIndex), 5));
			Runtime.AppendElement(Row, ObjectList);
		}
	}

	GameValue Index2 = 0;

	for (GameValue Index3 = 0; Index3 < 27; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue ObjectTablesBi = Runtime.Field(Self, FieldId::GameTextObjectLists);
		Runtime.SetAt(ObjectTablesBi,
			Index3,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Runtime.At(InitializeTablesRows, Index3))));

		for (GameValue Index4 = 0; Index4 < Runtime.Length(Runtime.At(InitializeTablesRows, Index3));
			Index4 = IntMath::Add(Index4, 1))
		{
			const GameValue ObjectTablesBiEntry = Runtime.At(Runtime.Field(Self, FieldId::GameTextObjectLists), Index3);
			const GameValue InitializeTablesRowEntry = Runtime.At(Runtime.At(InitializeTablesRows, Index3), Index4);
			Runtime.Check(InitializeTablesRowEntry, Kind::ObjectList);
			Runtime.SetAt(ObjectTablesBiEntry, Index4, InitializeTablesRowEntry);
		}

		for (GameValue Index5 = 0;
			Index5 < Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts), Index3);
			Index5 = IntMath::Add(Index5, 1))
		{
			Runtime.SetAt(
				Runtime.At(Runtime.Field(Self, FieldId::GameTextInitialRows), Index3), Index5, int8_t(Index2));
			const GameValue BaseSkillModifiers = Runtime.Field(Self, FieldId::GameTextBaseSkillModifiers);
			Runtime.SetAt(BaseSkillModifiers, Index2, int8_t(Index5));
			Index2 = int8_t(IntMath::Add(Index2, 1));
		}
	}
}

GameValue GameTextLogic::LookupText(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::GameText, __FUNCTION__);

	const GameValue TextRowEntry = Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextTextRows), Index);
	return Runtime.At(TextRowEntry,
		TextLayoutLogic::RandomBelow(
			Runtime, Runtime.Length(Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextTextRows), Index))));
}

void GameTextLogic::ReadClasses(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextClassNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillLookup, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 4}));
	Runtime.SetField(Self, FieldId::GameTextClassBaseValues, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStartingAttributes, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 5}));
	Runtime.SetField(Self, FieldId::GameTextClassLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextClassGrowth, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 3}));
	Runtime.SetField(Self, FieldId::GameTextClassHealth, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextClassDescriptions, Runtime.Matrix(Kind::ArrayOfObject, {RowCount, 4}));
	Runtime.SetField(Self, FieldId::GameTextClassMessages, Runtime.Array(Kind::ArrayOfObject, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ClassNames = Runtime.Field(Self, FieldId::GameTextClassNames);
		Runtime.SetAt(ClassNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue SkillLookupRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillLookup), RowIndex);
		Runtime.SetAt(SkillLookupRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillLookupRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillLookupRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillLookupRow, 3, int8_t(Runtime.ReadByte(Source)));
		const GameValue ClassBaseValues = Runtime.Field(Self, FieldId::GameTextClassBaseValues);
		Runtime.SetAt(ClassBaseValues, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StartingAttributeRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextStartingAttributes), RowIndex);
		Runtime.SetAt(StartingAttributeRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(StartingAttributeRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(StartingAttributeRow, 2, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(StartingAttributeRow, 3, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(StartingAttributeRow, 4, int16_t(Runtime.ReadShort(Source)));
		const GameValue ClassLabels = Runtime.Field(Self, FieldId::GameTextClassLabels);
		Runtime.SetAt(ClassLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue ClassGrowthRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextClassGrowth), RowIndex);
		Runtime.SetAt(ClassGrowthRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ClassGrowthRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ClassGrowthRow, 2, int16_t(Runtime.ReadShort(Source)));
		const GameValue ClassHealth = Runtime.Field(Self, FieldId::GameTextClassHealth);
		Runtime.SetAt(ClassHealth, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue ClassDescriptionRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextClassDescriptions), RowIndex);
		Runtime.SetAt(ClassDescriptionRow, 0, Runtime.ReadModifiedUtf(Source));
		Runtime.SetAt(ClassDescriptionRow, 1, Runtime.ReadModifiedUtf(Source));
		Runtime.SetAt(ClassDescriptionRow, 2, Runtime.ReadModifiedUtf(Source));
		Runtime.SetAt(ClassDescriptionRow, 3, Runtime.ReadModifiedUtf(Source));
		const GameValue ClassMessages = Runtime.Field(Self, FieldId::GameTextClassMessages);
		Runtime.SetAt(ClassMessages, RowIndex, Runtime.ReadModifiedUtf(Source));
	}
}

void GameTextLogic::ReadEnemies(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextActorNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorStates, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 3}));
	Runtime.SetField(Self, FieldId::GameTextActorDefinitions, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorFlags, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorBaseValues, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorGrowthValues, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorLimits, Runtime.Array(Kind::ArrayOfShort, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ActorNames = Runtime.Field(Self, FieldId::GameTextActorNames);
		Runtime.SetAt(ActorNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue ActorStateRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextActorStates), RowIndex);
		Runtime.SetAt(ActorStateRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateRow, 2, int16_t(Runtime.ReadShort(Source)));
		const GameValue ActorDefinitions = Runtime.Field(Self, FieldId::GameTextActorDefinitions);
		Runtime.SetAt(ActorDefinitions, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ActorLabels = Runtime.Field(Self, FieldId::GameTextActorLabels);
		Runtime.SetAt(ActorLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue ActorFlags = Runtime.Field(Self, FieldId::GameTextActorFlags);
		Runtime.SetAt(ActorFlags, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ActorBaseValues = Runtime.Field(Self, FieldId::GameTextActorBaseValues);
		Runtime.SetAt(ActorBaseValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue ActorGrowthValues = Runtime.Field(Self, FieldId::GameTextActorGrowthValues);
		Runtime.SetAt(ActorGrowthValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue ActorLimits = Runtime.Field(Self, FieldId::GameTextActorLimits);
		Runtime.SetAt(ActorLimits, RowIndex, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadEnemyBehavior(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextActorRanges, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextActorActionChances, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextHitReactionRanges, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextActorTargetRanges, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextActorHeights, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorWidths, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextActorCategories, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextDropWeights, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentDrops, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 4}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ActorRangeRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextActorRanges), RowIndex);
		Runtime.SetAt(ActorRangeRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorRangeRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue ActorActionChanceRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextActorActionChances), RowIndex);
		Runtime.SetAt(ActorActionChanceRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ActorActionChanceRow, 1, int8_t(Runtime.ReadByte(Source)));
		const GameValue HitReactionRangeRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextHitReactionRanges), RowIndex);
		Runtime.SetAt(HitReactionRangeRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(HitReactionRangeRow, 1, int8_t(Runtime.ReadByte(Source)));
		const GameValue ActorTargetRangeRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextActorTargetRanges), RowIndex);
		Runtime.SetAt(ActorTargetRangeRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorTargetRangeRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue ActorHeights = Runtime.Field(Self, FieldId::GameTextActorHeights);
		Runtime.SetAt(ActorHeights, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ActorWidths = Runtime.Field(Self, FieldId::GameTextActorWidths);
		Runtime.SetAt(ActorWidths, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ActorCategories = Runtime.Field(Self, FieldId::GameTextActorCategories);
		Runtime.SetAt(ActorCategories, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue DropWeights = Runtime.Field(Self, FieldId::GameTextDropWeights);
		Runtime.SetAt(DropWeights, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentDropRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextEquipmentDrops), RowIndex);
		Runtime.SetAt(EquipmentDropRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentDropRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentDropRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentDropRow, 3, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadEnemyBonuses(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextActorStateBonuses, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 3}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ActorStateBonuseRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextActorStateBonuses), RowIndex);
		Runtime.SetAt(ActorStateBonuseRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateBonuseRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateBonuseRow, 2, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadEnemyDrops(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextActorStateValues, Runtime.Matrix(Kind::ArrayOfInt, {RowCount, 3}));
	Runtime.SetField(Self, FieldId::GameTextActorDrops, Runtime.Array(Kind::ArrayOfInt, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ActorStateValueRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextActorStateValues), RowIndex);
		Runtime.SetAt(ActorStateValueRow, 0, Runtime.ReadInt(Source));
		Runtime.SetAt(ActorStateValueRow, 1, Runtime.ReadInt(Source));
		Runtime.SetAt(ActorStateValueRow, 2, Runtime.ReadInt(Source));
		const GameValue ActorDrops = Runtime.Field(Self, FieldId::GameTextActorDrops);
		Runtime.SetAt(ActorDrops, RowIndex, Runtime.ReadInt(Source));
	}
}

void GameTextLogic::ReadEnemyLimits(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextActorStateLimits, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 3}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ActorStateLimitRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextActorStateLimits), RowIndex);
		Runtime.SetAt(ActorStateLimitRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateLimitRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ActorStateLimitRow, 2, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadEquipment(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextEquipmentNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentThresholds, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentStats, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextEquipmentPriceOverrides, Runtime.Array(Kind::ArrayOfInt, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSpecialEquipmentTypes, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 9}));
	Runtime.SetField(Self, FieldId::GameTextSpecialEquipmentValues, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 9}));
	Runtime.SetField(Self, FieldId::GameTextModifierLimits, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardTypes, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue EquipmentNames = Runtime.Field(Self, FieldId::GameTextEquipmentNames);
		Runtime.SetAt(EquipmentNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue EquipmentThresholds = Runtime.Field(Self, FieldId::GameTextEquipmentThresholds);
		Runtime.SetAt(EquipmentThresholds, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue EquipmentStatRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextEquipmentStats), RowIndex);
		Runtime.SetAt(EquipmentStatRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(EquipmentStatRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue EquipmentPriceOverrides = Runtime.Field(Self, FieldId::GameTextEquipmentPriceOverrides);
		Runtime.SetAt(EquipmentPriceOverrides, RowIndex, Runtime.ReadInt(Source));
		const GameValue SpecialEquipmentTypeRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextSpecialEquipmentTypes), RowIndex);
		Runtime.SetAt(SpecialEquipmentTypeRow, 0, int8_t(Runtime.ReadByte(Source)));
		const GameValue SpecialEquipmentValueRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextSpecialEquipmentValues), RowIndex);
		Runtime.SetAt(SpecialEquipmentValueRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 2, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 3, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 3, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 4, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 4, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 5, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 5, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 6, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 6, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 7, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 7, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SpecialEquipmentTypeRow, 8, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SpecialEquipmentValueRow, 8, int16_t(Runtime.ReadShort(Source)));
		const GameValue ModifierLimits = Runtime.Field(Self, FieldId::GameTextModifierLimits);
		Runtime.SetAt(ModifierLimits, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue RewardTypes = Runtime.Field(Self, FieldId::GameTextRewardTypes);
		Runtime.SetAt(RewardTypes, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadEquipmentBonuses(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextEquipmentBonuses, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 6}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue EquipmentBonuseRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextEquipmentBonuses), RowIndex);
		Runtime.SetAt(EquipmentBonuseRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentBonuseRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentBonuseRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentBonuseRow, 3, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentBonuseRow, 4, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(EquipmentBonuseRow, 5, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadEvents(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextEventKinds, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEventValues, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEventText, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEventTimers, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue EventKinds = Runtime.Field(Self, FieldId::GameTextEventKinds);
		Runtime.SetAt(EventKinds, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EventValues = Runtime.Field(Self, FieldId::GameTextEventValues);
		Runtime.SetAt(EventValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue EventText = Runtime.Field(Self, FieldId::GameTextEventText);
		Runtime.SetAt(EventText, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue EventTimers = Runtime.Field(Self, FieldId::GameTextEventTimers);
		Runtime.SetAt(EventTimers, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadItems(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextItemNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextUpgradePercentages, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentDefinitions, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextEquipmentLevels, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextItemEffects, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentPrices, Runtime.Array(Kind::ArrayOfInt, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentValues, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentTypes, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentGroups, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentSlots, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentClassMasks, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextEquipmentRequiredLevels, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ItemNames = Runtime.Field(Self, FieldId::GameTextItemNames);
		Runtime.SetAt(ItemNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue UpgradePercentages = Runtime.Field(Self, FieldId::GameTextUpgradePercentages);
		Runtime.SetAt(UpgradePercentages, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue EquipmentDefinitionRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextEquipmentDefinitions), RowIndex);
		Runtime.SetAt(EquipmentDefinitionRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(EquipmentDefinitionRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue EquipmentLevels = Runtime.Field(Self, FieldId::GameTextEquipmentLevels);
		Runtime.SetAt(EquipmentLevels, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ItemEffects = Runtime.Field(Self, FieldId::GameTextItemEffects);
		Runtime.SetAt(ItemEffects, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentPrices = Runtime.Field(Self, FieldId::GameTextEquipmentPrices);
		Runtime.SetAt(EquipmentPrices, RowIndex, Runtime.ReadInt(Source));
		const GameValue EquipmentValues = Runtime.Field(Self, FieldId::GameTextEquipmentValues);
		Runtime.SetAt(EquipmentValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue EquipmentTypes = Runtime.Field(Self, FieldId::GameTextEquipmentTypes);
		Runtime.SetAt(EquipmentTypes, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::GameTextEquipmentGroups);
		Runtime.SetAt(EquipmentGroups, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentSlots = Runtime.Field(Self, FieldId::GameTextEquipmentSlots);
		Runtime.SetAt(EquipmentSlots, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentClassMasks = Runtime.Field(Self, FieldId::GameTextEquipmentClassMasks);
		Runtime.SetAt(EquipmentClassMasks, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue EquipmentRequiredLevels = Runtime.Field(Self, FieldId::GameTextEquipmentRequiredLevels);
		Runtime.SetAt(EquipmentRequiredLevels, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadMaps(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextMapNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextMapCoordinates, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextMapMarkers, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextMapLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextMapDescriptions, Runtime.Array(Kind::ArrayOfObject, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue MapNames = Runtime.Field(Self, FieldId::GameTextMapNames);
		Runtime.SetAt(MapNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue MapCoordinateRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextMapCoordinates), RowIndex);
		Runtime.SetAt(MapCoordinateRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(MapCoordinateRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue MapMarkerRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextMapMarkers), RowIndex);
		Runtime.SetAt(MapMarkerRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(MapMarkerRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue MapLabels = Runtime.Field(Self, FieldId::GameTextMapLabels);
		Runtime.SetAt(MapLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue MapDescriptions = Runtime.Field(Self, FieldId::GameTextMapDescriptions);
		Runtime.SetAt(MapDescriptions, RowIndex, Runtime.ReadModifiedUtf(Source));
	}
}

void GameTextLogic::ReadModifierRolls(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextExtraModifierWeights, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextExtraModifierRanges, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextExtraModifierValues, Runtime.Array(Kind::ArrayOfShort, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ExtraModifierWeights = Runtime.Field(Self, FieldId::GameTextExtraModifierWeights);
		Runtime.SetAt(ExtraModifierWeights, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue ExtraModifierRangeRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextExtraModifierRanges), RowIndex);
		Runtime.SetAt(ExtraModifierRangeRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ExtraModifierRangeRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue ExtraModifierValues = Runtime.Field(Self, FieldId::GameTextExtraModifierValues);
		Runtime.SetAt(ExtraModifierValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadModifiers(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextModifierLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextModifierNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextExtraModifierGroups, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue ModifierLabels = Runtime.Field(Self, FieldId::GameTextModifierLabels);
		Runtime.SetAt(ModifierLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue ModifierNames = Runtime.Field(Self, FieldId::GameTextModifierNames);
		Runtime.SetAt(ModifierNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue ExtraModifierGroups = Runtime.Field(Self, FieldId::GameTextExtraModifierGroups);
		Runtime.SetAt(ExtraModifierGroups, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

GameValue GameTextLogic::ReadNumberList(Engine& Runtime, GameValue Count)
{
	Frame Scope(Runtime, Kind::GameText, __FUNCTION__);

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 8);

	for (GameValue Index = 0;
		Index < Runtime.Length(Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomEntries));
		Index = IntMath::Add(Index, 1))
	{
		if (Count ==
			Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomEntries),
				Index))
		{
			const GameValue Integer = Runtime.New(Kind::Integer);
			Runtime.BoxInteger(Integer, Index);
			Runtime.AppendElement(Collection, Integer);
		}
	}

	const GameValue ReadNumberListCells = Runtime.Array(Kind::ArrayOfInt, Runtime.Length(Collection));

	for (GameValue Index2 = 0; Index2 < Runtime.Length(Collection); Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue CollectionEntry = Runtime.At(Collection, Index2);
		Runtime.Check(CollectionEntry, Kind::Integer);
		Runtime.SetAt(ReadNumberListCells, Index2, Runtime.UnboxInt(CollectionEntry));
	}

	return ReadNumberListCells;
}

void GameTextLogic::ReadQuestRewards(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextQuestRewardTypes, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextQuestRewards, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue QuestRewardTypes = Runtime.Field(Self, FieldId::GameTextQuestRewardTypes);
		Runtime.SetAt(QuestRewardTypes, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue QuestRewardRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextQuestRewards), RowIndex);
		Runtime.SetAt(QuestRewardRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(QuestRewardRow, 1, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadResource(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InputStream = Runtime.New(Kind::DataInputStream);
	Runtime.AttachStream(InputStream, Runtime.OpenResource(Runtime.New(Kind::Class), Text));
	const GameValue DecodedShort = Runtime.ReadShort(InputStream);

	for (GameValue Index = 0; Index < DecodedShort; Index = IntMath::Add(Index, 1))
	{
		switch (int(Index))
		{
			case 0:
			{
				GameTextLogic::ReadModifiers(Runtime, Self, InputStream);
				break;
			}
			case 1:
			{
				GameTextLogic::ReadModifierRolls(Runtime, Self, InputStream);
				break;
			}
			case 2:
			{
				GameTextLogic::ReadEvents(Runtime, Self, InputStream);
				break;
			}
			case 3:
			{
				GameTextLogic::ReadClasses(Runtime, Self, InputStream);
				break;
			}
			case 4:
			{
				GameTextLogic::ReadEquipmentBonuses(Runtime, Self, InputStream);
				break;
			}
			case 5:
			{
				GameTextLogic::ReadEquipment(Runtime, Self, InputStream);
				break;
			}
			case 6:
			{
				GameTextLogic::ReadRewards(Runtime, Self, InputStream);
				break;
			}
			case 7:
			{
				GameTextLogic::ReadItems(Runtime, Self, InputStream);
				break;
			}
			case 8:
			{
				GameTextLogic::ReadEnemyBehavior(Runtime, Self, InputStream);
				break;
			}
			case 9:
			{
				GameTextLogic::ReadEnemies(Runtime, Self, InputStream);
				break;
			}
			case 10:
			{
				GameTextLogic::ReadEnemyDrops(Runtime, Self, InputStream);
				break;
			}
			case 11:
			{
				GameTextLogic::ReadEnemyBonuses(Runtime, Self, InputStream);
				break;
			}
			case 12:
			{
				GameTextLogic::ReadEnemyLimits(Runtime, Self, InputStream);
				break;
			}
			case 13:
			{
				GameTextLogic::ReadQuestRewards(Runtime, Self, InputStream);
				break;
			}
			case 14:
			{
				GameTextLogic::ReadSkills(Runtime, Self, InputStream);
				break;
			}
			case 15:
			{
				GameTextLogic::ReadSkillEffects(Runtime, Self, InputStream);
				break;
			}
			case 16:
			{
				GameTextLogic::ReadRooms(Runtime, Self, InputStream);
				break;
			}
			case 17:
			{
				GameTextLogic::ReadStages(Runtime, Self, InputStream);
				break;
			}
			case 18:
			{
				GameTextLogic::ReadRoomNames(Runtime, Self, InputStream);
				break;
			}
			case 19:
			{
				GameTextLogic::ReadMaps(Runtime, Self, InputStream);
				break;
			}
			default:
			{
				const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
				Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::GameTextReadResourceLabel));
				break;
			}
		}
	}
}

void GameTextLogic::ReadRewards(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextRewardNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardSkills, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSpecialNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardValues, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardLevels, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextUpgradeOverrides, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardStats, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextModifierTypes, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 6}));
	Runtime.SetField(Self, FieldId::GameTextModifierValues, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 6}));
	Runtime.SetField(Self, FieldId::GameTextRewardItemIds, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRewardPrices, Runtime.Array(Kind::ArrayOfInt, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue RewardNames = Runtime.Field(Self, FieldId::GameTextRewardNames);
		Runtime.SetAt(RewardNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue RewardSkills = Runtime.Field(Self, FieldId::GameTextRewardSkills);
		Runtime.SetAt(RewardSkills, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue SpecialNames = Runtime.Field(Self, FieldId::GameTextSpecialNames);
		Runtime.SetAt(SpecialNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue RewardValues = Runtime.Field(Self, FieldId::GameTextRewardValues);
		Runtime.SetAt(RewardValues, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue RewardLevels = Runtime.Field(Self, FieldId::GameTextRewardLevels);
		Runtime.SetAt(RewardLevels, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue UpgradeOverrides = Runtime.Field(Self, FieldId::GameTextUpgradeOverrides);
		Runtime.SetAt(UpgradeOverrides, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue RewardStatRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextRewardStats), RowIndex);
		Runtime.SetAt(RewardStatRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(RewardStatRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue ModifierTypeRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextModifierTypes), RowIndex);
		Runtime.SetAt(ModifierTypeRow, 0, int8_t(Runtime.ReadByte(Source)));
		const GameValue ModifierValueRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextModifierValues), RowIndex);
		Runtime.SetAt(ModifierValueRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ModifierTypeRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ModifierValueRow, 1, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ModifierTypeRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ModifierValueRow, 2, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ModifierTypeRow, 3, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ModifierValueRow, 3, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ModifierTypeRow, 4, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ModifierValueRow, 4, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(ModifierTypeRow, 5, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(ModifierValueRow, 5, int16_t(Runtime.ReadShort(Source)));
		const GameValue RewardItemIds = Runtime.Field(Self, FieldId::GameTextRewardItemIds);
		Runtime.SetAt(RewardItemIds, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RewardPrices = Runtime.Field(Self, FieldId::GameTextRewardPrices);
		Runtime.SetAt(RewardPrices, RowIndex, Runtime.ReadInt(Source));
	}
}

void GameTextLogic::ReadRoomNames(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextRoomNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomDisplayValues, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomObjects, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue RoomNames = Runtime.Field(Self, FieldId::GameTextRoomNames);
		Runtime.SetAt(RoomNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue RoomDisplayValues = Runtime.Field(Self, FieldId::GameTextRoomDisplayValues);
		Runtime.SetAt(RoomDisplayValues, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomObjects = Runtime.Field(Self, FieldId::GameTextRoomObjects);
		Runtime.SetAt(RoomObjects, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadRooms(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextRoomEntries, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomHeights, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomWidths, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomTypes, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomGoals, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextRoomVariants, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue RoomEntries = Runtime.Field(Self, FieldId::GameTextRoomEntries);
		Runtime.SetAt(RoomEntries, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomHeights = Runtime.Field(Self, FieldId::GameTextRoomHeights);
		Runtime.SetAt(RoomHeights, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomWidths = Runtime.Field(Self, FieldId::GameTextRoomWidths);
		Runtime.SetAt(RoomWidths, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomTypes = Runtime.Field(Self, FieldId::GameTextRoomTypes);
		Runtime.SetAt(RoomTypes, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomGoals = Runtime.Field(Self, FieldId::GameTextRoomGoals);
		Runtime.SetAt(RoomGoals, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue RoomVariants = Runtime.Field(Self, FieldId::GameTextRoomVariants);
		Runtime.SetAt(RoomVariants, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void GameTextLogic::ReadSkillEffects(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextSkillEffects, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 23}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;

		for (GameValue Index = 0; Index < 23; Index = IntMath::Add(Index, 1))
		{
			const GameValue SkillEffectRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillEffects), RowIndex);
			Runtime.SetAt(SkillEffectRow, Index, int16_t(Runtime.ReadShort(Source)));
		}
	}
}

void GameTextLogic::ReadSkills(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextSkillDisplayNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillDescriptions, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillLevels, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillCosts, Runtime.Array(Kind::ArrayOfShort, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillCostFactors, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillTypes, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextSkillProperties, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextSkillRequirements, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextSkillPrerequisites, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextSkillValues, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue SkillDisplayNames = Runtime.Field(Self, FieldId::GameTextSkillDisplayNames);
		Runtime.SetAt(SkillDisplayNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue SkillNames = Runtime.Field(Self, FieldId::GameTextSkillNames);
		Runtime.SetAt(SkillNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue SkillDescriptions = Runtime.Field(Self, FieldId::GameTextSkillDescriptions);
		Runtime.SetAt(SkillDescriptions, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue SkillLevels = Runtime.Field(Self, FieldId::GameTextSkillLevels);
		Runtime.SetAt(SkillLevels, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillCosts = Runtime.Field(Self, FieldId::GameTextSkillCosts);
		Runtime.SetAt(SkillCosts, RowIndex, int16_t(Runtime.ReadShort(Source)));
		const GameValue SkillCostFactors = Runtime.Field(Self, FieldId::GameTextSkillCostFactors);
		Runtime.SetAt(SkillCostFactors, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillLabels = Runtime.Field(Self, FieldId::GameTextSkillLabels);
		Runtime.SetAt(SkillLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue SkillTypes = Runtime.Field(Self, FieldId::GameTextSkillTypes);
		Runtime.SetAt(SkillTypes, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillPropertieRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillProperties), RowIndex);
		Runtime.SetAt(SkillPropertieRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillPropertieRow, 1, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillRequirementRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillRequirements), RowIndex);
		Runtime.SetAt(SkillRequirementRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillRequirementRow, 1, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillPrerequisiteRow =
			Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillPrerequisites), RowIndex);
		Runtime.SetAt(SkillPrerequisiteRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(SkillPrerequisiteRow, 1, int8_t(Runtime.ReadByte(Source)));
		const GameValue SkillValueRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextSkillValues), RowIndex);
		Runtime.SetAt(SkillValueRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(SkillValueRow, 1, int16_t(Runtime.ReadShort(Source)));
	}
}

void GameTextLogic::ReadStages(Engine& Runtime, GameValue Self, GameValue Source)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RowCount = Runtime.ReadShort(Source);
	Runtime.SetField(Self, FieldId::GameTextStageNames, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageProgress, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageFlags, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageVariants, Runtime.Matrix(Kind::ArrayOfByte, {RowCount, 4}));
	Runtime.SetField(Self, FieldId::GameTextStageEnemies, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageLevels, Runtime.Matrix(Kind::ArrayOfShort, {RowCount, 2}));
	Runtime.SetField(Self, FieldId::GameTextStageExits, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageEntrances, Runtime.Array(Kind::ArrayOfByte, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageLabels, Runtime.Array(Kind::ArrayOfObject, RowCount));
	Runtime.SetField(Self, FieldId::GameTextStageParameters, Runtime.Array(Kind::ArrayOfByte, RowCount));

	for (GameValue RowIndex = RowCount; RowIndex > 0;)
	{
		--RowIndex;
		const GameValue StageNames = Runtime.Field(Self, FieldId::GameTextStageNames);
		Runtime.SetAt(StageNames, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue StageProgress = Runtime.Field(Self, FieldId::GameTextStageProgress);
		Runtime.SetAt(StageProgress, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageFlags = Runtime.Field(Self, FieldId::GameTextStageFlags);
		Runtime.SetAt(StageFlags, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageVariantRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextStageVariants), RowIndex);
		Runtime.SetAt(StageVariantRow, 0, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(StageVariantRow, 1, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(StageVariantRow, 2, int8_t(Runtime.ReadByte(Source)));
		Runtime.SetAt(StageVariantRow, 3, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageEnemies = Runtime.Field(Self, FieldId::GameTextStageEnemies);
		Runtime.SetAt(StageEnemies, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageLevelRow = Runtime.At(Runtime.Field(Self, FieldId::GameTextStageLevels), RowIndex);
		Runtime.SetAt(StageLevelRow, 0, int16_t(Runtime.ReadShort(Source)));
		Runtime.SetAt(StageLevelRow, 1, int16_t(Runtime.ReadShort(Source)));
		const GameValue StageExits = Runtime.Field(Self, FieldId::GameTextStageExits);
		Runtime.SetAt(StageExits, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageEntrances = Runtime.Field(Self, FieldId::GameTextStageEntrances);
		Runtime.SetAt(StageEntrances, RowIndex, int8_t(Runtime.ReadByte(Source)));
		const GameValue StageLabels = Runtime.Field(Self, FieldId::GameTextStageLabels);
		Runtime.SetAt(StageLabels, RowIndex, Runtime.ReadModifiedUtf(Source));
		const GameValue StageParameters = Runtime.Field(Self, FieldId::GameTextStageParameters);
		Runtime.SetAt(StageParameters, RowIndex, int8_t(Runtime.ReadByte(Source)));
	}
}

void PortraitDialogueLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex) >= 0)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventValues);

		if (Runtime.At(Instance, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)) >= 0)
		{
			const GameValue Instance2 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventValues);
			Runtime.SetField(Self,
				FieldId::PortraitDialogueResponseIndex,
				Runtime.At(Instance2, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)));
			const GameValue Instance3 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds);

			if (Runtime.At(Instance3, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)) >= 0)
			{
				const GameValue ConfirmationText = Runtime.Static(Kind::GameText, Shared::GameTextConfirmationText);
				const GameValue Instance4 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds);
				DialoguePanelLogic::SetMessage(Runtime,
					Self,
					Runtime.At(ConfirmationText,
						Runtime.At(Instance4, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex))));
				const GameValue Instance5 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds);
				DialoguePanelLogic::SetPortrait(
					Runtime, Self, Runtime.At(Instance5, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)));
			}
			else
			{
				const GameValue ConfirmationText = Runtime.Static(Kind::GameText, Shared::GameTextConfirmationText);
				const GameValue ClassOptions = Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassOptions);
				DialoguePanelLogic::SetMessage(Runtime,
					Self,
					Runtime.At(ConfirmationText,
						Runtime.At(ClassOptions,
							HeroStatsLogic::GetClassIndex(Runtime, SaveGameLogic::CurrentHero(Runtime)))));
				const GameValue Instance4 = Runtime.Field(
					Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds);
				DialoguePanelLogic::SetPortrait(
					Runtime, Self, Runtime.At(Instance4, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)));
			}

			const GameValue Instance6 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventText);
			DialoguePanelLogic::SetDialogue(
				Runtime, Self, Runtime.At(Instance6, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)));
			const GameValue Instance7 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventTimers);
			DialoguePanelLogic::SetResponse(
				Runtime, Self, Runtime.At(Instance7, Runtime.Field(Self, FieldId::PortraitDialogueResponseIndex)));
			return;
		}
	}

	Behavior::PanelClose(Runtime, Self);
	Behavior::PortraitDialogueFinishDialogue(Runtime, Self);
}

void PortraitDialogueLogic::FinishDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ItemRewardsLogic::GrantRewards(Runtime, SaveGameLogic::ReadItemRewards(Runtime));
}

void PortraitDialogueLogic::InitializePortraitDialogue(Engine& Runtime, GameValue Self, GameValue Index, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InstanceEntry2 = Runtime.At(
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventText), Index);
	const GameValue ConfirmationText = Runtime.Static(Kind::GameText, Shared::GameTextConfirmationText);
	const GameValue InstanceEntry = Runtime.At(ConfirmationText,
		Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds),
			Index));
	DialoguePanelLogic::InitializeDialoguePanel(Runtime,
		Self,
		InstanceEntry2,
		InstanceEntry,
		Code,
		Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEventKinds),
			Index));
	Runtime.SetField(Self, FieldId::PortraitDialogueResponseIndex, Index);
}

void SceneDialogueLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);

	if (Runtime.Field(Self, FieldId::SceneDialogueDialogueIndex) < 0)
	{
		return;
	}

	const GameValue Labels = Runtime.Static(Kind::TownActions, Shared::TownActionsLabels);

	if (Runtime.Length(Runtime.At(Labels, Runtime.Field(Self, FieldId::SceneDialogueDialogueIndex))) > 1)
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue TownActions = Runtime.New(Kind::TownActions);
		TownActionsLogic::InitializeTownActions(
			Runtime, TownActions, int8_t(Runtime.Field(Self, FieldId::SceneDialogueDialogueIndex)));
		static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, TownActions));
		return;
	}

	const GameValue Labels2 = Runtime.Static(Kind::TownActions, Shared::TownActionsLabels);
	TownActionsLogic::OpenService(
		Runtime, Runtime.At(Runtime.At(Labels2, Runtime.Field(Self, FieldId::SceneDialogueDialogueIndex)), 0));
}

void SceneDialogueLogic::InitializeSceneDialogue(
	Engine& Runtime, GameValue Self, GameValue DialogueIndex, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text = GameTextLogic::LookupText(Runtime, Index);
	DialoguePanelLogic::InitializeDialoguePanel(Runtime,
		Self,
		Text,
		Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextConfirmationText), Index),
		0,
		Index);
	Runtime.SetField(Self, FieldId::SceneDialogueDialogueIndex, DialogueIndex);
}

void StoryDataLogic::InitializeStoryData(
	Engine& Runtime, GameValue Self, GameValue InputText, GameValue DataInputStream)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::StoryDataResourceName, Runtime.ReadModifiedUtf(DataInputStream));
	Runtime.SetField(Self, FieldId::StoryDataScriptName, Runtime.ReadModifiedUtf(DataInputStream));
	Runtime.SetField(Self, FieldId::StoryDataEntryCount, Runtime.ReadShort(DataInputStream));
	Runtime.SetField(Self,
		FieldId::StoryDataEventTimes,
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)));
	Runtime.SetField(Self,
		FieldId::StoryDataSpeakerIds,
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)));
	Runtime.SetField(Self,
		FieldId::StoryDataPortraitIds,
		Runtime.Array(Kind::ArrayOfShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)));

	for (GameValue Index = 0; Index < Runtime.Field(Self, FieldId::StoryDataEntryCount); Index = IntMath::Add(Index, 1))
	{
		const GameValue EventTimes = Runtime.Field(Self, FieldId::StoryDataEventTimes);
		Runtime.SetAt(EventTimes, Index, int16_t(Runtime.ReadShort(DataInputStream)));
		const GameValue SpeakerIds = Runtime.Field(Self, FieldId::StoryDataSpeakerIds);
		Runtime.SetAt(SpeakerIds, Index, int16_t(Runtime.ReadShort(DataInputStream)));
		const GameValue PortraitIds = Runtime.Field(Self, FieldId::StoryDataPortraitIds);
		Runtime.SetAt(PortraitIds, Index, int16_t(Runtime.ReadShort(DataInputStream)));
	}

	const GameValue DecodedShort = Runtime.ReadShort(DataInputStream);
	Runtime.SetField(Self, FieldId::StoryDataLines, Runtime.Array(Kind::ArrayOfObject, DecodedShort));
	Runtime.SetField(Self, FieldId::StoryDataEnabledEvents, Runtime.Array(Kind::ArrayOfBool, DecodedShort));
	Runtime.SetField(Self,
		FieldId::StoryDataEventCoordinates,
		Runtime.Matrix(Kind::ArrayOfShort, {DecodedShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)}));
	Runtime.SetField(Self,
		FieldId::StoryDataEventValues,
		Runtime.Matrix(Kind::ArrayOfShort, {DecodedShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)}));
	Runtime.SetField(Self,
		FieldId::StoryDataEventTypes,
		Runtime.Matrix(Kind::ArrayOfByte, {DecodedShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)}));
	Runtime.SetField(Self,
		FieldId::StoryDataEventFlags,
		Runtime.Matrix(Kind::ArrayOfByte, {DecodedShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)}));
	Runtime.SetField(Self,
		FieldId::StoryDataEventParameters,
		Runtime.Matrix(Kind::ArrayOfByte, {DecodedShort, Runtime.Field(Self, FieldId::StoryDataEntryCount)}));

	for (GameValue Index2 = 0; Index2 < DecodedShort; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Lines = Runtime.Field(Self, FieldId::StoryDataLines);
		Runtime.SetAt(Lines, Index2, Runtime.ReadModifiedUtf(DataInputStream));
		const GameValue EnabledEvents = Runtime.Field(Self, FieldId::StoryDataEnabledEvents);
		Runtime.SetAt(EnabledEvents, Index2, int8_t(Runtime.ReadBoolean(DataInputStream)));

		for (GameValue Index3 = 0; Index3 < Runtime.Field(Self, FieldId::StoryDataEntryCount);
			Index3 = IntMath::Add(Index3, 1))
		{
			const GameValue EventCoordinateEntry =
				Runtime.At(Runtime.Field(Self, FieldId::StoryDataEventCoordinates), Index2);
			Runtime.SetAt(EventCoordinateEntry, Index3, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue EventValueEntry = Runtime.At(Runtime.Field(Self, FieldId::StoryDataEventValues), Index2);
			Runtime.SetAt(EventValueEntry, Index3, int16_t(Runtime.ReadShort(DataInputStream)));
			const GameValue EventTypeEntry = Runtime.At(Runtime.Field(Self, FieldId::StoryDataEventTypes), Index2);
			Runtime.SetAt(EventTypeEntry, Index3, int8_t(Runtime.ReadByte(DataInputStream)));
			const GameValue EventFlagEntry = Runtime.At(Runtime.Field(Self, FieldId::StoryDataEventFlags), Index2);
			Runtime.SetAt(EventFlagEntry, Index3, int8_t(Runtime.ReadByte(DataInputStream)));
			const GameValue EventParameterEntry =
				Runtime.At(Runtime.Field(Self, FieldId::StoryDataEventParameters), Index2);
			Runtime.SetAt(EventParameterEntry, Index3, int8_t(Runtime.ReadByte(DataInputStream)));
		}
	}
}

void StoryDialogueLogic::Cancel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StorySceneLogic::AdvanceStoryEvent(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene));
}

void StoryDialogueLogic::FinishDialogue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DialogueIndex =
		StorySceneLogic::GetDialogueIndex(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene));

	if (DialogueIndex >=
		StorySceneLogic::GetDialogueStep(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene)))
	{
		StorySceneLogic::AdvanceStoryEvent(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene));
		return;
	}

	static_cast<void>(
		StorySceneLogic::ClearDialogueMode(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene), 0));
	StorySceneLogic::StartStoryEvent(Runtime, Runtime.Field(Self, FieldId::StoryDialogueStoryScene));
}

void StoryDialogueLogic::InitializeStoryDialogue(
	Engine& Runtime, GameValue Self, GameValue StoryScene, GameValue StoryDialogueIndex, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PortraitDialogueLogic::InitializePortraitDialogue(Runtime, Self, StoryDialogueIndex, Code);
	Runtime.SetField(Self, FieldId::StoryDialogueStoryScene, StoryScene);
}

void StoryGroupLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorGroupAo =
		CombatLogic::CurrentActorGroup(Runtime, Runtime.Field(Self, FieldId::StoryGroupCombat));

	for (GameValue SizeVectorAIndex = 0; SizeVectorAIndex < ActorGroupLogic::ObjectCount(Runtime, ActorGroupAo);
		SizeVectorAIndex = IntMath::Add(SizeVectorAIndex, 1))
	{
		if (Runtime.Is(ActorGroupLogic::ObjectAt(Runtime, ActorGroupAo, SizeVectorAIndex), Kind::BattleObject) != 0)
		{
			const GameValue ElementAtVectorA = ActorGroupLogic::ObjectAt(Runtime, ActorGroupAo, SizeVectorAIndex);
			Runtime.Check(ElementAtVectorA, Kind::BattleObject);
			Behavior::BattleObjectDraw4(Runtime, ElementAtVectorA, Context, RangeMath);
		}
		else
		{
			if (Runtime.Is(ActorGroupLogic::ObjectAt(Runtime, ActorGroupAo, SizeVectorAIndex), Kind::ItemPickup) != 0)
			{
				static_cast<void>(ActorGroupLogic::ObjectAt(Runtime, ActorGroupAo, SizeVectorAIndex));
			}
		}
	}

	ActorGroupLogic::Draw(Runtime, Self, Context, RangeMath);
}

void StoryGroupLogic::InitializeStoryGroup(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActorGroupLogic::InitializeActorGroup(Runtime, Self);
	Runtime.SetField(Self, FieldId::StoryGroupCombat, Combat);
}

void StoryObjectLogic::Activate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::StoryObjectActive, 0);
	Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 0);
}

void StoryObjectLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context, GameValue RangeMath)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::StoryObjectEventType) == 0)
	{
		return;
	}

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue AdjustedX = IntMath::Subtract(IntMath::Subtract(X, RangeMathLogic::GetX(Runtime, RangeMath)), 14);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);
	const GameValue AdjustedY = IntMath::Subtract(IntMath::Subtract(Y, RangeMathLogic::GetY(Runtime, RangeMath)), 6);
	DrawingContextLogic::FillArc(Runtime,
		Context,
		AdjustedX,
		AdjustedY,
		LayoutRules::StoryObjectDrawFillArcWidth,
		LayoutRules::StoryObjectDrawFillArcHeight,
		0,
		360);
	WorldObjectLogic::Draw(Runtime, Self, Context, RangeMath);
}

void StoryObjectLogic::InitializeStoryObject(Engine& Runtime, GameValue Self, GameValue StoryScene, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LineEntry =
		Runtime.At(Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataLines), Index);
	const GameValue EventCoordinateEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataEventCoordinates), Index),
		0);
	AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
		Self,
		LineEntry,
		EventCoordinateEntry,
		0,
		Runtime.At(
			Runtime.At(
				Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataEventValues), Index),
			0));
	Runtime.SetField(Self, FieldId::StoryObjectStoryScene, StoryScene);
	Runtime.SetField(Self, FieldId::StoryObjectEventIndex, Index);
	AnimatedObjectLogic::StartAction(Runtime,
		Self,
		Runtime.At(
			Runtime.At(
				Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataEventTypes), Index),
			0));
	Behavior::AnimatedObjectSetFacing(Runtime,
		Self,
		Runtime.At(
			Runtime.At(
				Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataEventFlags), Index),
			0));
	Runtime.SetField(Self,
		FieldId::StoryObjectEventType,
		Runtime.At(
			Runtime.At(Runtime.Field(StorySceneLogic::GetStory(Runtime, StoryScene), FieldId::StoryDataEventParameters),
				Index),
			0));
}

bool StoryObjectLogic::IsActive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::StoryObjectActive);
}

void StoryObjectLogic::LoadEvent(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StoryScene =
		Runtime.Field(StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
			FieldId::StoryDataEventCoordinates);
	const GameValue EventIndexEntry =
		Runtime.At(Runtime.At(StoryScene, Runtime.Field(Self, FieldId::StoryObjectEventIndex)), Index);
	const GameValue StoryScene2 =
		Runtime.Field(StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
			FieldId::StoryDataEventValues);
	const GameValue EventIndexEntry2 =
		Runtime.At(Runtime.At(StoryScene2, Runtime.Field(Self, FieldId::StoryObjectEventIndex)), Index);
	const GameValue StoryScene3 =
		Runtime.Field(StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
			FieldId::StoryDataEventTypes);
	const GameValue EventIndexEntry3 =
		Runtime.At(Runtime.At(StoryScene3, Runtime.Field(Self, FieldId::StoryObjectEventIndex)), Index);
	const GameValue StoryScene4 =
		Runtime.Field(StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
			FieldId::StoryDataEventFlags);
	const GameValue EventIndexEntry4 =
		Runtime.At(Runtime.At(StoryScene4, Runtime.Field(Self, FieldId::StoryObjectEventIndex)), Index);
	const GameValue StoryScene5 =
		Runtime.Field(StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
			FieldId::StoryDataEventParameters);
	const GameValue EventIndexEntry5 =
		Runtime.At(Runtime.At(StoryScene5, Runtime.Field(Self, FieldId::StoryObjectEventIndex)), Index);

	const GameValue X = WorldObjectLogic::GetX2(Runtime, Self);
	const GameValue Y = WorldObjectLogic::GetY2(Runtime, Self);

	switch (int(Runtime.Field(Self, FieldId::StoryObjectTriggerType)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::StoryObjectEventType) != EventIndexEntry5)
			{
				const GameValue StoryScene6 = Runtime.Field(
					StorySceneLogic::GetStory(Runtime, Runtime.Field(Self, FieldId::StoryObjectStoryScene)),
					FieldId::StoryDataEnabledEvents);

				if (Runtime.At(StoryScene6, Runtime.Field(Self, FieldId::StoryObjectEventIndex)) != 0)
				{
					const GameValue StorySceneA = Runtime.Field(Self, FieldId::StoryObjectStoryScene);
					const GameValue ShadowCurse = Runtime.New(Kind::ShadowCurse);
					const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
					const GameValue VerticalOffset2 = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
					ShadowCurseLogic::InitializeShadowCurse(Runtime,
						ShadowCurse,
						X2,
						VerticalOffset2,
						IntMath::Add(WorldObjectLogic::GetY2(Runtime, Self), 1));
					StorySceneLogic::AddObject(Runtime, StorySceneA, ShadowCurse);
				}
			}

			Runtime.SetField(Self, FieldId::StoryObjectEventType, EventIndexEntry5);
			Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 1);
			return;
		}
		case 1:
		{
			if (Runtime.Length(Runtime.Field(
					AnimatedObjectLogic::GetSprite(Runtime, Self), FieldId::SpriteResourceActionFrames)) <= 1)
			{
				Behavior::WorldObjectSetPosition(Runtime, Self, EventIndexEntry, 0, EventIndexEntry2);
				Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 2);
				return;
			}

			if (X == EventIndexEntry && Y == EventIndexEntry2)
			{
				Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 2);
				AnimatedObjectLogic::StartAction(Runtime, Self, 0);
				return;
			}

			if (AnimatedObjectLogic::GetAction(Runtime, Self) == 0)
			{
				AnimatedObjectLogic::StartAction(Runtime, Self, 1);
			}

			if (X != EventIndexEntry)
			{
				if (X > EventIndexEntry)
				{
					const GameValue LargerOperand = std::max<GameValue>(EventIndexEntry, IntMath::Subtract(X, 4));
					const GameValue VerticalOffset2 = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
					Behavior::WorldObjectSetPosition(
						Runtime, Self, LargerOperand, VerticalOffset2, WorldObjectLogic::GetY2(Runtime, Self));
					Behavior::AnimatedObjectSetFacing(Runtime, Self, 2);
				}
				else
				{
					const GameValue MathMin = std::min<GameValue>(EventIndexEntry, IntMath::Add(X, 4));
					const GameValue VerticalOffset2 = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
					Behavior::WorldObjectSetPosition(
						Runtime, Self, MathMin, VerticalOffset2, WorldObjectLogic::GetY2(Runtime, Self));
					Behavior::AnimatedObjectSetFacing(Runtime, Self, 0);
				}
			}

			if (Y == EventIndexEntry2)
			{
				return;
			}

			if (Y <= EventIndexEntry2)
			{
				const GameValue X2 = WorldObjectLogic::GetX2(Runtime, Self);
				const GameValue VerticalOffset2 = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
				Behavior::WorldObjectSetPosition(
					Runtime, Self, X2, VerticalOffset2, std::min<GameValue>(EventIndexEntry2, IntMath::Add(Y, 2)));
				return;
			}

			const GameValue X3 = WorldObjectLogic::GetX2(Runtime, Self);
			const GameValue VerticalOffset = WorldObjectLogic::GetVerticalOffset(Runtime, Self);
			Behavior::WorldObjectSetPosition(
				Runtime, Self, X3, VerticalOffset, std::max<GameValue>(EventIndexEntry2, IntMath::Subtract(Y, 2)));
			return;
		}
		case 2:
		{
			Behavior::AnimatedObjectSetFacing(Runtime, Self, EventIndexEntry4);
			Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 3);
			return;
		}
		case 3:
		{
			if (EventIndexEntry3 < 2)
			{
				Runtime.SetField(Self, FieldId::StoryObjectActive, 1);
				return;
			}

			Runtime.SetField(Self, FieldId::StoryObjectTriggerType, 4);
			AnimatedObjectLogic::StartAction(Runtime, Self, EventIndexEntry3);
			return;
		}
		default:
		{
			return;
		}
	}
}

void StoryObjectLogic::OnActionFinished(Engine& Runtime, GameValue Self, GameValue Action)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ActionId = int(Action);

	if (ActionId == 0 || ActionId == 1)
	{
		AnimatedObjectLogic::SetFrame(Runtime, Self, 0);
		return;
	}
	else
	{
		if (Runtime.Field(Self, FieldId::StoryObjectTriggerType) != 4)
		{
			return;
		}

		AnimatedObjectLogic::StartAction(Runtime, Self, 0);
		Runtime.SetField(Self, FieldId::StoryObjectActive, 1);
		return;
	}
}
