// Fill out your copyright notice in the Description page of Project Settings.


#include "DroguelSaveGame.h"

UDroguelSaveGame::UDroguelSaveGame()
{
    //defaults
    currency = 0;
    SaveTimestamp = FDateTime(0);
    PlayTimeSeconds = 0.0;
}
