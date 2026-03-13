
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SKT_Character.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USkeletalMeshComponent;

UCLASS()
class SKATEBOARDINGPROJECT_API ASKT_Character : public ACharacter
{
	GENERATED_BODY()

public:
	ASKT_Character();
	
	// To add mapping context
	virtual void BeginPlay();

	virtual void Tick(float DeltaSeconds) override;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	// BlueprintCallable function to perform the wheel trace
	UFUNCTION(BlueprintCallable, Category="WheelTrace")
	FVector WheelTrace(FVector WheelLoc);

	// BlueprintCallable function to interpolate rotation
	UFUNCTION(BlueprintCallable, Category="Skate")
	void RotateSkateboardToSurface(USkeletalMeshComponent* SkeletalMesh, FVector StartPoint, FVector EndPoint, FRotator SkateboardRotation, float DeltaTime);

	float JumpStrengthIdle;
	float JumpStrengthSpeed;

	UFUNCTION(BlueprintCallable, Category = "Skate")
	void EnableTricks();

	UFUNCTION(BlueprintCallable, Category = "Skate")
	void DisableTricks();

	UPROPERTY(BlueprintReadOnly, Category = "Skate")
	bool CanDoTricks;
	
	// Update rate for rotation check (in seconds)
	UPROPERTY(EditAnywhere, Category = "Rotation")
	float RotationUpdateRate;

	// Threshold angle change to detect rotation (in degrees per second)
	UPROPERTY(EditAnywhere, Category = "Rotation")
	float RotationDetectionThreshold;

	// Blueprint Implementable Event to handle points when player do tricks
	UFUNCTION(BlueprintImplementableEvent, Category = "Widget Actions")
	void BP_PlayerDoTricks();
	
private:
	// Function to perform line trace by channel
	bool PerformLineTrace(const FVector& Start, const FVector& End, FHitResult& OutHit) const;

	FRotator PreviousRotation;

	// Function to check if character is rotating
	void CheckRotation(float DeltaSeconds);
	

};

