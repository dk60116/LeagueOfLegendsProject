#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SkillEffect_DianaQ.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTL_5_API USkillEffect_DianaQ : public UActorComponent
{
	GENERATED_BODY()

public:	
	USkillEffect_DianaQ();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	UFUNCTION(BlueprintCallable)
	void OnSpawn(const FTransform& transform);
	UFUNCTION(BlueprintCallable)
	void OnEnd();

	UFUNCTION(BlueprintCallable)
	void SetFillValue(const float value);

protected:
	static UStaticMeshComponent* FindStaticMeshByTag(AActor* owner, const FName tag);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class ACharacterBase> Owner;
	UPROPERTY(VisibleAnywhere, Category = "Fill")
	TObjectPtr<UStaticMeshComponent> Mesh_Crescent;
	UPROPERTY(VisibleAnywhere, Category = "Fill")
	TObjectPtr<UStaticMeshComponent> Mesh_Full;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> MID_Crescent;
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> MID_Full;

	UPROPERTY(VisibleAnywhere, Category = "Fill")
	bool alive;
	UPROPERTY(VisibleAnywhere, Category = "Fill")
	float fillValue;

	UPROPERTY(EditAnywhere, Category = "Fill")
	float targetTime;
	UPROPERTY(VisibleAnywhere, Category = "Fill")
	float currentTime;
};
