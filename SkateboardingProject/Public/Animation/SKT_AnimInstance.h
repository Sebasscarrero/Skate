// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SKT_AnimInstance.generated.h"

class ASKT_Character;
class ASKT_PlayerController;

/**
 * Base Class to handle the Animation Instance of the Skate Character
 */
UCLASS()
class SKATEBOARDINGPROJECT_API USKT_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	USKT_AnimInstance();
	
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:

	// Owning character and its controller

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	ASKT_Character* Character;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	ASKT_PlayerController* CharacterController;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float MoveForward;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float MoveRight;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float Speed;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool ShouldBrake;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool IsFalling;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool IsJumping;
};
