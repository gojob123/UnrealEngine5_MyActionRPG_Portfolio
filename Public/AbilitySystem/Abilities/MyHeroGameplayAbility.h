// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/MyGameplayAbility.h"
#include "MyHeroGameplayAbility.generated.h"

class AMyHeroCharacter;
class AMyHeroController;
class UMyHeroCombatComponent;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyHeroGameplayAbility : public UMyGameplayAbility
{
	GENERATED_BODY()
	
public:
	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	AMyHeroCharacter* GetHeroCharacterFromActorInfo();

	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	AMyHeroController* GetHeroControllerFromActorInfo();

	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	UMyHeroCombatComponent* GetHeroCombatComponentFromActorInfo();

	// AttackIndex는 LightAttack을 제외하고는 콤보카운트가 없기때문에 만든 변수 이름
	UFUNCTION(BlueprintPure, Category = "Ability")
	FGameplayEffectSpecHandle MakeHeroEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponDamage, FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCountOrAttackIndex);

private:
	TWeakObjectPtr<AMyHeroCharacter> CachedHeroCharacter;
	TWeakObjectPtr<AMyHeroController> CachedHeroController;

};
