#include "LOLGameInstance.h"
#include "EngineUtils.h"
#include "Game/Manager/RiftManager.h"
#include "Game/Manager/FogOfWarManager.h"
#include "Character/CharacterBase.h"
#include "Math/UnrealMathUtility.h"

ULOLGameInstance::ULOLGameInstance()
    : RiftManager(nullptr)
    , FogOfWarManager(nullptr)
	, championData(nullptr)
    , minionData(nullptr)
    , characterTranslucentMatBase(nullptr)
{
}

void ULOLGameInstance::Init()
{
    Super::Init();
}

FChampionData* ULOLGameInstance::GetChampionData(const FName& name)
{
    if (!championData)
    {
        UE_LOG(LogTemp, Error, TEXT("GetChampionData: DataTable is null."));
        return nullptr;
    }

    if (championData->GetRowStruct() != FChampionData::StaticStruct())
    {
        UE_LOG(LogTemp, Error, TEXT("GetChampionData: RowStruct mismatch. Expected FChampionData on %s"),
            *GetNameSafe(championData));
        
        return nullptr;
    }

    const TMap<FName, uint8*>& RowMap = championData->GetRowMap();
    for (const TPair<FName, uint8*>& Pair : RowMap)
    {
        FChampionData* Row = reinterpret_cast<FChampionData*>(Pair.Value);
        if (Row && Row->Name.IsEqual(name))
            return Row;
    }
    
    return nullptr;
}

FMinionData* ULOLGameInstance::GetMinionData(const FName& name)
{
    if (!minionData)
    {
        UE_LOG(LogTemp, Error, TEXT("GetMiniionData: DataTable is null."));
        return nullptr;
    }

    if (minionData->GetRowStruct() != FMinionData::StaticStruct())
    {
        UE_LOG(LogTemp, Error, TEXT("GetMiniionData: RowStruct mismatch. Expected FMinionData on %s"), *GetNameSafe(minionData));
        return nullptr;
    }

    const TMap<FName, uint8*>& RowMap = minionData->GetRowMap();
    for (const TPair<FName, uint8*>& Pair : RowMap)
    {
        FMinionData* Row = reinterpret_cast<FMinionData*>(Pair.Value);
        if (Row && Row->Name.IsEqual(name))
            return Row;
    }

    return nullptr;
}

FTurretData* ULOLGameInstance::GetTurretData(const FName& name)
{
    if (!turretData)
    {
        UE_LOG(LogTemp, Error, TEXT("GetTurretData: DataTable is null."));
        return nullptr;
    }

    if (turretData->GetRowStruct() != FTurretData::StaticStruct())
    {
        UE_LOG(LogTemp, Error, TEXT("GetMiniionData: RowStruct mismatch. Expected FTurretData on %s"), *GetNameSafe(turretData));
        return nullptr;
    }

    const TMap<FName, uint8*>& RowMap = turretData->GetRowMap();
    for (const TPair<FName, uint8*>& Pair : RowMap)
    {
        FTurretData* Row = reinterpret_cast<FTurretData*>(Pair.Value);
        if (Row && Row->Name.IsEqual(name))
            return Row;
    }

    return nullptr;
}

UMaterial* ULOLGameInstance::GetCharacterTranslucentMaterialBase()
{
    return characterTranslucentMatBase;
}

void ULOLGameInstance::SetRiftManager(ARiftManager* managerPtr)
{
    RiftManager = managerPtr;
}

ARiftManager* ULOLGameInstance::GetRiftManager()
{
    if (!RiftManager)
    {
        for (TActorIterator<ARiftManager> It(GetWorld()); It; ++It)
        {
            RiftManager = *It;
            break;
        }
    }

    return RiftManager;
}

AFogOfWarManager* ULOLGameInstance::SetFOWManager(AFogOfWarManager* managerPtr)
{
    if (!FogOfWarManager)
    {
        for (TActorIterator<AFogOfWarManager> It(GetWorld()); It; ++It)
        {
            FogOfWarManager = *It;
            break;
        }
    }

    return FogOfWarManager;
}

AFogOfWarManager* ULOLGameInstance::GetFOWManager()
{
    return FogOfWarManager;
}

AUIManager* ULOLGameInstance::SetUIManager(AUIManager* managerPtr)
{
    return UIManager = managerPtr;
}

AUIManager* ULOLGameInstance::GetUIManager()
{
    return UIManager;
}

ACharacterBase* ULOLGameInstance::GetPlayer()
{
    return playerCharacter;
}

void ULOLGameInstance::SetMainCharacter(ACharacterBase* character)
{
    playerCharacter = character;
}

const int32 ULOLGameInstance::CalculateDamage(class ACharacterBase* attaker, class ACharacterBase* defender, const FDamageValue& damage, FDamageOptions* options)
{
    float resultDamage = static_cast<float>(damage.value);

    switch (damage.type)
    {
    case EDamageType::Damage_True:
        break;
    case EDamageType::Damage_AD:
        resultDamage *= 100.f / (100.f + static_cast<float>(defender->GetStatus().CurrentArmor));
        break;
    case EDamageType::Damage_AP:
        break;
    default:
        break;
    }

    float finalRatio = 1.f;

    if (options)
    {
        for (int32 i = 0; i < options->finalRatio.Num(); ++i)
            finalRatio *= options->finalRatio[i];
    }

    resultDamage *= finalRatio;

    const int32 finalDamage = FMath::FloorToInt(resultDamage);

    return finalDamage;
}
