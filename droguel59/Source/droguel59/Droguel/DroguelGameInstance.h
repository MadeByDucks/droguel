// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "vector"
#include "TileMap.h"
#include "LevelMgr.h"
#include "Engine/GameInstance.h"
#include "DroguelGameInstance.generated.h"

class UDroguelSaveGame;

/**
 * Owns the generated dungeon data and the save-slot system used by the main menu.
 */
UCLASS()
class DROGUEL59_API UDroguelGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	//std::vector<TileMap::ue_panels> ue_panel_list;
	//std::vector<TileMap::ue_monster> ue_monster_list;
	TileMap *m_pTileMap = nullptr;
	//std::vector<int> m_levelLoaded;
	//LevelMgr levMgr;

	void LoadGameData();

	///////////////////////////////////////////////////////////////////////////
	// Save slots
	///////////////////////////////////////////////////////////////////////////

	static constexpr int32 NumSaveSlots = 3;

	/** Slot names are "Slot1".."Slot3" (index 0..2), so the original "Slot1" save keeps working. */
	UFUNCTION(BlueprintPure, Category = "Droguel|Save")
	static FString GetSlotName(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "Droguel|Save")
	bool DoesSlotExist(int32 SlotIndex) const;

	/** Loads a slot's data for display (does not make it the active game). Returns null if empty. */
	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	UDroguelSaveGame* PeekSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	bool DeleteSlot(int32 SlotIndex);

	/** Index of the most recently written slot, or -1 if there are no saves. */
	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	int32 GetMostRecentSlot() const;

	UFUNCTION(BlueprintPure, Category = "Droguel|Save")
	bool HasAnySave() const { return GetMostRecentSlot() != INDEX_NONE; }

	/** Starts a fresh game in the given slot (overwriting it) and travels to the gameplay level. */
	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	void StartNewGame(int32 SlotIndex);

	/** Loads the given slot and travels to the gameplay level. Returns false if the slot is empty. */
	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	bool LoadSavedGame(int32 SlotIndex);

	/** Writes the current game state to the active slot. */
	UFUNCTION(BlueprintCallable, Category = "Droguel|Save")
	void SaveGame();

	/** Slot the current game is being played/saved in, or -1 before a game has been started. */
	UPROPERTY(BlueprintReadOnly, Category = "Droguel|Save")
	int32 CurrentSlotIndex = INDEX_NONE;

	/** Map opened by New Game / Load Game / Continue. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Droguel|Levels")
	FName GameplayLevelName = TEXT("/Game/Droguel/LEV_drogMapAutoGen");

	/** Map opened when returning to the title screen. Full path: a second LEV_Menu exists in Droguel/UI. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Droguel|Levels")
	FName MainMenuLevelName = TEXT("/Game/Droguel/LEV_Menu");

	UFUNCTION(BlueprintCallable, Category = "Droguel|Levels")
	void ReturnToMainMenu();

	///////////////////////////////////////////////////////////////////////////
	// Audio settings (persisted in GameUserSettings.ini)
	///////////////////////////////////////////////////////////////////////////

	UFUNCTION(BlueprintPure, Category = "Droguel|Settings")
	static float GetSavedMasterVolume();

	UFUNCTION(BlueprintCallable, Category = "Droguel|Settings")
	static void SetMasterVolume(float Volume, bool bPersist = true);

	//The amount of currency the main player has at the current time
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Profile")
	int totalCurrency = 0;

	UPROPERTY(EditAnywhere)
	bool map_loaded = false;

private:
	void ResetGameState();
	void OpenGameplayLevel();

	/** Play time already banked in the active save, plus the time this session started. */
	double BankedPlayTimeSeconds = 0.0;
	double SessionStartSeconds = 0.0;
};
