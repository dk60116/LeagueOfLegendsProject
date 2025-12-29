#pragma once

#include "CoreMinimal.h"
#include "Character/Minion/MinionActor.h"
#include "MActor_Caster.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UMActor_Caster : public UMinionActor
{
	GENERATED_BODY()
	
public:
	UMActor_Caster();
};
