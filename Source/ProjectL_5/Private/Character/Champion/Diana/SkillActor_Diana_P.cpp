#include "Character/Champion/Diana/SkillActor_Diana_P.h"
#include "Character/CharacterBase.h"
#include "Components/PointLightComponent.h" 

USkillActor_Diana_P::USkillActor_Diana_P()
	: UChampionSkillActor{}
	, loonaCount(0)
	, loonaEnable(false)
	, loonaCountLifeTime(5.f)
	, loonaCountPassedTime(0.f)
	, attackSpdMaxTime(0.f)
	, attackSpdCrtTime(0.f)
	, WeaponLight(nullptr)
{
}

USkillActor_Diana_P::~USkillActor_Diana_P()
{
}

void USkillActor_Diana_P::BeginPlay()
{
	Super::BeginPlay();

	WeaponLight = ownerChamp->FindComponentByClass<UPointLightComponent>();

	if (WeaponLight)
	{
		UE_LOG(LogTemp, Error, TEXT("LIGHT!!!!"));
		WeaponLight->SetIntensity(0.f);
	}
}

void USkillActor_Diana_P::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (loonaEnable)
	{
		loonaCountPassedTime += DeltaTime;

		if (loonaCountPassedTime >= loonaCountLifeTime)
		{
			loonaCountPassedTime = 0.f;
			loonaCount = 0;
			loonaEnable = false;
			WeaponLight->SetIntensity(0.f);
		}
	}
}

void USkillActor_Diana_P::OnAttackEvent(ACharacterBase* target, void* data)
{
	if (!ownerChamp)
		return;

	if (!ownerChamp->GetLOLGameInstance())
		return;

	loonaEnable = true;
	loonaCountPassedTime = 0.f;
	++loonaCount;

	if (loonaCount == 2)
		WeaponLight->SetIntensity(2000.f);

	if (loonaCount == 3)
	{
		FDamageValue dmgValue = { EDamageType::Damage_AP, 100 };
		int32 damage = ownerChamp->GetLOLGameInstance()->CalculateDamage(ownerChamp, target, dmgValue);

		target->GetDamage(damage);

		loonaCount = 0;

		WeaponLight->SetIntensity(0.f);
	}
}
