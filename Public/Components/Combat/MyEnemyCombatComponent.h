// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/MyPawnCombatComponent.h"
#include "MyEnemyCombatComponent.generated.h"

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyEnemyCombatComponent : public UMyPawnCombatComponent
{
	GENERATED_BODY()
	
public:
	virtual void OnWeaponHitActor(AActor* HitActor) override;

};
