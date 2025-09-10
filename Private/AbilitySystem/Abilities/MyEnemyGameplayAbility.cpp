// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/MyEnemyGameplayAbility.h"
#include "Character/MyEnemyCharacter.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "MyGameplayTags.h"

AMyEnemyCharacter* UMyEnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
    if (!CachedEnemyCharacter.IsValid())
    {
        CachedEnemyCharacter = Cast<AMyEnemyCharacter>(CurrentActorInfo->AvatarActor);
    }

    return CachedEnemyCharacter.IsValid() ? CachedEnemyCharacter.Get() : nullptr;
}

UMyEnemyCombatComponent* UMyEnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
    return GetEnemyCharacterFromActorInfo()->GetEnemyCombatComponent();
}

FGameplayEffectSpecHandle UMyEnemyGameplayAbility::MakeEnemyEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InEnemyBaseDamage)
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
        InEnemyBaseDamage
    );

    return EffectSpecHandle;
}
