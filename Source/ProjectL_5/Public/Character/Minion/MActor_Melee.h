
#pragma once

#include "CoreMinimal.h"
#include "Character/Minion/MinionActor.h"
#include "MActor_Melee.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UMActor_Melee : public UMinionActor
{
	GENERATED_BODY()

	UMActor_Melee();
};
