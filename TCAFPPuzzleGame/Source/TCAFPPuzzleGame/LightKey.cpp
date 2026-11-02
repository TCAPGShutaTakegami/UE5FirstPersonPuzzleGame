#include "LightKey.h"
#include "Door1.h"
#include "GameFramework/Character.h"
#include "Components/SphereComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ALightKey::ALightKey()
{
	PrimaryActorTick.bCanEverTick = false;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	SphereComponent->InitSphereRadius(50.0f);
	SphereComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	PointLightComponent = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLightComponent"));
	PointLightComponent->SetupAttachment(RootComponent);

	KeyMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeyMeshComponent"));
	KeyMeshComponent->SetupAttachment(RootComponent);
	KeyMeshComponent->SetRelativeScale3D(FVector(0.5f));
	KeyMeshComponent->SetCollisionProfileName(TEXT("NoCollision"));
	KeyMeshComponent->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMeshAsset.Succeeded()) {
		KeyMeshComponent->SetStaticMesh(SphereMeshAsset.Object);
	}
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DoorMaterialAsset(TEXT("/Engine/EngineMaterials/WorldGridMaterial.WorldGridMaterial"));
	if (DoorMaterialAsset.Succeeded()) {
		KeyMeshComponent->SetMaterial(0, DoorMaterialAsset.Object);
	}

	KeyLightColor = FLinearColor::Red;
	KeyLightIntensity = 2.0f;

	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ALightKey::OnSphereOverlap);

	TargetDoor = nullptr;

}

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

void ALightKey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

