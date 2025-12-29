#include "Battle/Projectile.h"
#include "Game/Pooling/PooledActor.h"
#include "Character/CharacterBase.h"

AProjectile::AProjectile()
	: PoolActor(nullptr)
	, ProjectileMoveCom(nullptr)
	, CollisionCom(nullptr)
	, EffectCom(nullptr)
	, ownerCharacter(nullptr)
	, targetActor(nullptr)
	, ProjectileOptions({})
	, dmgValue({})
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProjectile::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	PoolActor = FindComponentByClass<UPooledActor>();
	ProjectileMoveCom = FindComponentByClass<UProjectileMovementComponent>();
	CollisionCom = FindComponentByClass<UPrimitiveComponent>();
	EffectCom = FindComponentByClass<UNiagaraComponent>();
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	if (EffectCom)
	{
		EffectCom->DeactivateImmediate();
		EffectCom->SetHiddenInGame(true);
	}
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Update(DeltaTime);
}

void AProjectile::InitProjectile(const TObjectPtr<ACharacterBase> character, const TObjectPtr<AActor> target, const FDamageValue* damage)
{
	ownerCharacter = character;
	targetActor = target;
	
	if (damage)
		dmgValue = *damage;

	SetActorLocation(character->GetActorLocation());

	if (EffectCom)
	{
		EffectCom->DeactivateImmediate();
		EffectCom->ResetSystem();
		EffectCom->SetHiddenInGame(false);

		EffectCom->ReinitializeSystem();
		EffectCom->Activate(true);
	}
}

void AProjectile::OnDetactAction()
{
	if (ProjectileOptions.hasDamage)
	{
		TObjectPtr<ACharacterBase> targetC = Cast<ACharacterBase>(targetActor);

		if (targetC)
		{
			int32 damage = Cast<ULOLGameInstance>(GetGameInstance())->CalculateDamage(ownerCharacter, targetC, dmgValue);
			targetC->GetDamage(damage);
			return;
		}
	}
}

void AProjectile::Update(const float DeltaTime)
{
	if (ProjectileOptions.autoTraking)
	{
		if (targetActor)
		{
			const FVector myPos = GetActorLocation();
			const FVector targetPos = targetActor->GetActorLocation();

			TObjectPtr<ACharacterBase> targetC = Cast<ACharacterBase>(targetActor);

			const FVector dir = (targetPos - myPos).GetSafeNormal();

			const float Speed = ProjectileOptions.speed;
			const FVector newPos = myPos + dir * Speed * DeltaTime;

			const FRotator targetRot = dir.Rotation();
			const FRotator smoothRot = FMath::RInterpTo(GetActorRotation(), targetRot, DeltaTime, 10.f);

			if (FVector::DistXY(newPos, targetPos) < 10.f || !targetC->IsAlive())
				OnDetactEvent();

			SetActorLocationAndRotation(newPos, smoothRot);
		}
	}
}

void AProjectile::OnDetactEvent()
{
	OnDetactAction();
	PoolActor->DisablePool();
	return;
}

