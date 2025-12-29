#include "Game/Spawner/MinionSpawner.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Character/Minion/MinionActor.h"

AMinionSpawner::AMinionSpawner()
	: spawnQueue({})
	, minionTimerHandle({})
	, currentSpawnIndex(0)
	, lane(ELane::Top)
{
}

void AMinionSpawner::SpawnNext()
{
	Super::SpawnNext();

	if (!activate)
		return;

	GetWorldTimerManager().ClearTimer(minionTimerHandle);

	spawnQueue.Reset();

	for (int i = 0; i < 3; ++i)
		spawnQueue.Add(TEXT("Melee"));

	if (spawnCount % 3 == 0)
		spawnQueue.Add(TEXT("Siege"));

	for (int i = 0; i < 3; ++i)
		spawnQueue.Add(TEXT("Caster"));

	currentSpawnIndex = 0;

	GetWorldTimerManager().SetTimer
	(
		minionTimerHandle,
		this,
		&AMinionSpawner::SpawnNextInQueue,
		0.5f,
		true
	);
}

void AMinionSpawner::SpawnNextInQueue()
{
	if (currentSpawnIndex >= spawnQueue.Num())
	{
		GetWorldTimerManager().ClearTimer(minionTimerHandle);
		return;
	}

	const FName& unitType = spawnQueue[currentSpawnIndex];
	ACharacterBase* newMinion = SpawnCharacter(unitType);

	if (!newMinion)
		return;

	 UMinionActor* minionActor = Cast<UMinionActor>(newMinion->GetActorCom());

	 newMinion->SetActivateAIController(true);

	 minionActor->SetLane(lane);
	 minionActor->OnSpawnHandler();

	++currentSpawnIndex;
}
