#pragma once

#include "CoreMinimal.h"
#include "Character/Building/CharacterActor_Building.h"
#include "InhibitorActor.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UInhibitorActor final : public UCharacterActor_Building
{
	GENERATED_BODY()
	
public:
	UInhibitorActor();

public:
	virtual void InitStatus(void* data) override;
};
