#include "Map/FogGrid.h"
#include "LOLGameInstance.h"
#include "Character/CharacterBase.h"
#include "Game/Manager/FogOfWarManager.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/Texture2D.h"
#include "Engine/Texture.h"
#include "Rendering/Texture2DResource.h"
#include "Async/ParallelFor.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Shader/FFogOfWarComputeShader.h"
#include "RHI.h"
#include "RHIResources.h"
#include "RenderGraphUtils.h"
#include "RenderGraphResources.h"  

AFogGrid::AFogGrid()
	: gridWidth(512)
	, gridHeight(512)
	, cellSize(25)
	, bCenterOnActor(false)
	, cellCount(0)
	, debugDrawStep(1)
	, CellMeshISMC(nullptr)
	, cellList({})
	, obstacleChannel(ECC_Visibility)
	, FogPlane(nullptr)
	, FogPlaneBaseMaterial(nullptr)
	, FogPlaneMID(nullptr)
	, FogTexture(nullptr)
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	CellMeshISMC = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("CellMeshISMC"));
	CellMeshISMC->SetupAttachment(RootComponent);
	CellMeshISMC->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	CellMeshISMC->NumCustomDataFloats = 1;

	FogPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FogPlane"));
	FogPlane->SetupAttachment(RootComponent);
	FogPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AFogGrid::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (FogPlaneBaseMaterial)
		FogPlaneMID = UMaterialInstanceDynamic::Create(FogPlaneBaseMaterial, this);

	if (FogPlane && FogPlaneMID)
		FogPlane->SetMaterial(0, FogPlaneMID);
}

void AFogGrid::BeginPlay()
{
	Super::BeginPlay();

	BuildGrid(true);
	CreateFogTexture();
}

void AFogGrid::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!cellList.IsEmpty())
		UpdateFogTexture_Compute();
}

const bool AFogGrid::IsInBounds(const int32 x, const int32 y) const
{
	return (0 <= x && x < gridWidth && 0 <= y && y < gridHeight);
}

const bool AFogGrid::WorldToCell(const FVector& worldPos, int32& outX, int32& outY) const
{
	if (gridWidth <= 0 || gridHeight <= 0 || cellSize <= 0.f)
	{
		outX = -1;
		outY = -1;
		return false;
	}

	const FTransform& ActorTransform = GetActorTransform();
	const FVector LocalPos = ActorTransform.InverseTransformPosition(worldPos);

	const float halfW = (gridWidth * cellSize) * 0.5f;
	const float halfH = (gridHeight * cellSize) * 0.5f;

	const float baseX = bCenterOnActor ? -halfW : 0.f;
	const float baseY = bCenterOnActor ? -halfH : 0.f;

	const float gridXFloat = (LocalPos.X - baseX) / cellSize;
	const float gridYFloat = (LocalPos.Y - baseY) / cellSize;

	const int32 cellX = FMath::FloorToInt(gridXFloat);
	const int32 cellY = FMath::FloorToInt(gridYFloat);

	if (!IsInBounds(cellX, cellY))
	{
		outX = -1;
		outY = -1;
		return false;
	}

	outX = cellX;
	outY = cellY;
	return true;
}

const FVector AFogGrid::CellToWorld(const int32 x, const int32 y) const
{
	float halfW = (gridWidth * cellSize) * 0.5f;
	float halfH = (gridHeight * cellSize) * 0.5f;

	float baseX = bCenterOnActor ? -halfW : 0.f;
	float baseY = bCenterOnActor ? -halfH : 0.f;

	float wx = baseX + (x + 0.5f) * cellSize;
	float wy = baseY + (y + 0.5f) * cellSize;

	return GetActorTransform().TransformPosition(FVector(wx, wy, 0.f));
}

void AFogGrid::Editor_RebuildGrid()
{
	BuildGrid(true);
}

void AFogGrid::Editor_ClearGrid()
{
	ClearGird();
}

void AFogGrid::CreateFogTexture()
{
	if (!FogRenderTarget)
	{
		FogRenderTarget = NewObject<UTextureRenderTarget2D>(this, TEXT("FogOfWarRT"));
		FogRenderTarget->RenderTargetFormat = RTF_R8;
		FogRenderTarget->bAutoGenerateMips = false;
		FogRenderTarget->bSupportsUAV = true;
		FogRenderTarget->ClearColor = FLinearColor::Black;

		FogRenderTarget->InitAutoFormat(gridWidth, gridHeight);

		FogRenderTarget->UpdateResourceImmediate(true);
	}

	if (FogPlaneMID && FogRenderTarget)
	{
		FogPlaneMID->SetTextureParameterValue(TEXT("FogTexObj"), FogRenderTarget);
	}
}

UTexture* AFogGrid::GetFogTexture()
{
	return FogRenderTarget;
}

TArray<int32> AFogGrid::RevealCellsInRadius(const FVector& worldPos, const float range)
{
	TArray<int32> resultList;

	int32 originX, originY;

	if (!WorldToCell(worldPos, originX, originY))
		return resultList;

	const float rangeSq = range * range;

	TSet<int32> visibleSet;

	const float rangeCellsF = range / cellSize;
	const int32 rangeCells = FMath::FloorToInt(rangeCellsF);

	for (int32 dy = -rangeCells; dy <= rangeCells; ++dy)
	{
		for (int32 dx = -rangeCells; dx <= rangeCells; ++dx)
		{
			const int32 tx = originX + dx;
			const int32 ty = originY + dy;

			if (!IsInBounds(tx, ty))
				continue;

			const int32 targetIdx = GetIndex(tx, ty);
			const FVector& targetWorld = cellList[targetIdx].WorldPos;

			if (FVector::DistSquared(worldPos, targetWorld) > rangeSq)
				continue;

			CastRayOnGrid(originX, originY, tx, ty, visibleSet);
		}
	}

	return visibleSet.Array();
}

void AFogGrid::BuildGrid(const bool scaling)
{
	if (gridWidth <= 0 || gridHeight <= 0 || cellSize <= 0.f)
		return;

	cellList.SetNum(gridWidth * gridHeight);

	if (!CellMeshISMC)
		return;

	CellMeshISMC->ClearInstances();

	for (int32 y = 0; y < gridHeight; ++y)
	{
		for (int32 x = 0; x < gridWidth; ++x)
		{
			const int32 index = GetIndex(x, y);

			FFogGridCell& cell = cellList[index];
			cell.X = x;
			cell.Y = y;
			cell.WorldPos = CellToWorld(x, y);
			cell.cellState = FOWGRID_NONE;

			if (CellMeshISMC && CellMeshISMC->GetStaticMesh())
			{
				int32 step = scaling ? debugDrawStep : 1;

				if (step <= 1 || (x % step == 0 && y % step == 0))
				{
					FTransform T;
					T.SetLocation(cell.WorldPos - GetActorLocation());
					T.SetScale3D(FVector(0.25f, 0.25f, 0.1f));

					const int32 InstIdx = CellMeshISMC->AddInstance(T);
					cell.InstanceIndex = InstIdx;

					CellMeshISMC->SetCustomDataValue(InstIdx, 0, 0.f, false);
				}
			}
		}
	}

	CellMeshISMC->MarkRenderStateDirty();

	cellCount = gridWidth * gridHeight;

	ComputeBlocksFromCollision();

	const float PlaneSourceSize = 100.f;

	const float widthWorld = gridWidth * cellSize;
	const float heightWorld = gridHeight * cellSize;

	FVector planeScale
	(
		widthWorld / PlaneSourceSize,
		heightWorld / PlaneSourceSize,
		1.f
	);
	FogPlane->SetRelativeScale3D(planeScale);
}

void AFogGrid::ClearGird()
{
	cellList.SetNum(0);

	if (CellMeshISMC)
		CellMeshISMC->ClearInstances();

	cellCount = 0;
}

void AFogGrid::ComputeBlocksFromCollision()
{
	UWorld* world = GetWorld();

	if (!world || cellList.IsEmpty())
		return;

	const float halfHeight = 200.f;

	FCollisionQueryParams queryParams(SCENE_QUERY_STAT(FogGrid_Overlap), false);

	queryParams.AddIgnoredActor(this);

	for (int32 y = 0; y < gridHeight; ++y)
	{
		for (int32 x = 0; x < gridWidth; ++x)
		{
			const int32 idx = GetIndex(x, y);
			FFogGridCell& Cell = cellList[idx];

			const FVector Center = Cell.WorldPos;
			const FVector Extent(cellSize * 0.5f, cellSize * 0.5f, halfHeight);

			FCollisionShape boxShape = FCollisionShape::MakeBox(Extent);

			const bool bHasBlocking = world->OverlapAnyTestByChannel
			(
				Center,
				FQuat::Identity,
				obstacleChannel,
				boxShape,
				queryParams
			);

			if (bHasBlocking)
			{
				SetCellBlockStateIndex(idx, FOWGRID_BLOCK);
			}
			else
			{
				SetCellBlockStateIndex(idx, FOWGRID_NONE);
			}
		}
	}
}

void AFogGrid::SetCellBlockState(FFogGridCell& cell, const EFogBlockState state)
{
	cell.cellState = state;

	if (!CellMeshISMC || cell.InstanceIndex == INDEX_NONE)
		return;

	float blockMask = 0.f;

	switch (cell.cellState)
	{
	case FOWGRID_NONE:
		blockMask = 0.f;
		break;
	case FOWGRID_BLOCK:
		blockMask = 0.5f;
		break;
	case FOWGRID_VISIBLE:
		blockMask = 1.f;
		break;
	}

	CellMeshISMC->SetCustomDataValue(cell.InstanceIndex, 0, blockMask, true);
}

void AFogGrid::SetCellBlockStateCoord(const int32 x, int32 y, const EFogBlockState state)
{
	if (!IsInBounds(x, y))
		return;

	const int32 idx = GetIndex(x, y);
	FFogGridCell& cell = cellList[idx];

	SetCellBlockState(cell, state);
}

void AFogGrid::SetCellBlockStateIndex(const int32 idx, const EFogBlockState state)
{
	if (!cellList.IsValidIndex(idx))
		return;

	int32 x = 0;
	int32 y = 0;

	GetCoordnate(idx, x, y);

	SetCellBlockStateCoord(x, y, state);
}

void AFogGrid::CastRayOnGrid(const int32 startX, const int32 startY, const int32 endX, const int32 endY, TSet<int32>& outVisible)
{
	int32 x0 = startX;
	int32 y0 = startY;
	int32 x1 = endX;
	int32 y1 = endY;

	int32 dx = FMath::Abs(x1 - x0);
	int32 dy = FMath::Abs(y1 - y0);

	int32 sx = (x0 < x1) ? 1 : -1;
	int32 sy = (y0 < y1) ? 1 : -1;

	int32 err = dx - dy;

	int32 x = x0;
	int32 y = y0;

	while (true)
	{
		if (!IsInBounds(x, y))
			break;

		const int32 idx = GetIndex(x, y);
		FFogGridCell& cell = cellList[idx];

		if (cell.cellState == FOWGRID_BLOCK && !(x == startX && y == startY))
			break;

		outVisible.Add(idx);

		if (x == x1 && y == y1)
			break;

		const int32 e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y += sy;
		}
	}
}

void AFogGrid::UpdateFogTexture_Compute()
{
	if (!FogRenderTarget || cellList.IsEmpty())
		return;

	UWorld* world = GetWorld();
	if (!world)
		return;

	FTextureRenderTargetResource* rtResource = FogRenderTarget->GameThread_GetRenderTargetResource();
	if (!rtResource)
		return;

	const uint32 rtWidth = FogRenderTarget->SizeX;
	const uint32 rtHeight = FogRenderTarget->SizeY;

	// BlockStatesCPU 채우기
	TArray<uint32> BlockStatesCPU;
	BlockStatesCPU.SetNumUninitialized(cellList.Num());
	for (int32 i = 0; i < cellList.Num(); ++i)
	{
		BlockStatesCPU[i] = (cellList[i].cellState == FOWGRID_BLOCK) ? 1u : 0u;
	}

	// ObserversCPU 채우기
	TArray<FFogObserverData> ObserversCPU;

	auto& observerList = Cast<ULOLGameInstance>(GetGameInstance())->GetFOWManager()->GetObserverList();
	for (ACharacterBase* Obs : observerList)
	{
		if (!Obs) continue;

		int32 cx, cy;
		if (!WorldToCell(Obs->GetActorLocation(), cx, cy))
			continue;

		const float visionCells = Obs->GetStatus().VisionRange / cellSize;

		FFogObserverData Data;
		Data.CellX = (uint32)cx;
		Data.CellY = (uint32)cy;
		Data.VisionRangeSq = FMath::Square(visionCells);
		Data.Padding = 0.f;

		ObserversCPU.Add(Data);
	}

	const uint32 NumObservers = (uint32)ObserversCPU.Num();

	ENQUEUE_RENDER_COMMAND(FogOfWarCSDispatch)
		(
			[rtResource, rtWidth, rtHeight,
			BlockStatesCPU = MoveTemp(BlockStatesCPU),
			ObserversCPU = MoveTemp(ObserversCPU),
			NumObservers](FRHICommandListImmediate& rhiCmdList)
			{
				FRDGBuilder graphBuilder(rhiCmdList);

				FRDGTextureRef RDGTexture =
					graphBuilder.RegisterExternalTexture(CreateRenderTarget(rtResource->GetRenderTargetTexture(), TEXT("FogOfWarRT")));

				// BlockStates 버퍼 생성
				const uint32 numCells = BlockStatesCPU.Num();
				const uint32 blocksBufSize = numCells * sizeof(uint32);
				FRDGBufferRef BlockStatesBuffer = CreateStructuredBuffer
				(
					graphBuilder,
					TEXT("FogOfWarBlockStates"),
					sizeof(uint32),
					numCells,
					BlockStatesCPU.GetData(),
					blocksBufSize
				);

				// Observers 버퍼 생성
				const uint32 ObserverBufSize = NumObservers * sizeof(FFogObserverData);
				FRDGBufferRef ObserversBuffer = nullptr;
				if (NumObservers > 0)
				{
					ObserversBuffer = CreateStructuredBuffer(
						graphBuilder,
						TEXT("FogOfWarObservers"),
						sizeof(FFogObserverData),
						NumObservers,
						ObserversCPU.GetData(),
						ObserverBufSize
					);
				}

				FFogOfWarComputeShader::FParameters* passParameters = graphBuilder.AllocParameters<FFogOfWarComputeShader::FParameters>();

				passParameters->GridWidth = rtWidth;
				passParameters->GridHeight = rtHeight;
				passParameters->CellStates = graphBuilder.CreateSRV(BlockStatesBuffer);
				passParameters->NumObservers = NumObservers;

				if (NumObservers > 0)
					passParameters->Observers = graphBuilder.CreateSRV(ObserversBuffer);
				else
					passParameters->Observers = nullptr;

				passParameters->OutFogTexture = graphBuilder.CreateUAV(FRDGTextureUAVDesc(RDGTexture));

				TShaderMapRef<FFogOfWarComputeShader> computeShader(GetGlobalShaderMap(GMaxRHIFeatureLevel));

				const uint32 groupSizeX = FMath::DivideAndRoundUp(rtWidth, 8u);
				const uint32 groupSizeY = FMath::DivideAndRoundUp(rtHeight, 8u);

				FComputeShaderUtils::AddPass
				(
					graphBuilder,
					RDG_EVENT_NAME("FogOfWarCS_GPU_LOS"),
					computeShader,
					passParameters,
					FIntVector(groupSizeX, groupSizeY, 1)
				);

				graphBuilder.Execute();
			}
			);
}

const bool AFogGrid::IsVisibleCell(const FVector& location) const
{
	int32 targetX = 0;
	int32 targetY = 0;

	if (!WorldToCell(location, targetX, targetY))
		return false;

	ULOLGameInstance* GI = Cast<ULOLGameInstance>(GetGameInstance());

	if (!GI)
		return false;

	const TArray<TObjectPtr<ACharacterBase>>& ObserverList = GI->GetFOWManager()->GetObserverList();

	for (ACharacterBase* Obs : ObserverList)
	{
		if (!Obs)
			continue;

		int32 ObsX = 0, ObsY = 0;
		if (!WorldToCell(Obs->GetActorLocation(), ObsX, ObsY))
			continue;

		const float VisionCells = Obs->GetStatus().VisionRange / cellSize;

		const float dx = float(targetX - ObsX);
		const float dy = float(targetY - ObsY);
		const float DistSqCells = dx * dx + dy * dy;

		if (DistSqCells > VisionCells * VisionCells)
			continue;

		if (HasLineOfSightGrid(ObsX, ObsY, targetX, targetY))
			return true;
	}

	return false;
}

const bool AFogGrid::IsCellBlocked(const int32 x, int32 y) const
{
	if (!IsInBounds(x, y))
		return true;

	const int32 Idx = GetIndex(x, y);
	
	return (cellList[Idx].cellState == FOWGRID_BLOCK);
}

const bool AFogGrid::HasLineOfSightGrid(const int32 startX, const int32 startY, const int32 endX, const int32 endY) const
{
	const int x0 = startX;
	const int y0 = startY;
	const int x1 = endX;
	const int y1 = endY;

	const int dx = FMath::Abs(endX - startX);
	const int dy = FMath::Abs(endY - startY);

	const int sx = (startX < endX) ? 1 : -1;
	const int sy = (startY < endY) ? 1 : -1;

	int err = dx - dy;

	int x = x0;
	int y = y0;

	while (true)
	{
		if (!(x == x0 && y == y0))
		{
			if (IsCellBlocked(x, y))
				return false;
		}

		if (x == x1 && y == y1)
			break;

		
		int e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y += sy;
		}
	}

	return true;
}

const int32 AFogGrid::GetIndex(const int32 x, const int32 y) const
{
	return y * gridWidth + x;
}

const void AFogGrid::GetCoordnate(const int32 idx, int32& outX, int32& outY) const
{
	outX = idx % gridWidth;
	outY = idx / gridWidth;
}
