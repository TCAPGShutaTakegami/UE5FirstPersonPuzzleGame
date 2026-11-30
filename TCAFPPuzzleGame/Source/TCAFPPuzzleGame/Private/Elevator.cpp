#include "Elevator.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float EndpointPauseSeconds = 1.0f;
}

AElevator::AElevator()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Platform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform"));
	SetRootComponent(Platform);
	Platform->SetMobility(EComponentMobility::Movable);
	Platform->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlatformMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (PlatformMesh.Succeeded()) {
		Platform->SetStaticMesh(PlatformMesh.Object);
	}
	Platform->SetRelativeScale3D(FVector(2.0, 2.0, 0.2));
}

void AElevator::BeginPlay()
{
	InitialLocation = GetActorLocation();
	Super::BeginPlay();
}

void AElevator::MoveToTop()
{
	StopCycling();
	StartMove(InitialLocation + FVector(0.0, 0.0, FMath::Max(0.0f, TravelHeight)));
}

void AElevator::MoveToBottom()
{
	StopCycling();
	StartMove(InitialLocation + FVector(0.0, 0.0, FMath::Min(0.0f, TravelHeight)));
}

void AElevator::OnSwitchActivated_Implementation()
{
	if (bIsCycling || FMath::IsNearlyZero(TravelHeight)) {
		return;
	}

	OffsetLocation = InitialLocation + FVector(0.0, 0.0, TravelHeight);
	bIsCycling = true;
	bNextMoveToOffset = !GetActorLocation().Equals(OffsetLocation);
	FinishMove();
}

void AElevator::MoveToNextEndpoint()
{
	const FVector Destination = bNextMoveToOffset ? OffsetLocation : InitialLocation;
	bNextMoveToOffset = !bNextMoveToOffset;
	StartMove(Destination);
}

void AElevator::StopCycling()
{
	bIsCycling = false;
	GetWorldTimerManager().ClearTimer(EndpointPauseTimer);
}

void AElevator::StartMove(const FVector& Destination)
{
	if (IsActorTickEnabled() && TargetLocation.Equals(Destination)) {
		return;
	}

	StartLocation = GetActorLocation();
	if (StartLocation.Equals(Destination)) {
		FinishMove();
		return;
	}

	TargetLocation = Destination;
	Elapsed = 0.0f;
	MoveDuration = FMath::Max(TravelDuration, 0.01f);
	SetActorTickEnabled(true);
}

void AElevator::FinishMove()
{
	SetActorTickEnabled(false);
	if (bIsCycling) {
		GetWorldTimerManager().SetTimer(EndpointPauseTimer, this, &AElevator::MoveToNextEndpoint, EndpointPauseSeconds);
	}
}

void AElevator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Elapsed += DeltaSeconds;
	const float Alpha = FMath::Clamp(Elapsed / MoveDuration, 0.0f, 1.0f);
	SetActorLocation(FMath::InterpEaseInOut(StartLocation, TargetLocation, Alpha, 2.0f));
	if (Alpha >= 1.0f) {
		FinishMove();
	}
}
