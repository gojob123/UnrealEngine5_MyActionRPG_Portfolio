// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/GEExecCalc/MyGEExecCalc_DealDamage.h"
#include "AbilitySystem/MyAttributeSet.h"
#include "MyGameplayTags.h"

#include "MyDebugHelper.h"

FString str;

// 다시 공부
struct FDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(DefencePower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(TakeDamaged);

	FDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMyAttributeSet, AttackPower, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMyAttributeSet, DefencePower, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMyAttributeSet, TakeDamaged, Target, false);
	}
};

static const FDamageCapture& GetDamageCapture()
{
	static FDamageCapture DamageCapture;
	return DamageCapture;
}

UMyGEExecCalc_DealDamage::UMyGEExecCalc_DealDamage()
{
	RelevantAttributesToCapture.Add(GetDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetDamageCapture().DefencePowerDef);
	RelevantAttributesToCapture.Add(GetDamageCapture().TakeDamagedDef);
}

void UMyGEExecCalc_DealDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	const FGameplayEffectSpec& EffectSpec = ExecutionParams.GetOwningSpec();

	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.SourceTags = EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParameters.TargetTags = EffectSpec.CapturedTargetTags.GetAggregatedTags();

	float SourceAttackPower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetDamageCapture().AttackPowerDef, EvaluateParameters, SourceAttackPower);

	float BaseDamage = 0.f;
	int32 UsedLightAttackComboCount = 0;
	int32 HeavyAttackIndex = 0;
	int32 HeavyChargeAttackIndex = 0;
	int32 SkillAttackIndex = 0;
	int32 JumpAttackIndex = 0;

	for (const TPair<FGameplayTag, float>& TagMagnitude : EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Shared_SetByCaller_Damage))
		{
			BaseDamage = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Player_SetByCaller_AttackType_Light))
		{
			UsedLightAttackComboCount = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Player_SetByCaller_AttackType_Heavy_Attack))
		{
			HeavyAttackIndex = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Player_SetByCaller_AttackType_Heavy_Charge))
		{
			HeavyChargeAttackIndex = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Player_SetByCaller_AttackType_Skill))
		{
			SkillAttackIndex = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(GameplayTags::Player_SetByCaller_AttackType_JumpLightAttack))
		{
			JumpAttackIndex = TagMagnitude.Value;
		}
	}

	float TargetDefencePower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetDamageCapture().DefencePowerDef, EvaluateParameters, TargetDefencePower);

	// LightAttack은 콤보가 늘어날수록 공격력이 15퍼센트씩 증가
	if (UsedLightAttackComboCount != 0)
	{
		const float DamageIncreasePercent = (UsedLightAttackComboCount - 1) * 0.15f + 1.f;

		BaseDamage *= DamageIncreasePercent;
	}

	// HeavyAttack은 100퍼센트 증가
	if (HeavyAttackIndex != 0)
	{
		const float DamageIncreasePercent = HeavyAttackIndex * 1.f + 1.f;

		BaseDamage *= DamageIncreasePercent;
	}

	// HeavyChargeAttack은 200퍼센트 증가
	if (HeavyChargeAttackIndex != 0)
	{
		const float DamageIncreasePercent = HeavyChargeAttackIndex * 2.f + 1.f;

		BaseDamage *= DamageIncreasePercent;
	}

	// SkillAttack은 50퍼센트 증가
	if (SkillAttackIndex != 0)
	{
		const float DamageIncreasePercent = SkillAttackIndex * 0.5f + 1.f;

		BaseDamage *= DamageIncreasePercent;
	}

	// JumpAttack은 5퍼센트 증가
	if (JumpAttackIndex != 0)
	{
		const float DamageIncreasePercent = JumpAttackIndex * 0.05f + 1.f;

		BaseDamage *= DamageIncreasePercent;
	}

	// 최종 데미지 계산
	const float FinalDamage = BaseDamage * SourceAttackPower / TargetDefencePower;

	//str = TEXT("FinalDamage : ") + FString::SanitizeFloat(FinalDamage);
	//Debug::Print(str);

	if (FinalDamage > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				GetDamageCapture().TakeDamagedProperty,
				EGameplayModOp::Override,
				FinalDamage
			)
		);
	}
}
