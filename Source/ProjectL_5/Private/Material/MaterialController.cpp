#include "Material/MaterialController.h"

UMaterialController::UMaterialController()
	: targetMesh(nullptr)
	, dynamicMaterial({})
	, dynamicMaterial_Trans({})
	, alpha(1.f)
{
}

void UMaterialController::Initialize(UMeshComponent* mesh, TArray<UMaterialInstanceDynamic*> materials, TArray<UMaterialInstanceDynamic*> material_Ts)
{
	targetMesh = mesh;
	dynamicMaterial = materials;
	dynamicMaterial_Trans = material_Ts;
}

void UMaterialController::BeginPlay()
{
}

void UMaterialController::SetAlpha(const float value)
{
	if (!targetMesh)
		return;

	alpha = value;

	if (alpha >= 1.f)
	{
		for (int32 i = 0; i < dynamicMaterial.Num(); ++i)
		{
			targetMesh->SetMaterial(i, dynamicMaterial[i]);
			dynamicMaterial[i]->SetScalarParameterValue(FName("Alpha"), alpha);
		}
	}
	else
	{
		for (int32 i = 0; i < dynamicMaterial_Trans.Num(); ++i)
		{
			targetMesh->SetMaterial(i, dynamicMaterial_Trans[i]);
			dynamicMaterial_Trans[i]->SetScalarParameterValue(FName("Alpha"), alpha);
		}
	}
}
