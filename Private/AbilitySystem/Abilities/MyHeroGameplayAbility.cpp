// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MyHeroGameplayAbility.h"
#include "Character/MyHeroCharacter.h"
#include "Controller/MyHeroController.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "MyGameplayTags.h"

AMyHeroCharacter* UMyHeroGameplayAbility::GetHeroCharacterFromActorInfo()
{
    if (!CachedHeroCharacter.IsValid())
    {
        CachedHeroCharacter = Cast<AMyHeroCharacter>(CurrentActorInfo->AvatarActor);
    }
    
    return CachedHeroCharacter.IsValid() ? CachedHeroCharacter.Get() : nullptr;
}

AMyHeroController* UMyHeroGameplayAbility::GetHeroControllerFromActorInfo()
{
    if (!CachedHeroController.IsValid())
    {
        CachedHeroController = Cast<AMyHeroController>(CurrentActorInfo->PlayerController);
    }

    return CachedHeroController.IsValid() ? CachedHeroController.Get() : nullptr;
}

UMyHeroCombatComponent* UMyHeroGameplayAbility::GetHeroCombatComponentFromActorInfo()
{
    return GetHeroCharacterFromActorInfo()->GetHeroCombatComponent();
}

// 다시 공부
FGameplayEffectSpecHandle UMyHeroGameplayAbility::MakeHeroEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponDamage, FGameplayTag InCurrentAttackTypeTag, int32 InUsedComboCountOrAttackIndex)
{
    check(EffectClass);

    FGameplayEffectContextHandle ContextHandle = GetASCFromActorInfo()->MakeEffectContext();
    ContextHandle.SetAbility(this);
    ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
    ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

    FGameplayEffectSpecHandle EffectSpecHandle = GetASCFromActorInfo()->MakeOutgoingSpec(
        EffectClass,
        1.f,
        ContextHandle
    );

    EffectSpecHandle.Data->SetSetByCallerMagnitude(
        GameplayTags::Shared_SetByCaller_Damage,
        InWeaponDamage
    );

    if (InCurrentAttackTypeTag.IsValid())
    {
        EffectSpecHandle.Data->SetSetByCallerMagnitude(InCurrentAttackTypeTag, InUsedComboCountOrAttackIndex);
    }

    return EffectSpecHandle;
}
