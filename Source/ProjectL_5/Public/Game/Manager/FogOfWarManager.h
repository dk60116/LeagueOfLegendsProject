#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LOLGameInstance.h"
#include "Map/FogGrid.h"
#include "Character/CharacterBase.h"
#include "FogOfWarManager.generated.h"

UCLASS()
class PROJECTL_5_API AFogOfWarManager : public AActor
{
	GENERATED_BODY()
	

public:
    AFogOfWarManager();

protected:
    virtual void PostInitializeComponents() override;
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

public:
    UFUNCTION(BlueprintPure)
    AFogGrid* GetFogGrid();

    UFUNCTION(BlueprintCallable)
    void AddObserver(ACharacterBase* character);

    UFUNCTION(BlueprintCallable)
    void SubObserver(ACharacterBase* character);

    TArray<TObjectPtr<ACharacterBase>>& GetObserverList();

public:
    UPROPERTY(EditAnywhere)
    TObjectPtr<AFogGrid> FogGrid;

    UPROPERTY(VisibleAnywhere)
    TArray<TObjectPtr<ACharacterBase>> observerList;
};
