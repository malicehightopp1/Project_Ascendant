// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "RPGPlayerState.generated.h"

/*
 *the persistent of the player state last longer than the actual player themselves - replicated by default great for multiplayer - handles it all instead of on player
 */

class URPGAbilitySystemComponent;
class URPGAtrributeSet;

UCLASS()
class ASCENDANT_API ARPGPlayerState : public APlayerState, public IAbilitySystemInterface //this is used for grabbing the ability system comp
{
	GENERATED_BODY()
	
public:
	ARPGPlayerState();
	
	//returns the ability system component
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintPure) URPGAbilitySystemComponent* GetRPGAbilitySystemComponent() const; 
		
	UFUNCTION(BlueprintPure) URPGAtrributeSet* GetRPGAttributeSet() const;
	
private:
	
	//this is saying we are going to use OUR ability system comp not default 
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = true)) TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComponent;
	
	//this is saying we are going to use OUR Attribute Set
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = true)) TObjectPtr<URPGAtrributeSet> RPGAttributeSet;
	
	//Net update values
	UPROPERTY() float CustomNetUpdateFrequency = 100.0f;
	UPROPERTY() float CustomMinNetUpdateFrequency = 60.0f;
};
