#include "Map/MapObstacle.h"

AMapObstacle::AMapObstacle()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMapObstacle::BeginPlay()
{
	Super::BeginPlay();
}

void AMapObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

