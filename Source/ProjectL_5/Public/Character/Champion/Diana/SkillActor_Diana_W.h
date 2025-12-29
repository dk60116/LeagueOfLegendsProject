#pragma once

#include "CoreMinimal.h"
#include "Character/Champion/ChampionSkillActor.h"
#include "SkillActor_Diana_W.generated.h"

UCLASS( ClassGroup = (Custom), meta = (BlueprintSpawnableComponent) )
class PROJECTL_5_API USkillActor_Diana_W : public UChampionSkillActor
{
	GENERATED_BODY()

public:
	USkillActor_Diana_W();
	~USkillActor_Diana_W();

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	virtual void OnAttackEvent(class ACharacterBase* target, void* data) override;
};
