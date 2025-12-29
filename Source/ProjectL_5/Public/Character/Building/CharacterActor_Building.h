#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterActor.h"
#include "CharacterActor_Building.generated.h"

UCLASS(Abstract)
class PROJECTL_5_API UCharacterActor_Building : public UCharacterActor
{
	GENERATED_BODY()
	
public:
	UCharacterActor_Building();

protected:
	virtual void BeginPlay() override;
};
