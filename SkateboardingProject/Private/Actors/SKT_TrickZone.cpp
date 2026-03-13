// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/SKT_TrickZone.h"

#include "Character/SKT_Character.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"

// ---------------------------------------------------------------------------------------------------------------------
ASKT_TrickZone::ASKT_TrickZone()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComponent;

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ASKT_TrickZone::OnBoxOverlapBegin);
	BoxComponent->OnComponentEndOverlap.AddDynamic(this, &ASKT_TrickZone::OnBoxOverlapEnd);
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_TrickZone::BeginPlay()
{
	Super::BeginPlay();
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_TrickZone::OnBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{
		if (ASKT_Character* SkateCharacter = Cast<ASKT_Character>(OtherActor))
		{
			SkateCharacter->EnableTricks();
		}
	}
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_TrickZone::OnBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{
		if (ASKT_Character* SkateCharacter = Cast<ASKT_Character>(OtherActor))
		{
			SkateCharacter->DisableTricks();
		}
	}
}


