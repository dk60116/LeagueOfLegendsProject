// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Game/Spawner/CharacterSpawner.h"
#include "MinionSpawner.generated.h"

UCLASS()
class PROJECTL_5_API AMinionSpawner : public ACharacterSpawner
{
	GENERATED_BODY()

public:
	AMinionSpawner();
	
public:
	virtual void SpawnNext() override;
	void SpawnNextInQueue();

	UPROPERTY()
	TArray<FName> spawnQueue;

protected:
	FTimerHandle minionTimerHandle;

	UPROPERTY(VisibleAnywhere)
	int currentSpawnIndex;

	UPROPERTY(EditAnywhere)
	ELane lane;
};
