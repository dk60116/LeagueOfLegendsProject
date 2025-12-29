#pragma once

#include "CoreMinimal.h"
#include "Character/Champion/ChampionSkillActor.h"
#include "SkillActor_Diana_Q.generated.h"

UCLASS( ClassGroup = (Custom), meta = (BlueprintSpawnableComponent) )
class PROJECTL_5_API USkillActor_Diana_Q : public UChampionSkillActor
{
	GENERATED_BODY()
	
public:
	USkillActor_Diana_Q();
	~USkillActor_Diana_Q();

public:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	virtual void OnUseEvent(class ACharacterBase* target, void* data) override;
	virtual void OnAttackEvent(class ACharacterBase* target, void* data) override;

protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<class AActor> EffectProto;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class AActor> EffectPtr;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class USkillEffect_DianaQ> EffectActorCom;
};
