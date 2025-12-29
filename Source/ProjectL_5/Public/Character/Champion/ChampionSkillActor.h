#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ChampionSkillActor.generated.h"

UENUM(BlueprintType)
enum class EChampionSkillType : uint8
{
	Passive,
	Active
};

UENUM(BlueprintType)
enum class EChampionSkillSlot : uint8
{
	P,
	Q,
	W,
	E,
	R,
	None
};

UCLASS( Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTL_5_API UChampionSkillActor : public UActorComponent
{
	GENERATED_BODY()

public:	
	UChampionSkillActor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	virtual void OnUseEvent(class ACharacterBase* target, void* data);
	virtual void OnAttackEvent(class ACharacterBase* target, void* data);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class ACharacterBase> ownerChamp;
	UPROPERTY(EditAnywhere)
	FName skillName;
	UPROPERTY(EditAnywhere)
	EChampionSkillType skillType;
	UPROPERTY(EditAnywhere)
	EChampionSkillSlot skillSlot;
	UPROPERTY(EditAnywhere)
	TObjectPtr<class UTexture2D> SkillIcon;
	UPROPERTY(VisibleAnywhere)
	bool playingAnim;
	UPROPERTY(EditAnywhere)
	float animationDuring;
	UPROPERTY(VisibleAnywhere)
	float animationPassedTime;
};
