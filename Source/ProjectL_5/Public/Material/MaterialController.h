#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MaterialController.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UMaterialController : public UActorComponent
{
	GENERATED_BODY()
	
public:
	UMaterialController();

public:
	void Initialize(UMeshComponent* mesh, TArray<UMaterialInstanceDynamic*> materials, TArray<UMaterialInstanceDynamic*> material_Ts);

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable)
	void SetAlpha(const float value);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMeshComponent> targetMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<UMaterialInstanceDynamic>> dynamicMaterial;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<UMaterialInstanceDynamic>> dynamicMaterial_Trans;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float alpha;
};
