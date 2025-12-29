#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "LOLGameInstance.generated.h"

using namespace std;

UENUM(BlueprintType)
enum class ESummonerCamp : uint8 { Neutral, Order, Chaos };
UENUM(BlueprintType)
enum class ELane : UINT8 { None, Top, Mid, Bottom };
UENUM(BlueprintType)
enum class EDamageType : uint8 { Damage_True, Damage_AD, Damage_AP };
UENUM(BlueprintType)
enum class ECampFilter : uint8 { NoFilter, OwnCamp, OtherCamp, Neutral, Order, Chaos };

USTRUCT()
struct FCharacterData : public FTableRowBase
{
	GENERATED_BODY()

	// 이름
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name;
};

USTRUCT()
struct FDamageValue
{
	GENERATED_BODY()

	EDamageType type;
	int32 value;
};

USTRUCT()
struct FDamageOptions
{
	GENERATED_BODY()

	int32 ADPenteration;
	float ArmorPenteration;

	int32 APPenteration;
	float MagicPenteration;

	TArray<float> finalRatio;
};

USTRUCT()
struct FChampionData : public FCharacterData
{
	GENERATED_BODY()

	// 체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HealthRegeneration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HPIncrease;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HPRIncrease;

	// 마나
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Mana;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ManaRegeneration;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MPIncrease;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MPRIncrease;

	// 공격력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 AttackDamage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ADIncrease;

	//공격속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeedIncrease;

	// 방어력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Armor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ArmorIncrease;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MagicResistance;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MagicResistanceIncrease;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRange;
};

USTRUCT()
struct FUnitData : public FCharacterData
{
	GENERATED_BODY()

	// 체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseHP;

	// 공격력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseAD;

	//공격속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseAttackSpeed;

	// 방어력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseArmor;
	
	// 마법저항력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseMagicResistance;

	// 이동속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseMoveSpeed;

	// 사정거리
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRange;

	// 골드
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 BaseGold;
	
	// 경험치
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseExp;
};

USTRUCT()
struct FMinionData : public FUnitData
{
	GENERATED_BODY()
};

USTRUCT()
struct FTurretData : public FUnitData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ADIncerase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HPRecursive;
};

UCLASS()
class PROJECTL_5_API  ULOLGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	ULOLGameInstance();

	virtual void Init() override;

public:
	UFUNCTION(BlueprintCallable)
	void SetRiftManager(class ARiftManager* managerPtr);
	UFUNCTION(BlueprintPure)
	class ARiftManager* GetRiftManager();

	UFUNCTION(BlueprintCallable)
	class AFogOfWarManager* SetFOWManager(class AFogOfWarManager* managerPtr);
	UFUNCTION(BlueprintPure)
	class AFogOfWarManager* GetFOWManager();

	UFUNCTION(BlueprintCallable)
	class AUIManager* SetUIManager(class AUIManager* managerPtr);
	UFUNCTION(BlueprintPure)
	class AUIManager* GetUIManager();
	
	UFUNCTION(BlueprintPure)
	ACharacterBase* GetPlayer();
	UFUNCTION()
	void SetMainCharacter(class ACharacterBase* character);

public:
	FChampionData* GetChampionData(const FName& name);
	FMinionData* GetMinionData(const FName& name);
	FTurretData* GetTurretData(const FName& name);

	UMaterial* GetCharacterTranslucentMaterialBase();

	const int32 CalculateDamage(class ACharacterBase* attaker, class ACharacterBase* defender, const FDamageValue& damage, FDamageOptions* options = nullptr);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Manager", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class ARiftManager> RiftManager;
	UPROPERTY(EditDefaultsOnly, Category = "Manager", meta = (AllowPrivateAccess = "true"))
	TObjectPtr <class AFogOfWarManager> FogOfWarManager;
	UPROPERTY(EditDefaultsOnly, Category = "Manager", meta = (AllowPrivateAccess = "true"))
	TObjectPtr <class AUIManager> UIManager;

	UPROPERTY(VisibleAnywhere, Category = "Data", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UDataTable> championData;
	UPROPERTY(EditDefaultsOnly, Category = "Data", meta = (AllowPrivateAccess = "true"))
	class UDataTable* minionData;
	UPROPERTY(EditDefaultsOnly, Category = "Data", meta = (AllowPrivateAccess = "true"))
	class UDataTable* turretData;
	UPROPERTY(EditDefaultsOnly, Category = "Material", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UMaterial> characterTranslucentMatBase;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class ACharacterBase> playerCharacter;
};
