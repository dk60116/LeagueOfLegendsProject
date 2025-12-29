#include "Game/Manager/RiftManager.h"

ARiftManager::ARiftManager()
	: playerCamp(ESummonerCamp::Order)
	, minionWayPointList({})
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARiftManager::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Cast<ULOLGameInstance>(GetGameInstance())->SetRiftManager(this);
}

void ARiftManager::BeginPlay()
{
	Super::BeginPlay();
}

void ARiftManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

const ESummonerCamp ARiftManager::GetPlayerCamp()
{
	return playerCamp;
}

AMinionWaypoint* ARiftManager::GetMinionWaypoint(const ELane lane)
{
	if (minionWayPointList.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("RiftManager::GetMinionWaypoint() - WayPointList is empty!"));
		return nullptr;
	}

    if (TObjectPtr<AMinionWaypoint>* Found = minionWayPointList.Find(lane))
        return Found->Get();

    UE_LOG(LogTemp, Warning, TEXT("RiftManager::GetMinionWaypoint - No entry for Lane=%s"),
        *StaticEnum<ELane>()->GetNameStringByValue((int64)lane));
    
    return nullptr;
}

