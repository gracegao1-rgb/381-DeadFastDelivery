	// Fill out your copyright notice in the Description page of Project Settings.


#include "NPCCharacter.h"
#include "NPCController.h"

	// Sets default values
ANPCCharacter::ANPCCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	AIControllerClass = ANPCController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

// Called when the game starts or when spawned
void ANPCCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (ANPCController* NPC = Cast<ANPCController>(this->GetController()))
	{
		NPC->SetMovementRadius(MovementRadius);
		NPC->SetDoesRandomlyWander(bRandomlyWander);
		NPC->SetLocationClass(StartingLocationClass);
		NPC->MoveNPC();
	}
}

// Called every frame
void ANPCCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANPCCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

