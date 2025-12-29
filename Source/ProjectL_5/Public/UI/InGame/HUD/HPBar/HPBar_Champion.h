// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/InGame/HUD/HPBar/HPBar.h"
#include "HPBar_Champion.generated.h"

UCLASS()
class PROJECTL_5_API UHPBar_Champion : public UHPBar
{
	GENERATED_BODY()

public:
	UHPBar_Champion(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

public:
	void UpdateHPBar(const int32 max, const int32 current) override;

public:
	void UpdateLevelText(int32 level);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> levelText;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> mpProgressBar;
};
