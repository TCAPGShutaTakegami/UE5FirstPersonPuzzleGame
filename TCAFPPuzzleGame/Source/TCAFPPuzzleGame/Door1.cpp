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
	SlideDuration = 1.5f;
	bIsSliding = false;
	bIsClosing = false;
	bIsOpen = false;
	SlideElapsed = 0.f;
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
	if (bIsSliding || bIsOpen) {
		return;
	}
	bIsSliding = true;
	bIsClosing = false;

	if (SlideCurve) {
		SlideTimeline.PlayFromStart();
	}
	else {
		SlideElapsed = 0.f;
	}
}
void ADoor1::StartSlideDown() {
	if (bIsSliding || !bIsOpen) {
		return;
	}
	bIsSliding = true;
	bIsClosing = true;

	if (SlideCurve) {
		SlideTimeline.ReverseFromEnd();
	}
	else {
		SlideElapsed = SlideDuration;
	}
}
void ADoor1::OnSwitchActivated_Implementation() {
	StartSlideUp();
}
void ADoor1::TickFallbackSlide(float DeltaTime) {
	if (bIsClosing) {
		SlideElapsed = FMath::Max(SlideElapsed - DeltaTime, 0.f);
		const float Alpha = SlideElapsed / SlideDuration;
		UpdateSlideProgress(FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.f));
		if (Alpha <= 0.f) {
			OnSlideFinished();
		}
		return;
	}

	SlideElapsed = FMath::Min(SlideElapsed + DeltaTime, SlideDuration);
	const float Alpha = SlideElapsed / SlideDuration;
	UpdateSlideProgress(FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.f));

	if (Alpha >= 1.f) {
		OnSlideFinished();
	}
}
void ADoor1::UpdateSlideProgress(float value) {
	FVector NewLocation = InitialLocation;
	NewLocation.Z += SlideHeight * value;

	SetActorLocation(NewLocation);
}
void ADoor1::OnSlideFinished() {
	bIsSliding = false;
	if (bIsClosing) {
		bIsClosing = false;
		bIsOpen = false;
		SetActorLocation(InitialLocation);
		OnDoorClosed.Broadcast(this);
		return;
	}

	bIsOpen = true;
	OnDoorOpened.Broadcast(this);
}
void ADoor1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SlideTimeline.TickTimeline(DeltaTime);

	if (bIsSliding && !SlideCurve) {
		TickFallbackSlide(DeltaTime);
	}
}
