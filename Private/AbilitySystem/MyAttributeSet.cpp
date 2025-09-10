// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/MyAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "MyFunctionLibrary.h"
#include "MyGameplayTags.h"
#include "Interfaces/MyPawnUIInterface.h"
#include "Components/UI/MyPawnUIComponent.h"
#include "Components/UI/MyHeroUIComponent.h"

#include "MyDebugHelper.h"

UMyAttributeSet::UMyAttributeSet()
{
	InitCurrentHealth(1.f);
	InitMaxHealth(1.f);
	InitCurrentGauge(1.f);
	InitMaxGauge(1.f);
	InitAttackPower(1.f);
	InitDefencePower(1.f);
}

void UMyAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	// UI Code
	if (!CachedPawnUIInterface.IsValid())
	{
		CachedPawnUIInterface = TWeakInterfacePtr<IMyPawnUIInterface>(Data.Target.GetAvatarActor());
	}
	UMyPawnUIComponent* PawnUIComponent = CachedPawnUIInterface->GetPawnUIComponent();

	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		const float NewCurrentHealth = FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth());

		SetCurrentHealth(NewCurrentHealth);

		// UI Broadcast
		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth() / GetMaxHealth());
	}

	if (Data.EvaluatedData.Attribute == GetCurrentGaugeAttribute())
	{
		const float NewCurrentGauge = FMath::Clamp(GetCurrentGauge(), 0.f, GetMaxGauge());

		SetCurrentGauge(NewCurrentGauge);

		if (GetCurrentGauge() == GetMaxGauge())
		{
			UMyFunctionLibrary::AddGameplayTagToActorIfNone(Data.Target.GetAvatarActor(), GameplayTags::Player_Status_Gauge_Full);
		}
		else if (GetCurrentGauge() == 0.f)
		{
			UMyFunctionLibrary::RemoveGameplayTagToActorIfFound(Data.Target.GetAvatarActor(), GameplayTags::Player_Status_Gauge_Full);
		}
		else
		{
			UMyFunctionLibrary::RemoveGameplayTagToActorIfFound(Data.Target.GetAvatarActor(), GameplayTags::Player_Status_Gauge_Full);
			UMyFunctionLibrary::RemoveGameplayTagToActorIfFound(Data.Target.GetAvatarActor(), GameplayTags::Player_Status_Gauge_None);
		}

		// UI Broadcast (Only Hero)
		if (UMyHeroUIComponent* HeroUIComponent = CachedPawnUIInterface->GetHeroUIComponent())
		{
			HeroUIComponent->OnCurrentGaugeChanged.Broadcast(GetCurrentGauge() / GetMaxGauge());
		}
	}

	// 실제로 데미지를 받았을 때
	if (Data.EvaluatedData.Attribute == GetTakeDamagedAttribute())
	{
		const float PreHealth = GetCurrentHealth();
		const float Damaged = GetTakeDamaged();

		const float NewCurrentHealth = FMath::Clamp(PreHealth - Damaged, 0.f, GetMaxHealth());

		SetCurrentHealth(NewCurrentHealth);

		/*const FString Str = FString::Printf(
			TEXT("PreHealth : %f, Damaged : %f, NewCurrentHealth : %f"),
			PreHealth,
			Damaged,
			NewCurrentHealth
		);

		Debug::Print(Str);*/

		// UI Broadcast
		PawnUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth() / GetMaxHealth());

		if (GetCurrentHealth() == 0.f)
		{
			UMyFunctionLibrary::AddGameplayTagToActorIfNone(Data.Target.GetAvatarActor(), GameplayTags::Shared_Status_Dead);
		}
	}
}
