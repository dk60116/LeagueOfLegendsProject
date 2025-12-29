// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/InGame/HUD/HPBar/HPBar_Champion.h"

UHPBar_Champion::UHPBar_Champion(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

void UHPBar_Champion::NativeConstruct()
{
    Super::NativeConstruct();
}

void UHPBar_Champion::UpdateHPBar(const int32 max, const int32 current)
{
    Super::UpdateHPBar(max, current);
}

void UHPBar_Champion::UpdateLevelText(int32 level)
{
    levelText->SetText(FText::AsNumber(level));
}
