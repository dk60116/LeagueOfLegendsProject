#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterActor.h"
#include "Character/Champion/ChampionSkillActor.h"
#include "ChampionActor.generated.h"

UCLASS(Abstract)
class PROJECTL_5_API UChampionActor : public UCharacterActor
{
	GENERATED_BODY()
	
public:
	UChampionActor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void InitStatus(void* data) override;

public:
	virtual void OnAttackHandler() override;
	UChampionSkillActor* GetSkill(const EChampionSkillSlot slot);

	UFUNCTION(BlueprintPure)
	const float GetSkillAnimValue() const;
	UFUNCTION(BlueprintCallable)
	void SetSkillAnimValue(const EChampionSkillSlot slot);
	UFUNCTION(BlueprintCallable)
	void SetSkillAnimValue_Float(const float value);

	UFUNCTION(BlueprintPure)
	const bool GetCastingSkill() const;
	UFUNCTION(BlueprintCallable)
	void SetCastingSkill (const bool value);

protected:
	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UChampionSkillActor>> skillList;

	UPROPERTY(VisibleAnywhere)
	bool castingSkill;
	UPROPERTY(VisibleAnywhere)
	float skillAnimationValue;
};
