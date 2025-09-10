// Fill out your copyright notice in the Description page of Project Settings.


#include "MyFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "Interfaces/MyPawnCombatInterface.h"
#include "GenericTeamAgentInterface.h"
#include "Kismet/KismetMathLibrary.h"
#include "MyGameplayTags.h"

UMyAbilitySystemComponent* UMyFunctionLibrary::GetASCFromActor(AActor* InActor)
{
    check(InActor);

    return Cast<UMyAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InActor));
}

void UMyFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
    UMyAbilitySystemComponent* ASC = GetASCFromActor(InActor);

    if (!ASC->HasMatchingGameplayTag(TagToAdd))
    {
        ASC->AddLooseGameplayTag(TagToAdd);
    }
}

void UMyFunctionLibrary::RemoveGameplayTagToActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
    UMyAbilitySystemComponent* ASC = GetASCFromActor(InActor);

    if (ASC->HasMatchingGameplayTag(TagToRemove))
    {
        ASC->RemoveLooseGameplayTag(TagToRemove);
    }
}

bool UMyFunctionLibrary::DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck)
{
    UMyAbilitySystemComponent* ASC = GetASCFromActor(InActor);

    return ASC->HasMatchingGameplayTag(TagToCheck);
}

void UMyFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, EConfirmType& OutConfirmType)
{
    OutConfirmType = DoesActorHaveTag(InActor, TagToCheck) ? EConfirmType::Yes : EConfirmType::No;
}

UMyPawnCombatComponent* UMyFunctionLibrary::GetPawnCombatComponentFromActor(AActor* InActor)
{
    //check(InActor);

    if (IMyPawnCombatInterface* PawnCombatInterface = Cast<IMyPawnCombatInterface>(InActor))
    {
        return PawnCombatInterface->GetPawnCombatComponent();
    }

    return nullptr;
}

UMyPawnCombatComponent* UMyFunctionLibrary::BP_GetPawnCombatComponentFromActor(AActor* InActor, EValidType& OutValidType)
{
    UMyPawnCombatComponent* CombatComponent = GetPawnCombatComponentFromActor(InActor);

    OutValidType = CombatComponent ? EValidType::Valid : EValidType::InValid;

    return CombatComponent;
}

bool UMyFunctionLibrary::IsTargetPawnHostile(APawn* OwningPawn, APawn* TargetPawn)
{
    check(OwningPawn && TargetPawn);

    IGenericTeamAgentInterface* OwningTeamAgent = Cast<IGenericTeamAgentInterface>(OwningPawn->GetController());
    IGenericTeamAgentInterface* TargetTeamAgent = Cast<IGenericTeamAgentInterface>(TargetPawn->GetController());

    if (OwningTeamAgent && TargetTeamAgent)
    {
        return OwningTeamAgent->GetGenericTeamId() != TargetTeamAgent->GetGenericTeamId();
    }

    return false;
}

FGameplayTag UMyFunctionLibrary::ComputeHitReactDirectionTag(AActor* InAttacker, AActor* InDefender, float& OutAngleDiff)
{
    check(InAttacker && InDefender);

    // 공격을 받는 Actor의 Forward Vector
    const FVector DefenderForward = InDefender->GetActorForwardVector();

    // 공격이 들어오는 방향을 Normalized
    const FVector AttackDirection = (InAttacker->GetActorLocation() - InDefender->GetActorLocation()).GetSafeNormal();

    const float DotResult = FVector::DotProduct(DefenderForward, AttackDirection);
    OutAngleDiff = UKismetMathLibrary::DegAcos(DotResult);

    const FVector CrossResult = FVector::CrossProduct(DefenderForward, AttackDirection);

    if (CrossResult.Z < 0.f)
    {
        OutAngleDiff *= -1.f;
    }

    if (OutAngleDiff >= -45.f && OutAngleDiff <= 45.f)
    {
        return GameplayTags::Shared_Status_HitReact_Front;
    }
    else if (OutAngleDiff < -45.f && OutAngleDiff >= -135.f)
    {
        return GameplayTags::Shared_Status_HitReact_Left;
    }
    else if (OutAngleDiff > 45.f && OutAngleDiff <= 135.f)
    {
        return GameplayTags::Shared_Status_HitReact_Right;
    }
    else if (OutAngleDiff < -135.f || OutAngleDiff > 135.f)
    {
        return GameplayTags::Shared_Status_HitReact_Back;
    }

    return GameplayTags::Shared_Status_HitReact_Front;
}

bool UMyFunctionLibrary::ApplyGameplayEffectSpecHandleToTargetActor(AActor* InInstigater, AActor* InTargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
    UMyAbilitySystemComponent* SourceASC = GetASCFromActor(InInstigater);
    UMyAbilitySystemComponent* TargetASC = GetASCFromActor(InTargetActor);

    FActiveGameplayEffectHandle ActiveGameplayEffectHandle = SourceASC->ApplyGameplayEffectSpecToTarget(*InSpecHandle.Data, TargetASC);

    return ActiveGameplayEffectHandle.WasSuccessfullyApplied();
}
