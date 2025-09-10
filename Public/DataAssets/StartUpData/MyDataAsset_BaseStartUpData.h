// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MyDataAsset_BaseStartUpData.generated.h"

class UMyGameplayAbility;
class UMyAbilitySystemComponent;
class UGameplayEffect;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyDataAsset_BaseStartUpData : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive);
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf< UMyGameplayAbility > > OnGivenAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf< UMyGameplayAbility > > OnTriggerAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf< UGameplayEffect > > StartUpGameplayEffects;

	void GrantAbilities(TArray< TSubclassOf< UMyGameplayAbility > >& InAbilitiesToGive, UMyAbilitySystemComponent* InASCToGive);

};
