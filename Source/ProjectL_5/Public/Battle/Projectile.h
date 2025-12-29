#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LOLGameInstance.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "NiagaraComponent.h"
#include "Projectile.generated.h"

USTRUCT(BlueprintType)
struct FProjectileOptions
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool hasDamage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool autoTraking;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float speed;
};

UCLASS()
class PROJECTL_5_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	AProjectile();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

public:
	void InitProjectile(const TObjectPtr<class ACharacterBase> character, const TObjectPtr<AActor> target, const FDamageValue* damage = nullptr);
	void OnDetactAction();

protected:
	void Update(const float DeltaTime);
	virtual void OnDetactEvent();

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UPooledActor> PoolActor;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMoveCom;
	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	TObjectPtr<UPrimitiveComponent> CollisionCom;
	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	TObjectPtr<UNiagaraComponent> EffectCom;

	UPROPERTY(VisibleDefaultsOnly, Category = "Projectile")
	TObjectPtr<class ACharacterBase> ownerCharacter;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<AActor> targetActor;

	UPROPERTY(EditAnywhere, Category = "Projectile")
	FProjectileOptions ProjectileOptions;

	UPROPERTY(VisibleAnywhere)
	FDamageValue dmgValue;
};
