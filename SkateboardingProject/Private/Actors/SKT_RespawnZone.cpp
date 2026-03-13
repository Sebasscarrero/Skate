// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/SKT_RespawnZone.h"
#include "Blueprint/UserWidget.h"
#include "Character/SKT_Character.h"
#include "Components/BoxComponent.h"
#include "GameFramework/PawnMovementComponent.h"

ASKT_RespawnZone::ASKT_RespawnZone()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComponent;

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ASKT_RespawnZone::OnBoxOverlapBegin);

	PointsToReduce = 20.f;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_RespawnZone::BeginPlay()
{
	Super::BeginPlay();
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_RespawnZone::OnBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{
		if (ActorRespawnLoc)
		{
			OtherActor->SetActorLocation(ActorRespawnLoc->GetActorLocation());

			if (const ASKT_Character* SkateCharacter = Cast<ASKT_Character>(OtherActor))
			{
				if (UPawnMovementComponent* MovementComp = SkateCharacter->GetMovementComponent())
				{
					MovementComp->Velocity = FVector::ZeroVector;
				}
			}
		}
		
		// Blueprint Implementable Event to handle the respawn logic in Blueprints
		BP_ReducePoints();
		
	}
}


