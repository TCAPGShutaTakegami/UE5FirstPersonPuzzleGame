// Fill out your copyright notice in the Description page of Project Settings.


#include "LightKey.h"
#include "Door1.h"
#include "GameFramework/Character.h"
#include "Components/SphereComponent.h"
#include "Components/PointLightComponent.h"

// Sets default values
ALightKey::ALightKey()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	SphereComponent->InitSphereRadius(50.0f);
	SphereComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	PointLightComponent = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLightComponent"));
	PointLightComponent->SetupAttachment(RootComponent);

	KeyLightColor = FLinearColor::Red;
	KeyLightIntensity = 2.0f;

	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ALightKey::OnSphereOverlap);

	TargetDoor = nullptr;

}

// Called when the game starts or when spawned
void ALightKey::BeginPlay()
{
	Super::BeginPlay();
	
}
void ALightKey::OnConstruction(const FTransform& Transform) {
	Super::OnConstruction(Transform);
	if (PointLightComponent) {
		PointLightComponent->SetLightColor(KeyLightColor);
		PointLightComponent->SetIntensity(KeyLightIntensity);

	}
}

void ALightKey::OnSphereOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyindex,
	bool bFromSweep,
	const FHitResult& SweepResult
) {
	ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor)
		;
	if (PlayerCharacter) {
		if (TargetDoor) {
			TargetDoor->StartSlideUp();
		}
		Destroy();
	}
}

// Called every frame
void ALightKey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

