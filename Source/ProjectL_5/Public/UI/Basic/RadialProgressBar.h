#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RadialProgressBar.generated.h"

UCLASS()
class PROJECTL_5_API URadialProgressBar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	URadialProgressBar(const FObjectInitializer& ObjectInitializer);
	~URadialProgressBar();

public:
	virtual void NativePreConstruct() override;

public:
	UFUNCTION(BlueprintCallable)
	class UTexture2D* GetBrushTex();
	UFUNCTION(BlueprintCallable)
	void SetBrushTex(class UTexture2D* texture);

	UFUNCTION(BlueprintPure)
	const float GetFillAmount() const;
	UFUNCTION(BlueprintCallable)
	void SetFillAmount(const float value);

	UFUNCTION(BlueprintPure)
	const FLinearColor& GetColor();
	UFUNCTION(BlueprintCallable)
	void SetColor(const FLinearColor& value);

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> Image;

	UPROPERTY(EditAnyWhere)
	TObjectPtr<class UTexture2D> BrushTex;

	UPROPERTY(EditAnyWhere)
	FLinearColor color;

	UPROPERTY(EditAnywhere)
	float fillAmount;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> ImageMID;
};
