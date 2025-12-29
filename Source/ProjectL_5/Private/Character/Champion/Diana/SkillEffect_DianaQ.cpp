#include "Character/Champion/Diana/SkillEffect_DianaQ.h"
#include "Character/CharacterBase.h"

namespace DianaQ
{
	static const FName ParamValue(TEXT("Value"));
	static const FName TagCrescent(TEXT("CrescentMesh"));
	static const FName TagFull(TEXT("FullMesh"));
}

USkillEffect_DianaQ::USkillEffect_DianaQ()
	: Owner(nullptr)
	, Mesh_Crescent(nullptr)
	, Mesh_Full(nullptr)
	, MID_Crescent(nullptr)
	, MID_Full(nullptr)
	, alive(false)
	, fillValue(0.f)
	, targetTime(0.3f)
	, currentTime(0.f)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USkillEffect_DianaQ::BeginPlay()
{
	Super::BeginPlay();

	TObjectPtr<AActor> owner = GetOwner();

	Owner = Cast<ACharacterBase>(owner);

	Mesh_Crescent = FindStaticMeshByTag(owner, DianaQ::TagCrescent);
	Mesh_Full = FindStaticMeshByTag(owner, DianaQ::TagFull);

	if (IsValid(Mesh_Crescent))
	{
		TObjectPtr<UMaterialInterface> sourceMat = Mesh_Crescent->GetMaterial(0);
		MID_Crescent = Mesh_Crescent->CreateDynamicMaterialInstance(0, sourceMat);
	}

	if (IsValid(Mesh_Full))
	{
		TObjectPtr<UMaterialInterface> sourceMat = Mesh_Full->GetMaterial(0);
		MID_Full = Mesh_Full->CreateDynamicMaterialInstance(0, sourceMat);
	}
}

void USkillEffect_DianaQ::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (alive)
	{
		currentTime += DeltaTime;

		fillValue = currentTime / targetTime;
		SetFillValue(fillValue);

		if (currentTime >= targetTime)
			OnEnd();
	}
}

void USkillEffect_DianaQ::OnSpawn(const FTransform& transform)
{
	alive = true;

	currentTime = 0.f;
	fillValue = currentTime / targetTime;
	SetFillValue(fillValue);

	Mesh_Full->SetVisibility(false);

	GetOwner()->SetActorLocation(transform.GetLocation());

	APlayerController* pc = GetWorld()->GetFirstPlayerController();

	if (!pc)
		return;

	FHitResult hit;

	if (pc->GetHitResultUnderCursor(ECC_Visibility, false, hit))
	{
		const FVector playerLoc = GetOwner()->GetActorLocation();
		const FVector targetLoc = hit.ImpactPoint;

		FVector toMouse = targetLoc - playerLoc;
		toMouse.Z = 0.f; 

		if (!toMouse.IsNearlyZero())
		{
			const FRotator TargetRot = toMouse.Rotation();
			FRotator NewRot(0.f, TargetRot.Yaw, 0.f);

			GetOwner()->SetActorRotation(NewRot);
		}
	}
}

void USkillEffect_DianaQ::OnEnd()
{
	alive = false;

	Mesh_Full->SetVisibility(true);
}

void USkillEffect_DianaQ::SetFillValue(const float value)
{
	fillValue = FMath::Clamp(value, 0.f, 1.f);

	if (IsValid(MID_Crescent))
	{
		MID_Crescent->SetScalarParameterValue(FName("Value"), fillValue);
	}
}

UStaticMeshComponent* USkillEffect_DianaQ::FindStaticMeshByTag(AActor* owner, const FName tag)
{
	if (!owner)
		return nullptr;

	const TArray<UActorComponent*> found = owner->GetComponentsByTag(UStaticMeshComponent::StaticClass(), tag);
	if (found.Num() <= 0)
		return nullptr;

	return Cast<UStaticMeshComponent>(found[0]);
}

