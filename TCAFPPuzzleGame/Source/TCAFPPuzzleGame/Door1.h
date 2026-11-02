#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "Door1.generated.h"

class UStaticMeshComponent;
class UCurveFloat;

UCLASS()
class TCAFPPUZZLEGAME_API ADoor1 : public AActor
{
	GENERATED_BODY()
	
public:	
	ADoor1();

protected:
	virtual void BeginPlay() override;

public:	
	UFUNCTION(BlueprintCallable, Category = "Door")
	void StartSlideUp();

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* DoorMesh;

	FTimeline SlideTimeline;

	UPROPERTY(EditAnywhere, Category = "Door|Effects")
	UCurveFloat* SlideCurve;

	UPROPERTY(EditAnywhere, Category = "Door|Effects")
	float SlideHeight;

	FVector InitialLocation;

	UFUNCTION()
	void UpdateSlideProgress(float Value);

	UFUNCTION()
	void OnSlideFinished();
public:
	virtual void Tick(float DeltaTime) override;
};
