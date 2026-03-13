// Fill out your copyright notice in the Description page of Project Settings.

//Engine Includes
#include "SkateboardingProject/Public/Character/SKT_Character.h"

//Project Includes
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/KismetMathLibrary.h"


// ---------------------------------------------------------------------------------------------------------------------
ASKT_Character::ASKT_Character()
{
	PrimaryActorTick.bCanEverTick = true;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	JumpStrengthIdle = 200.f;
	JumpStrengthSpeed = 500.f;
	CanDoTricks = false;

	RotationUpdateRate = 0.1f;  // Default update rate
	RotationDetectionThreshold = 10.0f;  // Default threshold (degrees per second)

	PreviousRotation = FRotator::ZeroRotator;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::BeginPlay()
{
	Super::BeginPlay();
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (CanDoTricks)
	{
		CheckRotation(DeltaSeconds);
	}
}

// ---------------------------------------------------------------------------------------------------------------------
FVector ASKT_Character::WheelTrace(FVector WheelLoc)
{
	FVector Start = WheelLoc + FVector(0.0f, 0.0f, 30.0f);
	FVector End = WheelLoc + FVector(0.0f, 0.0f, -30.0f); // Adjust the length as needed

	if (FHitResult HitResult; PerformLineTrace(Start, End, HitResult))
	{
		// Surface was hit
		return HitResult.Location;
	}
	
	return WheelLoc;
}

// ---------------------------------------------------------------------------------------------------------------------
bool ASKT_Character::PerformLineTrace(const FVector& Start, const FVector& End, FHitResult& OutHit) const
{
	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);

	// Perform the line trace
	bool bHit = World->LineTraceSingleByChannel(OutHit, Start, End, ECC_Camera, CollisionParams);
	
	return bHit;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::CheckRotation(float DeltaSeconds)
{
	FRotator CurrentRotation = GetActorRotation();
	FRotator RotationDelta = CurrentRotation - PreviousRotation;

	float YawRate = RotationDelta.Yaw / DeltaSeconds;
    
	// Check if yaw rate exceeds threshold
	if (FMath::Abs(YawRate) >= RotationDetectionThreshold)
	{
		BP_PlayerDoTricks();
	}

	// Update previous rotation for next tick
	PreviousRotation = CurrentRotation;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::RotateSkateboardToSurface(USkeletalMeshComponent* SkeletalMesh, FVector StartPoint, FVector EndPoint, FRotator SkateboardRotation, float DeltaTime)
{
	if (SkeletalMesh)
	{
		// Calculate the LookRotation
		FRotator LookRotation = UKismetMathLibrary::FindLookAtRotation(EndPoint, StartPoint);

		// Get the Skateboard Rotation
		FRotator SkateboardRot = SkeletalMesh->GetComponentTransform().GetRotation().Rotator();

		// Set the Skateboard Rotation with the new values from the hits
		FRotator NewRotation = FRotator(SkateboardRot.Pitch, SkateboardRot.Yaw, LookRotation.Pitch * -1.f);
		SkeletalMesh->SetWorldRotation(NewRotation);
	}
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::EnableTricks()
{
	CanDoTricks = true;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_Character::DisableTricks()
{
	CanDoTricks = false;
}


