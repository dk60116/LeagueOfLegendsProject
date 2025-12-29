#pragma once

#include "CoreMinimal.h"
#include "UI/InGame/HUD/HPBar/HPBar.h"
#include "HPBar_Building.generated.h"

UCLASS()
class PROJECTL_5_API UHPBar_Building : public UHPBar
{
	GENERATED_BODY()

public:
	UHPBar_Building(const FObjectInitializer& ObjectInitializer);
};
