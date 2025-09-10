// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/MyBaseCharacter.h"
#include "GameplayTagContainer.h"
#include "MyHeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UMyDataAsset_InputConfig;
struct FInputActionValue;
class UMyHeroCombatComponent;
class UMyHeroUIComponent;

/**
 * 
 */
UCLASS()
class MYACTIONRPG_API AMyHeroCharacter : public AMyBaseCharacter
{
	GENERATED_BODY()

public:
	AMyHeroCharacter();

	//~ Begin IMyPawnCombatInterface Interface
	virtual UMyPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End IMyPawnCombatInterface Interface
	
	//~ Begin IMyPawnUIInterface Interface
	virtual UMyPawnUIComponent* GetPawnUIComponent() const override;
	virtual UMyHeroUIComponent* GetHeroUIComponent() const override;
	//~ End IMyPawnUIInterface Interface

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//~ Begin APawn Interface
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	// 달리는 중인지 아닌지 판단하기 위한 변수
	UPROPERTY()
	FGameplayTagContainer ActiveTags;

private:

#pragma region CameraComponents

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	UMyHeroCombatComponent* HeroCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	UMyHeroUIComponent* HeroUIComponent;

#pragma endregion

#pragma region Inputs

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UMyDataAsset_InputConfig* InputConfigDataAsset;

	// InputActions
	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_Run_Pressed(const FInputActionValue& InputActionValue);
	void Input_Run_Released(const FInputActionValue& InputActionValue);
	void Input_SwitchTargetTriggered(const FInputActionValue& InputActionValue);
	void Input_SwitchTargetCompleted(const FInputActionValue& InputActionValue);
	
	FVector2D SwitchDirection = FVector2D::ZeroVector;

	// AbilityInputActions
	void Input_AbilityPressed(FGameplayTag InInputTag);
	void Input_AbilityReleased(FGameplayTag InInputTag);

#pragma endregion

public:
	FORCEINLINE UMyHeroCombatComponent* GetHeroCombatComponent() { return HeroCombatComponent; }

};
