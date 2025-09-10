// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/UI/MyEnemyUIComponent.h"
#include "Widgets/MyBaseWidget.h"

void UMyEnemyUIComponent::RegisterEnemyDrawnWidget(UMyBaseWidget* InWidgetToRegister)
{
	EnemyDrawnWidgets.Add(InWidgetToRegister);
}

void UMyEnemyUIComponent::RemoveEnemyDrawnWidget()
{
	if (EnemyDrawnWidgets.IsEmpty())
	{
		return;
	}

	for (UMyBaseWidget* DrawnWidget : EnemyDrawnWidgets)
	{
		if (DrawnWidget)
		{
			DrawnWidget->RemoveFromParent();
		}
	}

	EnemyDrawnWidgets.Empty();
}
