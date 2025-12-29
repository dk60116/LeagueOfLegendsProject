#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Character/CharacterBase.h"
#include "CharacterActor.generated.h"


UCLASS( Abstract, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )

class PROJECTL_5_API UCharacterActor : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCharacterActor();

protected:
	virtual void BeginPlay() override;

public:
	void Initializie(ACharacterBase* characterPointer);

public:
	virtual void InitComponents();
	virtual void InitStatus(void* data) PURE_VIRTUAL(UCharacterActor::InitStatus, );
	UFUNCTION(BlueprintCallable)
	virtual void ResetStatus();
	virtual void TickStatus(const float DeltaTIme);
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void TickTarget(const float DeltaTime);

	virtual void OnSpawnHandler();
	virtual void DeadHandler();
	void ReturnDead();

	UFUNCTION(BlueprintCallable)
	virtual void StartAttackHandler();
	UFUNCTION(BlueprintCallable)
	virtual void OnAttackHandler();
	UFUNCTION(BlueprintCallable)
	virtual void EndAttackHandler();

	UFUNCTION(BlueprintPure)
	ACharacterBase* GetTargetObject();
	UFUNCTION(BlueprintCallable)
	void SetTargetObject(ACharacterBase* target);

	UFUNCTION(BlueprintPure)
	ACharacterBase* FindCharacter(const TSet<ECharacterType>& types, const float range, const ECampFilter campFilter = ECampFilter::OtherCamp);

	void LookTarget(const AActor* target, const float interpSpeed, const float DeltaTime);

	UFUNCTION(BlueprintPure)
	const bool IsProjectile() const;
	UFUNCTION(BlueprintPure)
	const bool TryAttackTarget() const;
	UFUNCTION(BlueprintCallable)
	virtual void AttackTarget();
	UFUNCTION(BlueprintPure)
	const bool IsAttacking() const;
	UFUNCTION(BlueprintCallable)
	virtual void SetAttacking(const bool value);
	UFUNCTION(BlueprintPure)
	const bool IsAttackingPure() const;
	UFUNCTION(BlueprintPure)
	const bool IsAttackDelay() const;
	UFUNCTION(BlueprintCallable)
	virtual void ResetAttackDelay();
	UFUNCTION(BlueprintCallable)
	void SetAttackDuration(const float time);
	UFUNCTION(BlueprintPure)
	const float GetAttackValue() const;
	UFUNCTION(BlueprintCallable)
	void SetAttackValue(const float value);
	UFUNCTION(BlueprintPure)
	const bool IsHitSuccess() const;
	UFUNCTION(BlueprintPure)
	const float GetScaledArmRange() const;
	UFUNCTION(BlueprintCallable)
	void ShootProjectile();

protected:
	void SpawnEffectPools();
	void ScheduleDeadHandler(float delaySeconds = 3.f);

protected:
	TObjectPtr<ACharacterBase> character;
	bool looking;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<class USphereComponent> sphere;

	UPROPERTY(EditAnywhere)
	bool projectile;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ACharacterBase> targetObject;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool isAttack;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool attackDelay;

	// ÄÞº¸ °¹¼ö
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 comboCount;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int currentAattackCombo;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float attackDuration;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float attackValue;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool hitSuccess;
	UPROPERTY(VisibleAnywhere)
	bool attackingPure;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float radiusOffset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float targetDistance;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float scaledArmRange;

	UPROPERTY(VisibleAnywhere, Category = "Effect")
	TObjectPtr<class UPoolingSystem> effectContainer;
	UPROPERTY(EditAnywhere, Category = "Effect")
	TSubclassOf<AActor> attackEffect;

	FTimerHandle deadHandlerTimerHandle;
};
