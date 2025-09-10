// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyBasePawnExtensionComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MYACTIONRPG_API UMyBasePawnExtensionComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	template <class T>
	T* GetOwningPawn() const
	{
		//static_assert(TPointerIsConvertibleFromTo<T, APawn>::Value, "Failed");
		return CastChecked<T>(GetOwner());
	}

	APawn* GetOwningPawn() const
	{
		return GetOwningPawn<APawn>();
	}

	template <class T>
	T* GetOwningController() const
	{
		//static_assert(TPointerIsConvertibleFromTo<T, AController>::Value, "Failed");
		return GetOwningPawn<APawn>()->GetController<T>();
	}

};
