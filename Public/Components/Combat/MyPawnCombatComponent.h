// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/MyBasePawnExtensionComponent.h"
#include "GameplayTagContainer.h"
#include "MyPawnCombatComponent.generated.h"

class AMyBaseWeapon;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyPawnCombatComponent : public UMyBasePawnExtensionComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void RegisterSpawnedWeapon(FGameplayTag InWeaponTag, AMyBaseWeapon* InWeapon);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	AMyBaseWeapon* GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	AMyBaseWeapon* GetCharacterCurrentEquippedWeapon() const;

	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	FGameplayTag CurrentEquippedWeaponTag;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ToggleWeaponCollision(bool bShouldEnable);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ToggleBossLeftHandCollision(bool bShouldEnable);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ToggleBossRightHandCollision(bool bShouldEnable);

	virtual void OnWeaponHitActor(AActor* HitActor);
	virtual void OnWeaponInteractedActor(AActor* InteractedActor);

protected:
	TArray<AActor*> OverlappedActors;

private:
	TMap<FGameplayTag, AMyBaseWeapon*> CharacterCarriedWeaponMap;
	
};
