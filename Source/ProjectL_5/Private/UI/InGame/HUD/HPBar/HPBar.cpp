#include "UI/InGame/HUD/HPBar/HPBar.h"

UHPBar::UHPBar(const FObjectInitializer& objectInitializer)
	: Super(objectInitializer)
    , ownerCharacter(nullptr)
    , hpMax(0)
    , hpCurrent(0)
{
}

void UHPBar::InitHUD(ACharacterBase* characterPtr)
{
    ownerCharacter = characterPtr;
}

void UHPBar::UpdateHPBar(const int32 max, const int32 current)
{
    if (!hpProgressBar)
        return;

    hpMax = max;
    hpCurrent = current;

    if (max == 0)
    {
        hpProgressBar->SetPercent(0.f);
        return;
    }

    hpProgressBar->SetPercent(static_cast<float>(current) / static_cast<float>(max));
}

void UHPBar::AbleHPBar(const bool able)
{
    if (able)
        SetVisibility(ESlateVisibility::Visible);
    else
        SetVisibility(ESlateVisibility::Hidden);

    UpdateHPBar(hpMax, hpCurrent);
}
