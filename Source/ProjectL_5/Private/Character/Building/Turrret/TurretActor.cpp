#include "Character/Building/Turrret/TurretActor.h"

UTurretActor::UTurretActor()
{
}

void UTurretActor::InitStatus(void* data)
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

	characterStat.OriginAttackSpeed = status.BaseAttackSpeed;
	characterStat.CurrentAttackSpeed = characterStat.OriginAttackSpeed;

	characterStat.OriginAttackRange = status.AttackRange;
	characterStat.CurrentAttackRange = characterStat.OriginAttackRange;

	characterStat.OriginAD = status.BaseAD;
	characterStat.CurrentAD = characterStat.OriginAD;

	characterStat.OriginArmor = status.BaseArmor;
	characterStat.CurrentArmor = characterStat.OriginArmor;

	characterStat.OriginMagicResistance = status.BaseMagicResistance;
	characterStat.CurrentMagicResistance = characterStat.OriginMagicResistance;

	UE_LOG(LogTemp, Error, TEXT("InitStatus"));
}

void UTurretActor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!character->IsAlive())
		return;

	AttackProcess();
}

void UTurretActor::AttackProcess()
{
	if (!targetObject)
	{
		TObjectPtr<ACharacterBase> tempTarget = nullptr;

		{
			TSet<ECharacterType> type = { ECharacterType::Minion };
			tempTarget = FindCharacter(type, character->GetStatus().CurrentAttackRange, ECampFilter::OtherCamp);

			if (tempTarget)
				targetObject = tempTarget;
		}

		if (!targetObject)
		{
			TSet<ECharacterType> type = { ECharacterType::Champion };
			tempTarget = FindCharacter(type, character->GetStatus().CurrentAttackRange, ECampFilter::OtherCamp);

			if (tempTarget)
				targetObject = tempTarget;
		}
	}
	else
	{
		if (!targetObject->IsAlive())
			targetObject = nullptr;

		if (TryAttackTarget())
		{
			AttackTarget();
			OnAttackHandler();
		}
	}
}
