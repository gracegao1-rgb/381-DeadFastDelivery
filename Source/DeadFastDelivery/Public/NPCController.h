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
	
	FTimerHandle MoveTimerHandle;
	
	float MovementRadius = 2000;
	
	bool bRandomlyWander = true;
	
	int CurrentLocationClass = 0;
	
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveToRandomPosition(float const Radius);
	
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveToRandomLocation(int const LocationClass);

public:
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveNPC();
	
	void SetMovementRadius(float const NewMovementRadius);
	
	void SetDoesRandomlyWander(bool const DoesRandomlyWander);
	
	void SetLocationClass(int const NewLocationClass);
};
