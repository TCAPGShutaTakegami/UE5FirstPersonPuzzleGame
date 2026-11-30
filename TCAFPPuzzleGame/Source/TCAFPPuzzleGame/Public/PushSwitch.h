#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PushSwitch.generated.h"

class USceneComponent;
class USphereComponent;

UCLASS(Blueprintable, BlueprintType)
class TCAFPPUZZLEGAME_API APushSwitch : public AActor
{
	GENERATED_BODY()
	
public:	
	APushSwitch();

	UFUNCTION(BlueprintCallable, Category = "PushSwitch")
	void SetSwitchColor(FLinearColor NewColor);

	UFUNCTION(BlueprintPure, Category = "PushSwitch")
	FLinearColor GetSwitchColor() const { return SwitchColor; }

	UFUNCTION(BlueprintCallable, Category = "PushSwitch")
	void Press();

	UFUNCTION(BlueprintPure, Category = "PushSwitch")
	bool IsPressed() const { return bPressed; }

	UFUNCTION(BlueprintPure, Category = "PushSwitch")
	AActor* GetTargetActor() const { return TargetActor; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "PushSwitch")
	void ReceivePressed();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SwitchRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> InteractRange;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PushSwitch")
	FLinearColor SwitchColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PushSwitch")
	FLinearColor PressedColor = FLinearColor::Black;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PushSwitch")
	FName ColorParameterName = TEXT("Color");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PushSwitch")
	FName ColorMeshComponentName = TEXT("Sphere");

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "PushSwitch", meta = (MustImplement = "/Script/TCAFPPuzzleGame.SwitchActivatable"))
	TObjectPtr<AActor> TargetActor;

public:	
	virtual void Tick(float DeltaTime) override;

private:
	void ApplySphereColor();
	UPrimitiveComponent* FindColorMesh() const;

	UFUNCTION()
	void OnInteractRangeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	bool bPressed = false;
};
