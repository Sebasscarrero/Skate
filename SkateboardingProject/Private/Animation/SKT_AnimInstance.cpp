// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/SKT_AnimInstance.h"

#include "Character/SKT_Character.h"
#include "Framework/SKT_PlayerController.h"
#include "GameFramework/PawnMovementComponent.h"

// ---------------------------------------------------------------------------------------------------------------------
USKT_AnimInstance::USKT_AnimInstance()
{
	Character = nullptr;
	CharacterController = nullptr;
	MoveForward = 0.0f;
	MoveRight = 0.0f;
	Speed = 0.0f;
}

// ---------------------------------------------------------------------------------------------------------------------
void USKT_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	if (!TryGetPawnOwner())
	{
		return;
	}
	
	Character = Cast<ASKT_Character>(TryGetPawnOwner());
	CharacterController = Cast<ASKT_PlayerController>(Character->GetController());
	
}

// ---------------------------------------------------------------------------------------------------------------------
void USKT_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	// Get the character and controller if they are not already set
	if (!Character)
	{
		Character = Cast<ASKT_Character>(TryGetPawnOwner());
	}
    
	if (Character && !CharacterController)
	{
		CharacterController = Cast<ASKT_PlayerController>(Character->GetController());
	}

	// Ensure both Character and CharacterController are valid before accessing their members
	if (Character && CharacterController)
	{
		MoveForward = CharacterController->GetMovementVector().Y;
		MoveRight = CharacterController->GetMovementVector().X;

		FVector CharacterVelocity = Character->GetVelocity();
		CharacterVelocity.Z = 0; // Ignore vertical velocity
		Speed = CharacterVelocity.Size();

		ShouldBrake = CharacterController->GetShouldBrake();

		IsFalling = Character->GetMovementComponent()->IsFalling();

		IsJumping = CharacterController->GetIsJumping();
	}
}


