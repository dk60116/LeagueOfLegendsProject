#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShopKeeper.generated.h"

UCLASS()
class PROJECTL_5_API AShopKeeper : public AActor
{
	GENERATED_BODY()
	
public:	
	AShopKeeper();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
};
