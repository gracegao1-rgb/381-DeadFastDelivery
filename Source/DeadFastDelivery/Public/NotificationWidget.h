// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "NotificationWidget.generated.h"

/**
 * 
 */
UCLASS()
class DEADFASTDELIVERY_API UNotificationWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetNotificationText(const FText& Primary, const FText& Secondary) const;
	
protected:
	UPROPERTY(meta = (BindWidget)) UTextBlock* PrimaryText;
	UPROPERTY(meta = (BindWidget)) UTextBlock* SecondaryText;
	
};
