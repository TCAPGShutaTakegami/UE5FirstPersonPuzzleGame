#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SwitchGroupSubsystem.generated.h"

class APushSwitch;

UCLASS()
class TCAFPPUZZLEGAME_API USwitchGroupSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void RegisterSwitch(APushSwitch* Switch);
	void UnregisterSwitch(APushSwitch* Switch);
	void NotifySwitchPressed(APushSwitch* Switch);

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	bool AreAllSwitchesPressed(const TArray<TWeakObjectPtr<APushSwitch>>& Switches) const;
	void ActivateTarget(AActor* Target);

	TMap<TWeakObjectPtr<AActor>, TArray<TWeakObjectPtr<APushSwitch>>> SwitchesByTarget;
	TSet<TWeakObjectPtr<AActor>> ActivatedTargets;
};
