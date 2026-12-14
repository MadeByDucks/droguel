// Shared building blocks for the Droguel front-end menus.
// Everything is constructed in C++ (no designer asset required), but each class is Blueprintable
// so a designer can subclass it later.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateTypes.h"
#include "DrogMenuWidgets.generated.h"

class UButton;
class UTextBlock;
class UWidgetTree;
class UDroguelSaveGame;

/** Colors, fonts and widget factories shared by all menu screens. */
namespace DrogMenuStyle
{
	FLinearColor Accent();
	FLinearColor TextPrimary();
	FLinearColor TextMuted();
	FLinearColor PanelBackground();

	FSlateFontInfo Font(int32 Size, FName Typeface = TEXT("Regular"), int32 LetterSpacing = 0);

	/** Large, borderless list button used on the title screen. */
	FButtonStyle MenuButtonStyle();

	/** Smaller outlined button (Apply, Back, arrows, dialogs). */
	FButtonStyle SecondaryButtonStyle();

	UTextBlock* MakeText(UWidgetTree* Tree, const FText& Text, int32 Size, const FLinearColor& Color,
		FName Typeface = TEXT("Regular"), int32 LetterSpacing = 0);

	/** Button containing a single text label. OutLabel receives the label so callers can change it later. */
	UButton* MakeTextButton(UWidgetTree* Tree, const FText& Text, int32 FontSize, const FButtonStyle& Style,
		const FMargin& Padding, EHorizontalAlignment TextAlign, UTextBlock** OutLabel = nullptr);
}

DECLARE_DELEGATE_OneParam(FDrogOnOptionChanged, int32 /*NewIndex*/);

/** A "Label   <  Value  >" settings row. */
UCLASS(Blueprintable)
class DROGUEL59_API UDrogOptionSelector : public UUserWidget
{
	GENERATED_BODY()

public:
	void Setup(const FText& InLabel, const TArray<FText>& InOptions, int32 InSelectedIndex);
	void SetSelectedIndex(int32 NewIndex);
	int32 GetSelectedIndex() const { return SelectedIndex; }

	/** Fired when the user changes the value with the arrow buttons. */
	FDrogOnOptionChanged OnChanged;

	UButton* GetFocusTarget() const;

protected:
	virtual void NativeOnInitialized() override;

private:
	UFUNCTION() void HandlePrev();
	UFUNCTION() void HandleNext();
	void Step(int32 Delta);
	void Refresh();

	UPROPERTY() TObjectPtr<UTextBlock> LabelText;
	UPROPERTY() TObjectPtr<UTextBlock> ValueText;
	UPROPERTY() TObjectPtr<UButton> PrevButton;
	UPROPERTY() TObjectPtr<UButton> NextButton;

	TArray<FText> Options;
	int32 SelectedIndex = 0;
};

DECLARE_DELEGATE_OneParam(FDrogOnSlotEvent, int32 /*SlotIndex*/);

/** One row in the New Game / Load Game slot list. */
UCLASS(Blueprintable)
class DROGUEL59_API UDrogSaveSlotEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Save may be null for an empty slot. */
	void Setup(int32 InSlotIndex, const UDroguelSaveGame* Save, bool bSelectable);

	FDrogOnSlotEvent OnSelected;
	FDrogOnSlotEvent OnDeleteRequested;

	UButton* GetFocusTarget() const;

	static FText FormatSaveDetails(const UDroguelSaveGame* Save);

protected:
	virtual void NativeOnInitialized() override;

private:
	UFUNCTION() void HandleSelect();
	UFUNCTION() void HandleDelete();

	UPROPERTY() TObjectPtr<UButton> SelectButton;
	UPROPERTY() TObjectPtr<UButton> DeleteButton;
	UPROPERTY() TObjectPtr<UTextBlock> TitleText;
	UPROPERTY() TObjectPtr<UTextBlock> DetailText;

	int32 SlotIndex = INDEX_NONE;
};
