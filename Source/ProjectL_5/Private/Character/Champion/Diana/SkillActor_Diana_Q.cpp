#include "Character/Champion/Diana/SkillActor_Diana_Q.h"
#include "Character/Champion/Diana/SkillEffect_DianaQ.h"

USkillActor_Diana_Q::USkillActor_Diana_Q()
	: EffectProto(nullptr)
	, EffectPtr(nullptr)
	, EffectActorCom(nullptr)
{
}

USkillActor_Diana_Q::~USkillActor_Diana_Q()
{
}

void USkillActor_Diana_Q::BeginPlay()
{
	Super::BeginPlay();
	
	UWorld* world = GetWorld();

	const FTransform spawnTM = GetOwner()->GetActorTransform();

	FActorSpawnParameters params;
	params.Owner = GetOwner();
	params.Instigator = Cast<APawn>(GetOwner());
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	EffectPtr = world->SpawnActor<AActor>(EffectProto, spawnTM, params);
	
	if (!EffectPtr)
		return;

	EffectActorCom = EffectPtr->FindComponentByClass<USkillEffect_DianaQ>();
}

void USkillActor_Diana_Q::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void USkillActor_Diana_Q::OnUseEvent(ACharacterBase* target, void* data)
{
	Super::OnUseEvent(target, data);

	FTransform ownerTF = GetOwner()->GetTransform();

	EffectActorCom->OnSpawn(ownerTF);
}

void USkillActor_Diana_Q::OnAttackEvent(ACharacterBase* target, void* data)
{
	Super::OnAttackEvent(target, data);
}
