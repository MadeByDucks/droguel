#include "DrogMainMenuGameMode.h"

#include "DrogMainMenuWidget.h"
#include "GameFramework/SpectatorPawn.h"

ADrogMainMenuGameMode::ADrogMainMenuGameMode()
{
	PlayerControllerClass = ADrogMainMenuPlayerController::StaticClass();
	DefaultPawnClass = ASpectatorPawn::StaticClass();
	bStartPlayersAsSpectators = true;
}

void ADrogMainMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
		return;

	TSubclassOf<UDrogMainMenuWidget> WidgetClass = MenuWidgetClass ? MenuWidgetClass : TSubclassOf<UDrogMainMenuWidget>(UDrogMainMenuWidget::StaticClass());
	MenuWidget = CreateWidget<UDrogMainMenuWidget>(this, WidgetClass);
	if (!MenuWidget)
		return;

	MenuWidget->AddToViewport();

	SetShowMouseCursor(true);
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MenuWidget->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	MenuWidget->FocusDefaultWidget();
}
