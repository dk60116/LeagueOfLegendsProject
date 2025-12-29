#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Character/Champion/ChampionSkillActor.h"
#include "ChampiionStatusHUD.generated.h"

UCLASS()
class PROJECTL_5_API UChampiionStatusHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	UChampiionStatusHUD(const FObjectInitializer& ObjectInitializer);
	~UChampiionStatusHUD();

public:
	void SetSkillIcon(const EChampionSkillSlot slot, UTexture2D* image);
	void SetFogTexture(class UTexture* target);

	void SetSkillCoolFill(const EChampionSkillSlot slot, const float value);

protected:
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> IconSlot_P;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> IconSlot_Q;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> IconSlot_W;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> IconSlot_E;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> IconSlot_R;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class URadialProgressBar> IconSlot_P_Cool;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class URadialProgressBar> IconSlot_Q_Cool;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class URadialProgressBar> IconSlot_W_Cool;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class URadialProgressBar> IconSlot_E_Cool;
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class URadialProgressBar> IconSlot_R_Cool;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<class UImage> MapFog;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UMaterialInstanceDynamic> FogMID;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UTexture> FogTexture;
};
