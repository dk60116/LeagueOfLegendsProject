#pragma once

#include "CoreMinimal.h"
#include "Character/Building/CharacterActor_Building.h"
#include "Engine/SkeletalMesh.h"
#include "NexusActor.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UNexusActor final : public UCharacterActor_Building
{
	GENERATED_BODY()
	
public:
	UNexusActor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void InitStatus(void* data) override;

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkeletalMeshComponent> deadMesh;
};
