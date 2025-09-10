// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interfaces/MyPawnCombatInterface.h"
#include "Interfaces/MyPawnUIInterface.h"
#include "MyBaseCharacter.generated.h"

class UMyAbilitySystemComponent;
class UMyAttributeSet;
class UMyDataAsset_BaseStartUpData;
class UMotionWarpingComponent;

UCLASS()
class MYACTIONRPG_API AMyBaseCharacter : public ACharacter, public IAbilitySystemInterface, public IMyPawnCombatInterface, public IMyPawnUIInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyBaseCharacter();

	//~ Begin IAbilitySystemInterface Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface Interface

	//~ Begin IMyPawnCombatInterface Interface
	virtual UMyPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End IMyPawnCombatInterface Interface

	//~ Begin IMyPawnUIInterface Interface
	virtual UMyPawnUIComponent* GetPawnUIComponent() const override;
	//~ End IMyPawnUIInterface Interface

protected:
	//~ Begin APawn Interface
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AbilitySystem")
	UMyAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AbilitySystem")
	UMyAttributeSet* AttributeSet;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<UMyDataAsset_BaseStartUpData> CharacterStartUpData;

public:
	//FORCEINLINE UMyAbilitySystemComponent* GetAbilitySystemComponent() const { return AbilitySystemComponent; }
	//FORCEINLINE UMyAttributeSet* GetAttributeSet() const { return AttributeSet; }

};
