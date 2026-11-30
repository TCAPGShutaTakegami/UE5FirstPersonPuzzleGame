#include "LightKey.h"
#include "Door1.h"
#include "TCAFPPuzzleGameCameraManager.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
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
	bPickedUp = false;

}

void ALightKey::BeginPlay()
{
	Super::BeginPlay();
	
}
void ALightKey::EndPlay(const EEndPlayReason::Type EndPlayReason) {
	UnbindSequenceEvents();
	Super::EndPlay(EndPlayReason);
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
	ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor);
	if (!PlayerCharacter || bPickedUp) {
		return;
	}
	bPickedUp = true;

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	if (TryStartDoorFocus(PlayerCharacter)) {
		return;
	}

	if (TargetDoor) {
		TargetDoor->StartSlideUp();
	}
}

bool ALightKey::TryStartDoorFocus(ACharacter* PlayerCharacter) {
	if (!TargetDoor) {
		return false;
	}

	APlayerController* PlayerController = Cast<APlayerController>(PlayerCharacter->GetController());
	ATCAFPPuzzleGameCameraManager* CameraManager = PlayerController
		? Cast<ATCAFPPuzzleGameCameraManager>(PlayerController->PlayerCameraManager)
		: nullptr;

	if (!CameraManager || !CameraManager->StartFocus(TargetDoor)) {
		return false;
	}

	FocusCameraManager = CameraManager;
	CameraManager->OnFocusReachedTarget.AddDynamic(this, &ALightKey::HandleFocusReachedTarget);
	CameraManager->OnFocusReturned.AddDynamic(this, &ALightKey::HandleFocusReturned);
	TargetDoor->OnDoorOpened.AddDynamic(this, &ALightKey::HandleDoorOpened);
	return true;
}

void ALightKey::UnbindSequenceEvents() {
	if (ATCAFPPuzzleGameCameraManager* CameraManager = FocusCameraManager.Get()) {
		CameraManager->OnFocusReachedTarget.RemoveAll(this);
		CameraManager->OnFocusReturned.RemoveAll(this);
	}
	FocusCameraManager.Reset();

	if (TargetDoor) {
		TargetDoor->OnDoorOpened.RemoveAll(this);
	}
}

void ALightKey::HandleFocusReachedTarget() {
	if (TargetDoor && !TargetDoor->IsOpen()) {
		TargetDoor->StartSlideUp();
		return;
	}

	if (ATCAFPPuzzleGameCameraManager* CameraManager = FocusCameraManager.Get()) {
		CameraManager->ReleaseFocus();
	}
}

void ALightKey::HandleDoorOpened(ADoor1* Door) {
	if (ATCAFPPuzzleGameCameraManager* CameraManager = FocusCameraManager.Get()) {
		CameraManager->ReleaseFocus();
	}
}

void ALightKey::HandleFocusReturned() {
	UnbindSequenceEvents();
}

void ALightKey::ResetKey(FLinearColor NewLightColor) {
	UnbindSequenceEvents();

	KeyLightColor = NewLightColor;
	if (PointLightComponent) {
		PointLightComponent->SetLightColor(KeyLightColor);
		PointLightComponent->SetIntensity(KeyLightIntensity);
	}

	bPickedUp = false;
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
}

void ALightKey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

