#include "PushSwitch.h"
#include "PushSwitchInteractionSubsystem.h"
#include "SwitchGroupSubsystem.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"

static APlayerController* GetPushSwitchLocalPlayerController(AActor* Actor)
{
	const APawn* Pawn = Cast<APawn>(Actor);
	APlayerController* PlayerController = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	return (PlayerController && PlayerController->IsLocalController()) ? PlayerController : nullptr;
}

APushSwitch::APushSwitch()
{
	PrimaryActorTick.bCanEverTick = true;

	SwitchRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SwitchRoot"));
	RootComponent = SwitchRoot;

	InteractRange = CreateDefaultSubobject<USphereComponent>(TEXT("InteractRange"));
	InteractRange->SetupAttachment(RootComponent);
	InteractRange->InitSphereRadius(150.0f);
	InteractRange->SetCollisionProfileName(TEXT("Trigger"));
	InteractRange->OnComponentBeginOverlap.AddDynamic(this, &APushSwitch::OnInteractRangeBeginOverlap);
	InteractRange->OnComponentEndOverlap.AddDynamic(this, &APushSwitch::OnInteractRangeEndOverlap);
}

void APushSwitch::BeginPlay()
{
	Super::BeginPlay();

	if (USwitchGroupSubsystem* GroupSubsystem = GetWorld()->GetSubsystem<USwitchGroupSubsystem>()) {
		GroupSubsystem->RegisterSwitch(this);
	}
}

void APushSwitch::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld()) {
		if (UPushSwitchInteractionSubsystem* InteractionSubsystem = World->GetSubsystem<UPushSwitchInteractionSubsystem>()) {
			InteractionSubsystem->RemoveCandidate(this);
		}
		if (USwitchGroupSubsystem* GroupSubsystem = World->GetSubsystem<USwitchGroupSubsystem>()) {
			GroupSubsystem->UnregisterSwitch(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

void APushSwitch::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplySphereColor();
}

void APushSwitch::SetSwitchColor(FLinearColor NewColor)
{
	SwitchColor = NewColor;
	ApplySphereColor();
}

void APushSwitch::Press()
{
	if (bPressed) {
		return;
	}
	bPressed = true;
	ApplySphereColor();

	if (UPushSwitchInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPushSwitchInteractionSubsystem>()) {
		InteractionSubsystem->RemoveCandidate(this);
	}

	ReceivePressed();

	if (USwitchGroupSubsystem* GroupSubsystem = GetWorld()->GetSubsystem<USwitchGroupSubsystem>()) {
		GroupSubsystem->NotifySwitchPressed(this);
	}
}

void APushSwitch::ApplySphereColor()
{
	UPrimitiveComponent* ColorMesh = FindColorMesh();
	if (!ColorMesh) {
		return;
	}

	if (UMaterialInstanceDynamic* SphereMaterial = ColorMesh->CreateDynamicMaterialInstance(0)) {
		SphereMaterial->SetVectorParameterValue(ColorParameterName, bPressed ? PressedColor : SwitchColor);
	}
}

UPrimitiveComponent* APushSwitch::FindColorMesh() const
{
	TInlineComponentArray<UPrimitiveComponent*> Components(this);
	for (UPrimitiveComponent* Component : Components) {
		if (Component && Component->GetFName() == ColorMeshComponentName) {
			return Component;
		}
	}
	return nullptr;
}

void APushSwitch::OnInteractRangeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerController* PlayerController = GetPushSwitchLocalPlayerController(OtherActor);
	if (!PlayerController) {
		return;
	}

	if (UPushSwitchInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPushSwitchInteractionSubsystem>()) {
		InteractionSubsystem->AddCandidate(this, PlayerController);
	}
}

void APushSwitch::OnInteractRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!GetPushSwitchLocalPlayerController(OtherActor)) {
		return;
	}

	if (UPushSwitchInteractionSubsystem* InteractionSubsystem = GetWorld()->GetSubsystem<UPushSwitchInteractionSubsystem>()) {
		InteractionSubsystem->RemoveCandidate(this);
	}
}

void APushSwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
