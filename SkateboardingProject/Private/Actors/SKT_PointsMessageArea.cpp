// Fill out your copyright notice in the Description page of Project Settings.

//Engine Includes
#include "Actors/SKT_PointsMessageArea.h"

//Project Includes
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

// ---------------------------------------------------------------------------------------------------------------------
ASKT_PointsMessageArea::ASKT_PointsMessageArea()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComponent;

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ASKT_PointsMessageArea::OnBoxOverlapBegin);

	Message = FText::FromString("Message");
	Points = 0.0f;
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PointsMessageArea::BeginPlay()
{
	Super::BeginPlay();
	
}

// ---------------------------------------------------------------------------------------------------------------------
void ASKT_PointsMessageArea::OnBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{
		if (MessageWidgetClass)
		{
			MessageWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), MessageWidgetClass);
			if (MessageWidgetInstance)
			{
				MessageWidgetInstance->AddToViewport();
			}
		}
		// Call the Blueprint event to set the message and points
		BP_SetMessageAndPoints();
		
		Destroy();
	}
}


