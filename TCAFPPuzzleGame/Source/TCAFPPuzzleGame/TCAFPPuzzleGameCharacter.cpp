// Copyright Epic Games, Inc. All Rights Reserved.

#include "TCAFPPuzzleGameCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TCAFPPuzzleGame.h"

ATCAFPPuzzleGameCharacter::ATCAFPPuzzleGameCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void ATCAFPPuzzleGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ATCAFPPuzzleGameCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ATCAFPPuzzleGameCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATCAFPPuzzleGameCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATCAFPPuzzleGameCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ATCAFPPuzzleGameCharacter::LookInput);
	}
	else
	{
		UE_LOG(LogTCAFPPuzzleGame, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void ATCAFPPuzzleGameCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ATCAFPPuzzleGameCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ATCAFPPuzzleGameCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}

	if (FMath::Abs(Yaw) + FMath::Abs(Pitch) > 0.05f && GetWorld()) {
		RecentLookInput = FVector2D(Yaw, Pitch);
		LastLookInputTime = GetWorld()->GetTimeSeconds();
	}
}

void ATCAFPPuzzleGameCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}

	if (FMath::Abs(Right) + FMath::Abs(Forward) > 0.1f && GetWorld()) {
		RecentMoveInput = FVector2D(Right, Forward);
		LastMoveInputTime = GetWorld()->GetTimeSeconds();
	}
}

void ATCAFPPuzzleGameCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
	if (GetWorld()) {
		LastJumpInputTime = GetWorld()->GetTimeSeconds();
	}
}

void ATCAFPPuzzleGameCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

bool ATCAFPPuzzleGameCharacter::WasInputWithin(double InputTime, float WithinSeconds) const
{
	return InputTime >= 0.0 && GetWorld() && (GetWorld()->GetTimeSeconds() - InputTime) <= WithinSeconds;
}

bool ATCAFPPuzzleGameCharacter::HasRecentLookInput(float WithinSeconds) const
{
	return WasInputWithin(LastLookInputTime, WithinSeconds);
}

bool ATCAFPPuzzleGameCharacter::HasRecentMoveInput(float WithinSeconds) const
{
	return WasInputWithin(LastMoveInputTime, WithinSeconds);
}

bool ATCAFPPuzzleGameCharacter::HasRecentJumpInput(float WithinSeconds) const
{
	return WasInputWithin(LastJumpInputTime, WithinSeconds);
}
