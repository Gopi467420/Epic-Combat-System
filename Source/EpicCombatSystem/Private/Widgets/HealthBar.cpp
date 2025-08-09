// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HealthBar.h"
#include "Components/ProgressBar.h"

void UHealthBar::SetHealthBarPercent(float Percent)
{
	HealthProgressBar->SetPercent(Percent);


	StartPercent = DelayedHealthBar->GetPercent();
	TargetHealthPercent = Percent;
	ElapsedInterpTime = 0.0f;

	if (!bAnimateHealth)
	{
		bAnimateHealth = true;
		GetWorld()->GetTimerManager().SetTimer(HealthBarAnimationTimer, this, &UHealthBar::UpdateDelayedHealthBar, 0.01f, true);
	}

	
}

void UHealthBar::SetStaminaBarPercent(float Percent)
{
	StaminaProgressBar->SetPercent(Percent);
}

void UHealthBar::UpdateDelayedHealthBar()
{
	if (!DelayedHealthBar) return;

	ElapsedInterpTime += GetWorld()->GetDeltaSeconds();
	float Alpha = FMath::Clamp(ElapsedInterpTime / InterpDuration, 0.0f, 1.0f);

	float New = FMath::InterpEaseInOut(StartPercent, TargetHealthPercent, Alpha, 5);
	DelayedHealthBar->SetPercent(New);

	if (Alpha >= 1.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(HealthBarAnimationTimer);
		bAnimateHealth = false;
	}


}
