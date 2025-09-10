// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/MyPawnUIInterface.h"

// Add default functionality here for any IMyPawnUIInterface functions that are not pure virtual.

UMyHeroUIComponent* IMyPawnUIInterface::GetHeroUIComponent() const
{
	return nullptr;
}

UMyEnemyUIComponent* IMyPawnUIInterface::GetEnemyUIComponent() const
{
	return nullptr;
}
