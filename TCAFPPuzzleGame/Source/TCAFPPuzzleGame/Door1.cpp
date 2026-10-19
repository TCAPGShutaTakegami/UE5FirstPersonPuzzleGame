// Fill out your copyright notice in the Description page of Project Settings.


#include "Door1.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
ADoor1::ADoor1()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	RootComponent = DoorMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshAsset.Succeeded()) {
		DoorMesh->SetStaticMesh(CubeMeshAsset.Object);
	}

	SlideHeight = 300.f;
}

// Called when the game starts or when spawned
void ADoor1::BeginPlay()
{
	Super::BeginPlay();

	InitialLocation = GetActorLocation();

	if (SlideCurve) {
		FOnTimelineFloat ProgressUpdate;
		ProgressUpdate.BindUFunction(this, FName("UpdateSlideProgress"));
		SlideTimeline.AddInterpFloat(SlideCurve, ProgressUpdate);

		FOnTimelineEvent FinishedEvent;
		FinishedEvent.BindUFunction(this, FName("OnSlideFinished"));
		SlideTimeline.SetTimelineFinishedFunc(FinishedEvent);
	}
	
}
void ADoor1::StartSlideUp() {
	if (SlideCurve) {
		SlideTimeline.PlayFromStart();
	}
	else {
		FVector TargetLoc = InitialLocation + FVector(0.0f, 0.0f, SlideHeight);
		SetActorLocation(TargetLoc);
	}
}
void ADoor1::UpdateSlideProgress(float value) {
	FVector NewLocation = InitialLocation;
	NewLocation.Z += SlideHeight * value;

	SetActorLocation(NewLocation);
}
// Called every frame
void ADoor1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SlideTimeline.TickTimeline(DeltaTime);
}

