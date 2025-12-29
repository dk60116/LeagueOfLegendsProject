#include "Character/CharacterBase.h"
#include "Character/Champion/ChampionController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/CharacterActor.h"
#include "BrainComponent.h" 
#include "Components/WidgetComponent.h"
#include "Game/Manager/RiftManager.h"
#include "Game/Manager/FogOfWarManager.h"
#include "UI/InGame/HUD/HPBar/HPBar.h"

ACharacterBase::ACharacterBase()
	: gameInstance(nullptr)
	, type(ECharacterType::None)
	, name("")
	, camp(ESummonerCamp::Neutral)
	, alive(true)
	, attackable(false)
	, hpBar(nullptr)
	, actor(nullptr)
	, aiController(nullptr)
	, characterMesh(nullptr)
	, dynamicMaterial({})
	, dynamicMaterial_Trans({})
	, materialController(nullptr)
	, animationCom(nullptr)
	, isPlayable(false)
	, hiddenInFog(false)
{
	PrimaryActorTick.bCanEverTick = true;
}

void ACharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	gameInstance = Cast<ULOLGameInstance>(GetGameInstance());

	if (!GetWorld() || !GetWorld()->IsGameWorld())
		return;

	actor = FindComponentByClass<UCharacterActor>();

	if (actor)
		actor->Initializie(this);
	else
		UE_LOG(LogTemp, Error, TEXT("No have ActorCom: %s"), *GetActorNameOrLabel());

	characterMesh = GetMesh();
	materialController = FindComponentByClass<UMaterialController>();

	aiController = Cast<AUnitAI>(GetController());
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	InitComponents();
	InitStatus();
	InitHUD();
}

void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(GetLOLGameInstance()))
		return;

	UpdateHideInFog();
}

const FName& ACharacterBase::GetCharacterName()
{
	return name;
}

void ACharacterBase::InitStatus()
{
	if (!actor)
		return;

	alive = true;

	switch (type)
	{
	case ECharacterType::None:
		break;
	case ECharacterType::Champion:
	{
		status.VisionRange = 1500.f;
		FChampionData* data = gameInstance->GetChampionData(name);
		actor->InitStatus(data);
	}
	break;
	case ECharacterType::Turret:
	case ECharacterType::Nexus:
	case ECharacterType::Inhibitor:
	{
		status.VisionRange = 1500.f;
		FTurretData* data = gameInstance->GetTurretData(name);
		actor->InitStatus(data);
	}
	break;
	case ECharacterType::Minion:
	{
		status.VisionRange = 1000.f;
		FMinionData* data = gameInstance->GetMinionData(name);
		actor->InitStatus(data);
	}
	break;
	case ECharacterType::Monster:
		break;
	case ECharacterType::Boss:
		break;
	case ECharacterType::ETC:
		break;
	default:
		break;
	}

	if (materialController)
		materialController->SetAlpha(1.f);
	if (animationCom)
		animationCom->ResetDynamics(ETeleportType::ResetPhysics);
}

void ACharacterBase::InitComponents()
{
	if (isPlayable)
		GetLOLGameInstance()->SetMainCharacter(this);

	UCharacterMovementComponent* moveComp = GetCharacterMovement();

	if (moveComp)
	{
		bUseControllerRotationYaw = false;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->RotationRate = FRotator(0.f, 1500.f, 0.f);
		moveComp->bEnablePhysicsInteraction = false;
		moveComp->SetPlaneConstraintEnabled(false);
	}

	TArray<UMaterialInterface*> baseMaterials = characterMesh->GetMaterials();

	for (int32 i = 0; i < baseMaterials.Num(); ++i)
	{
		UMaterial* tmBase = gameInstance->GetCharacterTranslucentMaterialBase();

		dynamicMaterial.Add(UMaterialInstanceDynamic::Create(baseMaterials[i], this));
		dynamicMaterial_Trans.Add(UMaterialInstanceDynamic::Create(tmBase, this));

		if (dynamicMaterial_Trans.Last())
		{
			UTexture* retrievedTexture = nullptr;
			const bool copyTexture = dynamicMaterial.Last()->GetTextureParameterValue(FName("MainTex"), retrievedTexture);

			if (copyTexture)
			dynamicMaterial_Trans.Last()->SetTextureParameterValue(FName("MainTex"), retrievedTexture);
		}

		characterMesh->SetMaterial(i, dynamicMaterial.Last());

		if (materialController)
			materialController->Initialize(characterMesh, dynamicMaterial, dynamicMaterial_Trans);
	}

	animationCom = characterMesh->GetAnimInstance();

	if (UWidgetComponent* wc = FindComponentByClass<UWidgetComponent>())
	{
		hpBar = Cast<UHPBar>(wc->GetUserWidgetObject());

		if (hpBar)
			hpBar->InitHUD(this);
	}
}

void ACharacterBase::InitHUD()
{
	if (hpBar)
		hpBar->UpdateHPBar(status.MaxHealth, status.CurrentHealth);
	else
		UE_LOG(LogTemp, Error, TEXT("hpBar Not found - %s"), *GetActorNameOrLabel());
}

void ACharacterBase::UpdateHideInFog()
{
	if (!IsValid(GetLOLGameInstance()))
		return;

	if (!IsValid(GetLOLGameInstance()->GetRiftManager()))
		return;

	if (!IsValid(GetLOLGameInstance()->GetFOWManager()))
		return;

	if (!hiddenInFog || !alive)
		return;

	if (camp == GetLOLGameInstance()->GetRiftManager()->GetPlayerCamp() || GetLOLGameInstance()->GetFOWManager()->GetFogGrid()->IsVisibleCell(GetActorLocation()))
	{
		characterMesh->SetVisibility(true, true);
		hpBar->AbleHPBar(true);
	}
	else
	{
		characterMesh->SetVisibility(false, true);
		hpBar->AbleHPBar(false);
	}
}

ULOLGameInstance* ACharacterBase::GetLOLGameInstance() const
{
	return gameInstance;
}

const ECharacterType ACharacterBase::GetType() const
{
	return type;
}

const ESummonerCamp ACharacterBase::GetCamp() const
{
	return camp;
}

const bool ACharacterBase::IsAlive() const
{
	return alive;
}

const bool ACharacterBase::IsAttackable() const
{
	return attackable;
}

UAnimInstance* ACharacterBase::GetAnimationCom()
{
	return animationCom;
}

UHPBar* ACharacterBase::GetOverHeadHUD()
{
	return hpBar;
}

UMaterialController* ACharacterBase::GetMaterialController()
{
	return materialController;
}

UCharacterActor* ACharacterBase::GetActorCom()
{
	return actor;
}

const bool ACharacterBase::HasAI() const
{
	if (aiController)
		return true;

	return false;
}

void ACharacterBase::GetDamage(const int32 damage)
{
	status.CurrentHealth -= damage;

	if (hpBar)
		hpBar->UpdateHPBar(status.MaxHealth, status.CurrentHealth);

	if (status.CurrentHealth <= 0)
		Die();
}

void ACharacterBase::Die()
{
	alive = false;

	if (UCapsuleComponent* capsule = GetCapsuleComponent())
	{
		capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		capsule->SetGenerateOverlapEvents(false);
	}

	if (hpBar)
		hpBar->AbleHPBar(false);

	if (materialController)
		materialController->SetAlpha(0.5f);

	actor->DeadHandler();
}

FCharacterStatus& ACharacterBase::GetStatus()
{
	return status;
}

void ACharacterBase::SetActivateAIController(const bool enable)
{
	if (!aiController)
		return;

	if (UBrainComponent* brain = aiController->GetBrainComponent())
		brain->StopLogic(TEXT("Reset"));

	if (!enable)
	{
		aiController->StopMovement();
		aiController->UnPossess();
		
		GetCharacterMovement()->DisableMovement();

		return;
	}

	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	SpawnDefaultController();
	
	if (aiController)
	{
		aiController->RunBehaviorTree(aiController->GetBTAsset());
	}
}
