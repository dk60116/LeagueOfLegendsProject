#include "Character/Champion/ChampionActor.h"
#include "Character/Champion/ChampionSkillActor.h"

UChampionActor::UChampionActor()
	: skillList({})
	, castingSkill(false)
	, skillAnimationValue(0.f)
{
}

void UChampionActor::BeginPlay()
{
	Super::BeginPlay();

	OnSpawnHandler();

	TArray<UActorComponent*> foundComponents;
	character->GetComponents(UChampionSkillActor::StaticClass(), foundComponents);

	skillList.Reset();

	for (UActorComponent* comp : foundComponents)
	{
		if (UChampionSkillActor* skillComp = Cast<UChampionSkillActor>(comp))
			skillList.Add(skillComp);
	}

	UE_LOG(LogTemp, Error, TEXT("skillCount: %d"), skillList.Num());
}

void UChampionActor::InitStatus(void* data)
{
	if (!data)
	{
		UE_LOG(LogTemp, Error, TEXT("Not found ChampionData"));
		return;
	}

	const FChampionData status = *static_cast<FChampionData*>(data);

	FCharacterStatus& characterStat = character->GetStatus();

	characterStat.Level = 1;

	characterStat.MaxHealth = status.Health;
	characterStat.CurrentHealth = characterStat.MaxHealth;

	characterStat.MaxMana = status.Mana;
	characterStat.CurrentMana = characterStat.MaxMana;

	characterStat.OriginMoveSpeed = status.MoveSpeed;
	characterStat.CurrentMoveSpeed = characterStat.OriginMoveSpeed;

	characterStat.OriginAttackSpeed = status.AttackSpeed;
	characterStat.CurrentAttackSpeed = characterStat.OriginAttackSpeed;

	characterStat .OriginAttackRange = status.AttackRange;
	characterStat .CurrentAttackRange = characterStat.OriginAttackRange;

	characterStat.OriginAD = status.AttackDamage;
	characterStat.CurrentAD = characterStat.OriginAD;

	characterStat.OriginAP = 0;
	characterStat.CurrentAP = characterStat.OriginAP;

	characterStat.OriginArmor = status.Armor;
	characterStat.CurrentArmor = characterStat.OriginArmor;

	characterStat.OriginMagicResistance = status.MagicResistance;
	characterStat.CurrentMagicResistance = characterStat.OriginMagicResistance;
}

void UChampionActor::OnAttackHandler()
{
	Super::OnAttackHandler();

	for (auto s : skillList)
		s->OnAttackEvent(targetObject, nullptr);
}

UChampionSkillActor* UChampionActor::GetSkill(const EChampionSkillSlot slot)
{
	return skillList[static_cast<int32>(slot)];
}

const float UChampionActor::GetSkillAnimValue() const
{
	return skillAnimationValue;
}

void UChampionActor::SetSkillAnimValue(const EChampionSkillSlot slot)
{
	castingSkill = true;

	switch (slot)
	{
	case EChampionSkillSlot::None:
		skillAnimationValue = 0.f;
		castingSkill = false;
		break;
	case EChampionSkillSlot::P:
		break;
	case EChampionSkillSlot::Q:
		skillAnimationValue = 25.f;
		break;
	default:
		break;
	}
}

void UChampionActor::SetSkillAnimValue_Float(const float value)
{
	skillAnimationValue = value;

	if (skillAnimationValue <= 0.f)
		castingSkill = false;
}

const bool UChampionActor::GetCastingSkill() const
{
	return castingSkill;
}

void UChampionActor::SetCastingSkill(const bool value)
{
	castingSkill = value;
}
