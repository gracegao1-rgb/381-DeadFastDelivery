// Fill out your copyright notice in the Description page of Project Settings.


#include "NotificationWidget.h"

void UNotificationWidget::SetNotificationText(const FText& Primary, const FText& Secondary) const
{
	PrimaryText->SetText(Primary);
	SecondaryText->SetText(Secondary);
}
