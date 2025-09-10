// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/MyDataAsset_HeroStartUpData.h"
#include "AbilitySystem/Abilities/MyGameplayAbility.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"

void UMyDataAsset_HeroStartUpData::GiveToAbilitySystemComponent(UMyAbilitySystemComponent* InASCToGive)
{
	Super::GiveToAbilitySystemComponent(InASCToGive);

	for (const FHeroAbilitySet& AbilitySet : HeroStartUpAbilitySets)
	{
		if (!AbilitySet.IsValid()) continue;

		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);

		InASCToGive->GiveAbility(AbilitySpec);
	}
}
