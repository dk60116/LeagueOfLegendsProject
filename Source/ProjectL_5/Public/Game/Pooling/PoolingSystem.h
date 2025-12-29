#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PoolingSystem.generated.h"

USTRUCT(BlueprintType)
struct FActorPool
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> protoType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 defaultSize;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<TObjectPtr<AActor>> Actors;
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTL_5_API UPoolingSystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPoolingSystem();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	void PoolNewActor(const FName& key, TSubclassOf<AActor> actorClass, const int32 count);
	AActor* SpawnActorObject(const FName& target, const FVector& location, const FRotator& rotation, const float lifeTime = 0.f);
	void ReturnActorObject(const FName& key, TObjectPtr<AActor> ptr);

protected:
	AActor* SpawnNewActor(TSubclassOf<AActor> actorClass, const FName& key, FActorSpawnParameters& params);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<FName, FActorPool> poolList;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<FName, FActorPool> spawnedList;
};
