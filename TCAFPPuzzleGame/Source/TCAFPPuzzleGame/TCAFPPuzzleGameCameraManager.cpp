// Copyright Epic Games, Inc. All Rights Reserved.


#include "TCAFPPuzzleGameCameraManager.h"
#include "GameFramework/PlayerController.h"

ATCAFPPuzzleGameCameraManager::ATCAFPPuzzleGameCameraManager()
{
	// set the min/max pitch
	ViewPitchMin = -70.0f;
	ViewPitchMax = 80.0f;
}

bool ATCAFPPuzzleGameCameraManager::StartFocus(AActor* Target)
{
	if (!Target || IsFocusActive())
	{
		return false;
	}

	FVector BoundsExtent;
	Target->GetActorBounds(true, FocusPoint, BoundsExtent);

	FocusAlpha = 0.0f;
	FocusState = ECameraFocusState::MovingToTarget;
	SetPlayerInputLocked(true);
	return true;
}

void ATCAFPPuzzleGameCameraManager::ReleaseFocus()
{
	if (FocusState == ECameraFocusState::MovingToTarget || FocusState == ECameraFocusState::Holding)
	{
		FocusState = ECameraFocusState::Returning;
	}
}

void ATCAFPPuzzleGameCameraManager::UpdateCamera(float DeltaTime)
{
	AdvanceFocusAlpha(DeltaTime);

	Super::UpdateCamera(DeltaTime);
}

void ATCAFPPuzzleGameCameraManager::UpdateViewTarget(FTViewTarget& OutVT, float DeltaTime)
{
	Super::UpdateViewTarget(OutVT, DeltaTime);

	if (IsFocusActive() && &OutVT == &ViewTarget)
	{
		ApplyFocusToView(OutVT.POV);
		SetActorLocationAndRotation(OutVT.POV.Location, OutVT.POV.Rotation, false);
	}
}

void ATCAFPPuzzleGameCameraManager::AdvanceFocusAlpha(float DeltaTime)
{
	switch (FocusState)
	{
	case ECameraFocusState::MovingToTarget:
		FocusAlpha = FMath::Min(FocusAlpha + DeltaTime / FocusInDuration, 1.0f);
		if (FocusAlpha >= 1.0f)
		{
			FocusState = ECameraFocusState::Holding;
			OnFocusReachedTarget.Broadcast();
		}
		break;

	case ECameraFocusState::Returning:
		FocusAlpha = FMath::Max(FocusAlpha - DeltaTime / FocusOutDuration, 0.0f);
		if (FocusAlpha <= 0.0f)
		{
			FocusState = ECameraFocusState::Idle;
			SetPlayerInputLocked(false);
			OnFocusReturned.Broadcast();
		}
		break;

	default:
		break;
	}
}

void ATCAFPPuzzleGameCameraManager::ApplyFocusToView(FMinimalViewInfo& InOutPOV) const
{
	const FVector ToTarget = FocusPoint - InOutPOV.Location;
	const double Distance = ToTarget.Size();
	if (Distance <= UE_KINDA_SMALL_NUMBER)
	{
		return;
	}

	const FVector Direction = ToTarget / Distance;
	const double Approach = FMath::Clamp<double>(FocusApproachDistance, 0.0, FMath::Max(0.0, Distance - FocusMinDistanceToTarget));

	const FVector FocusLocation = InOutPOV.Location + Direction * Approach;
	const FQuat FocusRotation = Direction.Rotation().Quaternion();

	const float EasedAlpha = FMath::InterpEaseInOut(0.0f, 1.0f, FocusAlpha, FocusEaseExponent);

	InOutPOV.Location = FMath::Lerp(InOutPOV.Location, FocusLocation, EasedAlpha);
	InOutPOV.Rotation = FQuat::Slerp(InOutPOV.Rotation.Quaternion(), FocusRotation, EasedAlpha).Rotator();
}

void ATCAFPPuzzleGameCameraManager::SetPlayerInputLocked(bool bLocked)
{
	if (bInputLocked == bLocked || !PCOwner)
	{
		return;
	}

	bInputLocked = bLocked;
	PCOwner->SetIgnoreLookInput(bLocked);
	PCOwner->SetIgnoreMoveInput(bLocked);
}
