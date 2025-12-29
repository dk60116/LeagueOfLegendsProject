#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UIManager.generated.h"

UCLASS()
class PROJECTL_5_API AUIManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AUIManager();

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:	
	virtual void Tick(float DeltaTime) override;

public:
	class UChampiionStatusHUD* GetChampHUD();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HUD")
	TSubclassOf<class UUserWidget> ChampionStatusHUDClass;
	UPROPERTY(VisibleAnywhere, Category = "HUD")
	TObjectPtr<class UChampiionStatusHUD> ChampionStatusHUD;
};
