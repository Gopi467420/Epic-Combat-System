// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SpecialAbilityBar.generated.h"


class USpecialAbility;


UCLASS()
class EPICCOMBATSYSTEM_API USpecialAbilityBar : public UUserWidget
{
	GENERATED_BODY()



public:

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
    USpecialAbility* GroundKick;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	USpecialAbility* FallingStars;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	USpecialAbility* PowerBlast;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	USpecialAbility* SkyFall;


	UPROPERTY(BlueprintReadWrite)
	TArray<USpecialAbility*> SpecialAbilityPanel;


public:

	TArray<USpecialAbility*> GetAbilityPanel() { return SpecialAbilityPanel; }

};
