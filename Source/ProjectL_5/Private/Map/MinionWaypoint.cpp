#include "Map/MinionWaypoint.h"
#include "Components/SceneComponent.h"
#include "Components/LineBatchComponent.h"

AMinionWaypoint::AMinionWaypoint()
	: lane(ELane::Top)
	, root(nullptr)
	, waypointPositions({})
	, bDrawDebugPath(true)
	, debugLineColor(FColor::Green)
	, debugLineThickness(8.f)
{
	root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	debugLineBatch = CreateDefaultSubobject<ULineBatchComponent>(TEXT("DebugLineBatch"));
	debugLineBatch->SetupAttachment(root);
	debugLineBatch->SetHiddenInGame(false);
}

void AMinionWaypoint::BeginPlay()
{
	Super::BeginPlay();
}

void AMinionWaypoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMinionWaypoint::OnConstruction(const FTransform& Transform)
{
    waypointPositions.Empty();

	RebuildWaypointCache();
	RebuildDebugLines();
}

const ELane AMinionWaypoint::GetLane() const
{
	return lane;
}

const int32 AMinionWaypoint::GetPointCount() const
{
	return waypointPositions.Num();
}

void AMinionWaypoint::RebuildWaypointCache()
{
	if (!root)
	{
		UE_LOG(LogTemp, Warning, TEXT("AMinionWaypoint: root is null in OnConstruction"));
		return;
	}

	TArray<USceneComponent*> childrens;
	root->GetChildrenComponents(false, childrens);

	childrens.Sort([](const USceneComponent& L, const USceneComponent& R)
		{
			return L.GetName() < R.GetName();
		});

	for (USceneComponent* C : childrens)
	{
		if (!C->ComponentHasTag(FName("Waypoint")))
			continue;
		waypointPositions.Add(C->GetComponentLocation());
	}
}

void AMinionWaypoint::RebuildDebugLines()
{
	if (!debugLineBatch)
	{
		UE_LOG(LogTemp, Warning, TEXT("AMinionWaypoint: debugLineBatch is null in RebuildDebugLines"));
		return;
	}

	debugLineBatch->Flush();

	if (!bDrawDebugPath)
	{
		return;
	}

	const int32 Count = waypointPositions.Num();
	if (Count < 2)
	{
		for (int32 i = 0; i < Count; ++i)
		{
			debugLineBatch->DrawPoint
			(
				waypointPositions[i],
				FLinearColor(debugLineColor),
				8.f, 
				0,  
				0.f  
			);
		}
		return;
	}

	for (int32 i = 0; i < Count; ++i)
	{
		debugLineBatch->DrawPoint
		(
			waypointPositions[i],
			FLinearColor(debugLineColor),
			10.f,
			0,
			0.f
		);

		if (i < Count - 1)
		{
			debugLineBatch->DrawLine
			(
				waypointPositions[i],
				waypointPositions[i + 1],
				FLinearColor(debugLineColor),
				0,           
				debugLineThickness,
				0.f              
			);
		}
	}

	debugLineBatch->MarkRenderStateDirty();
}

const TArray<FVector>& AMinionWaypoint::GetWaypointList()
{
	return waypointPositions;
}

