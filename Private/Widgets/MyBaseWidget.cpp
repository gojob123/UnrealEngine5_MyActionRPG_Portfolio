// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/MyBaseWidget.h"
#include "Interfaces/MyPawnUIInterface.h"

void UMyBaseWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IMyPawnUIInterface* PawnUIInterface = Cast<IMyPawnUIInterface>(GetOwningPlayerPawn()))
	{
		if (UMyHeroUIComponent* HeroUIComponent = PawnUIInterface->GetHeroUIComponent())
		{
			BP_OnOwningHeroUIComponentInitialized(HeroUIComponent);
		}
	}
}

void UMyBaseWidget::InitEnemyCreatedWidget(AActor* OwningEnemyActor)
{
	if (IMyPawnUIInterface* PawnUIInterface = Cast<IMyPawnUIInterface>(OwningEnemyActor))
	{
		UMyEnemyUIComponent* EnemyUIComponent = PawnUIInterface->GetEnemyUIComponent();

		BP_OnOwningEnemyUIComponentInitialized(EnemyUIComponent);
	}
}
