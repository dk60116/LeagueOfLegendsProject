#include "Character/Building/Inhibitor/InhibitorActor.h"

UInhibitorActor::UInhibitorActor()
{
}

void UInhibitorActor::InitStatus(void* data)
{
	if (!data)
	{
		UE_LOG(LogTemp, Error, TEXT("Not found TurretData"));
		return;
	}

	const FTurretData status = *static_cast<FTurretData*>(data);

	FCharacterStatus& characterStat = character->GetStatus();

	characterStat.Level = 1;

	characterStat.MaxHealth = status.BaseHP;
	characterStat.CurrentHealth = characterStat.MaxHealth;

	characterStat.HealthRegeneration = status.HPRecursive;
}
