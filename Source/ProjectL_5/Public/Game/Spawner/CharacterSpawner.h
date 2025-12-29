#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/CharacterBase.h"
#include "Game/Pooling/PoolingSystem.h"
#include "CharacterSpawner.generated.h"

USTRUCT()
struct FSpawnerCharacterSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> actor;
	UPROPERTY(EditAnywhere)
	int32 count;
};

UCLASS(Abstract)
class PROJECTL_5_API ACharacterSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	ACharacterSpawner();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	ACharacterBase* SpawnCharacter(const FName& target);
	virtual void SpawnNext();
	
protected:
	UPROPERTY(EditAnywhere, Category = "Spawn")
	bool activate;
	UPROPERTY(EditAnywhere, Category = "Spawn")
	TMap<FName, FSpawnerCharacterSet> characterList;
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float spawnDelay;
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float spawnInterval;

	FTimerHandle spawnTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	TArray<FName> currentSpawnList;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawn")
	int spawnCount;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pool", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPoolingSystem> PoolingSystem;
};
