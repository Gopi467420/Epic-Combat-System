// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class EPICCOMBATSYSTEM_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAttributeComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	 void TakeDamage(float DamageAmount);
	 void SetStamina(float StaminaConsumed);
	 void RecoverStamina(float StaminaIncreaseSpeed);
	 void IncreaseAgression(float AgressionAmount);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:

	UPROPERTY(EditAnywhere, Category = "Attributes")
	float Health; 
	UPROPERTY(EditAnywhere, Category = "Attributes")
	float MaxHealth;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	float Stamina;
	UPROPERTY(EditAnywhere, Category = "Attributes")
	float MaxStamina;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	float Staminarecoveryspeed;
	UPROPERTY(EditAnywhere, Category = "Attributes")
	float Aggression;
	UPROPERTY(EditAnywhere, Category = "Attributes")
	float MaxAggression;

	
public:

	FORCEINLINE float GetHealthPercent();
	FORCEINLINE float GetStaminaPercent();
	FORCEINLINE float GetStamina();
	FORCEINLINE float GetAgressionPercent();
	FORCEINLINE float GetStaminaRecoverySpeed();
	void SetMaxHealth(float NewMaxHealth);
	void SetHealth();
	void Heal();
};
