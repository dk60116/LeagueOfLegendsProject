#include "Character/Minion/MinionActor.h"
#include "Game/Manager/RiftManager.h"
#include "Map/MinionWaypoint.h"

UMinionActor::UMinionActor()
	: lane(ELane::Top)
	, currentWaypointIndex(0)
{
}

void UMinionActor::BeginPlay()
{
	Super::BeginPlay();

	if (!character)
		return;
}

void UMinionActor::InitStatus(void* data)
{
	if (!data)
	{
		UE_LOG(LogTemp, Error, TEXT("Not found MinionData"));
		return;
	}

	const FMinionData status = *static_cast<FMinionData*>(data);

	FCharacterStatus& characterStat = character->GetStatus();

	characterStat.Level = 1;

	characterStat.MaxHealth = status.BaseHP;
	characterStat.CurrentHealth = characterStat.MaxHealth;

	characterStat.OriginMoveSpeed = status.BaseMoveSpeed;
	characterStat.CurrentMoveSpeed = characterStat.OriginMoveSpeed;

	characterStat.OriginAttackSpeed = status.BaseAttackSpeed;
	characterStat.CurrentAttackSpeed = characterStat.OriginAttackSpeed;

	characterStat.OriginAttackRange = status.AttackRange;
	characterStat.CurrentAttackRange = characterStat.OriginAttackRange;

	characterStat.OriginAD = status.BaseAD;
	characterStat.CurrentAD = characterStat.OriginAD;

	characterStat.OriginArmor = status.BaseArmor;
	characterStat.CurrentArmor = characterStat.OriginArmor;
}

void UMinionActor::OnSpawnHandler()
{
	Super::OnSpawnHandler();

	if (!IsValid(character))
		return;

	ARiftManager* rift = character->GetLOLGameInstance()->GetRiftManager();

	if (!IsValid(rift))
		return;

	currentWaypointIndex = 0;

	if (character->GetCamp() == ESummonerCamp::Chaos)
		currentWaypointIndex = rift->GetMinionWaypoint(lane)->GetPointCount() - 1;
}

const ELane UMinionActor::GetLane() const
{
	return lane;
}

void UMinionActor::SetLane(const ELane targetLane)
{
	lane = targetLane;
}

const int32 UMinionActor::GetWaypointIndex() const
{
	return currentWaypointIndex;
}

const int32 UMinionActor::NextWaypointIndex()
{
	if (character->GetCamp() == ESummonerCamp::Order)
		++currentWaypointIndex;
	else if (character->GetCamp() == ESummonerCamp::Chaos)
		--currentWaypointIndex;

	return currentWaypointIndex;
}
