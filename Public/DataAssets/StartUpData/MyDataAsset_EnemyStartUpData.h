// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/MyDataAsset_BaseStartUpData.h"
#include "MyDataAsset_EnemyStartUpData.generated.h"

class UMyEnemyGameplayAbility;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyDataAsset_EnemyStartUpData : public UMyDataAsset_BaseStartUpData
{
	GENERATED_BODY()
	
public:
	virtual void GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < UMyEnemyGameplayAbility > > EnemyCombatAbilities;

};
