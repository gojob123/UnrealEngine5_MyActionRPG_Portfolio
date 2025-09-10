// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/MyEnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "MyGameplayTags.h"
#include "MyFunctionLibrary.h"

#include "MyDebugHelper.h"

void UMyEnemyCombatComponent::OnWeaponHitActor(AActor* HitActor)
{
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}

	OverlappedActors.AddUnique(HitActor);

	const bool bIsPlayerInvincible = UMyFunctionLibrary::DoesActorHaveTag(HitActor, GameplayTags::Player_Status_Rolling);

	FGameplayEventData Data;
	Data.Instigator = GetOwningPawn();
	Data.Target = HitActor;

	if (bIsPlayerInvincible)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			HitActor,
			GameplayTags::Player_Event_Invincible,
			Data
		);
	}
	else
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			GetOwningPawn(),
			GameplayTags::Shared_Event_MeleeHit,
			Data
		);
	}
}