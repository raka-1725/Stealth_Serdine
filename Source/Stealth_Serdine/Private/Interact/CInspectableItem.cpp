#include "Interact/CInspectableItem.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/WidgetComponent.h"
#include "Interact/CInspectWidget.h"

#include "Player/CPlayerController.h"
#include "Character/CCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"

ACInspectableItem::ACInspectableItem()
{
    PrimaryActorTick.bCanEverTick = false;

    InspectPivot = CreateDefaultSubobject<USceneComponent>(TEXT("InspectPivot"));
    InspectPivot->SetupAttachment(SceneComponent);

    SceneCaptureComp = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComp"));
    SceneCaptureComp->SetupAttachment(InspectPivot);
    SceneCaptureComp->bCaptureEveryFrame = false;
    SceneCaptureComp->bCaptureOnMovement = false;
    SceneCaptureComp->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
    SceneCaptureComp->CaptureSource = ESceneCaptureSource::SCS_SceneColorHDR;
}

void ACInspectableItem::RotateInspect(const FVector2D& LookDelta)
{
    UE_LOG(LogTemp, Log, TEXT("Rotating: %s"), *LookDelta.ToString());

    // If it turns the wrong way, flip the sign on that line
    InspectRotation.Yaw += LookDelta.X * RotationSpeed;
    InspectRotation.Pitch = FMath::Clamp(InspectRotation.Pitch - LookDelta.Y * RotationSpeed, -89.f, 89.f);

    ApplyInspectView();
}

void ACInspectableItem::ZoomInspect(float Axis)
{
    UE_LOG(LogTemp, Log, TEXT("Zooming: %f"), Axis);

    const float Step = Mesh->Bounds.SphereRadius * ZoomSpeed;
    InspectDistance = FMath::Clamp(InspectDistance - Axis * Step, MinInspectDistance, MaxInspectDistance);
    ApplyInspectView();
}

void ACInspectableItem::BeginPlay()
{
    Super::BeginPlay();

    SceneCaptureComp->ShowOnlyActors.Add(this);
    if (SpatialWidget)
    {
        SceneCaptureComp->HideComponent(SpatialWidget.Get());
    }

    UpdateInspectPivotToCenter();

    const float Radius = Mesh->Bounds.SphereRadius;
    InspectDistance = Radius * 2.5f;
    MinInspectDistance = Radius * 1.2f;
    MaxInspectDistance = Radius * 5.f;
    ApplyInspectView();
}

void ACInspectableItem::UpdateInspectPivotToCenter()
{
    if (!Mesh || !InspectPivot)
    {
        return;
    }

    Mesh->UpdateBounds();
    InspectPivot->SetWorldLocation(Mesh->Bounds.Origin);
}

void ACInspectableItem::PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController)
{
    Super::PressedInteract_Implementation(Character, PlayerController);

    if (!IsValid(PlayerController))
    {
        return;
    }

    if (bIsInspecting)
    {
        EndInspect();
    }
    else
    {
        BeginInspect(PlayerController);
    }
}

void ACInspectableItem::BeginInspect(ACPlayerController* PlayerController)
{
    UE_LOG(LogTemp, Log, TEXT("Inspect started"));

    ActivePlayerController = PlayerController;
    bIsInspecting = true;

    InspectRotation = FRotator::ZeroRotator;
    ApplyInspectView();
    SceneCaptureComp->bCaptureEveryFrame = true;

    UE_LOG(LogTemp, Log, TEXT("Inspect widget class: %s"), *GetNameSafe(InspectWidgetClass.Get()));

    if (InspectWidgetClass)
    {
        InspectWidget = CreateWidget<UCInspectWidget>(PlayerController, InspectWidgetClass);
        if (InspectWidget)
        {
            InspectWidget->SetItemInfo(ItemName, ItemDescription);
            InspectWidget->AddToViewport(100);
            UE_LOG(LogTemp, Log, TEXT("Inspect widget added, inViewport=%s"),
                InspectWidget->IsInViewport() ? TEXT("yes") : TEXT("no"));
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Inspect: CreateWidget returned null"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Inspect: InspectWidgetClass is not set"));
    }
    PlayerController->SetIgnoreMoveInput(true);
    PlayerController->SetIgnoreLookInput(true);
}

void ACInspectableItem::EndInspect()
{
    UE_LOG(LogTemp, Log, TEXT("Inspect ended"));

    bIsInspecting = false;
    SceneCaptureComp->bCaptureEveryFrame = false;

    if (InspectWidget)
    {
        InspectWidget->RemoveFromParent();
        InspectWidget = nullptr;
    }

    if (IsValid(ActivePlayerController))
    {
        ActivePlayerController->SetIgnoreLookInput(false);
        ActivePlayerController->SetIgnoreMoveInput(false);

        DisableInput(ActivePlayerController);
    }

    ActivePlayerController = nullptr;
}

void ACInspectableItem::ApplyInspectView()
{
    InspectPivot->SetRelativeRotation(InspectRotation);
    SceneCaptureComp->SetRelativeLocation(FVector(-InspectDistance, 0.f, 0.f));
}

void ACInspectableItem::SetInspectRotation(const FRotator& NewRotation)
{
    if (Mesh)
    {
        Mesh->SetRelativeRotation(NewRotation);
        UpdateInspectPivotToCenter();
    }
}

void ACInspectableItem::SetInspectScale(const FVector& NewScale)
{
    if (Mesh)
    {
        Mesh->SetRelativeScale3D(NewScale);
        UpdateInspectPivotToCenter();
    }
}