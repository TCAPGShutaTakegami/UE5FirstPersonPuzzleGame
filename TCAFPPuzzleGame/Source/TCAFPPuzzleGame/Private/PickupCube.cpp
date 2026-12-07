#include "PickupCube.h"

#include "PickupCubeInteractionSubsystem.h"
#include "TCAFPPuzzleGameCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

static APlayerController* GetPickupCubeLocalPlayerController(AActor* Actor)
{
	const APawn* Pawn = Cast<APawn>(Actor);
	APlayerController* PlayerController = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	return (PlayerController && PlayerController->IsLocalController()) ? PlayerController : nullptr;
}

APickupCube::APickupCube()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
	RootComponent = CubeMesh;
	CubeMesh->SetMobility(EComponentMobility::Movable);
	CubeMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	CubeMesh->SetRelativeScale3D(FVector(0.4f));

	InteractRange = CreateDefaultSubobject<USphereComponent>(TEXT("InteractRange"));
	InteractRange->SetupAttachment(RootComponent);
	InteractRange->InitSphereRadius(180.0f);
	InteractRange->SetCollisionProfileName(TEXT("Trigger"));
	InteractRange->OnComponentBeginOverlap.AddDynamic(this, &APickupCube::OnInteractRangeBeginOverlap);
	InteractRange->OnComponentEndOverlap.AddDynamic(this, &APickupCube::OnInteractRangeEndOverlap);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshAsset.Succeeded()) {
		CubeMesh->SetStaticMesh(CubeMeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> CubeMaterialAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (CubeMaterialAsset.Succeeded()) {
		CubeMesh->SetMaterial(0, CubeMaterialAsset.Object);
	}
}

void APickupCube::BeginPlay()
{
	Super::BeginPlay();

	if (!bHeld && CubeMesh) {
		CubeMesh->SetSimulatePhysics(true);
	}
}

void APickupCube::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld()) {
		if (UPickupCubeInteractionSubsystem* InteractionSubsystem = World->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
			InteractionSubsystem->RemoveCandidate(this);
			InteractionSubsystem->ClearHeld(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

bool APickupCube::Pickup(APawn* Pawn)
{
	if (bHeld || !Pawn || !CubeMesh) {
		return false;
	}

	UCameraComponent* Camera = Pawn->FindComponentByClass<UCameraComponent>();
	if (!Camera) {
		return false;
	}

	bHeld = true;
	Holder = Pawn;
	ReleaseVelocityAppliesLeft = 0;
	bHasLookSample = false;
	YawRate = 0.0f;
	PitchRate = 0.0f;
	LastControlRotation = Pawn->GetControlRotation();
	SetActorTickEnabled(true);

	if (UPickupCubeInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
		InteractionSubsystem->SetHeld(this);
		InteractionSubsystem->RemoveCandidate(this);
	}

	CubeMesh->SetSimulatePhysics(false);
	CubeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttachToComponent(Camera, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	SetActorRelativeLocation(FVector(HoldDistance, 0.0f, 0.0f));
	SetActorRelativeRotation(FRotator::ZeroRotator);
	ReceivePickedUp();
	return true;
}

void APickupCube::Throw()
{
	if (!bHeld || !CubeMesh) {
		return;
	}

	APawn* Pawn = Holder.Get();
	UCameraComponent* Camera = Pawn ? Pawn->FindComponentByClass<UCameraComponent>() : nullptr;
	const FVector ReleaseVelocity = GetReleaseVelocity(Pawn, Camera);

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	bHeld = false;
	Holder = nullptr;

	CubeMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CubeMesh->SetSimulatePhysics(true);
	ReleaseVelocityToApply = ReleaseVelocity;
	ReleaseVelocityAppliesLeft = 5;
	SetActorTickEnabled(true);
	CubeMesh->SetPhysicsLinearVelocity(ReleaseVelocity, false);
	CubeMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	CubeMesh->WakeAllRigidBodies();

	if (UPickupCubeInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
		InteractionSubsystem->ClearHeld(this);
	}

	ReceiveThrown();
	RefreshOverlapCandidate();
}

void APickupCube::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bHeld) {
		SampleLook(Holder.Get(), DeltaSeconds);
	}

	if (ReleaseVelocityAppliesLeft > 0 && CubeMesh) {
		CubeMesh->SetPhysicsLinearVelocity(ReleaseVelocityToApply, false);
		CubeMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
		--ReleaseVelocityAppliesLeft;
	}

	if (!bHeld && ReleaseVelocityAppliesLeft <= 0) {
		SetActorTickEnabled(false);
	}
}

void APickupCube::SampleLook(APawn* Pawn, float DeltaSeconds)
{
	if (!Pawn || DeltaSeconds <= KINDA_SMALL_NUMBER) {
		return;
	}

	const FRotator CurrentRotation = Pawn->GetControlRotation();
	if (bHasLookSample) {
		const float YawDelta = FMath::FindDeltaAngleDegrees(LastControlRotation.Yaw, CurrentRotation.Yaw);
		const float PitchDelta = FMath::FindDeltaAngleDegrees(LastControlRotation.Pitch, CurrentRotation.Pitch);
		const float Blend = 1.0f - FMath::Exp(-DeltaSeconds / 0.08f);
		YawRate = FMath::Lerp(YawRate, YawDelta / DeltaSeconds, Blend);
		PitchRate = FMath::Lerp(PitchRate, PitchDelta / DeltaSeconds, Blend);
	}

	LastControlRotation = CurrentRotation;
	bHasLookSample = true;
}

FVector APickupCube::GetReleaseVelocity(APawn* Pawn, UCameraComponent* Camera) const
{
	const ATCAFPPuzzleGameCharacter* Character = Cast<ATCAFPPuzzleGameCharacter>(Pawn);
	if (!Character || !Pawn) {
		return FVector::ZeroVector;
	}

	FVector ReleaseVelocity = FVector::ZeroVector;
	const float LookSpeed = FMath::Sqrt(YawRate * YawRate + PitchRate * PitchRate);
	if (Camera && LookSpeed > KINDA_SMALL_NUMBER) {
		const FVector LookDirection = Camera->GetRightVector() * YawRate + Camera->GetUpVector() * PitchRate;
		const float Alpha = FMath::Clamp(LookSpeed / FullLookSpeed, 0.0f, 1.0f);
		if (!LookDirection.IsNearlyZero()) {
			ReleaseVelocity += LookDirection.GetSafeNormal() * ThrowSpeed * Alpha;
		}
	}

	if (Character->HasRecentMoveInput(InputRememberSeconds) || Character->HasRecentJumpInput(InputRememberSeconds)) {
		ReleaseVelocity += Pawn->GetVelocity() * MoveThrowScale;
	}

	if (ReleaseVelocity.SizeSquared() > FMath::Square(ThrowSpeed)) {
		ReleaseVelocity = ReleaseVelocity.GetSafeNormal() * ThrowSpeed;
	}

	return ReleaseVelocity;
}

void APickupCube::OnInteractRangeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHeld) {
		return;
	}

	APlayerController* PlayerController = GetPickupCubeLocalPlayerController(OtherActor);
	if (!PlayerController) {
		return;
	}

	if (UPickupCubeInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
		InteractionSubsystem->AddCandidate(this, PlayerController);
	}
}

void APickupCube::OnInteractRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!GetPickupCubeLocalPlayerController(OtherActor)) {
		return;
	}

	if (UPickupCubeInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
		InteractionSubsystem->RemoveCandidate(this);
	}
}

void APickupCube::RefreshOverlapCandidate()
{
	if (bHeld || !InteractRange) {
		return;
	}

	TArray<AActor*> OverlappingActors;
	InteractRange->GetOverlappingActors(OverlappingActors, APawn::StaticClass());
	for (AActor* Actor : OverlappingActors) {
		if (APlayerController* PlayerController = GetPickupCubeLocalPlayerController(Actor)) {
			if (UPickupCubeInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPickupCubeInteractionSubsystem>()) {
				InteractionSubsystem->AddCandidate(this, PlayerController);
			}
			return;
		}
	}
}
