#include "Character/Champion/ChampionController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/Champion/ChampionActor.h"
#include "NavigationSystem.h"
#include "Character/CharacterBase.h"
#include "Character/CharacterActor.h"
#include "Components/CapsuleComponent.h"
#include "Game/Pooling/PoolingSystem.h"
#include "NiagaraComponent.h"

AChampionController::AChampionController()
    : InputContext(nullptr)
    , bClickRightMouse(false)
    , targetLocation(FVector::ZeroVector)
    , MyChampion(nullptr)
    , characterChannel(ECC_Visibility)
    , PoolingCom(nullptr)
    , spawnedEffect(false)
{
}

AChampionController::~AChampionController()
{
}

void AChampionController::SetupInputComponent()
{
    Super::SetupInputComponent();

    bShowMouseCursor = true;

    UEnhancedInputComponent* enhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

    InputComponent->BindAction("RightClick", IE_Pressed, this, &AChampionController::InputRightMouseButtonPressed);
    InputComponent->BindAction("RightClick", IE_Released, this, &AChampionController::InputRightMouseButtonReleased);

    UEnhancedInputComponent* enhancedInput = CastChecked<UEnhancedInputComponent>(InputComponent);

    if (enhancedInput)
    {
        enhancedInput->BindAction(CastSkillAction, ETriggerEvent::Started, this, &AChampionController::CastSkill);
    }
}

void AChampionController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (ULocalPlayer* lp = GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem* subsystem = lp->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            subsystem->AddMappingContext(InputContext, 0);
    }

    MyChampion = Cast<ACharacterBase>(InPawn);
    PoolingCom = FindComponentByClass<UPoolingSystem>();
}

void AChampionController::OnUnPossess()
{
    Super::OnUnPossess();
}

void AChampionController::BeginPlay()
{
    UWorld* world = GetWorld();

    PoolingCom->PoolNewActor(FName("MoveEffect"), MoveToEffectActor, 10);
}

void AChampionController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    if (!MyChampion)
        return;

    ACharacterBase* taregt = MyChampion->GetActorCom()->GetTargetObject();

    GEngine->GameViewport->GetViewportSize(screenSize);
    GEngine->GameViewport->GetMousePosition(mousePos);

    FVector2D mouse = mousePos;

    if (bClickRightMouse)
        MoveToMouseCursor();

    LookTarget(DeltaTime, taregt);

    if (taregt)
        TryAttackTarget(taregt);
}

void AChampionController::SetNewDestination(const FVector targetPos)
{
    APawn* const myPawn = GetPawn();

    if (!MyChampion)
        return;

    ACharacterBase* taregt = MyChampion->GetActorCom()->GetTargetObject();

    float attackRange = MyChampion->GetStatus().CurrentAttackRange;

    // 타겟이 있는 경우: 타겟 가장자리까지 이동
    if (taregt)
    {
        const FVector myLoc = myPawn->GetActorLocation();
        const FVector targetLoc = taregt->GetActorLocation();

        UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, targetLoc);

        float targetR = 0.f;

        const float radius = taregt->GetCapsuleComponent() ? taregt->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.5f : 0.f;

        if (taregt->IsAttackable())
        {
            targetR = attackRange;
        }
        else
        {
            targetR = radius;
        }

        const float margin = -25.f;
        const float stopDist = targetR + margin;

        const FVector dir = (targetLoc - myLoc).GetSafeNormal();
        FVector dest = targetLoc - dir * stopDist;

        // NavMesh 위로 투영(막힌 곳 방지)
        if (UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld()))
        {
            FNavLocation proj;
            if (NavSys->ProjectPointToNavigation(dest, proj, FVector(80.f, 80.f, 300.f)))
            {
                dest = proj.Location;
            }
        }

        // 이미 충분히 가까우면 이동 안 함
        const float remain = FVector::Dist(myLoc, targetLoc) - stopDist;

        if (remain > 5.f)
        {
            UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, dest);
        }

        return;
    }

    if (MyChampion->GetActorCom()->IsAttackingPure())
        MyChampion->GetActorCom()->ResetAttackDelay();

    MyChampion->GetActorCom()->SetAttacking(false);

    // 타겟이 없는 경우: 클릭한 바닥 지점으로 이동
    const float distance = FVector::Dist(targetPos, myPawn->GetActorLocation());

    if (distance > 120.f)
    {
        UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, targetPos);
    }

    if (!spawnedEffect)
    {
        spawnedEffect = true;
        TObjectPtr<UNiagaraComponent> effect = PoolingCom->SpawnActorObject(FName("MoveEffect"), targetPos, FRotator::ZeroRotator, 1.f)->GetComponentByClass<UNiagaraComponent>();
        effect->ResetSystem();
    }
}

void AChampionController::MoveToMouseCursor()
{
    FHitResult hitFloor = {};
    GetHitResultUnderCursor(ECC_Visibility, false, hitFloor);

    FHitResult hitPawn = {};
    GetHitResultUnderCursor(characterChannel, false, hitPawn);

    if (ACharacterBase* character = Cast<ACharacterBase>(hitPawn.GetActor()))
    {
        if (character != MyChampion)
        {
            MyChampion->GetActorCom()->SetTargetObject(character);
        }
        else
            MyChampion->GetActorCom()->SetTargetObject(nullptr);
    }
    else
        MyChampion->GetActorCom()->SetTargetObject(nullptr);

    if (hitFloor.bBlockingHit)
    {
        targetLocation = hitFloor.ImpactPoint;
        SetNewDestination(targetLocation);
    }
}

void AChampionController::InputRightMouseButtonPressed()
{
    if (MyChampion == nullptr)
        return;

    if (!MyChampion->GetActorCom()->IsHitSuccess())
        MyChampion->GetActorCom()->ResetAttackDelay();

    bClickRightMouse = true;
}

void AChampionController::InputRightMouseButtonReleased()
{
    bClickRightMouse = false;
    spawnedEffect = false;
}

void AChampionController::TryAttackTarget(ACharacterBase* target)
{
    if (!target->IsAlive())
        return;

    const float attackRange = MyChampion->GetActorCom()->GetScaledArmRange();
    const float dist = FVector::DistXY(MyChampion->GetActorLocation(), target->GetActorLocation());

    if (dist > attackRange + 5.f)
    {
        if (!MyChampion->GetActorCom()->IsAttackingPure())
        {
            const FVector targetLoc = target->GetActorLocation();
            SetNewDestination(targetLoc);
            MyChampion->GetActorCom()->SetAttacking(false);
        }

        return;
    }

    if (MyChampion->GetActorCom()->IsAttacking())
        return;
    if (MyChampion->GetActorCom()->IsAttackDelay())
        return;

    MyChampion->GetActorCom()->AttackTarget();
}

void AChampionController::LookTarget(const float DeltaTIme, ACharacterBase* target)
{
    if (!MyChampion)
        return;

    if (target && IsValid(target))
    {
        float attackRange = MyChampion->GetStatus().CurrentAttackRange + target->GetCapsuleComponent()->GetScaledCapsuleRadius() * 0.5f;
        float dist = FVector::Distance(MyChampion->GetActorLocation(), target->GetActorLocation());

        if (dist <= attackRange + 15.f)
        {
            // 타겟 방향(Yaw만)으로 회전
            const FVector myLoc = MyChampion->GetActorLocation();
            FVector dir = target->GetActorLocation() - myLoc;
            dir.Z = 0.f;

            if (!dir.IsNearlyZero(1e-3f))
            {
                const FRotator targetRot = dir.Rotation();
                const FRotator currentCtrlRot = GetControlRotation();

                const FRotator newCtrlRot = FMath::RInterpTo(currentCtrlRot, targetRot, DeltaTIme, 12.f);
                SetControlRotation(newCtrlRot);

                if (MyChampion->GetCharacterMovement())
                    MyChampion->GetCharacterMovement()->bOrientRotationToMovement = false;

                const FRotator newPawnRot(0.f, newCtrlRot.Yaw, 0.f);
                MyChampion->SetActorRotation(newPawnRot);
            }
        }
        else
        {
            if (MyChampion && MyChampion->GetCharacterMovement())
                MyChampion->GetCharacterMovement()->bOrientRotationToMovement = true;
        }
    }
    else
    {
        if (MyChampion && MyChampion->GetCharacterMovement())
            MyChampion->GetCharacterMovement()->bOrientRotationToMovement = true;
    }
}

void AChampionController::CastSkill(const FInputActionValue& inputActionValue)
{
    TObjectPtr<UChampionActor> champActor = Cast<UChampionActor>(MyChampion->GetActorCom());

    if (IsInputKeyDown(EKeys::Q))
    {
        TObjectPtr<UChampionSkillActor> skillActor = champActor->GetSkill(EChampionSkillSlot::Q);
        skillActor->OnUseEvent(champActor->GetTargetObject(), nullptr);
    }
    if (IsInputKeyDown(EKeys::W))
    {
        TObjectPtr<UChampionSkillActor> skillActor = champActor->GetSkill(EChampionSkillSlot::W);
        skillActor->OnUseEvent(champActor->GetTargetObject(), nullptr);
    }
    if (IsInputKeyDown(EKeys::E))
    {
        TObjectPtr<UChampionSkillActor> skillActor = champActor->GetSkill(EChampionSkillSlot::E);
        skillActor->OnUseEvent(champActor->GetTargetObject(), nullptr);
    }
    if (IsInputKeyDown(EKeys::R))
    {
        TObjectPtr<UChampionSkillActor> skillActor = champActor->GetSkill(EChampionSkillSlot::R);
        skillActor->OnUseEvent(champActor->GetTargetObject(), nullptr);
    }
}
