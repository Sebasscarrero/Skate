// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKT_PointsMessageArea.generated.h"

class UBoxComponent;

UCLASS()
class SKATEBOARDINGPROJECT_API ASKT_PointsMessageArea : public AActor
{
	GENERATED_BODY()
	
public:    
	// Sets default values for this actor's properties
	ASKT_PointsMessageArea();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:    
	
	// Box Collision Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* BoxComponent;

	// Blueprint Widgets
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	TSubclassOf<UUserWidget> MessageWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	UUserWidget* MessageWidgetInstance;
	
	// Blueprint Implementable Event to handle setting the text and points in Blueprints
	UFUNCTION(BlueprintImplementableEvent, Category = "Widget Actions")
	void BP_SetMessageAndPoints();
	
	// Editable properties for message and points
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MessageArea")
	FText Message;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MessageArea")
	float Points;

private:
	UFUNCTION()
	void OnBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						   bool bFromSweep, const FHitResult& SweepResult);


	

};
