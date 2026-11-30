#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SwitchActivatable.h"
#include "TimerManager.h"
#include "Elevator.generated.h"

class UStaticMeshComponent;

UCLASS(Blueprintable)
class TCAFPPUZZLEGAME_API AElevator : public AActor, public ISwitchActivatable
{
	GENERATED_BODY()

public:
	AElevator();

	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void MoveToTop();

	UFUNCTION(BlueprintCallable, Category = "Elevator")
	void MoveToBottom();

	virtual void OnSwitchActivated_Implementation() override;
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Elevator")
	TObjectPtr<UStaticMeshComponent> Platform;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elevator")
	float TravelHeight = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elevator", meta = (ClampMin = "0.01"))
	float TravelDuration = 2.0f;

private:
	void StartMove(const FVector& Destination);
	void FinishMove();
	void MoveToNextEndpoint();
	void StopCycling();

	FVector InitialLocation = FVector::ZeroVector;
	FVector OffsetLocation = FVector::ZeroVector;
	FVector StartLocation = FVector::ZeroVector;
	FVector TargetLocation = FVector::ZeroVector;
	FTimerHandle EndpointPauseTimer;
	float Elapsed = 0.0f;
	float MoveDuration = 0.0f;
	bool bIsCycling = false;
	bool bNextMoveToOffset = true;
};
