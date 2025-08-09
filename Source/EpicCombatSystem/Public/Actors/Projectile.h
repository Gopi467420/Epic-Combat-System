// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/Item.h"

#include "Projectile.generated.h"

/**
 * 
 */

class APlayerProjectile;
class UProjectileMovementComponent;
class UGeometryCollectionComponent;
UCLASS()
class EPICCOMBATSYSTEM_API AProjectile : public AItem
{
	GENERATED_BODY()

public:
	AProjectile();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent)
    void Move(FVector ImpulseDestination, AActor* Target, ABaseCharacter* OwnerRef);

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	AActor* CombatTarget;

protected:
	virtual void BeginPlay() override;

	//UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	//UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class AGeometryCollectionActor> FractureActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ProjectileSpeed = 800000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage;

	

	UFUNCTION()
	virtual void OnColliderOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

private:
	

	UFUNCTION()
	void Explode(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	
	
	
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	

public:
	void EnableCollision();
	void DisableCollision();

	void AddActortoIgnore(AActor* Actor);
};
