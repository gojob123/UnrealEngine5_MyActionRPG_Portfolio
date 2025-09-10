// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/MyPawnCombatComponent.h"
#include "Items/Weapon/MyBaseWeapon.h"
#include "Character/MyEnemyCharacter.h"
#include "Components/BoxComponent.h"

#include "MyDebugHelper.h"

void UMyPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTag, AMyBaseWeapon* InWeapon)
{
	CharacterCarriedWeaponMap.Emplace(InWeaponTag, InWeapon);

	InWeapon->OnWeaponBeginOverlapActor.BindUObject(this, &ThisClass::OnWeaponHitActor);
	InWeapon->OnWeaponEndOverlapActor.BindUObject(this, &ThisClass::OnWeaponInteractedActor);

	CurrentEquippedWeaponTag = InWeaponTag;
}

AMyBaseWeapon* UMyPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
	if (AMyBaseWeapon* const* FoundWeapon = CharacterCarriedWeaponMap.Find(InWeaponTag))
	{
		return *FoundWeapon;
	}

	return nullptr;
}

AMyBaseWeapon* UMyPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
	if (!CurrentEquippedWeaponTag.IsValid())
	{
		return nullptr;
	}

	return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}

void UMyPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable)
{
	AMyBaseWeapon* CurrentWeapon = GetCharacterCurrentEquippedWeapon();

	check(CurrentWeapon);

	if (bShouldEnable)
	{
		CurrentWeapon->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		CurrentWeapon->GetWeaponCollisionBox()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		OverlappedActors.Empty();
	}
}

void UMyPawnCombatComponent::ToggleBossLeftHandCollision(bool bShouldEnable)
{
	AMyEnemyCharacter* OwningBossCharacter = GetOwningPawn<AMyEnemyCharacter>();

	check(OwningBossCharacter);

	UBoxComponent* LeftHandCollisionBox = OwningBossCharacter->GetLeftHandCollisionBox();

	check(LeftHandCollisionBox);

	if (bShouldEnable)
	{
		LeftHandCollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		LeftHandCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		OverlappedActors.Empty();
	}
}

void UMyPawnCombatComponent::ToggleBossRightHandCollision(bool bShouldEnable)
{
	AMyEnemyCharacter* OwningBossCharacter = GetOwningPawn<AMyEnemyCharacter>();

	check(OwningBossCharacter);

	UBoxComponent* RightHandCollisionBox = OwningBossCharacter->GetRightHandCollisionBox();

	check(RightHandCollisionBox);

	if (bShouldEnable)
	{
		RightHandCollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		RightHandCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		OverlappedActors.Empty();
	}
}

void UMyPawnCombatComponent::OnWeaponHitActor(AActor* HitActor)
{

}

void UMyPawnCombatComponent::OnWeaponInteractedActor(AActor* InteractedActor)
{

}
