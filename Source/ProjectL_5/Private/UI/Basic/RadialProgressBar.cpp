#include "UI/Basic/RadialProgressBar.h"
#include "Components/Image.h"

URadialProgressBar::URadialProgressBar(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, Image(nullptr)
	, BrushTex(nullptr)
	, color(FLinearColor::White)
	, fillAmount(1.f)
	, ImageMID(nullptr)
{
}

URadialProgressBar::~URadialProgressBar()
{
}

void URadialProgressBar::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (!IsValid(ImageMID))
		ImageMID = Image->GetDynamicMaterial();

	if (!IsValid(ImageMID))
		return;

	SetFillAmount(fillAmount);
	SetBrushTex(BrushTex);
	SetColor(color);
}

UTexture2D* URadialProgressBar::GetBrushTex()
{
	return BrushTex;
}

void URadialProgressBar::SetBrushTex(UTexture2D* texture)
{
	if (!IsValid(Image))
		return;
	if (!IsValid(ImageMID))
		return;

	BrushTex = texture;

	if (IsValid(BrushTex))
		ImageMID->SetTextureParameterValue("Image", BrushTex);
}

const float URadialProgressBar::GetFillAmount() const
{
	return fillAmount;
}

void URadialProgressBar::SetFillAmount(const float value)
{
	if (!IsValid(Image))
		return;
	if (!IsValid(ImageMID))
		return;

	fillAmount = value;
	ImageMID->SetScalarParameterValue(FName("FillAmount"), fillAmount);
}

const FLinearColor& URadialProgressBar::GetColor()
{
	return color;
}

void URadialProgressBar::SetColor(const FLinearColor& value)
{
	if (!IsValid(Image))
		return;
	if (!IsValid(ImageMID))
		return;

	color = value;
	ImageMID->SetVectorParameterValue(FName("ColorTint"), color);
}
