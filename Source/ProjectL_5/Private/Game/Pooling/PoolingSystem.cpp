#include "Game/Pooling/PoolingSystem.h"
#include "Game/Pooling/PooledActor.h"

UPoolingSystem::UPoolingSystem()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPoolingSystem::BeginPlay()
{
	Super::BeginPlay();
}

void UPoolingSystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UPoolingSystem::PoolNewActor(const FName& key, TSubclassOf<AActor> actorClass, const int32 count)
{
	UWorld* world = GetWorld();
	
	if (!world) 
		return;
	if (count <= 0)
		return;

	FActorSpawnParameters params;
	params.Owner = GetOwner();
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	FActorPool actorPool = {};

	actorPool.protoType = actorClass;
	actorPool.defaultSize = count;

	for (int32 i = 0; i < count; ++i)
	{
		actorPool.Actors.Add(SpawnNewActor(actorClass, key, params));
	}

	poolList.Add(key, actorPool);
}

AActor* UPoolingSystem::SpawnActorObject(const FName& target, const FVector& location, const FRotator& rotation, const float lifeTime)
{
	if (!poolList.Contains(target))
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnCharacter: Key '%s' not found in poolList!"), *target.ToString());
		return nullptr;
	}

	if (poolList[target].Actors.IsEmpty())
	{
		FActorSpawnParameters params;
		params.Owner = GetOwner();
		params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		for (int32 i = 0; i < poolList[target].defaultSize; ++i)
			poolList[target].Actors.Add(SpawnNewActor(poolList[target].protoType, target, params));
	}

	TObjectPtr<AActor> actor = poolList[target].Actors.Pop();

	if (actor)
	{
		const bool ad = lifeTime > 0.f;

		TObjectPtr<UPooledActor> poolCom = actor->FindComponentByClass<UPooledActor>();

		if (poolCom)
			poolCom->SpawnPoolHandler(ad, lifeTime);

		FActorPool& spawned = spawnedList.FindOrAdd(target);
		spawned.Actors.Add(actor);

		actor->SetActorHiddenInGame(false);
		actor->SetActorEnableCollision(true);
		actor->SetActorTickEnabled(true);

		actor->SetActorLocation(location);
		actor->SetActorRotation(rotation);
	}
	else
		UE_LOG(LogTemp, Warning, TEXT("SpawnCharacter: Key '%s' No Spawn Actor"), *target.ToString());

	return actor;
}

void UPoolingSystem::ReturnActorObject(const FName& key, TObjectPtr<AActor> ptr)
{
	ptr->SetActorHiddenInGame(true);
	ptr->SetActorEnableCollision(false);
	ptr->SetActorTickEnabled(false);

	spawnedList[key].Actors.RemoveSingleSwap(ptr);
	poolList[key].Actors.Add(ptr);
}

AActor* UPoolingSystem::SpawnNewActor(TSubclassOf<AActor> actorClass, const FName& key, FActorSpawnParameters& params)
{
	UWorld* world = GetWorld();

	if (!world)
		return nullptr;

	AActor* newActor = world->SpawnActor<AActor>(actorClass, GetOwner()->GetActorLocation(), FRotator::ZeroRotator, params);

	if (newActor)
	{
		TObjectPtr<UPooledActor> poolCom = newActor->FindComponentByClass<UPooledActor>();

		if (poolCom)
			poolCom->CreatePoolHandler(this, key);

		newActor->SetActorHiddenInGame(true);
		newActor->SetActorEnableCollision(false);
		newActor->SetActorTickEnabled(false);
	}

	return newActor;
}

