#pragma once

#include "CoreMinimal.h"
#include "Character/Champion/ChampionActor.h"
#include "CActor_Diana.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UCActor_Diana final : public UChampionActor
{
	GENERATED_BODY()
	
public:
	UCActor_Diana();
};
