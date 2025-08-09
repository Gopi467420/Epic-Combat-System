// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SpecialAbility.generated.h"

/**
 * 
 */
UCLASS()
class EPICCOMBATSYSTEM_API USpecialAbility : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 RequiredMana;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 CurrentMana;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float ManaMultiplier = 1;

	void UpdateMana(float DamageAmount);

	UFUNCTION(BlueprintCallable)
	void ConsumeMana();

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	class UProgressBar* AbilityProgressBar;

	bool HaveEnoughMana();

	void SelectAbility();
	void DeselectAbility();

	UPROPERTY(EditAnywhere)
	float FillAmount = 0.7;

private:
	



};
