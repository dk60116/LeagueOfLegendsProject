#include "Character/Champion/ChampionSkillActor.h"
#include "Character/CharacterBase.h"
#include "Character/Champion/ChampionActor.h"
#include "Game/Manager/UIManager.h"
#include "UI/InGame/HUD/ChampiionStatusHUD.h"

UChampionSkillActor::UChampionSkillActor()
	: ownerChamp(nullptr)
	, skillName(TEXT(""))
	, skillType(EChampionSkillType::Passive)
	, skillSlot(EChampionSkillSlot::P)
	, SkillIcon(nullptr)
	, playingAnim(false)
	, animationDuring(0.5f)
	, animationPassedTime(0.f)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UChampionSkillActor::BeginPlay()
{
	Super::BeginPlay();

	ownerChamp = Cast<ACharacterBase>(GetOwner());

	ownerChamp->GetLOLGameInstance()->GetUIManager()->GetChampHUD()->SetSkillIcon(skillSlot, SkillIcon);
}

void UChampionSkillActor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (playingAnim)
	{
		TObjectPtr<UChampionActor> champActor = Cast<UChampionActor>(ownerChamp->GetActorCom());

		animationPassedTime += DeltaTime;

		if (animationPassedTime >= animationDuring)
		{
			animationPassedTime = 0.f;
			champActor->SetSkillAnimValue_Float(0.f);
		}

		float f = champActor->GetSkillAnimValue();

		UE_LOG(LogTemp, Error, TEXT("%f"), f);

		//if (animationPassedTime >= animationDuring)
			//champActor->SetSkillAnimValue_Float(f - 200.f * DeltaTime);
	}
}

void UChampionSkillActor::OnUseEvent(ACharacterBase* target, void* data)
{
	TObjectPtr<UChampionActor> champActor = Cast<UChampionActor>(ownerChamp->GetActorCom());

	champActor->SetSkillAnimValue(skillSlot);

	if (animationDuring > 0.f)
		playingAnim = true;

	animationPassedTime = 0.f;
}

void UChampionSkillActor::OnAttackEvent(ACharacterBase* target, void* data)
{
}

