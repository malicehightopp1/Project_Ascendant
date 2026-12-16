// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "RPGGameMode.generated.h"

//this game mode will only exist on the server 

class UCharacterClassInfo;

UCLASS()
class ASCENDANT_API ARPGGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:
	//Getter for class default info
	UCharacterClassInfo* GetCharacterClassDefaultInfo() const;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Custom Values|Class Defaults") TObjectPtr<UCharacterClassInfo> ClassDefaults;
};
