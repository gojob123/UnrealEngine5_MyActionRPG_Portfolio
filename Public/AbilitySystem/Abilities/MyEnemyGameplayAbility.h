// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MyGameplayAbility.h"
#include "MyEnemyGameplayAbility.generated.h"

class AMyEnemyCharacter;
class UMyEnemyCombatComponent;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyEnemyGameplayAbility : public UMyGameplayAbility
{
	GENERATED_BODY()
	
public:
	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	AMyEnemyCharacter* GetEnemyCharacterFromActorInfo();

	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	UMyEnemyCombatComponent* GetEnemyCombatComponentFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Ability")
	FGameplayEffectSpecHandle MakeEnemyEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InEnemyBaseDamage);

private:
	TWeakObjectPtr<AMyEnemyCharacter> CachedEnemyCharacter;

};
