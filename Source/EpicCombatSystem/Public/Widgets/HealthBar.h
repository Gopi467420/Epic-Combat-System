// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBar.generated.h"



/**
 * 
 */
UCLASS()
class EPICCOMBATSYSTEM_API UHealthBar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetHealthBarPercent(float Percent);
	void SetStaminaBarPercent(float Percent);
	

private:
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* HealthProgressBar;

	UPROPERTY(meta = (BindWidget))
	class UProgressBar* StaminaProgressBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* DelayedHealthBar;

	

	float StartPercent;
	float TargetHealthPercent;
	float ElapsedInterpTime = 0.0f;
	float InterpDuration = 0.5f;
	
	bool bAnimateHealth = false;

	FTimerHandle HealthBarAnimationTimer;

	void UpdateDelayedHealthBar();

	
};
