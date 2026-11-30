#include "WarpPad.h"

#include "Door1.h"
#include "LightKey.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInstanceDynamic.h"

AWarpPad::AWarpPad()
{
	PrimaryActorTick.bCanEverTick = false;

	WarpRoot = CreateDefaultSubobject<USceneComponent>(TEXT("WarpRoot"));
	RootComponent = WarpRoot;

	TriggerVolume = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerVolume"));
	TriggerVolume->SetupAttachment(RootComponent);
	TriggerVolume->InitSphereRadius(120.0f);
	TriggerVolume->SetCollisionProfileName(TEXT("Trigger"));
	TriggerVolume->OnComponentBeginOverlap.AddDynamic(this, &AWarpPad::OnTriggerBeginOverlap);
}

void AWarpPad::BeginPlay()
{
	Super::BeginPlay();
	ApplyPadColor(bIsActive ? ActiveColor : InactiveColor);
}

void AWarpPad::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyPadColor(bIsActive ? ActiveColor : InactiveColor);
}

void AWarpPad::ActivateWarp()
{
	if (bIsActive) {
		return;
	}

	bIsActive = true;
	ApplyPadColor(ActiveColor);
	ReceiveActivated();
	WarpOverlappingActors();
}

void AWarpPad::OnSwitchActivated_Implementation()
{
	ActivateWarp();
}

void AWarpPad::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TryWarp(OtherActor);
}

void AWarpPad::TryWarp(AActor* OtherActor)
{
	if (!CanWarp(OtherActor)) {
		return;
	}

	FVector Destination = FVector::ZeroVector;
	FRotator DestinationRotation = OtherActor->GetActorRotation();
	if (!GetWarpTransform(Destination, DestinationRotation)) {
		return;
	}

	OtherActor->TeleportTo(Destination, DestinationRotation, false, true);

	LastWarpTimeSeconds = GetWorld()->GetTimeSeconds();
	ApplyRoomReset();
	ReceiveWarped(OtherActor);
}

bool AWarpPad::CanWarp(AActor* OtherActor) const
{
	if (!bIsActive || !OtherActor || OtherActor == this) {
		return false;
	}

	if (bWarpPawnsOnly && !Cast<APawn>(OtherActor)) {
		return false;
	}

	FVector UnusedLocation;
	FRotator UnusedRotation;
	if (!GetWarpTransform(UnusedLocation, UnusedRotation)) {
		return false;
	}

	const double Now = GetWorld()->GetTimeSeconds();
	if (Now - LastWarpTimeSeconds < WarpCooldown) {
		return false;
	}

	return true;
}

bool AWarpPad::GetWarpTransform(FVector& OutLocation, FRotator& OutRotation) const
{
	if (DestinationActor) {
		OutLocation = DestinationActor->GetActorLocation() + DestinationOffset;
		OutRotation = DestinationActor->GetActorRotation();
		return true;
	}

	if (!bUsePlayerStartIfNoDestination || !GetWorld()) {
		return false;
	}

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It) {
		OutLocation = It->GetActorLocation() + DestinationOffset;
		OutRotation = It->GetActorRotation();
		return true;
	}

	return false;
}

void AWarpPad::WarpOverlappingActors()
{
	TArray<AActor*> OverlappingActors;
	TriggerVolume->GetOverlappingActors(OverlappingActors, bWarpPawnsOnly ? APawn::StaticClass() : AActor::StaticClass());
	for (AActor* Actor : OverlappingActors) {
		TryWarp(Actor);
	}
}

void AWarpPad::ApplyRoomReset()
{
	if (DoorToReset) {
		DoorToReset->StartSlideDown();
	}

	if (LightKeyToReset) {
		LightKeyToReset->ResetKey(ResetKeyLightColor);
	}
}

void AWarpPad::ApplyPadColor(const FLinearColor& Color)
{
	UPrimitiveComponent* ColorMesh = FindColorMesh();
	if (!ColorMesh) {
		return;
	}

	if (UMaterialInstanceDynamic* DynamicMaterial = ColorMesh->CreateDynamicMaterialInstance(0)) {
		DynamicMaterial->SetVectorParameterValue(ColorParameterName, Color);
	}
}

UPrimitiveComponent* AWarpPad::FindColorMesh() const
{
	TInlineComponentArray<UPrimitiveComponent*> Components(this);
	for (UPrimitiveComponent* Component : Components) {
		if (Component && Component->GetFName() == ColorMeshComponentName) {
			return Component;
		}
	}

	for (UPrimitiveComponent* Component : Components) {
		if (Component && Component != TriggerVolume && Component->IsA(UStaticMeshComponent::StaticClass())) {
			return Component;
		}
	}

	return nullptr;
}
