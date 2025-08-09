// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "Enemy.generated.h"

/**
 * 
 */

class AAIController;
class UPawnSensingComponent;
class USphereComponent;



UCLASS()
class EPICCOMBATSYSTEM_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemy();
	virtual void Tick(float DeltaTime) override;


	virtual void GetHit_Implementation(FName BoneName, float Damage, AActor* DamageCasuser) override;



protected:
	virtual void BeginPlay() override;
   
	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* LandMontage;

	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* HeavyAttacks;

	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* LightAttacks;

	
	virtual void EndReact() override;


	UFUNCTION(BlueprintCallable)
	void AttackEnd();

	


	UFUNCTION(BlueprintCallable)
	void Teleport();


	UFUNCTION(BlueprintCallable)
	void PatrolTimerFinished();
	// Current patrol target
	UPROPERTY(BlueprintReadWrite,VisibleAnywhere, Category = "AI Navigation")
	AActor* CurrentPatrolTarget;

	UPROPERTY(VisibleAnywhere, Category = "Montages")
	UAnimMontage* CurrentAttackMontage;

	UPROPERTY(VisibleAnywhere, Category = "Montages")
	FName SelectionName;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "AI Navigation")
	TArray<AActor*> PatrolTargets;


private:

	void ChaseTarget( AActor* Target);
	

	UPROPERTY(EditAnywhere)
	AActor* EnemyLandActor;

	//Navigation
	AActor* SelectPatrolTargets();
	void MoveToTarget(AActor* Target);
	void CheckPatrolTarget();	
	bool InTargetRange(AActor* Target, float Range);

	
	
	void CheckCombatTarget();

	void Lightattack();

	float PatrolRadius = 200.f;

	FTimerHandle PatrolTimer;

	

	AAIController* EnemyController;

	bool interrotation;

	UPROPERTY(VisibleAnywhere);
	EEnemyState EnemyState = EEnemyState::EES_None;

	void StartPatrol();

	void AttackTimerFinished();

	void SelectAttackMontageToPlay(UAnimMontage* AnimMontagetoPlay);
	

	FRotator InterpRotation;

	UPROPERTY(EditAnywhere)
	float AttackRadius = 500.0f;

	float BaseBoneHitDamage = 5.0f;
	
	UPROPERTY(VisibleAnywhere);
	EEnemyActionState EnemyActionState = EEnemyActionState::EEAS_Free;

	bool CanAttack();
	void Attack();
	

	FTimerHandle AttackTimer;
};
