// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "TCAFPPuzzleGameCameraManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCameraFocusEvent);

UENUM(BlueprintType)
enum class ECameraFocusState : uint8
{
	Idle,
	MovingToTarget,
	Holding,
	Returning
};

/**
 *  Basic First Person camera manager.
 *  Limits min/max look pitch.
 */
UCLASS()
class ATCAFPPuzzleGameCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:

	/** Constructor */
	ATCAFPPuzzleGameCameraManager();

	UFUNCTION(BlueprintCallable, Category = "Camera|Focus")
	bool StartFocus(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Camera|Focus")
	void ReleaseFocus();

	UFUNCTION(BlueprintPure, Category = "Camera|Focus")
	bool IsFocusActive() const { return FocusState != ECameraFocusState::Idle; }

	UPROPERTY(BlueprintAssignable, Category = "Camera|Focus")
	FOnCameraFocusEvent OnFocusReachedTarget;

	UPROPERTY(BlueprintAssignable, Category = "Camera|Focus")
	FOnCameraFocusEvent OnFocusReturned;

	virtual void UpdateCamera(float DeltaTime) override;

protected:

	virtual void UpdateViewTarget(FTViewTarget& OutVT, float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Camera|Focus", meta = (ClampMin = "0.01"))
	float FocusInDuration = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|Focus", meta = (ClampMin = "0.01"))
	float FocusOutDuration = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|Focus", meta = (ClampMin = "1.0"))
	float FocusEaseExponent = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|Focus", meta = (ClampMin = "0.0"))
	float FocusApproachDistance = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Camera|Focus", meta = (ClampMin = "0.0"))
	float FocusMinDistanceToTarget = 150.0f;

private:

	void AdvanceFocusAlpha(float DeltaTime);
	void ApplyFocusToView(FMinimalViewInfo& InOutPOV) const;
	void SetPlayerInputLocked(bool bLocked);

	ECameraFocusState FocusState = ECameraFocusState::Idle;

	float FocusAlpha = 0.0f;

	FVector FocusPoint = FVector::ZeroVector;

	bool bInputLocked = false;
};
