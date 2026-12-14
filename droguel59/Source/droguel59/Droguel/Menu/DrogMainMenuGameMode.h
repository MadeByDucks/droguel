// Game mode + player controller for the title screen map (LEV_Menu).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "DrogMainMenuGameMode.generated.h"

class UDrogMainMenuWidget;

/** Shows the main menu widget and puts input into UI-only mode. */
UCLASS(Blueprintable)
class DROGUEL59_API ADrogMainMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Widget class to show. Defaults to the C++ menu; point this at a Blueprint subclass to restyle it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<UDrogMainMenuWidget> MenuWidgetClass;

protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr<UDrogMainMenuWidget> MenuWidget;
};

/** Title-screen game mode: no player pawn, just the menu. */
UCLASS(Blueprintable)
class DROGUEL59_API ADrogMainMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADrogMainMenuGameMode();
};
