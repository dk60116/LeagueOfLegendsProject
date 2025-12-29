#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ChampionController.generated.h"

UCLASS()
class PROJECTL_5_API  AChampionController : public APlayerController
{
	GENERATED_BODY()

public:
	AChampionController();
	~AChampionController();

public:
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	virtual void BeginPlay() override;
	virtual void PlayerTick(float DeltaTime) override;

protected:
	void SetNewDestination(const FVector targetPos);
	void MoveToMouseCursor();

private:
	void InputRightMouseButtonPressed();
	void InputRightMouseButtonReleased();

public:
	void TryAttackTarget(class ACharacterBase* target);
	void LookTarget(const float DeltaTIme, class ACharacterBase* target);

	void CastSkill(const struct FInputActionValue& inputActionValue);

private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<class UInputMappingContext> InputContext;
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<class UInputAction> CastSkillAction;

	UPROPERTY(VisibleAnywhere)
	FVector2D screenSize;
	UPROPERTY(VisibleAnywhere)
	FVector2D mousePos;

	UPROPERTY(EditAnywhere)
	bool bClickRightMouse;

	UPROPERTY(VisibleAnywhere)
	FVector targetLocation;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class ACharacterBase> MyChampion;

	UPROPERTY(EditAnywhere)
	TEnumAsByte<ECollisionChannel> characterChannel;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UPoolingSystem> PoolingCom;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> MoveToEffectActor;

	UPROPERTY(VisibleAnywhere)
	bool spawnedEffect;
};
