// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/MyDataAsset_EnemyStartUpData.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MyEnemyGameplayAbility.h"

void UMyDataAsset_EnemyStartUpData::GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive)
{
	Super::GiveToAbilitySystemComponent(InASCToGive);

	if (!EnemyCombatAbilities.IsEmpty())
	{
		for (const TSubclassOf<UMyEnemyGameplayAbility>& AbilityClass : EnemyCombatAbilities)
		{
			if (!AbilityClass) continue;

			FGameplayAbilitySpec AbilitySpec(AbilityClass);
			AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();

			InASCToGive->GiveAbility(AbilitySpec);
		}
	}
}
