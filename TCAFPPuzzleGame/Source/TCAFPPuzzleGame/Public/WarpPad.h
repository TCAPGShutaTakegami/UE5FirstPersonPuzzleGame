#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SwitchActivatable.h"
#include "WarpPad.generated.h"

class ADoor1;
class ALightKey;
class USceneComponent;
class USphereComponent;

UCLASS(Blueprintable, BlueprintType)
class TCAFPPUZZLEGAME_API AWarpPad : public AActor, public ISwitchActivatable
{
	GENERATED_BODY()

public:
	AWarpPad();

	UFUNCTION(BlueprintCallable, Category = "Warp")
	void ActivateWarp();

	UFUNCTION(BlueprintPure, Category = "Warp")
	bool IsWarpActive() const { return bIsActive; }

	virtual void OnSwitchActivated_Implementation() override;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Warp")
	void ReceiveActivated();

	UFUNCTION(BlueprintImplementableEvent, Category = "Warp")
	void ReceiveWarped(AActor* WarpedActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> WarpRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> TriggerVolume;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Warp")
	TObjectPtr<AActor> DestinationActor;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	bool bUsePlayerStartIfNoDestination = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FVector DestinationOffset = FVector(0.0f, 0.0f, 100.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp", meta = (ClampMin = "0.0"))
	float WarpCooldown = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	bool bWarpPawnsOnly = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FLinearColor InactiveColor = FLinearColor(0.2f, 0.2f, 0.2f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FLinearColor ActiveColor = FLinearColor(0.0f, 0.35f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FName ColorParameterName = TEXT("Color");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FName ColorMeshComponentName = TEXT("StaticMesh");

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Warp")
	TObjectPtr<ADoor1> DoorToReset;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Warp")
	TObjectPtr<ALightKey> LightKeyToReset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Warp")
	FLinearColor ResetKeyLightColor = FLinearColor(0.0f, 0.35f, 1.0f);

private:
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void TryWarp(AActor* OtherActor);
	bool CanWarp(AActor* OtherActor) const;
	bool GetWarpTransform(FVector& OutLocation, FRotator& OutRotation) const;
	void WarpOverlappingActors();
	void ApplyRoomReset();
	void ApplyPadColor(const FLinearColor& Color);
	UPrimitiveComponent* FindColorMesh() const;

	bool bIsActive = false;
	double LastWarpTimeSeconds = -BIG_NUMBER;
};
