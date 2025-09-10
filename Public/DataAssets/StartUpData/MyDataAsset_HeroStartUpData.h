// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/MyDataAsset_BaseStartUpData.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Abilities/MyGameplayAbility.h"
#include "MyDataAsset_HeroStartUpData.generated.h"

USTRUCT(BlueprintType)
struct FHeroAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UMyGameplayAbility> AbilityToGrant;

	// Helper Function
	bool IsValid() const
	{
		return InputTag.IsValid() && AbilityToGrant;
	}
};

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyDataAsset_HeroStartUpData : public UMyDataAsset_BaseStartUpData
{
	GENERATED_BODY()
	
public:
	virtual void GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData", meta = (TitleProperty = "InputTag"))
	TArray<FHeroAbilitySet> HeroStartUpAbilitySets;

};
