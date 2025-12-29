#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterActor.h"
#include "MinionActor.generated.h"

UCLASS()
class PROJECTL_5_API UMinionActor : public UCharacterActor
{
	GENERATED_BODY()

public:
	UMinionActor();

public:
	virtual void BeginPlay() override;

public:
	virtual void InitStatus(void* data) override;
	virtual void OnSpawnHandler() override;

	UFUNCTION(BlueprintPure)
	const ELane GetLane() const;
	UFUNCTION(BlueprintCallable)
	void SetLane(const ELane targetLane);
	UFUNCTION(BlueprintPure)
	const int32 GetWaypointIndex() const;
	UFUNCTION(BlueprintCallable)
	const int32 NextWaypointIndex();

protected:
	UPROPERTY(EditAnywhere)
	ELane lane;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 currentWaypointIndex;
};
