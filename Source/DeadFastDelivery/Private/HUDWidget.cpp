// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDWidget.h"

void UHUDWidget::SetTimeRemaining(int32 Seconds) const
{
	int32 const MinutesLeft = static_cast<int32>(Seconds / 60.0);
	int32 const SecondsLeft = static_cast<int32>(Seconds % 60);
	TimeText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), MinutesLeft, SecondsLeft)));
}

void UHUDWidget::SetDeliveredItems(int32 DeliveredItems, int32 TotalNumberOfItems) const
{
	DeliveredText->SetText(FText::FromString(FString::Printf(TEXT("%d/%d Delivered"), DeliveredItems, TotalNumberOfItems)));
}


void UHUDWidget::SetDestroyedItems(int32 DestroyedItems) const
{
	if (DestroyedItems > 0)
		DestroyedText->SetText(FText::FromString(FString::Printf(TEXT("%d Destroyed"), DestroyedItems)));
	else
		DestroyedText->SetText(FText::FromString(FString::Printf(TEXT(""))));
}


void UHUDWidget::SetLeftGripBar(float LeftHandGrip) const
{
	LeftGripBar->SetPercent(LeftHandGrip);
}

void UHUDWidget::SetRightGripBar(float RightHandGrip) const
{
	RightGripBar->SetPercent(RightHandGrip);
}

void UHUDWidget::SetNotificationOpacity(float Opacity) const
{
	NotificationWidget->SetRenderOpacity(Opacity);
}

void UHUDWidget::SetNotificationText(const FText& PrimaryText, const FText& SecondaryText) const
{
	NotificationWidget->SetNotificationText(PrimaryText, SecondaryText);
}

void UHUDWidget::SetScoreStarsFill(float ScoreStarFill1, float ScoreStarFill2, float ScoreStarFill3) const
{
	ScoreStar1->SetPercent(ScoreStarFill1);
	ScoreStar2->SetPercent(ScoreStarFill2);
	ScoreStar3->SetPercent(ScoreStarFill3);
}
