// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "MyGameplayAbility.generated.h"

class UMyPawnCombatComponent;
class UMyAbilitySystemComponent;
class UMyCharacterAnimInstance;

UENUM(BlueprintType)
enum class EAbilityActivationPolicy :uint8
{
	OnTrigger,
	OnGiven
};

UENUM(BlueprintType)
enum class ESuccessType : uint8
{
	Successful,
	Failed
};

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AnimInstance")
	UMyCharacterAnimInstance* AnimInstance;
	
protected:
	//~ Begin UGameplayAbility Interface
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface

	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	EAbilityActivationPolicy AbilityActivationPolicy = EAbilityActivationPolicy::OnTrigger;

	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	UMyPawnCombatComponent* GetPawnCombatComponentFromActorInfo() const;

	// Helper Function
	UFUNCTION(BlueprintPure, Category = "Ability")
	UMyAbilitySystemComponent* GetASCFromActorInfo() const;

	FActiveGameplayEffectHandle ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "Ability", meta = (DisplayName = "Apply Effect Spec Handle To Target", ExpandEnumAsExecs = "OutSuccessType"))
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, ESuccessType& OutSuccessType);

};
