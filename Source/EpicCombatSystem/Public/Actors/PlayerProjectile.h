// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Projectile.h"
#include "PlayerProjectile.generated.h"

/**
 * 
 */
UCLASS()
class EPICCOMBATSYSTEM_API APlayerProjectile : public AProjectile
{
	GENERATED_BODY()
	
private:


	void OnColliderOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult) override;
};
