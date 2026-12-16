// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayAbilitySystems/AttributeSets/RPGAtrributeSet.h"
#include "GameplayEffectExtension.h" //this is needed to use Data in postGameplayEffectExecute
#include "Net/UnrealNetwork.h"

void URPGAtrributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(URPGAtrributeSet, Health, COND_None, REPNOTIFY_Always)
	DOREPLIFETIME_CONDITION_NOTIFY(URPGAtrributeSet, MaxHealth, COND_None, REPNOTIFY_Always)
}

void URPGAtrributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	//Turning the Data.attribute into a variables for easy use
	const FGameplayAttribute& Attribute = Data.EvaluatedData.Attribute;
	
	//Clamping values
	if (Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}
}

void URPGAtrributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPGAtrributeSet, Health, OldHealth);
}

void URPGAtrributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(URPGAtrributeSet, MaxHealth, OldMaxHealth);
}
