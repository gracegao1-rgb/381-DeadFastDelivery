// Fill out your copyright notice in the Description page of Project Settings.


#include "NPCController.h"

#include "DeadFastDeliveryGameMode.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"


void ANPCController::MoveNPC()
{
	if (bRandomlyWander)
		MoveToRandomPosition(MovementRadius);
	else
		MoveToRandomLocation(CurrentLocationClass);
}

// Moves to a random valid position within a radius
void ANPCController::MoveToRandomPosition(float const Radius)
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

void ANPCController::MoveToRandomLocation(int const LocationClass)
{
	if (ADeadFastDeliveryGameMode* GM = Cast<ADeadFastDeliveryGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		if (!GM->NPCLocationsClasses.IsValidIndex(LocationClass))
		{
			CurrentLocationClass = 0;
			
			return;
		}

		TArray<ANPCLocation*>* Locations = GM->NPCLocationsClasses[LocationClass];
		if (Locations && Locations->Num() > 0)
		{
			ANPCLocation* Location = (*Locations)[FMath::RandHelper(Locations->Num())];
			if (Location)
			{
				MoveToActor(Location);
			}
		}
		else
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("No Valid move location"));
			}
		}

		// Increment LocationClass
		CurrentLocationClass++;
		if (CurrentLocationClass >= GM->NumberOfLocationsClasses)
		{
			CurrentLocationClass = 0;
		}
	}
}

void ANPCController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	
	// 1 second delay
	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &ANPCController::MoveNPC, 1.0f, false);
}

void ANPCController::SetMovementRadius(float const NewMovementRadius)
{
	MovementRadius = NewMovementRadius;
}

void ANPCController::SetDoesRandomlyWander(bool const DoesRandomlyWander)
{
	bRandomlyWander = DoesRandomlyWander;
}

void ANPCController::SetLocationClass(int const NewLocationClass)
{
	CurrentLocationClass = NewLocationClass;
}
