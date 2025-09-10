// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "MyGEExecCalc_DealDamage.generated.h"

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyGEExecCalc_DealDamage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
	
public:
	UMyGEExecCalc_DealDamage();

	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

};
