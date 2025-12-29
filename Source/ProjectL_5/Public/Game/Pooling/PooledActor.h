// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledActor.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTL_5_API UPooledActor : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPooledActor();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
	void CreatePoolHandler(const TObjectPtr<class UPoolingSystem> ps, const FName& key);
	void SpawnPoolHandler(const bool, const float lifeTime);
	void DisablePool();


protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UPoolingSystem> container;

	UPROPERTY(VisibleAnywhere)
	FName poolKey;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool autoDisable;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float passedTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float targetTime;
};
