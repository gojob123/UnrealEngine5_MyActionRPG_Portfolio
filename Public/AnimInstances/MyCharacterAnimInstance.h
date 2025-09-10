// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/MyBaseAnimInstance.h"
#include "MyCharacterAnimInstance.generated.h"

class AMyBaseCharacter;
class UCharacterMovementComponent;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API UMyCharacterAnimInstance : public UMyBaseAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY()
	AMyBaseCharacter* OwningCharacter;

	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData")
	float GroundSpeed;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData")
	bool bHasAcceleration;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData")
	bool bIsFalling = false;

	// Strafing º¯¼ö
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData")
	float LocomotionDirection;

};
