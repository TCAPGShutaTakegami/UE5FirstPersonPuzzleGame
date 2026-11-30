#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "SwitchActivatable.h"
#include "Door1.generated.h"

class UStaticMeshComponent;
class UCurveFloat;
class ADoor1;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoorOpened, ADoor1*, Door);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoorClosed, ADoor1*, Door);

UCLASS()
class TCAFPPUZZLEGAME_API ADoor1 : public AActor, public ISwitchActivatable
{
	GENERATED_BODY()
	
public:	
	ADoor1();

protected:
	virtual void BeginPlay() override;

public:	
	UFUNCTION(BlueprintCallable, Category = "Door")
	void StartSlideUp();

	UFUNCTION(BlueprintCallable, Category = "Door")
	void StartSlideDown();

	UFUNCTION(BlueprintPure, Category = "Door")
	bool IsOpen() const { return bIsOpen; }

	UPROPERTY(BlueprintAssignable, Category = "Door")
	FOnDoorOpened OnDoorOpened;

	UPROPERTY(BlueprintAssignable, Category = "Door")
	FOnDoorClosed OnDoorClosed;

	virtual void OnSwitchActivated_Implementation() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* DoorMesh;

	FTimeline SlideTimeline;

	UPROPERTY(EditAnywhere, Category = "Door|Effects")
	UCurveFloat* SlideCurve;

	UPROPERTY(EditAnywhere, Category = "Door|Effects")
	float SlideHeight;

	UPROPERTY(EditAnywhere, Category = "Door|Effects", meta = (ClampMin = "0.01"))
	float SlideDuration;

	FVector InitialLocation;

	bool bIsSliding;
	bool bIsClosing;
	bool bIsOpen;
	float SlideElapsed;

	void TickFallbackSlide(float DeltaTime);

	UFUNCTION()
	void UpdateSlideProgress(float Value);

	UFUNCTION()
	void OnSlideFinished();
public:
	virtual void Tick(float DeltaTime) override;
};
