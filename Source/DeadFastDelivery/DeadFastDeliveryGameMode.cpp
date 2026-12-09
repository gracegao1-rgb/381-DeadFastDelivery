// Copyright Epic Games, Inc. All Rights Reserved.

#include "DeadFastDeliveryGameMode.h"

#include "DeadFastDeliveryPlayerController.h"
#include "DeliveryItem.h"
#include "InteractableLock.h"
#include "MyHUD.h"
#include "MyWorldSettings.h"
#include "NPCLocation.h"
#include "Kismet/GameplayStatics.h"

ADeadFastDeliveryGameMode::ADeadFastDeliveryGameMode()
{
	// Set HUD
	HUDClass = AMyHUD::StaticClass();
}

// Import per-level settings from WorldSettings
void ADeadFastDeliveryGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	if (const AMyWorldSettings* WS = Cast<AMyWorldSettings>(GetWorldSettings()))
	{
		LevelSeconds = WS->LevelSeconds;
		MinPassingScore = WS->MinPassingScore;
		PerfectScore = WS->PerfectScore;
	}
}

void ADeadFastDeliveryGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// Start timer
	GetWorldTimerManager().SetTimer(LevelTimer, this, &ADeadFastDeliveryGameMode::UpdateCountdown, 1.0f, true);
	
	// Determine number of items to deliver
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADeliveryItem::StaticClass(), FoundActors);
	TotalNumberOfItems = FoundActors.Num();
	
	// Get all locations NPCs can walk to
	TArray<AActor*> FoundLocations;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANPCLocation::StaticClass(), FoundLocations);
	// Find number of location classes
	NumberOfLocationsClasses = 0;
	for (AActor* Actor : FoundLocations)
	{
		if (const ANPCLocation* Location = Cast<ANPCLocation>(Actor))
		{
			NumberOfLocationsClasses = FMath::Max(NumberOfLocationsClasses, Location->LocationClass + 1);
		}
	}
	NPCLocationsClasses.SetNum(NumberOfLocationsClasses);
	for (int32 i = 0; i < NumberOfLocationsClasses; ++i)
	{
		NPCLocationsClasses[i] = new TArray<ANPCLocation*>();
	}
	
	// Add Locations to each class array
	for (AActor* Actor : FoundLocations)
	{
		if (ANPCLocation* Location = Cast<ANPCLocation>(Actor))
		{
			int LocationClassIndex =  Location->LocationClass; // zero-based indexing
			NPCLocationsClasses[LocationClassIndex]->Add(Location);
		}
	}
	
	// set game started to true after all actors have run their BeginPlay
	GetWorldTimerManager().SetTimerForNextTick([this]()
	{
		bGameStarted = true;
	});

}

// Free up memory
void ADeadFastDeliveryGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (TArray<ANPCLocation*>* Group : NPCLocationsClasses)
	{
		delete Group;
	}
	NPCLocationsClasses.Empty();

	Super::EndPlay(EndPlayReason);
}

void ADeadFastDeliveryGameMode::UpdateCountdown()
{
	if (LevelSeconds > 0.0f)
	{
		LevelSeconds -= 1;
	}
	else
	{
		// TODO: end game
		
		GEngine->AddOnScreenDebugMessage(
			1,
			2.0f,
			FColor::Blue, 
			TEXT("Timer Ended")        
		);
	}
}

float ADeadFastDeliveryGameMode::GetTimeRemaining() const
{
	return LevelSeconds;
}

int32 ADeadFastDeliveryGameMode::GetTotalNumberOfItems() const
{
	return TotalNumberOfItems;
}

int32 ADeadFastDeliveryGameMode::GetNumberOfDeliveredItems() const
{
	return NumberOfDeliveredItems;
}

int32 ADeadFastDeliveryGameMode::GetNumberOfDestroyedItems() const
{
	return NumberOfDestroyedItems;
}

void ADeadFastDeliveryGameMode::UpdateNumberOfDeliveredItems()
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADeliveryItem::StaticClass(), FoundActors);
	
	int32 Count = 0;
	for (AActor* Actor : FoundActors)
	{
		ADeliveryItem* Item = Cast<ADeliveryItem>(Actor);
		if (Item->bIsDelivered)
		{
			Count++;
		}
	}
	NumberOfDeliveredItems = Count;
	
	if (NumberOfDeliveredItems == (TotalNumberOfItems - NumberOfDestroyedItems))
	{
		TriggerGameWin();
	}
}

void ADeadFastDeliveryGameMode::IncrementNumberOfDestroyedItems()
{
	NumberOfDestroyedItems++;
}

/** A key was picked up. The key itself does not know what that means. */
void ADeadFastDeliveryGameMode::ReportKeyCollected()
{
	KeysCollected++;
}

void ADeadFastDeliveryGameMode::ReportLockReached()
{
	if (GetKeysCollected() >= 1)
	{
		// open/destroy the lock
		if (AInteractableLock* Lock = Cast<AInteractableLock>(UGameplayStatics::GetActorOfClass(this, AInteractableLock::StaticClass())))
		{
			Lock->Unlock();
		}
	}
}

// Max Cost represents total earnable
void ADeadFastDeliveryGameMode::ReportMaxCost(float Cost)
{
	// called on level load -- all deliverables report cost to game mode
	// also called whenever a deliverable takes damage
	MaxScore += Cost;
	
	// game lost if score less than minimum passing
	if (MaxScore < MinPassingScore && bGameStarted)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green,FString::Printf(TEXT("Level Fail: Too many broken deliverables")));
		TriggerGameOver();
	}
}

void ADeadFastDeliveryGameMode::ReportCost(float Cost)
{
	// add/subtract cost on entering/leaving delivery zone (+/- decided by caller)
	TotalScore += Cost;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green,FString::Printf(TEXT("Max Score: %d"), FMath::RoundToInt(MaxScore)));
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green,FString::Printf(TEXT("Current Score: %d"), FMath::RoundToInt(TotalScore)));
}

void ADeadFastDeliveryGameMode::TriggerGameOver()
{
	// Prevent firing multiple times once the condition fails
	if (bIsGameOver)
	{
		return;
	}
	bIsGameOver = true;

	if (ADeadFastDeliveryPlayerController* PC = Cast<ADeadFastDeliveryPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ShowGameOverScreen();
	}
}

void ADeadFastDeliveryGameMode::TriggerGameWin()
{
	// Prevent firing multiple times once the condition fails
	if (bIsGameWin)
	{
		return;
	}
	bIsGameWin = true;

	if (ADeadFastDeliveryPlayerController* PC = Cast<ADeadFastDeliveryPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ShowGameWinScreen();
	}
}

void ADeadFastDeliveryGameMode::CreateNotification(FText PrimaryText, FText SecondaryText, float Duration)
{
	NotificationPrimaryText = PrimaryText;
	NotificationSecondaryText = SecondaryText;
	NotificationDuration = Duration;
	NotificationStartTime = GetWorld()->GetTimeSeconds();
}
