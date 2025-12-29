#include "Game/Pooling/PooledActor.h"
#include "Game/Pooling/PoolingSystem.h"

UPooledActor::UPooledActor()
	: container(nullptr)
	, poolKey(NAME_None)
	, autoDisable(false)
	, passedTime(0.f)
	, targetTime(0.f)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPooledActor::BeginPlay()
{
	Super::BeginPlay();

	container = GetOwner()->FindComponentByClass<UPoolingSystem>();
}

void UPooledActor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	passedTime += DeltaTime;

	if (autoDisable)
	{
		if (passedTime >= targetTime)
			DisablePool();
	}
}

void UPooledActor::CreatePoolHandler(const TObjectPtr<UPoolingSystem> ps, const FName& key)
{
	container = ps;
	poolKey = key;
}

void UPooledActor::SpawnPoolHandler(const bool ad, const float lifeTime)
{
	autoDisable = ad;
	passedTime = 0.f;
	targetTime = lifeTime;
}

void UPooledActor::DisablePool()
{
	autoDisable = false;
	passedTime = 0.f;
	targetTime = 0.f;

	container->ReturnActorObject(poolKey, GetOwner());
}

