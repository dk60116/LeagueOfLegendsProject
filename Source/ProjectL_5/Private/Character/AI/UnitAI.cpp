#include "Character/AI/UnitAI.h"
#include "LOLGameInstance.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Game/Manager/RiftManager.h"

AUnitAI::AUnitAI()
	: behaviorTreeAsset(nullptr)
	, blackboardAsset(nullptr)
{
}

void AUnitAI::BeginPlay()
{
	Super::BeginPlay();

	UBlackboardComponent* blackboardPtr = nullptr;

	if (UseBlackboard(blackboardAsset, blackboardPtr))
	{
		ARiftManager* riftManager = Cast<ULOLGameInstance>(GetGameInstance())->GetRiftManager();

		if (riftManager)
		{
			blackboardPtr->SetValueAsObject(TEXT("RiftManager"), riftManager);
		}
	}
}

UBehaviorTree* AUnitAI::GetBTAsset()
{
	return behaviorTreeAsset;
}
