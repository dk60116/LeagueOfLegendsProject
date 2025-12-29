#include "Character/Champion/Diana/SkillActor_Diana_W.h"

USkillActor_Diana_W::USkillActor_Diana_W()
{
}

USkillActor_Diana_W::~USkillActor_Diana_W()
{
}

void USkillActor_Diana_W::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void USkillActor_Diana_W::OnAttackEvent(ACharacterBase* target, void* data)
{
}
