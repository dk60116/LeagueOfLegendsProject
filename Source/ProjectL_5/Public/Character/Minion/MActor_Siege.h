#pragma once

#include "CoreMinimal.h"
#include "Character/Minion/MinionActor.h"
#include "MActor_Siege.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UMActor_Siege : public UMinionActor
{
	GENERATED_BODY()
	
	UMActor_Siege();
};
