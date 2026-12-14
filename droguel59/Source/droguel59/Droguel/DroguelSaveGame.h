// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DroguelSaveGame.generated.h"


//data
//THisPC documents programming FGTemplate FG Saved SaveGames

/**
 * Persistent data for one save slot.
 * New fields are tagged-property serialized, so older .sav files still load (missing fields keep their defaults).
 */
UCLASS()
class DROGUEL59_API UDroguelSaveGame : public USaveGame
{
	GENERATED_BODY()

//droguel
public:
	UDroguelSaveGame();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	int currency;

	/** When this slot was last written (UTC). Zero for saves created before timestamps existed. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FDateTime SaveTimestamp;

	/** Total time played on this save, in seconds. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	double PlayTimeSeconds;
};
