#include "Game/Manager/UIManager.h"
#include "LOLGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/InGame/HUD/ChampiionStatusHUD.h"
#include "Game/Manager/FogOfWarManager.h"

AUIManager::AUIManager()
	: ChampionStatusHUDClass(nullptr)
	, ChampionStatusHUD(nullptr)
{
	PrimaryActorTick.bCanEverTick = false;
}

void AUIManager::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    Cast<ULOLGameInstance>(GetGameInstance())->SetUIManager(this);
}

void AUIManager::BeginPlay()
{
	Super::BeginPlay();

    if (ChampionStatusHUDClass)
    {
        if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
        {
            ChampionStatusHUD = CreateWidget<UChampiionStatusHUD>(PC, ChampionStatusHUDClass);
            if (ChampionStatusHUD)
            {
                ChampionStatusHUD->AddToViewport(10);
            }
        }
    }

    ChampionStatusHUD->SetFogTexture(Cast<ULOLGameInstance>(GetGameInstance())->GetFOWManager()->GetFogGrid()->GetFogTexture());
}

void AUIManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (ChampionStatusHUD)
    {
        ChampionStatusHUD->RemoveFromParent();
        ChampionStatusHUD = nullptr;
    }

    Super::EndPlay(EndPlayReason);
}

void AUIManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UChampiionStatusHUD* AUIManager::GetChampHUD()
{
    return ChampionStatusHUD;
}

