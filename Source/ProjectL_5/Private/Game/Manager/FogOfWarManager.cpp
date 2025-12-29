#include "Game/Manager/FogOfWarManager.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Components/PostProcessComponent.h"
#include "Engine/World.h"
#include "Character/CharacterBase.h"
#include "LOLGameInstance.h"

AFogOfWarManager::AFogOfWarManager()
	: FogGrid(nullptr)
	, observerList({})
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFogOfWarManager::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Cast<ULOLGameInstance>(GetGameInstance())->SetFOWManager(this);
}

void AFogOfWarManager::BeginPlay()
{
	Super::BeginPlay();
}

void AFogOfWarManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

AFogGrid* AFogOfWarManager::GetFogGrid()
{
	return FogGrid;
}

void AFogOfWarManager::AddObserver(ACharacterBase* character)
{
	if (!IsValid(character))
		return;

	observerList.Add(character);
}

void AFogOfWarManager::SubObserver(ACharacterBase* character)
{
	if (!IsValid(character))
		return;

	observerList.RemoveSwap(character);
}

TArray<TObjectPtr<ACharacterBase>>& AFogOfWarManager::GetObserverList()
{
	return observerList;
}
