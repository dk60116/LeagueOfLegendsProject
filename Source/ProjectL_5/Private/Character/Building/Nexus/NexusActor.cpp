#include "Character/Building/Nexus/NexusActor.h"

UNexusActor::UNexusActor()
	: deadMesh(nullptr)
{
}

void UNexusActor::BeginPlay()
{
	Super::BeginPlay();

	TArray<USkeletalMeshComponent*> skeletalMeshes;
	GetOwner()->GetComponents<USkeletalMeshComponent>(skeletalMeshes);

	for (USkeletalMeshComponent* comp : skeletalMeshes)
	{
		if (!comp)
			continue;

		if (comp->GetName() == TEXT("Mesh (Dead)"))
			deadMesh = comp;
	}

	if (deadMesh)
	{
		deadMesh->SetVisibility(false);
		deadMesh->SetHiddenInGame(true);
	}
}

void UNexusActor::InitStatus(void* data)
{
	if (!data)
	{
		UE_LOG(LogTemp, Error, TEXT("Not found TurretData"));
		return;
	}

	const FTurretData status = *static_cast<FTurretData*>(data);

	FCharacterStatus& characterStat = character->GetStatus();

	characterStat.MaxHealth = status.BaseHP;
	characterStat.CurrentHealth = characterStat.MaxHealth;

	characterStat.HealthRegeneration = status.HPRecursive;
}
