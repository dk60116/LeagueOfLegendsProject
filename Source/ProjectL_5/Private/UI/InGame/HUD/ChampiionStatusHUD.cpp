#include "UI/InGame/HUD/ChampiionStatusHUD.h"
#include "Components/Image.h"
#include "UI/Basic/RadialProgressBar.h"

UChampiionStatusHUD::UChampiionStatusHUD(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, IconSlot_P(nullptr)
	, IconSlot_Q(nullptr)
	, IconSlot_W(nullptr)
	, IconSlot_E(nullptr)
	, IconSlot_R(nullptr)
	, IconSlot_P_Cool(nullptr)
	, IconSlot_Q_Cool(nullptr)
	, IconSlot_W_Cool(nullptr)
	, IconSlot_E_Cool(nullptr)
	, IconSlot_R_Cool(nullptr)
	, MapFog(nullptr)
	, FogMID(nullptr)
	, FogTexture(nullptr)
{
}

UChampiionStatusHUD::~UChampiionStatusHUD()
{
}

void UChampiionStatusHUD::SetSkillIcon(const EChampionSkillSlot slot, UTexture2D* image)
{
	switch (slot)
	{
	case EChampionSkillSlot::P:
		IconSlot_P->SetBrushFromTexture(image, true);
		break;
	case EChampionSkillSlot::Q:
		IconSlot_Q->SetBrushFromTexture(image, true);
		break;
	case EChampionSkillSlot::W:
		IconSlot_W->SetBrushFromTexture(image, true);
		break;
	case EChampionSkillSlot::E:
		IconSlot_E->SetBrushFromTexture(image, true);
		break;
	case EChampionSkillSlot::R:
		IconSlot_R->SetBrushFromTexture(image, true);
		break;
	default:
		break;
	}
}

void UChampiionStatusHUD::SetFogTexture(UTexture* target)
{
	if (!MapFog || !target)
		return;

	FogTexture = target;

	if (!IsValid(FogMID))
		FogMID = MapFog->GetDynamicMaterial();

	if (IsValid(FogMID))
		FogMID->SetTextureParameterValue(TEXT("FogTexObj"), FogTexture);
}

void UChampiionStatusHUD::SetSkillCoolFill(const EChampionSkillSlot slot, const float value)
{
	switch (slot)
	{
	case EChampionSkillSlot::P:
		IconSlot_P_Cool->SetFillAmount(value);
		break;
	case EChampionSkillSlot::Q:
		IconSlot_Q_Cool->SetFillAmount(value);
		break;
	case EChampionSkillSlot::W:
		IconSlot_W_Cool->SetFillAmount(value);
		break;
	case EChampionSkillSlot::E:
		IconSlot_E_Cool->SetFillAmount(value);
		break;
	case EChampionSkillSlot::R:
		IconSlot_R_Cool->SetFillAmount(value);
		break;
	default:
		break;
	}
}
