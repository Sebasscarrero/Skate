// Fill out your copyright notice in the Description page of Project Settings.

//Engine Includes
#include "SkateboardingProject/Public/Framework/SKT_PlayerController.h"

//Project Includes
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "FrameTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SkateboardingProject/Public/Character/SKT_Character.h"

// ---------------------------------------------------------------------------------------------------------------------
ASKT_PlayerController::ASKT_PlayerController()
{
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	SkateCharacter = Cast<ASKT_Character>(GetPawn());

	// Configure character movement
	SkateCharacter->GetCharacterMovement()->bOrientRotationToMovement = true; 	
	SkateCharacter->GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); 
	
	if (!PlayerContext)
	{
		return;
	}
	
	if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		InputSubsystem->AddMappingContext(PlayerContext, 0);
	}

	
	if (!SkateCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("Error - SkateCharacter SM not valid in ASKT_PlayerController::BeginPlay()"));
		return;
	}

}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASKT_PlayerController::Move);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ASKT_PlayerController::MoveStop);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASKT_PlayerController::Look);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ASKT_PlayerController::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ASKT_PlayerController::StopJumping);
	EnhancedInputComponent->BindAction(BoostAction, ETriggerEvent::Triggered, this, &ASKT_PlayerController::Boost);

}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::Move(const FInputActionValue& InputActionValue)
{

	// Update movement vector
	MovementVector = InputActionValue.Get<FVector2D>();

	// Handle movement input
	const float TurningMultiplier = 0.5f;
	float FixedRightValue = MovementVector.X * TurningMultiplier;

	if (MovementVector.Y > 0.f && !SkateCharacter->CanDoTricks)
	{
		// Moving forward
		const FRotator Rotation = SkateCharacter->GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		SkateCharacter->AddMovementInput(ForwardDirection, MovementVector.Y);
		ShouldBrake = false;
	}
	else if (MovementVector.Y < 0.f && !SkateCharacter->CanDoTricks)
	{
		if (!SkateCharacter->GetMovementComponent()->IsFalling())
		{
			const float BrakeStrength = 0.98f; // Adjust this value to control braking intensity
			SkateCharacter->GetMovementComponent()->Velocity = SkateCharacter->GetVelocity() * BrakeStrength;
			ShouldBrake = true;
		}
	}

	if (SkateCharacter->CanDoTricks)
	{
		const FRotator Rotation = SkateCharacter->GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		SkateCharacter->AddMovementInput(ForwardDirection, MovementVector.Y);
		SkateCharacter->AddMovementInput(RightDirection, MovementVector.X);
	}
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::MoveStop(const FInputActionValue& InputActionValue)
{
	MovementVector = FVector2D::ZeroVector;
	ShouldBrake = false;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (SkateCharacter->GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		SkateCharacter->AddControllerYawInput(LookAxisVector.X);
		SkateCharacter->AddControllerPitchInput(LookAxisVector.Y);
	}
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::Jump(const FInputActionValue& Value)
{
	if (SkateCharacter)
	{
		// Check if the character can jump
		if (SkateCharacter->CanJump())
		{
			// Get the character's movement component
			UCharacterMovementComponent* MovementComp = SkateCharacter->GetCharacterMovement();

			FVector CharacterVelocity = SkateCharacter->GetVelocity();
			CharacterVelocity.Z = 0; // Ignore vertical velocity
			float Speed = CharacterVelocity.Size();

			MovementComp->JumpZVelocity = (Speed > 300.f) ? SkateCharacter->JumpStrengthSpeed : SkateCharacter->JumpStrengthIdle;
			
			// Perform the jump
			MovementComp->DoJump(true); // true = bClientSimulation (simulate the jump locally)

			if (MovementComp->IsFalling())
			{
				// Character is jumping and the falling
				IsJumping = true;
			}
			
		}
	}
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::StopJumping(const FInputActionValue& Value)
{
	IsJumping = false;

	if (SkateCharacter)
	{
		UCharacterMovementComponent* MovementComp = SkateCharacter->GetCharacterMovement();
		
		// Check if the character is considered falling after stopping jumping
		if (!MovementComp->IsFalling())
		{
			IsJumping = false;
		}
	}
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PlayerController::Boost(const FInputActionValue& Value)
{
	if (MovementVector.Y == 1.0f) // Boost if we are moving
	{
		if (UCharacterMovementComponent* MovementComp = Cast<UCharacterMovementComponent>(SkateCharacter->GetMovementComponent()))
		{
			FVector ForwardImpulse = SkateCharacter->GetActorForwardVector() * 250.0f; //Boost Force
			MovementComp->AddImpulse(ForwardImpulse, true);
		}
	}
}
