#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapObstacle.generated.h"

UCLASS()
class PROJECTL_5_API AMapObstacle : public AActor
{
	GENERATED_BODY()
	
public:	
	AMapObstacle();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
};
