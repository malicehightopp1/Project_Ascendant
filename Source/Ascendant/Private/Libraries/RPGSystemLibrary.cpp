// Fill out your copyright notice in the Description page of Project Settings.


#include "Libraries/RPGSystemLibrary.h"

#include "GameModes/RPGGameMode.h"
#include "Kismet/GameplayStatics.h"

UCharacterClassInfo* URPGSystemLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	if (const ARPGGameMode* RPGGameMode = Cast<ARPGGameMode>(UGameplayStatics::GetGameMode(WorldContextObject)))
	{
		return RPGGameMode->GetCharacterClassDefaultInfo();
	}
	return nullptr;
}
