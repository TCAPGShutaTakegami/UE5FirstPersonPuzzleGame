#include "Door1.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "UObject/ConstructorHelpers.h"

ADoor1::ADoor1()
{
	PrimaryActorTick.bCanEverTick = true;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	RootComponent = DoorMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshAsset.Succeeded()) {
		DoorMesh->SetStaticMesh(CubeMeshAsset.Object);
	}

	SlideHeight = 300.f;
}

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
void ADoor1::OnSlideFinished() {
}
void ADoor1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SlideTimeline.TickTimeline(DeltaTime);
}

