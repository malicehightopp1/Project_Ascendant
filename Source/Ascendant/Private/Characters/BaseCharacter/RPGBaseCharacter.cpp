
#include "Characters/BaseCharacter/RPGBaseCharacter.h"

#include "Data/CharacterClassInfo.h"
#include "Game/PlayerState/RPGPlayerState.h"
#include "GameplayAbilitySystems/AbilitySystemComp/RPGAbilitySystemComponent.h"
#include "Libraries/RPGSystemLibrary.h"

ARPGBaseCharacter::ARPGBaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ARPGBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARPGBaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARPGBaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ARPGBaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (HasAuthority())
	{
		InitAbilityActorInfo();
	}
}

void ARPGBaseCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	//Only happens on the clients
	InitAbilityActorInfo();
}

void ARPGBaseCharacter::InitAbilityActorInfo()
{
	if (ARPGPlayerState* RPGPlayerState = GetPlayerState<ARPGPlayerState>())
	{
		//Grabbing and setting the ability system comp and attribute set
		RPGAbilitySystemComponent = RPGPlayerState->GetRPGAbilitySystemComponent();
		RPGAttributeSet = RPGPlayerState->GetRPGAttributeSet();
		
		if (IsValid(RPGAbilitySystemComponent))
		{
			//owners the player state owns the ability system comp and the "this" is the physical player 
			RPGAbilitySystemComponent->InitAbilityActorInfo(RPGPlayerState, this);
			
			//Only server inits defaults 
			if (HasAuthority())
			{
				InitClassDefaults();
			}
		}
	}
}

void ARPGBaseCharacter::InitClassDefaults()
{
	if (!CharacterTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("No character tag selected in this character %s"), *GetNameSafe(this));
	}
	else if (UCharacterClassInfo* ClassInfo = URPGSystemLibrary::GetCharacterClassInfo(this))
	{
		if (const FCharacterClassDefaultInfo* SelectedClassInfo = ClassInfo->ClassDefaultInfoMap.Find(CharacterTag))
		{
			if (IsValid(RPGAbilitySystemComponent))
			{
				RPGAbilitySystemComponent->AddCharacterAbilities(SelectedClassInfo->StartingAbilities);
				RPGAbilitySystemComponent->AddCharacterPassiveAbilities(SelectedClassInfo->StartingPassives);
				RPGAbilitySystemComponent->InitDefaultAttributes(SelectedClassInfo->DefaultAttributes);
			}
		}
	}
}

