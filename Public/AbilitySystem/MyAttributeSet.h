// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "MyAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

class IMyPawnUIInterface;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UMyAttributeSet();

	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, CurrentHealth);

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, MaxHealth);

	UPROPERTY(BlueprintReadOnly, Category = "Gauge")
	FGameplayAttributeData CurrentGauge;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, CurrentGauge);

	UPROPERTY(BlueprintReadOnly, Category = "Gauge")
	FGameplayAttributeData MaxGauge;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, MaxGauge);

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, AttackPower);

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData DefencePower;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, DefencePower);

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData TakeDamaged;
	ATTRIBUTE_ACCESSORS(UMyAttributeSet, TakeDamaged);

private:
	TWeakInterfacePtr<IMyPawnUIInterface> CachedPawnUIInterface;

};
