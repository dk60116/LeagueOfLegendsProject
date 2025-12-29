#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LOLGameInstance.h"
#include "RiftManager.generated.h"

UCLASS()
class PROJECTL_5_API ARiftManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ARiftManager();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintPure)
	const ESummonerCamp GetPlayerCamp();

	UFUNCTION(BlueprintPure)
	AMinionWaypoint* GetMinionWaypoint(const ELane lane);

private:
	UPROPERTY(EditAnywhere)
	ESummonerCamp playerCamp;

	UPROPERTY(EditAnywhere)
	TMap<ELane, TObjectPtr<class AMinionWaypoint>> minionWayPointList;
};
