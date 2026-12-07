#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupCube.generated.h"

class UCameraComponent;
class USphereComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable, BlueprintType)
class TCAFPPUZZLEGAME_API APickupCube : public AActor
{
	GENERATED_BODY()

public:
	APickupCube();

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	bool Pickup(APawn* Pawn);

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void Throw();

	UFUNCTION(BlueprintPure, Category = "Pickup")
	bool IsHeld() const { return bHeld; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Pickup")
	void ReceivePickedUp();

	UFUNCTION(BlueprintImplementableEvent, Category = "Pickup")
	void ReceiveThrown();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> CubeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> InteractRange;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup", meta = (ClampMin = "0.0"))
	float HoldDistance = 140.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup", meta = (ClampMin = "0.0"))
	float ThrowSpeed = 1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup", meta = (ClampMin = "0.0"))
	float MoveThrowScale = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup", meta = (ClampMin = "1.0"))
	float FullLookSpeed = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pickup", meta = (ClampMin = "0.0"))
	float InputRememberSeconds = 0.15f;

private:
	UFUNCTION()
	void OnInteractRangeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void RefreshOverlapCandidate();
	FVector GetReleaseVelocity(APawn* Pawn, UCameraComponent* Camera) const;

	void SampleLook(APawn* Pawn, float DeltaSeconds);

	TWeakObjectPtr<APawn> Holder;
	FRotator LastControlRotation = FRotator::ZeroRotator;
	FVector ReleaseVelocityToApply = FVector::ZeroVector;
	float YawRate = 0.0f;
	float PitchRate = 0.0f;
	int32 ReleaseVelocityAppliesLeft = 0;
	bool bHasLookSample = false;
	bool bHeld = false;
};
