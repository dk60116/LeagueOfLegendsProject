#include "Camera/PlayerCamera.h"
#include "Camera/CameraComponent.h"
#include "Kismet/KismetMathLibrary.h"

UPlayerCamera::UPlayerCamera()
    : camera(nullptr)
	, viewportOffset()
	, mousePos()
	, screenOffset(10)
	, moveSpeed(1200.f)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerCamera::BeginPlay()
{
	Super::BeginPlay();

    camera = GetOwner()->FindComponentByClass<UCameraComponent>();
}


void UPlayerCamera::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!GEngine || !GEngine->GameViewport)
        return;

    FVector2D viewportSize;
    GEngine->GameViewport->GetViewportSize(viewportSize);

    if (!GEngine->GameViewport->GetMousePosition(mousePos))
        return;

    float camAspect = viewportSize.X / FMath::Max(1.f, viewportSize.Y); // 기본값(제한 없으면 뷰포트 비율)
    
    if (camera)
    {
        if (camera->bConstrainAspectRatio)
            camAspect = camera->AspectRatio;
    }

    const float windowAspect = viewportSize.X / FMath::Max(1.f, viewportSize.Y);

    FVector2D viewSize = viewportSize;  
    FVector2D viewOffset = FVector2D::ZeroVector; 

    if (windowAspect > camAspect)
    {
        viewSize.X = viewportSize.Y * camAspect;
        viewSize.Y = viewportSize.Y;
        viewOffset.X = (viewportSize.X - viewSize.X) * 0.5f;
        viewOffset.Y = 0.f;
    }
    else if (windowAspect < camAspect)
    {
        viewSize.X = viewportSize.X;
        viewSize.Y = viewportSize.X / camAspect;
        viewOffset.X = 0.f;
        viewOffset.Y = (viewportSize.Y - viewSize.Y) * 0.5f;
    }

    const FVector2D mouseInView = mousePos - viewOffset;

    const float Edge = screenOffset;
    FVector moveValue = FVector::ZeroVector;

    if (mouseInView.X <= Edge)
        moveValue.X -= moveSpeed * DeltaTime;
    else if (mouseInView.X >= viewSize.X - Edge)
        moveValue.X += moveSpeed * DeltaTime;

    if (mouseInView.Y <= Edge)
        moveValue.Y -= moveSpeed * DeltaTime;
    else if (mouseInView.Y >= viewSize.Y - Edge)
        moveValue.Y += moveSpeed * DeltaTime;

    if (!moveValue.IsNearlyZero())
    {
        GetOwner()->SetActorLocation(GetOwner()->GetActorLocation() + moveValue);
    }
}

