// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "RPGBaseCharacter.generated.h"

class URPGAtrributeSet;
class URPGAbilitySystemComponent;

UCLASS()
class ASCENDANT_API ARPGBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARPGBaseCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
public:
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	
	
private:
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true)) TObjectPtr<URPGAbilitySystemComponent> RPGAbilitySystemComponent;
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true)) TObjectPtr<URPGAtrributeSet> RPGAttributeSet; 
	
	UPROPERTY(EditAnywhere, Category = "Custom Values | Character Info") FGameplayTag CharacterTag;
	
	void InitAbilityActorInfo(); //you have to do this
	void InitClassDefaults();
};
