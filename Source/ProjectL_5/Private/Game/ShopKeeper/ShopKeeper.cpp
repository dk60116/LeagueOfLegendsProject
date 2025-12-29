#include "Game/ShopKeeper/ShopKeeper.h"

AShopKeeper::AShopKeeper()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AShopKeeper::BeginPlay()
{
	Super::BeginPlay();
	
}

void AShopKeeper::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

