// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/MyPawnCombatComponent.h"
#include "MyHeroCombatComponent.generated.h"

class AMyHeroWeapon;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyHeroCombatComponent : public UMyPawnCombatComponent
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Combat")
	AMyHeroWeapon* GetHeroCarriedWeaponByTag(FGameplayTag InWeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	AMyHeroWeapon* GetHeroCurrentEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	float GetHeroCurrentEquippedWeaponDamage() const;

	virtual void OnWeaponHitActor(AActor* HitActor) override;
	virtual void OnWeaponInteractedActor(AActor* InteractedActor) override;

};
