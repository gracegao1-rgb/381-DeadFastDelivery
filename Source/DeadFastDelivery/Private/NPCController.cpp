// Fill out your copyright notice in the Description page of Project Settings.


#include "NPCController.h"
#include "NavigationSystem.h"

void ANPCController::MoveToRandomLocation(float const Radius)
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn) return;

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys) return;

	FNavLocation RandomLocation;
	if (NavSys->GetRandomReachablePointInRadius(ControlledPawn->GetActorLocation(), Radius, RandomLocation))
	{
		MoveToLocation(RandomLocation.Location);
	}
}

void ANPCController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	
	MoveToRandomLocation(MovementRadius);
}

void ANPCController::SetMovementRadius(float NewMovementRadius)
{
	MovementRadius = NewMovementRadius;
}
