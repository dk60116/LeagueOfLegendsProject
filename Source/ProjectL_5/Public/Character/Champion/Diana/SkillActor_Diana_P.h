#pragma once

#include "CoreMinimal.h"
#include "Character/Champion/ChampionSkillActor.h"
#include "SkillActor_Diana_P.generated.h"

UCLASS( ClassGroup = (Custom), meta = (BlueprintSpawnableComponent) )
class PROJECTL_5_API USkillActor_Diana_P : public UChampionSkillActor
{
	GENERATED_BODY()

public:
	USkillActor_Diana_P();
	~USkillActor_Diana_P();

public:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	virtual void OnAttackEvent(class ACharacterBase* target, void* data) override;

protected:
	UPROPERTY(VisibleAnywhere)
	int loonaCount;
	UPROPERTY(VisibleAnywhere)
	bool loonaEnable;
	UPROPERTY(EditAnywhere)
	float loonaCountLifeTime;
	UPROPERTY(VisibleAnywhere)
	float loonaCountPassedTime;

	UPROPERTY(VisibleAnywhere)
	float attackSpdMaxTime;
	UPROPERTY(VisibleAnywhere)
	float attackSpdCrtTime;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UPointLightComponent> WeaponLight;
};
