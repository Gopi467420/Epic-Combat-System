// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enums/Enums.h"
#include "SpecialAbilityComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class EPICCOMBATSYSTEM_API USpecialAbilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USpecialAbilityComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSpecialAbilityData> SpecialAbilities;

	UPROPERTY(VisibleAnywhere)
	FSpecialAbilityData SelectedAbility;


public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SelectAbility(FSpecialAbilityData AbilitytoSelect);
	
	FSpecialAbilityData GetSpecialAbility(int32 Index) { return SpecialAbilities[Index]; }

	FSpecialAbilityData GetSelectedAbility() { return SelectedAbility; }
};
