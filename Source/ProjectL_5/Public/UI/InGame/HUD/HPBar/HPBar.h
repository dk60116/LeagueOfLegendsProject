#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Character/CharacterBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "HPBar.generated.h"

class ACharacterBase;

UCLASS(Abstract)
class PROJECTL_5_API UHPBar : public UUserWidget
{
	GENERATED_BODY()

public:
	UHPBar(const FObjectInitializer& objectInitializer);

public:
	UFUNCTION(BlueprintCallable)
	virtual void InitHUD(ACharacterBase* characterPtr);
	UFUNCTION(BlueprintCallable)
	virtual void UpdateHPBar(const int32 max, const int32 current);

	UFUNCTION(BlueprintCallable)
	void AbleHPBar(const bool able);
	
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ACharacterBase> ownerCharacter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 hpMax;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 hpCurrent;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> hpProgressBar;
};
