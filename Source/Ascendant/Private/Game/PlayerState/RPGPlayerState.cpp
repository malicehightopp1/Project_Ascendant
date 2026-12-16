// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/PlayerState/RPGPlayerState.h"
#include "GameplayAbilitySystems/AbilitySystemComp/RPGAbilitySystemComponent.h"
#include "GameplayAbilitySystems/AttributeSets/RPGAtrributeSet.h"

ARPGPlayerState::ARPGPlayerState()
{
	//How fast things are replicated AKA stats changes and such
	SetNetUpdateFrequency(CustomNetUpdateFrequency);
	SetMinNetUpdateFrequency(CustomMinNetUpdateFrequency);
	
	//Ability System Component
	RPGAbilitySystemComponent = CreateDefaultSubobject<URPGAbilitySystemComponent>("AbilitySystemComponent");
	
	RPGAbilitySystemComponent->SetIsReplicated(true);
	RPGAbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed); //For multiplayer 
	
	//Attribute Set
	RPGAttributeSet = CreateDefaultSubobject<URPGAtrributeSet>("AttributeSet");
}

UAbilitySystemComponent* ARPGPlayerState::GetAbilitySystemComponent() const
{
	return RPGAbilitySystemComponent;
}

URPGAbilitySystemComponent* ARPGPlayerState::GetRPGAbilitySystemComponent() const
{
	return RPGAbilitySystemComponent;
}

URPGAtrributeSet* ARPGPlayerState::GetRPGAttributeSet() const
{
	return RPGAttributeSet;
}
