// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/MyHeroController.h"

AMyHeroController::AMyHeroController()
{
	HeroTeamId = FGenericTeamId(0);
}

FGenericTeamId AMyHeroController::GetGenericTeamId() const
{
	return HeroTeamId;
}
