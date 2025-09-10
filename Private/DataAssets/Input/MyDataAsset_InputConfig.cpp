// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Input/MyDataAsset_InputConfig.h"

UInputAction* UMyDataAsset_InputConfig::FindInputActionByTag(const FGameplayTag& InInputTag) const
{
	for (const FInputActionConfig& InputActionConfig : InputActions)
	{
		if (InputActionConfig.InputTag == InInputTag && InputActionConfig.InputAction)
		{
			return InputActionConfig.InputAction;
		}
	}
	return nullptr;
}
