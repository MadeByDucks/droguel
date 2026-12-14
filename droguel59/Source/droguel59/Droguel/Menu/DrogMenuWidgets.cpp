#include "DrogMenuWidgets.h"

#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Button.h"
#include "Components/ButtonSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "DroguelSaveGame.h"
#include "Styling/CoreStyle.h"

#define LOCTEXT_NAMESPACE "DrogMenu"

///////////////////////////////////////////////////////////////////////////////
// Style
///////////////////////////////////////////////////////////////////////////////

namespace DrogMenuStyle
{
	FLinearColor Accent()          { return FLinearColor(0.95f, 0.62f, 0.20f, 1.0f); }
	FLinearColor TextPrimary()     { return FLinearColor(0.94f, 0.93f, 0.90f, 1.0f); }
	FLinearColor TextMuted()       { return FLinearColor(0.62f, 0.62f, 0.66f, 1.0f); }
	FLinearColor PanelBackground() { return FLinearColor(0.015f, 0.017f, 0.025f, 0.86f); }

	FSlateFontInfo Font(int32 Size, FName Typeface, int32 LetterSpacing)
	{
		FSlateFontInfo Info = FCoreStyle::GetDefaultFontStyle(Typeface, Size);
		Info.LetterSpacing = LetterSpacing;
		return Info;
	}

	FButtonStyle MenuButtonStyle()
	{
		FLinearColor Hover = Accent();   Hover.A = 0.22f;
		FLinearColor Press = Accent();   Press.A = 0.40f;

		FButtonStyle Style;
		Style.SetNormal(FSlateNoResource());
		Style.SetHovered(FSlateRoundedBoxBrush(Hover, 4.0f));
		Style.SetPressed(FSlateRoundedBoxBrush(Press, 4.0f));
		Style.SetDisabled(FSlateNoResource());
		Style.SetNormalPadding(FMargin(0));
		Style.SetPressedPadding(FMargin(0));
		return Style;
	}

	FButtonStyle SecondaryButtonStyle()
	{
		FLinearColor Hover = Accent();   Hover.A = 0.28f;
		FLinearColor Press = Accent();   Press.A = 0.45f;

		FButtonStyle Style;
		Style.SetNormal(FSlateRoundedBoxBrush(FLinearColor(1, 1, 1, 0.06f), 4.0f, FLinearColor(1, 1, 1, 0.18f), 1.0f));
		Style.SetHovered(FSlateRoundedBoxBrush(Hover, 4.0f, Accent(), 1.0f));
		Style.SetPressed(FSlateRoundedBoxBrush(Press, 4.0f, Accent(), 1.0f));
		Style.SetDisabled(FSlateRoundedBoxBrush(FLinearColor(1, 1, 1, 0.02f), 4.0f, FLinearColor(1, 1, 1, 0.06f), 1.0f));
		Style.SetNormalPadding(FMargin(0));
		Style.SetPressedPadding(FMargin(0));
		return Style;
	}

	UTextBlock* MakeText(UWidgetTree* Tree, const FText& Text, int32 Size, const FLinearColor& Color, FName Typeface, int32 LetterSpacing)
	{
		UTextBlock* Block = Tree->ConstructWidget<UTextBlock>();
		Block->SetText(Text);
		Block->SetFont(Font(Size, Typeface, LetterSpacing));
		Block->SetColorAndOpacity(FSlateColor(Color));
		return Block;
	}

	UButton* MakeTextButton(UWidgetTree* Tree, const FText& Text, int32 FontSize, const FButtonStyle& Style,
		const FMargin& Padding, EHorizontalAlignment TextAlign, UTextBlock** OutLabel)
	{
		UButton* Button = Tree->ConstructWidget<UButton>();
		Button->SetStyle(Style);

		UTextBlock* Label = MakeText(Tree, Text, FontSize, TextPrimary(), TEXT("Regular"), 80);
		if (UButtonSlot* ButtonSlot = Cast<UButtonSlot>(Button->AddChild(Label)))
		{
			ButtonSlot->SetPadding(Padding);
			ButtonSlot->SetHorizontalAlignment(TextAlign);
			ButtonSlot->SetVerticalAlignment(VAlign_Center);
		}
		if (OutLabel)
		{
			*OutLabel = Label;
		}
		return Button;
	}
}

///////////////////////////////////////////////////////////////////////////////
// UDrogOptionSelector
///////////////////////////////////////////////////////////////////////////////

void UDrogOptionSelector::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget)
		return; // a Blueprint subclass supplied its own layout

	using namespace DrogMenuStyle;

	UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
	WidgetTree->RootWidget = Row;

	LabelText = MakeText(WidgetTree, FText::GetEmpty(), 18, TextPrimary());
	if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(LabelText))
	{
		S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		S->SetVerticalAlignment(VAlign_Center);
	}

	const FMargin ArrowPadding(14, 6);
	PrevButton = MakeTextButton(WidgetTree, LOCTEXT("Prev", "<"), 18, SecondaryButtonStyle(), ArrowPadding, HAlign_Center);
	PrevButton->OnClicked.AddDynamic(this, &UDrogOptionSelector::HandlePrev);
	Row->AddChildToHorizontalBox(PrevButton)->SetVerticalAlignment(VAlign_Center);

	USizeBox* ValueBox = WidgetTree->ConstructWidget<USizeBox>();
	ValueBox->SetWidthOverride(210.0f);
	ValueText = MakeText(WidgetTree, FText::GetEmpty(), 18, Accent());
	ValueText->SetJustification(ETextJustify::Center);
	ValueBox->AddChild(ValueText);
	if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(ValueBox))
	{
		S->SetVerticalAlignment(VAlign_Center);
	}

	NextButton = MakeTextButton(WidgetTree, LOCTEXT("Next", ">"), 18, SecondaryButtonStyle(), ArrowPadding, HAlign_Center);
	NextButton->OnClicked.AddDynamic(this, &UDrogOptionSelector::HandleNext);
	Row->AddChildToHorizontalBox(NextButton)->SetVerticalAlignment(VAlign_Center);
}

void UDrogOptionSelector::Setup(const FText& InLabel, const TArray<FText>& InOptions, int32 InSelectedIndex)
{
	Options = InOptions;
	if (LabelText)
		LabelText->SetText(InLabel);
	SetSelectedIndex(InSelectedIndex);
}

void UDrogOptionSelector::SetSelectedIndex(int32 NewIndex)
{
	SelectedIndex = Options.Num() > 0 ? FMath::Clamp(NewIndex, 0, Options.Num() - 1) : 0;
	Refresh();
}

UButton* UDrogOptionSelector::GetFocusTarget() const
{
	return NextButton;
}

void UDrogOptionSelector::HandlePrev() { Step(-1); }
void UDrogOptionSelector::HandleNext() { Step(+1); }

void UDrogOptionSelector::Step(int32 Delta)
{
	const int32 Old = SelectedIndex;
	SetSelectedIndex(SelectedIndex + Delta);
	if (SelectedIndex != Old)
		OnChanged.ExecuteIfBound(SelectedIndex);
}

void UDrogOptionSelector::Refresh()
{
	if (ValueText)
		ValueText->SetText(Options.IsValidIndex(SelectedIndex) ? Options[SelectedIndex] : FText::GetEmpty());
	if (PrevButton)
		PrevButton->SetIsEnabled(SelectedIndex > 0);
	if (NextButton)
		NextButton->SetIsEnabled(SelectedIndex < Options.Num() - 1);
}

///////////////////////////////////////////////////////////////////////////////
// UDrogSaveSlotEntry
///////////////////////////////////////////////////////////////////////////////

void UDrogSaveSlotEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	using namespace DrogMenuStyle;

	UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
	WidgetTree->RootWidget = Row;

	// Main (select) button: slot title + details.
	SelectButton = WidgetTree->ConstructWidget<UButton>();
	SelectButton->SetStyle(SecondaryButtonStyle());
	SelectButton->OnClicked.AddDynamic(this, &UDrogSaveSlotEntry::HandleSelect);

	UVerticalBox* TextColumn = WidgetTree->ConstructWidget<UVerticalBox>();
	TitleText = MakeText(WidgetTree, FText::GetEmpty(), 20, TextPrimary(), TEXT("Bold"), 60);
	DetailText = MakeText(WidgetTree, FText::GetEmpty(), 14, TextMuted());
	TextColumn->AddChildToVerticalBox(TitleText);
	TextColumn->AddChildToVerticalBox(DetailText)->SetPadding(FMargin(0, 4, 0, 0));

	if (UButtonSlot* S = Cast<UButtonSlot>(SelectButton->AddChild(TextColumn)))
	{
		S->SetPadding(FMargin(20, 14));
		S->SetHorizontalAlignment(HAlign_Left);
	}
	if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(SelectButton))
	{
		S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	// Delete button.
	DeleteButton = MakeTextButton(WidgetTree, LOCTEXT("DeleteSlot", "DELETE"), 14, SecondaryButtonStyle(), FMargin(16, 0), HAlign_Center);
	DeleteButton->OnClicked.AddDynamic(this, &UDrogSaveSlotEntry::HandleDelete);
	if (UHorizontalBoxSlot* S = Row->AddChildToHorizontalBox(DeleteButton))
	{
		S->SetPadding(FMargin(8, 0, 0, 0));
		S->SetVerticalAlignment(VAlign_Fill);
	}
}

void UDrogSaveSlotEntry::Setup(int32 InSlotIndex, const UDroguelSaveGame* Save, bool bSelectable)
{
	SlotIndex = InSlotIndex;

	if (TitleText)
	{
		TitleText->SetText(FText::Format(LOCTEXT("SlotTitle", "SLOT {0}"), FText::AsNumber(SlotIndex + 1)));
		TitleText->SetColorAndOpacity(FSlateColor(Save ? DrogMenuStyle::TextPrimary() : DrogMenuStyle::TextMuted()));
	}
	if (DetailText)
	{
		DetailText->SetText(Save ? FormatSaveDetails(Save) : LOCTEXT("EmptySlot", "Empty"));
	}
	if (SelectButton)
	{
		SelectButton->SetIsEnabled(bSelectable);
	}
	if (DeleteButton)
	{
		// Hidden (not collapsed) keeps every row the same width.
		DeleteButton->SetVisibility(Save ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

UButton* UDrogSaveSlotEntry::GetFocusTarget() const
{
	return SelectButton;
}

void UDrogSaveSlotEntry::HandleSelect()
{
	OnSelected.ExecuteIfBound(SlotIndex);
}

void UDrogSaveSlotEntry::HandleDelete()
{
	OnDeleteRequested.ExecuteIfBound(SlotIndex);
}

FText UDrogSaveSlotEntry::FormatSaveDetails(const UDroguelSaveGame* Save)
{
	if (!Save)
		return FText::GetEmpty();

	const FText When = Save->SaveTimestamp.GetTicks() > 0
		? FText::AsDateTime(Save->SaveTimestamp, EDateTimeStyle::Medium, EDateTimeStyle::Short) // stored as UTC, shown in local time
		: LOCTEXT("UnknownDate", "unknown date");

	const int32 TotalMinutes = FMath::FloorToInt32(Save->PlayTimeSeconds / 60.0);
	const FText Played = FText::Format(LOCTEXT("PlayTime", "{0}h {1}m"),
		FText::AsNumber(TotalMinutes / 60), FText::AsNumber(TotalMinutes % 60));

	return FText::Format(LOCTEXT("SlotDetails", "Saved {0}   ·   Played {1}"), When, Played);
}

#undef LOCTEXT_NAMESPACE
