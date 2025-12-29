// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerCamera.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTL_5_API  UPlayerCamera : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerCamera();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	class UCameraComponent* camera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Screen")
	FVector2D viewportOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Screen")
	FVector2D mousePos;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Screen")
	int screenOffset;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float moveSpeed;
};
