// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MyHeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/Input/MyDataAsset_InputConfig.h"
#include "Components/Input/MyInputComponent.h"
#include "MyGameplayTags.h"
#include "AbilitySystem/MyAbilitySystemComponent.h"
#include "DataAssets/StartUpData/MyDataAsset_BaseStartUpData.h"
#include "Components/Combat/MyHeroCombatComponent.h"
#include "Components/UI/MyHeroUIComponent.h"
#include "MyFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"

#include "MyDebugHelper.h"

AMyHeroCharacter::AMyHeroCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 350.f;
	CameraBoom->SocketOffset = FVector(0.f, 0.f, 100.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	HeroCombatComponent = CreateDefaultSubobject<UMyHeroCombatComponent>(TEXT("HeroCombatComponent"));

	HeroUIComponent = CreateDefaultSubobject<UMyHeroUIComponent>(TEXT("HeroUIComponent"));
}

UMyPawnCombatComponent* AMyHeroCharacter::GetPawnCombatComponent() const
{
	return HeroCombatComponent;
}

UMyPawnUIComponent* AMyHeroCharacter::GetPawnUIComponent() const
{
	return HeroUIComponent;
}

UMyHeroUIComponent* AMyHeroCharacter::GetHeroUIComponent() const
{
	return HeroUIComponent;
}

void AMyHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);

	UMyInputComponent* MyInputComponent = CastChecked<UMyInputComponent>(PlayerInputComponent);

	// InputActions
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_Jump, ETriggerEvent::Started, this, &ACharacter::Jump);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_Run, ETriggerEvent::Triggered, this, &ThisClass::Input_Run_Pressed);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_Run, ETriggerEvent::Completed, this, &ThisClass::Input_Run_Released);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_SwitchTarget, ETriggerEvent::Triggered, this, &ThisClass::Input_SwitchTargetTriggered);
	MyInputComponent->BindInputAction(InputConfigDataAsset, GameplayTags::InputTag_SwitchTarget, ETriggerEvent::Completed, this, &ThisClass::Input_SwitchTargetCompleted);

	// AbilityInputActions
	MyInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityPressed, &ThisClass::Input_AbilityReleased);
}

void AMyHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// LoadSynchronous 동기 방식
	if (!CharacterStartUpData.IsNull())
	{
		if (UMyDataAsset_BaseStartUpData* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(AbilitySystemComponent);
		}
	}
}

void AMyHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	// TargetLock 상태에서는 걷는 속도 감소 (달리기는 그대로)
	if (UMyFunctionLibrary::DoesActorHaveTag(this, GameplayTags::Player_Status_TargetLock))
	{
		GetCharacterMovement()->MaxWalkSpeed = 200.f;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = 400.f;
	}

	// 카메라 방향 기준으로 Forward 방향을 구하기 위해 RotateVector를 사용
	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);

		AddMovementInput(ForwardDirection, MovementVector.Y);
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection, MovementVector.X);
	}

	if (ActiveTags.HasTag(GameplayTags::InputTag_Run))
	{
		GetCharacterMovement()->MaxWalkSpeed = 600.f;
	}
}

void AMyHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}

	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AMyHeroCharacter::Input_Run_Pressed(const FInputActionValue& InputActionValue)
{
	ActiveTags.AddTag(GameplayTags::InputTag_Run);
}

void AMyHeroCharacter::Input_Run_Released(const FInputActionValue& InputActionValue)
{
	ActiveTags.RemoveTag(GameplayTags::InputTag_Run);
}

void AMyHeroCharacter::Input_SwitchTargetTriggered(const FInputActionValue& InputActionValue)
{
	SwitchDirection = InputActionValue.Get<FVector2D>();
}

void AMyHeroCharacter::Input_SwitchTargetCompleted(const FInputActionValue& InputActionValue)
{
	FGameplayEventData Data;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		this,
		SwitchDirection.X > 0.f ? GameplayTags::Player_Event_SwitchTarget_Right : GameplayTags::Player_Event_SwitchTarget_Left,
		Data
	);
}

void AMyHeroCharacter::Input_AbilityPressed(FGameplayTag InInputTag)
{
	AbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AMyHeroCharacter::Input_AbilityReleased(FGameplayTag InInputTag)
{
	AbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}

