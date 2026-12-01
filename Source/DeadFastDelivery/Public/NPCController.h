// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NPCController.generated.h"

/**
 * 
 */
UCLASS()
class DEADFASTDELIVERY_API ANPCController : public AAIController
{
	GENERATED_BODY()

protected:
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;
	
	float MovementRadius = 2000;
	
public:
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveToRandomLocation(float const Radius);
	
	void SetMovementRadius(float NewMovementRadius);
};
