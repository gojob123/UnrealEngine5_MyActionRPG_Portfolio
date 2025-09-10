// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/MyHeroCombatComponent.h"
#include "Items/Weapon/MyHeroWeapon.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "MyGameplayTags.h"

#include "MyDebugHelper.h"

AMyHeroWeapon* UMyHeroCombatComponent::GetHeroCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
	return Cast<AMyHeroWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}

AMyHeroWeapon* UMyHeroCombatComponent::GetHeroCurrentEquippedWeapon() const
{
	return Cast<AMyHeroWeapon>(GetCharacterCurrentEquippedWeapon());
}

float UMyHeroCombatComponent::GetHeroCurrentEquippedWeaponDamage() const
{
	return GetHeroCurrentEquippedWeapon()->GetWeaponDamage().GetValue();
}

void UMyHeroCombatComponent::OnWeaponHitActor(AActor* HitActor)
{
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}

	OverlappedActors.AddUnique(HitActor);

	FGameplayEventData Data;
	Data.Instigator = GetOwningPawn();
	Data.Target = HitActor;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		GetOwningPawn(),
		GameplayTags::Shared_Event_MeleeHit,
		Data
	);
}

void UMyHeroCombatComponent::OnWeaponInteractedActor(AActor* InteractedActor)
{
	
}
