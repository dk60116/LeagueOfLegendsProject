#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FogGrid.generated.h"

UENUM()
enum EFogBlockState : int { FOWGRID_NONE, FOWGRID_VISIBLE, FOWGRID_BLOCK };

USTRUCT(BlueprintType)
struct FFogGridCell
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    int32 X = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    int32 Y = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    FVector WorldPos = FVector::ZeroVector;

    UPROPERTY()
    TEnumAsByte<EFogBlockState> cellState = FOWGRID_NONE;

    UPROPERTY()
    int32 InstanceIndex = INDEX_NONE;
};

USTRUCT(BlueprintType)
struct FObserverViewInfo
{
    GENERATED_BODY()

    FVector Location;
    float VisionRange;
};

struct FFogObserverData
{
    uint32 CellX;
    uint32 CellY;
    float  VisionRangeSq;
    float  Padding;
};

UCLASS()
class PROJECTL_5_API AFogGrid : public AActor
{
	GENERATED_BODY()
	
public:	
	AFogGrid();

protected:
    void PostInitializeComponents() override;
	virtual void BeginPlay() override;

public:	
    virtual void Tick(float DeltaTime) override;

public:
    UFUNCTION(BlueprintPure, Category = "Fog|Grid")
    const int32 GetIndex(const int32 x, const int32 y) const;

    UFUNCTION(BlueprintPure, Category = "Fog|Grid")
    const void GetCoordnate(const int32 idx, int32& outX, int32& outY) const;

    UFUNCTION(BlueprintPure, Category = "Fog|Grid")
    const bool IsInBounds(const int32 x, const int32 y) const;

    UFUNCTION(BlueprintPure, Category = "Fog|Grid")
    const bool WorldToCell(const FVector& worldPos, int32& outX, int32& outY) const;

    UFUNCTION(BlueprintPure, Category = "Fog|Grid")
    const FVector CellToWorld(const int32 x, const int32 y) const;

    UFUNCTION(CallInEditor, Category = "Fog|Grid", meta = (DisplayName = "Rebuild Grid"))
    void Editor_RebuildGrid();
    UFUNCTION(CallInEditor, Category = "Fog|Grid", meta = (DisplayName = "Clear Grid"))
    void Editor_ClearGrid();

    UFUNCTION(BlueprintCallable, Category = "Fog|Texture")
    void CreateFogTexture();

    UFUNCTION(BlueprintPure, Category = "Fog|Texture")
    class UTexture* GetFogTexture();

public:
    TArray<int32> RevealCellsInRadius(const FVector& worldPos, const float range);

protected:
    void BuildGrid(const bool scaling);
    void ClearGird();

    void ComputeBlocksFromCollision();

    UFUNCTION(BlueprintCallable, Category = "Fog")
    void SetCellBlockState(FFogGridCell& cell, const EFogBlockState state);
    UFUNCTION(BlueprintCallable, Category = "Fog")
    void SetCellBlockStateCoord(const int32 x, int32 y, const EFogBlockState state);
    UFUNCTION(BlueprintCallable, Category = "Fog")
    void SetCellBlockStateIndex(const int32 idx, const EFogBlockState state);
    UFUNCTION(BlueprintCallable, Category = "Fog")
    void CastRayOnGrid(const int32 startX, const int32 startY, const int32 endX, const int32 endY, TSet<int32>& outVisible);

    void UpdateFogTexture_Compute();

public:
    const bool IsVisibleCell(const FVector& location) const;
    const bool IsCellBlocked(const int32 x, int32 y) const;
    const bool HasLineOfSightGrid(const int32 startX, const int32 startY, const int32 endX, const int32 endY) const;

protected:
    UPROPERTY(EditAnywhere, Category = "Fog|Grid")
    int32 gridWidth;
    UPROPERTY(EditAnywhere, Category = "Fog|Grid")
    int32 gridHeight;

    UPROPERTY(EditAnywhere, Category = "Fog|Grid")
    float cellSize;

    UPROPERTY(EditAnywhere, Category = "Fog|Grid")
    bool bCenterOnActor = true;

    UPROPERTY(VisibleAnywhere, Category = "Fog|Grid")
    int32 cellCount;

    UPROPERTY(EditAnywhere, Category = "Fog|Grid|Visual")
    int32 debugDrawStep;

    UPROPERTY(VisibleAnywhere, Category = "Fog|Render")
    TObjectPtr<UInstancedStaticMeshComponent> CellMeshISMC;

    UPROPERTY(Transient)
    TArray<FFogGridCell> cellList;

    UPROPERTY(EditAnywhere, Category = "Fog|Grid")
    TEnumAsByte<ECollisionChannel> obstacleChannel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fog")
    TObjectPtr<UStaticMeshComponent> FogPlane;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fog")
    TObjectPtr<UMaterialInterface> FogPlaneBaseMaterial;

    UPROPERTY(Transient)
    TObjectPtr<UMaterialInstanceDynamic> FogPlaneMID;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fog|Texture")
    TObjectPtr<class UTexture2D> FogTexture;
    UPROPERTY()
    TObjectPtr<class UTexture2D> BlockGridTexture;

    UPROPERTY(VisibleAnywhere, Category = "Fog|ComputeShade")
    TObjectPtr<class UTextureRenderTarget2D> FogRenderTarget;
};
