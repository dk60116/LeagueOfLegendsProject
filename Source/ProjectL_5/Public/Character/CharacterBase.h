#pragma once

#include "CoreMinimal.h"
#include "LOLGameInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Character/AI/UnitAI.h"
#include "Components/SkeletalMeshComponent.h"
#include "Material/MaterialController.h"
#include "CharacterBase.generated.h"

USTRUCT(BlueprintType)
struct PROJECTL_5_API FCharacterStatus
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 Level;

	// 시야
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float VisionRange;

	// 체력
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 MaxHealth;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentHealth;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 HealthRegeneration;

	// 마나
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 MaxMana;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentMana;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 ManaRegeneration;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 MPIncrease;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 MPRIncrease;

	// 공격력
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 OriginAD;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentAD;

	// 주문력
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 OriginAP;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentAP;

	//공격속도
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float OriginAttackSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float CurrentAttackSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float AttackSpeedIncrease;

	// 방어력
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 OriginArmor;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentArmor;

	// 마법저항력
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 OriginMagicResistance;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentMagicResistance;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)

	int32 MagicResistanceIncrease;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float OriginMoveSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float CurrentMoveSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float OriginAttackRange;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	float CurrentAttackRange;
};

UENUM(BlueprintType)
enum class ECharacterType : uint8 
{
	None		UMETA(DisplayName = "None"),
	Champion	UMETA(DisplayName = "Champion"),
	Turret		UMETA(DisplayName = "Turret"),
	Nexus		UMETA(DisplayName = "Nexus"),
	Inhibitor	UMETA(DisplayName = "Inhibitor"),
	Minion		UMETA(DisplayName = "Minion"),
	Monster		UMETA(DisplayName = "Monster"),
	Boss		UMETA(DisplayName = "Boss"),
	ETC			UMETA(DisplayName = "ETC")
};

UCLASS(Abstract)
class PROJECTL_5_API  ACharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ACharacterBase();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintPure)
	const FName& GetCharacterName();
	
	UFUNCTION(BlueprintCallable)
	virtual void InitStatus();
	UFUNCTION(BlueprintCallable)
	virtual void InitHUD();

protected:
	virtual void InitComponents();
	UFUNCTION(BlueprintCallable)
	void UpdateHideInFog();

public:
	UFUNCTION(BlueprintPure)
	ULOLGameInstance* GetLOLGameInstance() const;
	UFUNCTION(BlueprintPure)
	const ECharacterType GetType() const;
	UFUNCTION(BlueprintPure)
	const ESummonerCamp GetCamp() const;
	UFUNCTION(BlueprintPure)
	const bool IsAlive() const;
	UFUNCTION(BlueprintPure)
	const bool IsAttackable() const;

	UFUNCTION(BlueprintPure)
	UAnimInstance* GetAnimationCom();

	UFUNCTION(BlueprintPure)
	class UHPBar* GetOverHeadHUD();

	class UMaterialController* GetMaterialController();
	UFUNCTION(BlueprintPure)
	class UCharacterActor* GetActorCom();

	UFUNCTION(BlueprintPure)
	const bool HasAI() const;

public:
	UFUNCTION(BlueprintCallable)
	virtual void GetDamage(const int32 damage);

	UFUNCTION(BlueprintCallable)
	virtual void Die();

public:
	UFUNCTION(BlueprintPure)
	FCharacterStatus& GetStatus();

	UFUNCTION(BlueprintCallable)
	void SetActivateAIController(const bool enable);

protected:
	TObjectPtr<ULOLGameInstance> gameInstance;

	UPROPERTY(EditAnywhere)
	ECharacterType type;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName name;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ESummonerCamp camp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool alive;

	UPROPERTY(EditAnywhere)
	bool attackable;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FCharacterStatus status;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	TObjectPtr<class UHPBar>  hpBar;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UCharacterActor> actor;


	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class AUnitAI> aiController;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Render")
	TObjectPtr<USkeletalMeshComponent> characterMesh;

	UPROPERTY(VisibleAnywhere, Category = "Render")
	TArray<TObjectPtr<UMaterialInstanceDynamic>> dynamicMaterial;


	UPROPERTY(VisibleAnywhere, Category = "Render")
	TArray<TObjectPtr<UMaterialInstanceDynamic>> dynamicMaterial_Trans;

	UPROPERTY(VisibleAnywhere, Category = "Render")
	TObjectPtr<UMaterialController> materialController;

	UPROPERTY(VisibleAnywhere, Category = "Animation")
	TObjectPtr<UAnimInstance> animationCom;

	UPROPERTY(EditAnywhere)
	bool isPlayable;

	UPROPERTY(EditAnywhere)
	bool hiddenInFog;
};
