#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PickupCubeInteractionSubsystem.generated.h"

class APickupCube;
class APlayerController;
class UEnhancedInputComponent;
class UInputAction;
class UInputMappingContext;

UCLASS()
class TCAFPPUZZLEGAME_API UPickupCubeInteractionSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void AddCandidate(APickupCube* Cube, APlayerController* PlayerController);
	void RemoveCandidate(APickupCube* Cube);
	void SetHeld(APickupCube* Cube);
	void ClearHeld(APickupCube* Cube);

	virtual void Deinitialize() override;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	static constexpr int32 GrabMappingPriority = 1;

	void EnsureInputAssets();
	void BindGrabInput(APlayerController* PlayerController);
	void UnbindGrabInput();
	void UpdateMappingContext();
	void SetMappingContextActive(bool bActive);
	void HandleGrabInput();
	APickupCube* FindNearestCandidate() const;

	UPROPERTY()
	TObjectPtr<UInputAction> GrabAction;

	UPROPERTY()
	TObjectPtr<UInputMappingContext> GrabMappingContext;

	TArray<TWeakObjectPtr<APickupCube>> Candidates;
	TWeakObjectPtr<APickupCube> HeldCube;
	TWeakObjectPtr<APlayerController> InteractingController;
	TWeakObjectPtr<UEnhancedInputComponent> BoundInputComponent;
	uint32 GrabBindingHandle = 0;
	bool bMappingContextActive = false;
};
