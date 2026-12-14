#include "DrogMainMenuWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ScaleBox.h"
#include "Components/SizeBox.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WidgetSwitcher.h"
#include "DrogMenuWidgets.h"
#include "DroguelGameInstance.h"
#include "Engine/Texture2D.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

#define LOCTEXT_NAMESPACE "DrogMenu"

using namespace DrogMenuStyle;

namespace
{
	const EWindowMode::Type WindowModeValues[] = { EWindowMode::Fullscreen, EWindowMode::WindowedFullscreen, EWindowMode::Windowed };

	void AddSpacer(UWidgetTree* Tree, UVerticalBox* Box, float Height)
	{
		USpacer* Spacer = Tree->ConstructWidget<USpacer>();
		Spacer->SetSize(FVector2D(1.0f, Height));
		Box->AddChildToVerticalBox(Spacer);
	}

	void AddFill(UWidgetTree* Tree, UVerticalBox* Box, float Ratio)
	{
		FSlateChildSize Size(ESlateSizeRule::Fill);
		Size.Value = Ratio;
		Box->AddChildToVerticalBox(Tree->ConstructWidget<USpacer>())->SetSize(Size);
	}

	void FillOverlaySlot(UOverlaySlot* OverlaySlot)
	{
		OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
		OverlaySlot->SetVerticalAlignment(VAlign_Fill);
	}

	UButton* MakeSmallButton(UWidgetTree* Tree, const FText& Text, UTextBlock** OutLabel = nullptr)
	{
		return MakeTextButton(Tree, Text, 16, SecondaryButtonStyle(), FMargin(28, 10), HAlign_Center, OutLabel);
	}

	int32 FindClosestIndex(const TArray<float>& Values, float Target)
	{
		int32 Best = 0;
		for (int32 i = 1; i < Values.Num(); ++i)
		{
			if (FMath::Abs(Values[i] - Target) < FMath::Abs(Values[Best] - Target))
				Best = i;
		}
		return Best;
	}
}

UDrogMainMenuWidget::UDrogMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsFocusable(true);

	BackgroundTexture = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(TEXT("/Game/Droguel/UI/IMG_DrogBack.IMG_DrogBack")));
	GameTitle = LOCTEXT("GameTitle", "DROGUEL");
	Tagline = LOCTEXT("Tagline", "A PROCEDURAL DUNGEON CRAWLER");
	CreditsBody = LOCTEXT("CreditsBody",
		"DROGUEL\n\n"
		"Design & Programming\nThe Droguel Team\n\n"
		"Built with Unreal Engine 5\n\n"
		"Thanks for playing!");
}

///////////////////////////////////////////////////////////////////////////////
// Lifecycle
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildLayout();
	}
}

void UDrogMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ShowScreen(EScreen::Main);
}

FReply UDrogMainMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right)
	{
		HandleBack();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

UDroguelGameInstance* UDrogMainMenuWidget::GetDrogGameInstance() const
{
	return Cast<UDroguelGameInstance>(GetGameInstance());
}

///////////////////////////////////////////////////////////////////////////////
// Layout
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::BuildLayout()
{
	UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
	WidgetTree->RootWidget = Root;

	// Background art, scaled to cover the screen without distortion.
	if (UTexture2D* Texture = BackgroundTexture.LoadSynchronous())
	{
		UScaleBox* Scale = WidgetTree->ConstructWidget<UScaleBox>();
		Scale->SetStretch(EStretch::ScaleToFill);
		UImage* Background = WidgetTree->ConstructWidget<UImage>();
		Background->SetBrushFromTexture(Texture, true);
		Scale->AddChild(Background);
		FillOverlaySlot(Root->AddChildToOverlay(Scale));
	}

	// Darken everything slightly so the menu reads well.
	UImage* Tint = WidgetTree->ConstructWidget<UImage>();
	Tint->SetColorAndOpacity(FLinearColor(0.01f, 0.015f, 0.03f, 0.45f));
	FillOverlaySlot(Root->AddChildToOverlay(Tint));

	// Left-hand menu panel.
	UBorder* Panel = WidgetTree->ConstructWidget<UBorder>();
	Panel->SetBrushColor(PanelBackground());
	Panel->SetPadding(FMargin(72, 0));
	if (UOverlaySlot* S = Root->AddChildToOverlay(Panel))
	{
		S->SetHorizontalAlignment(HAlign_Left);
		S->SetVerticalAlignment(VAlign_Fill);
	}

	USizeBox* PanelWidth = WidgetTree->ConstructWidget<USizeBox>();
	PanelWidth->SetWidthOverride(600.0f);
	Panel->SetContent(PanelWidth);

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	PanelWidth->AddChild(Column);

	AddFill(WidgetTree, Column, 1.0f);

	UTextBlock* Title = MakeText(WidgetTree, GameTitle, 76, TextPrimary(), TEXT("Bold"), 350);
	Title->SetShadowOffset(FVector2D(0, 3));
	Title->SetShadowColorAndOpacity(FLinearColor(0, 0, 0, 0.6f));
	Column->AddChildToVerticalBox(Title);

	if (!Tagline.IsEmpty())
	{
		Column->AddChildToVerticalBox(MakeText(WidgetTree, Tagline, 15, Accent(), TEXT("Regular"), 400))
			->SetPadding(FMargin(4, 0, 0, 0));
	}

	UImage* AccentBar = WidgetTree->ConstructWidget<UImage>();
	AccentBar->SetColorAndOpacity(Accent());
	AccentBar->SetDesiredSizeOverride(FVector2D(96, 3));
	if (UVerticalBoxSlot* S = Column->AddChildToVerticalBox(AccentBar))
	{
		S->SetHorizontalAlignment(HAlign_Left);
		S->SetPadding(FMargin(4, 18, 0, 0));
	}

	AddSpacer(WidgetTree, Column, 48.0f);

	ScreenSwitcher = WidgetTree->ConstructWidget<UWidgetSwitcher>();
	ScreenSwitcher->AddChild(BuildMainScreen());     // EScreen::Main
	ScreenSwitcher->AddChild(BuildSlotsScreen());    // EScreen::Slots
	ScreenSwitcher->AddChild(BuildSettingsScreen()); // EScreen::Settings
	ScreenSwitcher->AddChild(BuildCreditsScreen());  // EScreen::Credits
	Column->AddChildToVerticalBox(ScreenSwitcher);

	AddFill(WidgetTree, Column, 1.4f);

	Column->AddChildToVerticalBox(MakeText(WidgetTree, LOCTEXT("Hint", "ESC / (B)   BACK"), 12, TextMuted(), TEXT("Regular"), 200))
		->SetPadding(FMargin(4, 0, 0, 36));

	// Modal confirmation dialog on top of everything.
	ConfirmDialog = BuildConfirmDialog();
	FillOverlaySlot(Root->AddChildToOverlay(ConfirmDialog));
	ConfirmDialog->SetVisibility(ESlateVisibility::Collapsed);
}

UButton* UDrogMainMenuWidget::AddMainButton(UVerticalBox* Box, const FText& Text)
{
	UButton* Button = MakeTextButton(WidgetTree, Text, 26, MenuButtonStyle(), FMargin(18, 10), HAlign_Left);
	if (UVerticalBoxSlot* S = Box->AddChildToVerticalBox(Button))
	{
		S->SetPadding(FMargin(0, 2));
		S->SetHorizontalAlignment(HAlign_Fill);
	}
	return Button;
}

UWidget* UDrogMainMenuWidget::BuildScreenHeader(const FText& Title, UTextBlock** OutTitle, UTextBlock** OutSubtitle)
{
	UVerticalBox* Header = WidgetTree->ConstructWidget<UVerticalBox>();
	UTextBlock* TitleText = MakeText(WidgetTree, Title, 30, TextPrimary(), TEXT("Bold"), 200);
	UTextBlock* Subtitle = MakeText(WidgetTree, FText::GetEmpty(), 15, TextMuted());
	Header->AddChildToVerticalBox(TitleText);
	Header->AddChildToVerticalBox(Subtitle)->SetPadding(FMargin(0, 4, 0, 0));

	if (OutTitle) *OutTitle = TitleText;
	if (OutSubtitle) *OutSubtitle = Subtitle;
	return Header;
}

UWidget* UDrogMainMenuWidget::BuildMainScreen()
{
	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();

	ContinueButton = AddMainButton(Box, LOCTEXT("Continue", "CONTINUE"));
	ContinueButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnContinueClicked);

	NewGameButton = AddMainButton(Box, LOCTEXT("NewGame", "NEW GAME"));
	NewGameButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnNewGameClicked);

	LoadGameButton = AddMainButton(Box, LOCTEXT("LoadGame", "LOAD GAME"));
	LoadGameButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnLoadGameClicked);

	AddMainButton(Box, LOCTEXT("Settings", "SETTINGS"))->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnSettingsClicked);
	AddMainButton(Box, LOCTEXT("Credits", "CREDITS"))->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnCreditsClicked);

	AddSpacer(WidgetTree, Box, 16.0f);
	AddMainButton(Box, LOCTEXT("Quit", "QUIT"))->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnQuitClicked);

	return Box;
}

UWidget* UDrogMainMenuWidget::BuildSlotsScreen()
{
	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();
	UTextBlock* TitleText = nullptr;
	UTextBlock* SubtitleText = nullptr;
	Box->AddChildToVerticalBox(BuildScreenHeader(FText::GetEmpty(), &TitleText, &SubtitleText))
		->SetPadding(FMargin(0, 0, 0, 24));
	SlotsTitle = TitleText;
	SlotsSubtitle = SubtitleText;

	for (int32 i = 0; i < UDroguelGameInstance::NumSaveSlots; ++i)
	{
		UDrogSaveSlotEntry* Entry = WidgetTree->ConstructWidget<UDrogSaveSlotEntry>(UDrogSaveSlotEntry::StaticClass());
		Entry->OnSelected.BindUObject(this, &UDrogMainMenuWidget::OnSlotSelected);
		Entry->OnDeleteRequested.BindUObject(this, &UDrogMainMenuWidget::OnSlotDeleteRequested);
		Box->AddChildToVerticalBox(Entry)->SetPadding(FMargin(0, 0, 0, 10));
		SlotEntries.Add(Entry);
	}

	SlotsBackButton = MakeSmallButton(WidgetTree, LOCTEXT("Back", "BACK"));
	SlotsBackButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnBackClicked);
	if (UVerticalBoxSlot* S = Box->AddChildToVerticalBox(SlotsBackButton))
	{
		S->SetHorizontalAlignment(HAlign_Left);
		S->SetPadding(FMargin(0, 18, 0, 0));
	}
	return Box;
}

UWidget* UDrogMainMenuWidget::BuildSettingsScreen()
{
	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();
	UTextBlock* Subtitle = nullptr;
	Box->AddChildToVerticalBox(BuildScreenHeader(LOCTEXT("SettingsTitle", "SETTINGS"), nullptr, &Subtitle))
		->SetPadding(FMargin(0, 0, 0, 20));
	Subtitle->SetText(LOCTEXT("SettingsSubtitle", "Display, graphics and audio"));

	auto AddOption = [this, Box]() -> UDrogOptionSelector*
	{
		UDrogOptionSelector* Option = WidgetTree->ConstructWidget<UDrogOptionSelector>(UDrogOptionSelector::StaticClass());
		Option->OnChanged.BindWeakLambda(this, [this](int32)
		{
			if (SettingsStatusText) SettingsStatusText->SetText(FText::GetEmpty());
		});
		Box->AddChildToVerticalBox(Option)->SetPadding(FMargin(0, 5));
		return Option;
	};

	WindowModeOption = AddOption();
	ResolutionOption = AddOption();
	VSyncOption = AddOption();
	FrameRateOption = AddOption();
	QualityOption = AddOption();
	VolumeOption = AddOption();

	SettingsStatusText = MakeText(WidgetTree, FText::GetEmpty(), 14, Accent());
	Box->AddChildToVerticalBox(SettingsStatusText)->SetPadding(FMargin(0, 14, 0, 0));

	UHorizontalBox* Buttons = WidgetTree->ConstructWidget<UHorizontalBox>();
	UButton* Back = MakeSmallButton(WidgetTree, LOCTEXT("Back", "BACK"));
	Back->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnBackClicked);
	Buttons->AddChildToHorizontalBox(Back);

	Buttons->AddChildToHorizontalBox(WidgetTree->ConstructWidget<USpacer>())->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	UButton* Reset = MakeSmallButton(WidgetTree, LOCTEXT("Defaults", "DEFAULTS"));
	Reset->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnResetSettingsClicked);
	Buttons->AddChildToHorizontalBox(Reset)->SetPadding(FMargin(0, 0, 10, 0));

	UButton* Apply = MakeSmallButton(WidgetTree, LOCTEXT("Apply", "APPLY"));
	Apply->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnApplySettingsClicked);
	Buttons->AddChildToHorizontalBox(Apply);

	Box->AddChildToVerticalBox(Buttons)->SetPadding(FMargin(0, 14, 0, 0));
	return Box;
}

UWidget* UDrogMainMenuWidget::BuildCreditsScreen()
{
	UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();
	Box->AddChildToVerticalBox(BuildScreenHeader(LOCTEXT("CreditsTitle", "CREDITS")))
		->SetPadding(FMargin(0, 0, 0, 20));

	UTextBlock* Body = MakeText(WidgetTree, CreditsBody, 17, TextPrimary());
	Body->SetAutoWrapText(true);
	Box->AddChildToVerticalBox(Body);

	CreditsBackButton = MakeSmallButton(WidgetTree, LOCTEXT("Back", "BACK"));
	CreditsBackButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnBackClicked);
	if (UVerticalBoxSlot* S = Box->AddChildToVerticalBox(CreditsBackButton))
	{
		S->SetHorizontalAlignment(HAlign_Left);
		S->SetPadding(FMargin(0, 28, 0, 0));
	}
	return Box;
}

UWidget* UDrogMainMenuWidget::BuildConfirmDialog()
{
	// Full-screen dimmer that also blocks clicks to the menu underneath.
	UBorder* Dimmer = WidgetTree->ConstructWidget<UBorder>();
	Dimmer->SetBrushColor(FLinearColor(0, 0, 0, 0.72f));
	Dimmer->SetHorizontalAlignment(HAlign_Center);
	Dimmer->SetVerticalAlignment(VAlign_Center);

	USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>();
	Width->SetWidthOverride(560.0f);
	Dimmer->SetContent(Width);

	UBorder* Box = WidgetTree->ConstructWidget<UBorder>();
	Box->SetBrush(FSlateRoundedBoxBrush(FLinearColor(0.035f, 0.038f, 0.05f, 0.98f), 6.0f, FLinearColor(1, 1, 1, 0.14f), 1.0f));
	Box->SetPadding(FMargin(36, 32));
	Width->AddChild(Box);

	UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
	Box->SetContent(Column);

	ConfirmMessage = MakeText(WidgetTree, FText::GetEmpty(), 20, TextPrimary());
	ConfirmMessage->SetAutoWrapText(true);
	Column->AddChildToVerticalBox(ConfirmMessage);

	UHorizontalBox* Buttons = WidgetTree->ConstructWidget<UHorizontalBox>();
	Buttons->AddChildToHorizontalBox(WidgetTree->ConstructWidget<USpacer>())->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	ConfirmNoButton = MakeSmallButton(WidgetTree, LOCTEXT("Cancel", "CANCEL"));
	ConfirmNoButton->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnConfirmNoClicked);
	Buttons->AddChildToHorizontalBox(ConfirmNoButton)->SetPadding(FMargin(0, 0, 10, 0));

	UTextBlock* YesLabel = nullptr;
	UButton* Yes = MakeSmallButton(WidgetTree, LOCTEXT("Confirm", "CONFIRM"), &YesLabel);
	ConfirmYesLabel = YesLabel;
	Yes->OnClicked.AddDynamic(this, &UDrogMainMenuWidget::OnConfirmYesClicked);
	Buttons->AddChildToHorizontalBox(Yes);

	Column->AddChildToVerticalBox(Buttons)->SetPadding(FMargin(0, 28, 0, 0));
	return Dimmer;
}

///////////////////////////////////////////////////////////////////////////////
// Navigation
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::ShowScreen(EScreen Screen)
{
	CurrentScreen = Screen;
	if (ScreenSwitcher)
		ScreenSwitcher->SetActiveWidgetIndex(static_cast<int32>(Screen));

	switch (Screen)
	{
	case EScreen::Main:     RefreshMainButtons(); break;
	case EScreen::Slots:    RefreshSlots(); break;
	case EScreen::Settings: LoadSettingsIntoControls(); break;
	default: break;
	}

	FocusDefaultWidget();
}

void UDrogMainMenuWidget::HandleBack()
{
	if (ConfirmDialog && ConfirmDialog->IsVisible())
	{
		HideConfirm();
	}
	else if (CurrentScreen != EScreen::Main)
	{
		ShowScreen(EScreen::Main);
	}
	else
	{
		OnQuitClicked();
	}
}

void UDrogMainMenuWidget::FocusDefaultWidget()
{
	UWidget* Target = nullptr;

	if (ConfirmDialog && ConfirmDialog->IsVisible())
	{
		Target = ConfirmNoButton;
	}
	else
	{
		switch (CurrentScreen)
		{
		case EScreen::Main:
			Target = (ContinueButton && ContinueButton->IsVisible()) ? ContinueButton.Get() : NewGameButton.Get();
			break;
		case EScreen::Slots:
			for (UDrogSaveSlotEntry* Entry : SlotEntries)
			{
				if (Entry && Entry->GetFocusTarget() && Entry->GetFocusTarget()->GetIsEnabled())
				{
					Target = Entry->GetFocusTarget();
					break;
				}
			}
			if (!Target) Target = SlotsBackButton;
			break;
		case EScreen::Settings:
			Target = WindowModeOption ? WindowModeOption->GetFocusTarget() : nullptr;
			break;
		case EScreen::Credits:
			Target = CreditsBackButton;
			break;
		}
	}

	if (Target)
		Target->SetFocus();
}

void UDrogMainMenuWidget::RefreshMainButtons()
{
	const UDroguelGameInstance* GI = GetDrogGameInstance();
	const bool bHasSave = GI && GI->HasAnySave();

	if (ContinueButton)
		ContinueButton->SetVisibility(bHasSave ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	if (LoadGameButton)
		LoadGameButton->SetIsEnabled(bHasSave);
	if (NewGameButton)
		NewGameButton->SetIsEnabled(GI != nullptr);
}

void UDrogMainMenuWidget::OnContinueClicked()
{
	UDroguelGameInstance* GI = GetDrogGameInstance();
	const int32 RecentSlot = GI ? GI->GetMostRecentSlot() : INDEX_NONE;
	if (RecentSlot != INDEX_NONE)
	{
		PrepareForGameplay();
		GI->LoadSavedGame(RecentSlot);
	}
}

void UDrogMainMenuWidget::OnNewGameClicked()   { OpenSlots(ESlotMode::NewGame); }
void UDrogMainMenuWidget::OnLoadGameClicked()  { OpenSlots(ESlotMode::LoadGame); }
void UDrogMainMenuWidget::OnSettingsClicked()  { ShowScreen(EScreen::Settings); }
void UDrogMainMenuWidget::OnCreditsClicked()   { ShowScreen(EScreen::Credits); }
void UDrogMainMenuWidget::OnBackClicked()      { ShowScreen(EScreen::Main); }

void UDrogMainMenuWidget::OnQuitClicked()
{
	ShowConfirm(LOCTEXT("QuitPrompt", "Quit to desktop?"), LOCTEXT("QuitConfirm", "QUIT"), [this]()
	{
		UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
	});
}

///////////////////////////////////////////////////////////////////////////////
// Save slots
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::OpenSlots(ESlotMode Mode)
{
	SlotMode = Mode;
	if (SlotsTitle && SlotsSubtitle)
	{
		const bool bNew = Mode == ESlotMode::NewGame;
		SlotsTitle->SetText(bNew ? LOCTEXT("NewGameTitle", "NEW GAME") : LOCTEXT("LoadGameTitle", "LOAD GAME"));
		SlotsSubtitle->SetText(bNew ? LOCTEXT("NewGameSubtitle", "Choose a slot for your new adventure")
		                            : LOCTEXT("LoadGameSubtitle", "Choose a saved game to continue"));
	}
	ShowScreen(EScreen::Slots);
}

void UDrogMainMenuWidget::RefreshSlots()
{
	const UDroguelGameInstance* GI = GetDrogGameInstance();
	for (int32 i = 0; i < SlotEntries.Num(); ++i)
	{
		const UDroguelSaveGame* Save = GI ? GI->PeekSlot(i) : nullptr;
		const bool bSelectable = GI && (SlotMode == ESlotMode::NewGame || Save != nullptr);
		SlotEntries[i]->Setup(i, Save, bSelectable);
	}
}

void UDrogMainMenuWidget::OnSlotSelected(int32 SlotIndex)
{
	UDroguelGameInstance* GI = GetDrogGameInstance();
	if (!GI)
		return;

	if (SlotMode == ESlotMode::LoadGame)
	{
		PrepareForGameplay();
		GI->LoadSavedGame(SlotIndex);
		return;
	}

	auto Start = [this, SlotIndex]()
	{
		if (UDroguelGameInstance* GameInstance = GetDrogGameInstance())
		{
			PrepareForGameplay();
			GameInstance->StartNewGame(SlotIndex);
		}
	};

	if (GI->DoesSlotExist(SlotIndex))
	{
		ShowConfirm(
			FText::Format(LOCTEXT("OverwritePrompt", "Overwrite Slot {0}?\nThe saved game in this slot will be lost."), FText::AsNumber(SlotIndex + 1)),
			LOCTEXT("OverwriteConfirm", "OVERWRITE"), Start);
	}
	else
	{
		Start();
	}
}

void UDrogMainMenuWidget::OnSlotDeleteRequested(int32 SlotIndex)
{
	ShowConfirm(
		FText::Format(LOCTEXT("DeletePrompt", "Delete Slot {0}?\nThis cannot be undone."), FText::AsNumber(SlotIndex + 1)),
		LOCTEXT("DeleteConfirm", "DELETE"), [this, SlotIndex]()
	{
		if (UDroguelGameInstance* GI = GetDrogGameInstance())
			GI->DeleteSlot(SlotIndex);
		RefreshSlots();
		RefreshMainButtons();
	});
}

void UDrogMainMenuWidget::PrepareForGameplay()
{
	// Input mode lives on the viewport and survives level travel, so hand control back to the game first.
	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(false);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Settings
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::LoadSettingsIntoControls()
{
	UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings();
	if (!Settings || !WindowModeOption)
		return;

	if (SettingsStatusText)
		SettingsStatusText->SetText(FText::GetEmpty());

	// Window mode
	{
		const TArray<FText> Labels = {
			LOCTEXT("Fullscreen", "Fullscreen"),
			LOCTEXT("Borderless", "Borderless"),
			LOCTEXT("Windowed", "Windowed") };
		int32 Index = 1;
		for (int32 i = 0; i < (int32)UE_ARRAY_COUNT(WindowModeValues); ++i)
			if (WindowModeValues[i] == Settings->GetFullscreenMode()) Index = i;
		WindowModeOption->Setup(LOCTEXT("WindowModeLabel", "Window Mode"), Labels, Index);
	}

	// Resolution
	{
		const FIntPoint Current = Settings->GetScreenResolution();
		ResolutionValues.Reset();
		UKismetSystemLibrary::GetSupportedFullscreenResolutions(ResolutionValues);
		ResolutionValues.AddUnique(Current);
		ResolutionValues.Sort([](const FIntPoint& A, const FIntPoint& B) { return A.X != B.X ? A.X < B.X : A.Y < B.Y; });

		TArray<FText> Labels;
		for (const FIntPoint& R : ResolutionValues)
			Labels.Add(FText::FromString(FString::Printf(TEXT("%d x %d"), R.X, R.Y)));
		ResolutionOption->Setup(LOCTEXT("ResolutionLabel", "Resolution"), Labels, ResolutionValues.IndexOfByKey(Current));
	}

	// VSync
	VSyncOption->Setup(LOCTEXT("VSyncLabel", "VSync"),
		{ LOCTEXT("Off", "Off"), LOCTEXT("On", "On") }, Settings->IsVSyncEnabled() ? 1 : 0);

	// Frame rate limit (0 = unlimited)
	{
		FrameRateValues = { 30.f, 60.f, 120.f, 144.f, 165.f, 240.f, 0.f };
		const float Current = Settings->GetFrameRateLimit();
		if (!FrameRateValues.Contains(Current))
			FrameRateValues.Insert(Current, FrameRateValues.Num() - 1);

		TArray<FText> Labels;
		for (float Fps : FrameRateValues)
			Labels.Add(Fps <= 0.f ? LOCTEXT("Unlimited", "Unlimited") : FText::Format(LOCTEXT("Fps", "{0} FPS"), FText::AsNumber(FMath::RoundToInt(Fps))));
		FrameRateOption->Setup(LOCTEXT("FrameRateLabel", "Frame Rate Limit"), Labels, FrameRateValues.IndexOfByKey(Current));
	}

	// Overall graphics quality
	{
		const int32 Current = Settings->GetOverallScalabilityLevel(); // -1 when individual settings differ
		QualityValues = { 0, 1, 2, 3, 4 };
		TArray<FText> Labels = {
			LOCTEXT("QLow", "Low"), LOCTEXT("QMedium", "Medium"), LOCTEXT("QHigh", "High"),
			LOCTEXT("QEpic", "Epic"), LOCTEXT("QCinematic", "Cinematic") };
		if (Current < 0)
		{
			QualityValues.Insert(-1, 0);
			Labels.Insert(LOCTEXT("QCustom", "Custom"), 0);
		}
		QualityOption->Setup(LOCTEXT("QualityLabel", "Graphics Quality"), Labels, QualityValues.IndexOfByKey(Current));
	}

	// Master volume
	{
		VolumeValues.Reset();
		TArray<FText> Labels;
		for (int32 Step = 0; Step <= 10; ++Step)
		{
			VolumeValues.Add(Step / 10.0f);
			Labels.Add(FText::AsPercent(Step / 10.0f));
		}
		VolumeOption->Setup(LOCTEXT("VolumeLabel", "Master Volume"), Labels,
			FindClosestIndex(VolumeValues, UDroguelGameInstance::GetSavedMasterVolume()));
	}
}

void UDrogMainMenuWidget::OnApplySettingsClicked()
{
	UGameUserSettings* Settings = UGameUserSettings::GetGameUserSettings();
	if (!Settings)
		return;

	Settings->SetFullscreenMode(WindowModeValues[FMath::Clamp(WindowModeOption->GetSelectedIndex(), 0, 2)]);
	if (ResolutionValues.IsValidIndex(ResolutionOption->GetSelectedIndex()))
		Settings->SetScreenResolution(ResolutionValues[ResolutionOption->GetSelectedIndex()]);
	Settings->SetVSyncEnabled(VSyncOption->GetSelectedIndex() == 1);
	if (FrameRateValues.IsValidIndex(FrameRateOption->GetSelectedIndex()))
		Settings->SetFrameRateLimit(FrameRateValues[FrameRateOption->GetSelectedIndex()]);
	if (QualityValues.IsValidIndex(QualityOption->GetSelectedIndex()))
	{
		const int32 Quality = QualityValues[QualityOption->GetSelectedIndex()];
		if (Quality >= 0)
			Settings->SetOverallScalabilityLevel(Quality);
	}

	Settings->ApplySettings(false); // applies and saves GameUserSettings.ini

	if (VolumeValues.IsValidIndex(VolumeOption->GetSelectedIndex()))
		UDroguelGameInstance::SetMasterVolume(VolumeValues[VolumeOption->GetSelectedIndex()], true);

	LoadSettingsIntoControls(); // reflect anything the engine adjusted (e.g. borderless forces desktop resolution)
	SettingsStatusText->SetText(LOCTEXT("SettingsApplied", "Settings applied."));
}

void UDrogMainMenuWidget::OnResetSettingsClicked()
{
	// Only updates the controls; nothing changes until Apply.
	WindowModeOption->SetSelectedIndex(1); // Borderless

	const FIntPoint Desktop = UGameUserSettings::GetGameUserSettings()
		? UGameUserSettings::GetGameUserSettings()->GetDesktopResolution() : FIntPoint::ZeroValue;
	const int32 DesktopIndex = ResolutionValues.IndexOfByKey(Desktop);
	if (DesktopIndex != INDEX_NONE)
		ResolutionOption->SetSelectedIndex(DesktopIndex);

	VSyncOption->SetSelectedIndex(1);
	FrameRateOption->SetSelectedIndex(FrameRateValues.IndexOfByKey(0.f));
	QualityOption->SetSelectedIndex(QualityValues.IndexOfByKey(3)); // Epic
	VolumeOption->SetSelectedIndex(VolumeValues.Num() - 1);

	SettingsStatusText->SetText(LOCTEXT("DefaultsPending", "Defaults selected. Press Apply to keep them."));
}

///////////////////////////////////////////////////////////////////////////////
// Confirm dialog
///////////////////////////////////////////////////////////////////////////////

void UDrogMainMenuWidget::ShowConfirm(const FText& Message, const FText& ConfirmLabel, TFunction<void()> OnConfirm)
{
	PendingConfirm = MoveTemp(OnConfirm);
	ConfirmMessage->SetText(Message);
	ConfirmYesLabel->SetText(ConfirmLabel);
	ConfirmDialog->SetVisibility(ESlateVisibility::Visible);
	FocusDefaultWidget();
}

void UDrogMainMenuWidget::HideConfirm()
{
	PendingConfirm.Reset();
	ConfirmDialog->SetVisibility(ESlateVisibility::Collapsed);
	FocusDefaultWidget();
}

void UDrogMainMenuWidget::OnConfirmYesClicked()
{
	TFunction<void()> Action = MoveTemp(PendingConfirm);
	HideConfirm();
	if (Action)
		Action();
}

void UDrogMainMenuWidget::OnConfirmNoClicked()
{
	HideConfirm();
}

#undef LOCTEXT_NAMESPACE
