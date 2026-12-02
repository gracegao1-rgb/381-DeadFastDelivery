// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NPCLocation.generated.h"

UCLASS()
class DEADFASTDELIVERY_API ANPCLocation : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANPCLocation();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// An NPC should go to a different location class each time
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tuning")
	int LocationClass = 0;

};
