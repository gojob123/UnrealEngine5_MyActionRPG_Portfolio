// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/UI/MyPawnUIComponent.h"
#include "MyHeroUIComponent.generated.h"

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyHeroUIComponent : public UMyPawnUIComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentGaugeChanged;

};
