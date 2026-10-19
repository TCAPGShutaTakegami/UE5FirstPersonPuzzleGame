// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightKey.generated.h"

class ADoor1;
class USphereComponent;
class UPointLightComponent;

UCLASS()
class TCAFPPUZZLEGAME_API ALightKey : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALightKey();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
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
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* SphereComponent;
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UPointLightComponent* PointLightComponent;
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Light Color"))
	FLinearColor KeyLightColor;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Light Intensity"))
	float KeyLightIntensity;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "LightKey|Settings", meta = (DisplayName = "Target Door"))
	ADoor1* TargetDoor;
};
