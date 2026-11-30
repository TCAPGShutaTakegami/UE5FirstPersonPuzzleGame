#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PushSwitchInteractionSubsystem.generated.h"

class APushSwitch;
class APlayerController;
class UEnhancedInputComponent;
class UInputAction;
class UInputMappingContext;

UCLASS()
class TCAFPPUZZLEGAME_API UPushSwitchInteractionSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void AddCandidate(APushSwitch* Switch, APlayerController* PlayerController);
	void RemoveCandidate(APushSwitch* Switch);

	virtual void Deinitialize() override;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	static constexpr int32 PressMappingPriority = 1;

	void EnsureInputAssets();
	void BindPressInput(APlayerController* PlayerController);
	void UnbindPressInput();
	void UpdateMappingContext();
	void SetMappingContextActive(bool bActive);
	void HandlePressInput();
	APushSwitch* FindNearestCandidate() const;

	UPROPERTY()
	TObjectPtr<UInputAction> PressAction;

	UPROPERTY()
	TObjectPtr<UInputMappingContext> PressMappingContext;

	TArray<TWeakObjectPtr<APushSwitch>> Candidates;
	TWeakObjectPtr<APlayerController> InteractingController;
	TWeakObjectPtr<UEnhancedInputComponent> BoundInputComponent;
	uint32 PressBindingHandle = 0;
	bool bMappingContextActive = false;
};
