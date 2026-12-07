#include "PickupCubeInteractionSubsystem.h"

#include "PickupCube.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"

void UPickupCubeInteractionSubsystem::AddCandidate(APickupCube* Cube, APlayerController* PlayerController)
{
	if (!Cube || Cube->IsHeld() || !PlayerController) {
		return;
	}

	if (InteractingController.Get() != PlayerController) {
		SetMappingContextActive(false);
		UnbindGrabInput();
		InteractingController = PlayerController;
	}

	EnsureInputAssets();
	BindGrabInput(PlayerController);

	Candidates.AddUnique(Cube);
	UpdateMappingContext();
}

void UPickupCubeInteractionSubsystem::RemoveCandidate(APickupCube* Cube)
{
	Candidates.Remove(Cube);
	UpdateMappingContext();
}

void UPickupCubeInteractionSubsystem::SetHeld(APickupCube* Cube)
{
	HeldCube = Cube;
	if (Cube) {
		EnsureInputAssets();
		if (APlayerController* PlayerController = InteractingController.Get()) {
			BindGrabInput(PlayerController);
		}
	}
	UpdateMappingContext();
}

void UPickupCubeInteractionSubsystem::ClearHeld(APickupCube* Cube)
{
	if (!Cube || HeldCube.Get() == Cube) {
		HeldCube.Reset();
	}
	UpdateMappingContext();
}

void UPickupCubeInteractionSubsystem::Deinitialize()
{
	SetMappingContextActive(false);
	UnbindGrabInput();
	Candidates.Reset();
	HeldCube.Reset();
	InteractingController.Reset();

	Super::Deinitialize();
}

bool UPickupCubeInteractionSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UPickupCubeInteractionSubsystem::EnsureInputAssets()
{
	if (GrabAction && GrabMappingContext) {
		return;
	}

	GrabAction = NewObject<UInputAction>(this, TEXT("IA_GrabCube"));
	GrabAction->ValueType = EInputActionValueType::Boolean;
	GrabAction->bConsumeInput = true;

	GrabMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_GrabCube"));
	GrabMappingContext->MapKey(GrabAction, EKeys::LeftMouseButton);
}

void UPickupCubeInteractionSubsystem::BindGrabInput(APlayerController* PlayerController)
{
	UEnhancedInputComponent* InputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent);
	if (!InputComponent || BoundInputComponent.Get() == InputComponent) {
		return;
	}

	UnbindGrabInput();
	GrabBindingHandle = InputComponent->BindAction(GrabAction, ETriggerEvent::Started, this, &UPickupCubeInteractionSubsystem::HandleGrabInput).GetHandle();
	BoundInputComponent = InputComponent;
}

void UPickupCubeInteractionSubsystem::UnbindGrabInput()
{
	if (UEnhancedInputComponent* InputComponent = BoundInputComponent.Get()) {
		InputComponent->RemoveBindingByHandle(GrabBindingHandle);
	}
	BoundInputComponent.Reset();
	GrabBindingHandle = 0;
}

void UPickupCubeInteractionSubsystem::UpdateMappingContext()
{
	Candidates.RemoveAll([](const TWeakObjectPtr<APickupCube>& Cube) {
		return !Cube.IsValid() || Cube->IsHeld();
	});

	SetMappingContextActive(HeldCube.IsValid() || !Candidates.IsEmpty());
}

void UPickupCubeInteractionSubsystem::SetMappingContextActive(bool bActive)
{
	if (bMappingContextActive == bActive || !GrabMappingContext) {
		return;
	}

	APlayerController* PlayerController = InteractingController.Get();
	ULocalPlayer* LocalPlayer = PlayerController ? PlayerController->GetLocalPlayer() : nullptr;
	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer ? LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr;
	if (!InputSubsystem) {
		bMappingContextActive = false;
		return;
	}

	if (bActive) {
		InputSubsystem->AddMappingContext(GrabMappingContext, GrabMappingPriority);
	}
	else {
		InputSubsystem->RemoveMappingContext(GrabMappingContext);
	}
	bMappingContextActive = bActive;
}

void UPickupCubeInteractionSubsystem::HandleGrabInput()
{
	if (APickupCube* Held = HeldCube.Get()) {
		Held->Throw();
		return;
	}

	if (APickupCube* Cube = FindNearestCandidate()) {
		APlayerController* PlayerController = InteractingController.Get();
		APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
		if (Pawn) {
			Cube->Pickup(Pawn);
		}
	}
}

APickupCube* UPickupCubeInteractionSubsystem::FindNearestCandidate() const
{
	const APlayerController* PlayerController = InteractingController.Get();
	const APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	if (!Pawn) {
		return nullptr;
	}

	APickupCube* Nearest = nullptr;
	double NearestDistanceSq = TNumericLimits<double>::Max();
	for (const TWeakObjectPtr<APickupCube>& Candidate : Candidates) {
		APickupCube* Cube = Candidate.Get();
		if (!Cube || Cube->IsHeld()) {
			continue;
		}

		const double DistanceSq = FVector::DistSquared(Pawn->GetActorLocation(), Cube->GetActorLocation());
		if (DistanceSq < NearestDistanceSq) {
			NearestDistanceSq = DistanceSq;
			Nearest = Cube;
		}
	}
	return Nearest;
}
