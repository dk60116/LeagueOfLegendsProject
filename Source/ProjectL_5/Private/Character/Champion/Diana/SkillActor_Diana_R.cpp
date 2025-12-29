#include "Character/Champion/Diana/SkillActor_Diana_R.h"

USkillActor_Diana_R::USkillActor_Diana_R()
{
}

USkillActor_Diana_R::~USkillActor_Diana_R()
{
}

void USkillActor_Diana_R::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void USkillActor_Diana_R::OnAttackEvent(ACharacterBase* target, void* data)
{
}
