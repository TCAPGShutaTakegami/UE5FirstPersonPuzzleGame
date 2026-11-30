#include "PushSwitchInteractionSubsystem.h"
#include "PushSwitch.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"

void UPushSwitchInteractionSubsystem::AddCandidate(APushSwitch* Switch, APlayerController* PlayerController)
{
	if (!Switch || Switch->IsPressed() || !PlayerController) {
		return;
	}

	if (InteractingController.Get() != PlayerController) {
		SetMappingContextActive(false);
		UnbindPressInput();
		InteractingController = PlayerController;
	}

	EnsureInputAssets();
	BindPressInput(PlayerController);

	Candidates.AddUnique(Switch);
	UpdateMappingContext();
}

void UPushSwitchInteractionSubsystem::RemoveCandidate(APushSwitch* Switch)
{
	Candidates.Remove(Switch);
	UpdateMappingContext();
}

void UPushSwitchInteractionSubsystem::Deinitialize()
{
	SetMappingContextActive(false);
	UnbindPressInput();
	Candidates.Reset();
	InteractingController.Reset();

	Super::Deinitialize();
}

bool UPushSwitchInteractionSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UPushSwitchInteractionSubsystem::EnsureInputAssets()
{
	if (PressAction && PressMappingContext) {
		return;
	}

	PressAction = NewObject<UInputAction>(this, TEXT("IA_PressSwitch"));
	PressAction->ValueType = EInputActionValueType::Boolean;
	PressAction->bConsumeInput = true;

	PressMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_PressSwitch"));
	PressMappingContext->MapKey(PressAction, EKeys::SpaceBar);
}

void UPushSwitchInteractionSubsystem::BindPressInput(APlayerController* PlayerController)
{
	UEnhancedInputComponent* InputComponent = Cast<UEnhancedInputComponent>(PlayerController->InputComponent);
	if (!InputComponent || BoundInputComponent.Get() == InputComponent) {
		return;
	}

	UnbindPressInput();
	PressBindingHandle = InputComponent->BindAction(PressAction, ETriggerEvent::Started, this, &UPushSwitchInteractionSubsystem::HandlePressInput).GetHandle();
	BoundInputComponent = InputComponent;
}

void UPushSwitchInteractionSubsystem::UnbindPressInput()
{
	if (UEnhancedInputComponent* InputComponent = BoundInputComponent.Get()) {
		InputComponent->RemoveBindingByHandle(PressBindingHandle);
	}
	BoundInputComponent.Reset();
	PressBindingHandle = 0;
}

void UPushSwitchInteractionSubsystem::UpdateMappingContext()
{
	Candidates.RemoveAll([](const TWeakObjectPtr<APushSwitch>& Switch) {
		return !Switch.IsValid() || Switch->IsPressed();
	});

	SetMappingContextActive(!Candidates.IsEmpty());
}

void UPushSwitchInteractionSubsystem::SetMappingContextActive(bool bActive)
{
	if (bMappingContextActive == bActive || !PressMappingContext) {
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
		InputSubsystem->AddMappingContext(PressMappingContext, PressMappingPriority);
	}
	else {
		InputSubsystem->RemoveMappingContext(PressMappingContext);
	}
	bMappingContextActive = bActive;
}

void UPushSwitchInteractionSubsystem::HandlePressInput()
{
	if (APushSwitch* Switch = FindNearestCandidate()) {
		Switch->Press();
	}
}

APushSwitch* UPushSwitchInteractionSubsystem::FindNearestCandidate() const
{
	const APlayerController* PlayerController = InteractingController.Get();
	const APawn* Pawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	if (!Pawn) {
		return nullptr;
	}

	APushSwitch* Nearest = nullptr;
	double NearestDistanceSq = TNumericLimits<double>::Max();
	for (const TWeakObjectPtr<APushSwitch>& Candidate : Candidates) {
		APushSwitch* Switch = Candidate.Get();
		if (!Switch || Switch->IsPressed()) {
			continue;
		}

		const double DistanceSq = FVector::DistSquared(Pawn->GetActorLocation(), Switch->GetActorLocation());
		if (DistanceSq < NearestDistanceSq) {
			NearestDistanceSq = DistanceSq;
			Nearest = Switch;
		}
	}
	return Nearest;
}
