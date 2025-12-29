// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "UnitAI.generated.h"

UCLASS()
class PROJECTL_5_API AUnitAI : public AAIController
{
	GENERATED_BODY()
	
public:
    AUnitAI();

protected:
    virtual void BeginPlay() override;

public:
    UFUNCTION(BlueprintPure)
    UBehaviorTree* GetBTAsset();

private:
    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBehaviorTree> behaviorTreeAsset;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBlackboardData> blackboardAsset;
};
