#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LOLGameInstance.h"
#include "Game/Manager/RiftManager.h"
#include "MinionWaypoint.generated.h"

UCLASS()
class PROJECTL_5_API AMinionWaypoint : public AActor
{
	GENERATED_BODY()
	
public:	
	AMinionWaypoint();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

public:
	UFUNCTION(BlueprintPure)
	const ELane GetLane() const;
	UFUNCTION(BlueprintPure)
	const int32 GetPointCount() const;

protected:
	void RebuildWaypointCache();
	void RebuildDebugLines();


	const TArray<FVector>& GetWaypointList();

protected:
	UPROPERTY(EditAnywhere, Category = "Lane")
	ESummonerCamp camp;
	UPROPERTY(EditAnywhere, Category = "Lane")
	ELane lane;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lane")
	TArray<FVector> waypointPositions;

	UPROPERTY(VisibleDefaultsOnly, Category = "Components")
	class ULineBatchComponent* debugLineBatch;
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugPath = true;
	UPROPERTY(EditAnywhere, Category = "Debug")
	FColor debugLineColor;
	UPROPERTY(EditAnywhere, Category = "Debug")
	float debugLineThickness;
};
