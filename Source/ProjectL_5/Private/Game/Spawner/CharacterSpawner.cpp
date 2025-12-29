#include "Game/Spawner/CharacterSpawner.h"

ACharacterSpawner::ACharacterSpawner()
	: activate(true)
	, characterList({})
	, spawnDelay(0.f)
	, spawnInterval(30.f)
	, spawnTimerHandle({})
	, currentSpawnList({})
	, spawnCount(0)
	, PoolingSystem(nullptr)
{
	PrimaryActorTick.bCanEverTick = true;
	PoolingSystem = CreateDefaultSubobject<UPoolingSystem>(TEXT("PoolingSystem"));
}

void ACharacterSpawner::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ACharacterSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (PoolingSystem)
	{
		for (auto& pair : characterList)
		{
			PoolingSystem->PoolNewActor(pair.Key, pair.Value.actor, pair.Value.count);
		}
	}

	if (spawnInterval > 0.f)
	{
		GetWorldTimerManager().SetTimer
		(
			spawnTimerHandle,
			this,
			&ACharacterSpawner::SpawnNext,
			spawnInterval,
			true,
			spawnDelay
		);
	}
}

void ACharacterSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

ACharacterBase* ACharacterSpawner::SpawnCharacter(const FName& target)
{
	if (!PoolingSystem)
		return nullptr;

	if (!characterList.Contains(target))
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnCharacter: Key '%s' not found in characterList!"), *target.ToString());
		return nullptr;
	}

	const FVector spawnLocation = GetActorLocation();
	const FRotator spawnRotation = GetActorRotation();

	AActor* newCharacter = PoolingSystem->SpawnActorObject(target, spawnLocation, spawnRotation);

	return Cast<ACharacterBase>(newCharacter);
}

void ACharacterSpawner::SpawnNext()
{
	if (!activate)
		return;

	++spawnCount;
}

