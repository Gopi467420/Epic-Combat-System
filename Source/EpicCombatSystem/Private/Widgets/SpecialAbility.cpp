// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SpecialAbility.h"
#include "Components/ProgressBar.h"

void USpecialAbility::UpdateMana(float DamageAmount)
{

	if (!AbilityProgressBar) return;

	const float MaxDamage = 1500.0f;


	float CurrentPercent = AbilityProgressBar->GetPercent();
	float ManaGain = (DamageAmount / MaxDamage) * ManaMultiplier;

	float NewPercent = FMath::Clamp(CurrentPercent + ManaGain, 0.0f, 1.0f);
	AbilityProgressBar->SetPercent(NewPercent);

	
	
}

void USpecialAbility::ConsumeMana()
{
	AbilityProgressBar->SetPercent(0);
}

bool USpecialAbility::HaveEnoughMana()
{
	return AbilityProgressBar->GetPercent() >= FillAmount;
}

void USpecialAbility::SelectAbility()
{
	FVector2D NewScale =  FVector2D(1.2, 1.2);
	AbilityProgressBar->SetRenderScale(NewScale);
}

void USpecialAbility::DeselectAbility()
{
	FVector2D NewScale =  FVector2D(1,1);
	AbilityProgressBar->SetRenderScale(NewScale);
}
