// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SKT_RespawnZone.generated.h"

class UBoxComponent;

UCLASS()
class SKATEBOARDINGPROJECT_API ASKT_RespawnZone : public AActor
{
	GENERATED_BODY()
	
public:	
	ASKT_RespawnZone();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* BoxComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Respawn")
	AActor* ActorRespawnLoc;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widgets")
	UUserWidget* PointsWidgetInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Respawn")
	float PointsToReduce;

	// Blueprint Implementable Event to handle setting the text and points in Blueprints
	UFUNCTION(BlueprintImplementableEvent, Category = "Widget Actions")
	void BP_ReducePoints();
	

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void OnBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						   bool bFromSweep, const FHitResult& SweepResult);



};
