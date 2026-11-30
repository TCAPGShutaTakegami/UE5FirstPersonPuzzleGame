#include "SwitchGroupSubsystem.h"
#include "PushSwitch.h"
#include "SwitchActivatable.h"

void USwitchGroupSubsystem::RegisterSwitch(APushSwitch* Switch)
{
	if (!Switch || !Switch->GetTargetActor()) {
		return;
	}

	SwitchesByTarget.FindOrAdd(Switch->GetTargetActor()).AddUnique(Switch);
}

void USwitchGroupSubsystem::UnregisterSwitch(APushSwitch* Switch)
{
	if (!Switch || !Switch->GetTargetActor()) {
		return;
	}

	const TWeakObjectPtr<AActor> TargetKey = Switch->GetTargetActor();
	if (TArray<TWeakObjectPtr<APushSwitch>>* Switches = SwitchesByTarget.Find(TargetKey)) {
		Switches->Remove(Switch);
		if (Switches->IsEmpty()) {
			SwitchesByTarget.Remove(TargetKey);
		}
	}
}

void USwitchGroupSubsystem::NotifySwitchPressed(APushSwitch* Switch)
{
	if (!Switch) {
		return;
	}

	AActor* Target = Switch->GetTargetActor();
	if (!Target || ActivatedTargets.Contains(Target)) {
		return;
	}

	RegisterSwitch(Switch);

	const TArray<TWeakObjectPtr<APushSwitch>>* Switches = SwitchesByTarget.Find(Target);
	if (!Switches || !AreAllSwitchesPressed(*Switches)) {
		return;
	}

	ActivatedTargets.Add(Target);
	ActivateTarget(Target);
}

bool USwitchGroupSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

bool USwitchGroupSubsystem::AreAllSwitchesPressed(const TArray<TWeakObjectPtr<APushSwitch>>& Switches) const
{
	for (const TWeakObjectPtr<APushSwitch>& Switch : Switches) {
		if (Switch.IsValid() && !Switch->IsPressed()) {
			return false;
		}
	}
	return true;
}

void USwitchGroupSubsystem::ActivateTarget(AActor* Target)
{
	if (!Target->Implements<USwitchActivatable>()) {
		return;
	}

	ISwitchActivatable::Execute_OnSwitchActivated(Target);
}
