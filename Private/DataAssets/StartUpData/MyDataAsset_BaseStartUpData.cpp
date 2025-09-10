// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/MyDataAsset_BaseStartUpData.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/MyGameplayAbility.h"

void UMyDataAsset_BaseStartUpData::GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive)
{
	check(InASCToGive);

	GrantAbilities(OnGivenAbilities, InASCToGive);
	GrantAbilities(OnTriggerAbilities, InASCToGive);

	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& EffectClass : StartUpGameplayEffects)
		{
			if (!EffectClass) continue;

			UGameplayEffect* EffectCDO = EffectClass->GetDefaultObject<UGameplayEffect>();
			InASCToGive->ApplyGameplayEffectToSelf(
				EffectCDO,
				1,
				InASCToGive->MakeEffectContext()
			);
		}
	}
}

void UMyDataAsset_BaseStartUpData::GrantAbilities(TArray<TSubclassOf<UMyGameplayAbility>>& InAbilitiesToGive, UMyAbilitySystemComponent* InASCToGive)
{
	if (InAbilitiesToGive.IsEmpty())
	{
		return;
	}

	for (const TSubclassOf<UMyGameplayAbility>& Ability : InAbilitiesToGive)
	{
		if (!Ability) continue;

		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();

		InASCToGive->GiveAbility(AbilitySpec);
	}
}
