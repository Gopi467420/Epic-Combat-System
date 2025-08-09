// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeComponent.h"

// Sets default values for this component's properties
UAttributeComponent::UAttributeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}

float UAttributeComponent::GetHealthPercent()
{
	return Health / MaxHealth;
}

float UAttributeComponent::GetStaminaPercent()
{
	return Stamina/MaxStamina;
}

float UAttributeComponent::GetStamina()
{
	return Stamina;
}

float UAttributeComponent::GetAgressionPercent()
{
	return Aggression/MaxAggression;
}

float UAttributeComponent::GetStaminaRecoverySpeed()
{
	return Staminarecoveryspeed;
}

void UAttributeComponent::SetMaxHealth(float NewMaxHealth)
{
	MaxHealth = NewMaxHealth;
}

void UAttributeComponent::SetHealth()
{
	Health = MaxHealth;
}

void UAttributeComponent::Heal()
{


}



// Called every frame
void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// ...
}

void UAttributeComponent::TakeDamage(float DamageAmount)
{
	Health  = FMath::Clamp(Health - DamageAmount, 0, MaxHealth);
}

void UAttributeComponent::SetStamina(float StaminaConsumed)
{
	if (Stamina > StaminaConsumed)
	{
		Stamina = FMath::Clamp(Stamina - StaminaConsumed, 0, MaxStamina);
	}
	
}

void UAttributeComponent::RecoverStamina(float StaminaIncreaseSpeed)
{
	Stamina = FMath::Clamp(Stamina + (StaminaIncreaseSpeed *  Staminarecoveryspeed), 0, MaxStamina);
}

void UAttributeComponent::IncreaseAgression(float AgressionAmount)
{
	Aggression = FMath::Clamp(Aggression + AgressionAmount, 0, MaxAggression);
}

