#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightKey.generated.h"

class ACharacter;
class ADoor1;
class ATCAFPPuzzleGameCameraManager;
class USphereComponent;
class UPointLightComponent;
class UStaticMeshComponent;

UCLASS()
class TCAFPPUZZLEGAME_API ALightKey : public AActor
{
	GENERATED_BODY()
	
public:	
	ALightKey();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnConstruction(const FTransform& Transform) override;
	UFUNCTION()
	void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

public:	
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "LightKey")
	void ResetKey(FLinearColor NewLightColor);

	UFUNCTION(BlueprintPure, Category = "LightKey")
	bool IsPickedUp() const { return bPickedUp; }

private:
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* SphereComponent;
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UPointLightComponent* PointLightComponent;
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* KeyMeshComponent;

	TWeakObjectPtr<ATCAFPPuzzleGameCameraManager> FocusCameraManager;
	bool bPickedUp;

	bool TryStartDoorFocus(ACharacter* PlayerCharacter);
	void UnbindSequenceEvents();

	UFUNCTION()
	void HandleFocusReachedTarget();

	UFUNCTION()
	void HandleDoorOpened(ADoor1* Door);

	UFUNCTION()
	void HandleFocusReturned();
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Light Color"))
	FLinearColor KeyLightColor;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Light Intensity"))
	float KeyLightIntensity;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Target Door"))
	ADoor1* TargetDoor;
};
