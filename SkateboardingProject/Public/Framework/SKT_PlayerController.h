// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// Engine Includes
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SKT_PlayerController.generated.h"

// Project Includes
struct FInputActionValue;
class UInputAction;
class UInputMappingContext;
class UStaticMeshComponent;
class ASKT_Character;

/**
 * Base Player Controller Class to Handle Character Logic
 */
UCLASS()
class SKATEBOARDINGPROJECT_API ASKT_PlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
	TObjectPtr<ASKT_Character> SkateCharacter;

	// Movement input value for the SKT_AnimInstance
	FVector2D MovementVector;
	float MoveForwardValue;
	float MoveRightValue;
	bool ShouldBrake;
	bool IsJumping;

private:
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> PlayerContext;
	
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputAction> MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> BoostAction;


	void Move(const FInputActionValue& InputActionValue);
	void MoveStop(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& Value);
	void Jump(const FInputActionValue& Value);
	void StopJumping(const FInputActionValue& Value);
	void Boost(const FInputActionValue& Value);

public:
	ASKT_PlayerController();

	// Getters for movement input values to use in the SKT_AnimInstance
	FVector2D GetMovementVector() const { return MovementVector; }
	float GetMoveForwardValue() const { return MoveForwardValue; }
	float GetMoveRightValue() const { return MoveRightValue; }
	bool GetShouldBrake() const { return ShouldBrake; }
	bool GetIsJumping() const { return IsJumping; }
};
