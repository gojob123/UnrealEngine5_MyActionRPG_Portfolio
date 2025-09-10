// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/UI/MyPawnUIComponent.h"
#include "MyEnemyUIComponent.generated.h"

class UMyBaseWidget;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyEnemyUIComponent : public UMyPawnUIComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void RegisterEnemyDrawnWidget(UMyBaseWidget* InWidgetToRegister);

	UFUNCTION(BlueprintCallable)
	void RemoveEnemyDrawnWidget();

private:
	TArray<UMyBaseWidget*> EnemyDrawnWidgets;

};
