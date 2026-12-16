// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RPGSystemLibrary.generated.h"

class UCharacterClassInfo;
/**
 * 
 */
UCLASS()
class ASCENDANT_API URPGSystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure) static UCharacterClassInfo* GetCharacterClassInfo(const UObject* WorldContextObject); 
};
