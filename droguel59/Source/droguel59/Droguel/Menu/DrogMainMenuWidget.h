// Title screen: Continue / New Game / Load Game / Settings / Credits / Quit.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DrogMainMenuWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;
class UWidget;
class UWidgetSwitcher;
class UTexture2D;
class UDrogOptionSelector;
class UDrogSaveSlotEntry;
class UDroguelGameInstance;

UCLASS(Blueprintable)
class DROGUEL59_API UDrogMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Full-screen image behind the menu. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	TSoftObjectPtr<UTexture2D> BackgroundTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	FText GameTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	FText Tagline;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu", meta = (MultiLine = true))
	FText CreditsBody;

	UDrogMainMenuWidget(const FObjectInitializer& ObjectInitializer);

	/** Gives keyboard/gamepad focus to the first usable button on the current screen. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void FocusDefaultWidget();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	enum class EScreen : uint8 { Main, Slots, Settings, Credits };
	enum class ESlotMode : uint8 { NewGame, LoadGame };

	// --- construction ---
	void BuildLayout();
	UWidget* BuildMainScreen();
	UWidget* BuildSlotsScreen();
	UWidget* BuildSettingsScreen();
	UWidget* BuildCreditsScreen();
	UWidget* BuildConfirmDialog();
	UWidget* BuildScreenHeader(const FText& Title, UTextBlock** OutTitle = nullptr, UTextBlock** OutSubtitle = nullptr);
	UButton* AddMainButton(UVerticalBox* Box, const FText& Text);

	// --- navigation ---
	void ShowScreen(EScreen Screen);
	void HandleBack();
	void RefreshMainButtons();
	UDroguelGameInstance* GetDrogGameInstance() const;

	// --- main screen ---
	UFUNCTION() void OnContinueClicked();
	UFUNCTION() void OnNewGameClicked();
	UFUNCTION() void OnLoadGameClicked();
	UFUNCTION() void OnSettingsClicked();
	UFUNCTION() void OnCreditsClicked();
	UFUNCTION() void OnQuitClicked();
	UFUNCTION() void OnBackClicked();

	// --- save slots ---
	void OpenSlots(ESlotMode Mode);
	void RefreshSlots();
	void OnSlotSelected(int32 SlotIndex);
	void OnSlotDeleteRequested(int32 SlotIndex);
	void PrepareForGameplay();

	// --- settings ---
	void LoadSettingsIntoControls();
	UFUNCTION() void OnApplySettingsClicked();
	UFUNCTION() void OnResetSettingsClicked();

	// --- confirm dialog ---
	void ShowConfirm(const FText& Message, const FText& ConfirmLabel, TFunction<void()> OnConfirm);
	void HideConfirm();
	UFUNCTION() void OnConfirmYesClicked();
	UFUNCTION() void OnConfirmNoClicked();

	// --- widgets ---
	UPROPERTY() TObjectPtr<UWidgetSwitcher> ScreenSwitcher;

	UPROPERTY() TObjectPtr<UButton> ContinueButton;
	UPROPERTY() TObjectPtr<UButton> NewGameButton;
	UPROPERTY() TObjectPtr<UButton> LoadGameButton;

	UPROPERTY() TObjectPtr<UTextBlock> SlotsTitle;
	UPROPERTY() TObjectPtr<UTextBlock> SlotsSubtitle;
	UPROPERTY() TArray<TObjectPtr<UDrogSaveSlotEntry>> SlotEntries;
	UPROPERTY() TObjectPtr<UButton> SlotsBackButton;

	UPROPERTY() TObjectPtr<UDrogOptionSelector> WindowModeOption;
	UPROPERTY() TObjectPtr<UDrogOptionSelector> ResolutionOption;
	UPROPERTY() TObjectPtr<UDrogOptionSelector> VSyncOption;
	UPROPERTY() TObjectPtr<UDrogOptionSelector> FrameRateOption;
	UPROPERTY() TObjectPtr<UDrogOptionSelector> QualityOption;
	UPROPERTY() TObjectPtr<UDrogOptionSelector> VolumeOption;
	UPROPERTY() TObjectPtr<UTextBlock> SettingsStatusText;

	UPROPERTY() TObjectPtr<UButton> CreditsBackButton;

	UPROPERTY() TObjectPtr<UWidget> ConfirmDialog;
	UPROPERTY() TObjectPtr<UTextBlock> ConfirmMessage;
	UPROPERTY() TObjectPtr<UTextBlock> ConfirmYesLabel;
	UPROPERTY() TObjectPtr<UButton> ConfirmNoButton;

	// --- state ---
	EScreen CurrentScreen = EScreen::Main;
	ESlotMode SlotMode = ESlotMode::NewGame;
	TFunction<void()> PendingConfirm;

	TArray<FIntPoint> ResolutionValues;
	TArray<float> FrameRateValues;
	TArray<int32> QualityValues;   // -1 = keep custom scalability
	TArray<float> VolumeValues;
};
