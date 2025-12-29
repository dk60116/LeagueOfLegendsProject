#include "Character/CharacterActor.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/SphereComponent.h"
#include "Game/Pooling/PoolingSystem.h"
#include "Game/Pooling/PooledActor.h"
#include "Battle/Projectile.h"
#include "Game/Manager/RiftManager.h"
#include "Game/Manager/FogOfWarManager.h"

UCharacterActor::UCharacterActor()
	: character(nullptr)
	, looking(false)
	, sphere(nullptr)
	, projectile(false)
	, targetObject(nullptr)
	, isAttack(false)
	, attackDelay(0.f)
	, attackDuration(0.f)
	, attackValue(0.f)
	, hitSuccess(false)
	, attackingPure(false)
	, radiusOffset(0.f)
	, targetDistance(-1.f)
	, effectContainer(nullptr)
	, attackEffect(nullptr)
	, deadHandlerTimerHandle({})
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCharacterActor::BeginPlay()
{
	Super::BeginPlay();

	InitComponents();
}
void UCharacterActor::Initializie(ACharacterBase* characterPointer)
{
	character = characterPointer;
}

void UCharacterActor::InitComponents()
{
	if (!character)
		return;

	sphere = character->FindComponentByClass<USphereComponent>();
	effectContainer = character->FindComponentByClass<UPoolingSystem>();

	if (effectContainer)
		SpawnEffectPools();
}

void UCharacterActor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!character)
	{
		UE_LOG(LogTemp, Error, TEXT("No have character : % s"), *GetName());
		return;
	}

	TickStatus(DeltaTime);
	TickTarget(DeltaTime);

	looking = targetObject && isAttack;

	if (looking)
	{
		LookTarget(targetObject, 180.f, DeltaTime);
	}
}


void UCharacterActor::ResetStatus()
{
	FCharacterStatus& status = character->GetStatus();

	status.CurrentHealth = status.MaxHealth;
	status.CurrentMana = status.MaxMana;

	status.CurrentAD = status.OriginAD;
	status.CurrentAP = status.OriginAP;

	status.CurrentArmor = status.OriginArmor;
	status.CurrentMagicResistance = status.OriginMagicResistance;

	status.CurrentAttackSpeed = status.OriginAttackSpeed;
	status.CurrentMoveSpeed = status.OriginMoveSpeed;

	status.CurrentAttackRange = status.OriginAttackRange;
}

void UCharacterActor::TickStatus(const float DeltaTIme)
{
	character->GetCharacterMovement()->bOrientRotationToMovement = character->IsAlive();

	character->GetCharacterMovement()->MaxWalkSpeed = character->GetStatus().CurrentMoveSpeed;

	if (!character->IsAlive())
		character->GetCharacterMovement()->MaxWalkSpeed = 0.f;

	attackDuration += DeltaTIme;

	if (attackDuration >= 1.f / character->GetStatus().CurrentAttackSpeed)
	{
		attackDuration = 0.f;
		isAttack = false;
		attackDelay = false;
		attackingPure = false;
	}
}

void UCharacterActor::TickTarget(const float DeltaTime)
{
	if (!targetObject || !targetObject->GetActorCom())
	{
		targetDistance = -1.f;
		scaledArmRange = 0.f;
		return;
	}

	targetDistance = FVector::DistXY(character->GetActorLocation(), targetObject->GetActorLocation());

	scaledArmRange = character->GetStatus().CurrentAttackRange + (character->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.5f) + (targetObject->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.5f) + targetObject->GetActorCom()->radiusOffset;
}

void UCharacterActor::OnSpawnHandler()
{
	if (character)
	{
		character->InitStatus();
		character->InitHUD();

		character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

		if (UCharacterMovementComponent* move = character->GetCharacterMovement())
		{
			move->SetComponentTickEnabled(true);
			move->SetMovementMode(MOVE_Walking);
			move->MaxWalkSpeed = character->GetStatus().CurrentMoveSpeed;
		}

		character->SetActivateAIController(true);

		isAttack = false;
		attackDelay = false;
		attackingPure = false;
		hitSuccess = false;
		attackDuration = 0.f;
		attackValue = 0.f;
		targetObject = nullptr;
		targetDistance = -1.f;
		scaledArmRange = 0.f;

		if (UWorld* World = GetWorld())
			World->GetTimerManager().ClearTimer(deadHandlerTimerHandle);
		
		if (character->GetLOLGameInstance()->GetRiftManager()->GetPlayerCamp() == character->GetCamp())
			character->GetLOLGameInstance()->GetFOWManager()->AddObserver(character);
	}
}

void UCharacterActor::DeadHandler()
{
	if (!sphere)
		return;

	sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (UCharacterMovementComponent* move = character->GetCharacterMovement())
	{
		move->StopMovementImmediately();
		move->DisableMovement();
		move->SetComponentTickEnabled(false);
	}

	ScheduleDeadHandler();

	character->GetLOLGameInstance()->GetFOWManager()->SubObserver(character);
}

void UCharacterActor::ReturnDead()
{
	TObjectPtr<UPooledActor> poolCom = GetOwner()->FindComponentByClass<UPooledActor>();

	if (poolCom)
		poolCom->DisablePool();
}

void UCharacterActor::StartAttackHandler()
{
	attackingPure = true;
}

void UCharacterActor::OnAttackHandler()
{
	if (!targetObject)
		return;

	attackingPure = false;
	hitSuccess = true;

	++currentAattackCombo;

	if (currentAattackCombo > comboCount - 1)
		currentAattackCombo = 0;

	if (!projectile)
	{
		FDamageValue damageValue = FDamageValue{ EDamageType::Damage_AD, character->GetStatus().CurrentAD };
		int32 damage = character->GetLOLGameInstance()->CalculateDamage(character, targetObject, damageValue);
		targetObject->GetDamage(damage);
	}
	else
	{
		ShootProjectile();
	}
}

void UCharacterActor::EndAttackHandler()
{
	isAttack = false;

	attackValue = 0;
}
ACharacterBase* UCharacterActor::GetTargetObject()
{
	return targetObject;
}

void UCharacterActor::SetTargetObject(ACharacterBase* target)
{
	targetObject = target;
}

ACharacterBase* UCharacterActor::FindCharacter(const TSet<ECharacterType>& types, const float range, const ECampFilter campFilter)
{
	if (!character)
	{
		UE_LOG(LogTemp, Error, TEXT("No have character : %s"), *GetName());
		return nullptr;
	}

	UObject* worldContexObj = character;
	TArray<TEnumAsByte<EObjectTypeQuery>> objectTypes;

	objectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));
	UClass* filterClass = ACharacterBase::StaticClass();

	TArray<AActor*> ignoreActors;
	ignoreActors.Add(character);

	if (!worldContexObj || objectTypes.IsEmpty())
		return nullptr;

	TArray<AActor*> overlaps;

	UKismetSystemLibrary::SphereOverlapActors
	(
		worldContexObj,
		character->GetActorLocation(),
		range,
		objectTypes,
		filterClass,
		ignoreActors,
		overlaps
	);

	if (overlaps.IsEmpty())
		return nullptr;

	ACharacterBase* resultCharacter = nullptr;

	ACharacterBase* closest = nullptr;
	float closestDistSq = TNumericLimits<float>::Max();
	const FVector myLoc = character->GetActorLocation();

	for (AActor* actor : overlaps)
	{
		ACharacterBase* candidate = Cast<ACharacterBase>(actor);

		if (!candidate)
			continue;
		
		if (!candidate->IsAlive())
			continue;
		if (!candidate->IsAttackable())
			continue;

		if (!types.IsEmpty())
		{
			if (!types.Contains(ECharacterType::None) && !types.Contains(candidate->GetType()))
				continue;
		}

		switch (campFilter)
		{
		case ECampFilter::OwnCamp:
		{
			if (character->GetCamp() != candidate->GetCamp())
				continue;
		}
			break;
		case ECampFilter::OtherCamp:
		{
			if (character->GetCamp() == candidate->GetCamp())
				continue;
		}
			break;
		case ECampFilter::Neutral:
		{
			if (candidate->GetCamp() != ESummonerCamp::Neutral)
				continue;
		}
			break;
		case ECampFilter::Order:
		{
			if (candidate->GetCamp() != ESummonerCamp::Order)
				continue;
		}
			break;
		case ECampFilter::Chaos:
		{
			if (candidate->GetCamp() != ESummonerCamp::Chaos)
				continue;
		}
			break;
		default:
			break;
		}

		const float distSq = FVector::DistSquared(myLoc, candidate->GetActorLocation());
		if (distSq < closestDistSq)
		{
			closestDistSq = distSq;
			closest = candidate;
		}
	}

	SetTargetObject(closest);

	return closest;
}

void UCharacterActor::LookTarget(const AActor* target, const float interpSpeed, const float DeltaTime)
{
	if (!character)
	{
		UE_LOG(LogTemp, Error, TEXT("No have character : % sz"), *GetName());
		return;
	}

	if (character->GetStatus().CurrentMoveSpeed <= 0)
		return;

	if (!target)
		return;

	FVector dir = (target->GetActorLocation() - character->GetActorLocation()).GetSafeNormal();
	FRotator targetRot = dir.Rotation();

	FRotator newRot = FMath::RInterpTo(character->GetActorRotation(), targetRot, DeltaTime, interpSpeed);
	newRot.Pitch = 0.f;
	newRot.Roll = 0.f;

	character->SetActorRotation(newRot);
}

const bool UCharacterActor::IsProjectile() const
{
	return projectile;
}

const bool UCharacterActor::TryAttackTarget() const
{
	if (!character->IsAlive())
		return false;
	if (!targetObject)
		return false;
	if (isAttack)
		return false;
	if (attackDelay)
		return false;

	if (targetDistance > scaledArmRange + 5.f)
		return false;

	return true;
}

void UCharacterActor::AttackTarget()
{
	isAttack = true;
	attackDelay = true;

	SetAttackValue(25.f + currentAattackCombo * 25.f);
}

const bool UCharacterActor::IsAttacking() const
{
	return isAttack;
}

void UCharacterActor::SetAttacking(const bool value)
{
	isAttack = value;

	if (value)
	{
		SetAttackDuration(0.f);
		attackDelay = true;
	}
}

const bool UCharacterActor::IsAttackingPure() const
{
	return attackingPure;
}

const bool UCharacterActor::IsAttackDelay() const
{
	return attackDelay;
}

void UCharacterActor::ResetAttackDelay()
{
	attackDuration = 0.f;
	attackDelay = false;
}

void UCharacterActor::SetAttackDuration(const float time)
{
	attackDuration = time;
}

const float UCharacterActor::GetAttackValue() const
{
	return attackValue;
}

void UCharacterActor::SetAttackValue(const float value)
{
	attackValue = value;
}

const bool UCharacterActor::IsHitSuccess() const
{
	return hitSuccess;
}

const float UCharacterActor::GetScaledArmRange() const
{
	return scaledArmRange;
}

void UCharacterActor::ShootProjectile()
{
	TObjectPtr<AActor> projectileObj = effectContainer->SpawnActorObject(FName("AttackEffect"), FVector::ZeroVector, FRotator::ZeroRotator);

	TObjectPtr<AProjectile> projectileActor = Cast<AProjectile>(projectileObj);

	if (!projectileActor)
		return;

	FDamageValue damage = {};

	damage.type = EDamageType::Damage_AD;
	damage.value = character->GetStatus().CurrentAD;

	projectileActor->InitProjectile(character, targetObject, &damage);
}

void UCharacterActor::SpawnEffectPools()
{
	if (!effectContainer)
		return;

	if (attackEffect)
		effectContainer->PoolNewActor(FName("AttackEffect"), attackEffect, 3);
}

void UCharacterActor::ScheduleDeadHandler(float delaySeconds)
{
	if (UWorld* world = GetWorld())
	{
		world->GetTimerManager().ClearTimer(deadHandlerTimerHandle);

		FTimerDelegate delegate = FTimerDelegate::CreateUObject(this, &UCharacterActor::ReturnDead);
		world->GetTimerManager().SetTimer(deadHandlerTimerHandle, delegate, delaySeconds, false);
	}
}

