#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SwitchActivatable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class USwitchActivatable : public UInterface
{
	GENERATED_BODY()
};

class TCAFPPUZZLEGAME_API ISwitchActivatable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Switch")
	void OnSwitchActivated();
};
