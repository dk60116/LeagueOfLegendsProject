// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/Building/CharacterActor_Building.h"
#include "TurretActor.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTL_5_API UTurretActor final : public UCharacterActor_Building
{
	GENERATED_BODY()
	
public:
	UTurretActor();

public:
	virtual void InitStatus(void* data) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	void AttackProcess();
};
