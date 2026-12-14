// Fill out your copyright notice in the Description page of Project Settings.


#include "DroguelGameInstance.h"
#include "MapBuilder.h"
#include "Kismet/GameplayStatics.h"
#include "DroguelSaveGame.h"
#include "AudioDevice.h"
#include "Engine/Engine.h"
#include "Misc/ConfigCacheIni.h"

//Saving& Loading!| How To Make YOUR OWN Fighting Game | UE4 / UE5 & C++ Tutorial, Part 181
//https://www.youtube.com/watch?v=1XojoHjAOMY

namespace
{
    const TCHAR* AudioConfigSection = TEXT("Droguel.Audio");
    const TCHAR* MasterVolumeKey = TEXT("MasterVolume");
}


void UDroguelGameInstance::Init()
{
    Super::Init();
    //FCoreDelegates::OnControllerConnectionChange.AddUObject(this, &UBaseGameInstance::ControllerConnectionChanged);

    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("UDroguelGameInstance::Init()"));

    map_loaded = false;
    LoadGameData();

    // Re-apply the player's saved audio volume.
    SetMasterVolume(GetSavedMasterVolume(), false);

    // Saves are no longer loaded automatically: the main menu decides between New Game / Continue / Load.
}

void UDroguelGameInstance::LoadGameData()
{
    if (map_loaded == false)
    {
        m_pTileMap = new TileMap(MAPDEF_DEFAULT_TILES_X, MAPDEF_DEFAULT_TILES_Y, MAPDEF_DEFAULT_LEVELS_Z, 0, "main");
        MapBuilder x;
        x.BuildMap(*m_pTileMap, true); //stacked map
        m_pTileMap->dumpTileMap("D:\\projects\\devduck\\temp\\droguel\\active_level_data.txt");
        map_loaded = true;
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Blue, TEXT("UDroguelGameInstance::LoadGameData - Map Data Loaded"));
    }
}

///////////////////////////////////////////////////////////////////////////////
// Save slots
///////////////////////////////////////////////////////////////////////////////

FString UDroguelGameInstance::GetSlotName(int32 SlotIndex)
{
    return FString::Printf(TEXT("Slot%d"), SlotIndex + 1);
}

bool UDroguelGameInstance::DoesSlotExist(int32 SlotIndex) const
{
    return SlotIndex >= 0 && SlotIndex < NumSaveSlots
        && UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0);
}

UDroguelSaveGame* UDroguelGameInstance::PeekSlot(int32 SlotIndex) const
{
    if (!DoesSlotExist(SlotIndex))
        return nullptr;
    return Cast<UDroguelSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSlotName(SlotIndex), 0));
}

bool UDroguelGameInstance::DeleteSlot(int32 SlotIndex)
{
    if (!DoesSlotExist(SlotIndex))
        return false;
    if (SlotIndex == CurrentSlotIndex)
        CurrentSlotIndex = INDEX_NONE;
    return UGameplayStatics::DeleteGameInSlot(GetSlotName(SlotIndex), 0);
}

int32 UDroguelGameInstance::GetMostRecentSlot() const
{
    int32 Best = INDEX_NONE;
    FDateTime BestTime = FDateTime::MinValue();
    for (int32 i = 0; i < NumSaveSlots; ++i)
    {
        if (const UDroguelSaveGame* Save = PeekSlot(i))
        {
            if (Best == INDEX_NONE || Save->SaveTimestamp > BestTime)
            {
                Best = i;
                BestTime = Save->SaveTimestamp;
            }
        }
    }
    return Best;
}

void UDroguelGameInstance::ResetGameState()
{
    totalCurrency = 0;
    BankedPlayTimeSeconds = 0.0;
    SessionStartSeconds = FPlatformTime::Seconds();
}

void UDroguelGameInstance::StartNewGame(int32 SlotIndex)
{
    if (SlotIndex < 0 || SlotIndex >= NumSaveSlots)
        return;

    ResetGameState();
    CurrentSlotIndex = SlotIndex;
    SaveGame(); // claim the slot immediately so it shows up under Continue / Load
    OpenGameplayLevel();
}

bool UDroguelGameInstance::LoadSavedGame(int32 SlotIndex)
{
    UDroguelSaveGame* Save = PeekSlot(SlotIndex);
    if (!Save)
        return false;

    ResetGameState();
    CurrentSlotIndex = SlotIndex;
    totalCurrency = Save->currency;
    BankedPlayTimeSeconds = Save->PlayTimeSeconds;

    OpenGameplayLevel();
    return true;
}

void UDroguelGameInstance::SaveGame()
{
    if (CurrentSlotIndex == INDEX_NONE)
        return;

    UDroguelSaveGame* Save = Cast<UDroguelSaveGame>(UGameplayStatics::CreateSaveGameObject(UDroguelSaveGame::StaticClass()));
    if (!Save)
        return;

    const double Now = FPlatformTime::Seconds();
    BankedPlayTimeSeconds += Now - SessionStartSeconds;
    SessionStartSeconds = Now;

    Save->currency = totalCurrency;
    Save->PlayTimeSeconds = BankedPlayTimeSeconds;
    Save->SaveTimestamp = FDateTime::UtcNow();

    UGameplayStatics::SaveGameToSlot(Save, GetSlotName(CurrentSlotIndex), 0);
}

void UDroguelGameInstance::OpenGameplayLevel()
{
    UGameplayStatics::OpenLevel(this, GameplayLevelName);
}

void UDroguelGameInstance::ReturnToMainMenu()
{
    UGameplayStatics::OpenLevel(this, MainMenuLevelName);
}

///////////////////////////////////////////////////////////////////////////////
// Audio settings
///////////////////////////////////////////////////////////////////////////////

float UDroguelGameInstance::GetSavedMasterVolume()
{
    float Volume = 1.0f;
    if (GConfig)
        GConfig->GetFloat(AudioConfigSection, MasterVolumeKey, Volume, GGameUserSettingsIni);
    return FMath::Clamp(Volume, 0.0f, 1.0f);
}

void UDroguelGameInstance::SetMasterVolume(float Volume, bool bPersist)
{
    Volume = FMath::Clamp(Volume, 0.0f, 1.0f);

    if (GEngine)
    {
        if (FAudioDeviceHandle AudioDevice = GEngine->GetMainAudioDevice())
            AudioDevice->SetTransientPrimaryVolume(Volume);
    }

    if (bPersist && GConfig)
    {
        GConfig->SetFloat(AudioConfigSection, MasterVolumeKey, Volume, GGameUserSettingsIni);
        GConfig->Flush(false, GGameUserSettingsIni);
    }
}
