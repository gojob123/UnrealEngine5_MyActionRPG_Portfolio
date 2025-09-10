// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/MyBaseAnimInstance.h"
#include "MyFunctionLibrary.h"

bool UMyBaseAnimInstance::DoesOwnerHaveTag(FGameplayTag TagToCheck) const
{
    if (APawn* OwningPawn = TryGetPawnOwner())
    {
        return UMyFunctionLibrary::DoesActorHaveTag(OwningPawn, TagToCheck);
    }

    return false;
}
