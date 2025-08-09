// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enums/Enums.h"
#include "Interface/HitInterface.h"
#include "GameFramework/Actor.h"
#include "BaseCharacter.generated.h"





class UCharacterMovementComponent;
class UAnimMontage;
class AProjectile;
class UAttributeComponent;
class UMotionWarpingComponent;
class UHealthBar;



UCLASS()
class EPICCOMBATSYSTEM_API ABaseCharacter : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();
	//virtual void Tick(float DeltaTime) override;

	virtual void GetHit_Implementation(FName BoneName, float Damage, AActor* DamageCasuser) override;

protected:
	
	virtual void BeginPlay() override;
	
    void FaceTarget();
	
	void PlayMontage(UAnimMontage* MontagetoPlay);

	

    UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* AttackMontage;
	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* ParryMontage;
	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* DodgeMontage;

	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* LightAttackMontage;

	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* HeavyAttackMontage;

	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* HitReactMontage;


	UPROPERTY(EditAnywhere, Category = "Montages")
	UAnimMontage* Deadmontage;



	UPROPERTY(BlueprintReadWrite, Category = "Damage")
	TMap<FName, float> HitBoneDamage;

	UFUNCTION(BlueprintCallable)
	void SetBoneDamageMapping(FName BoneNameToStart, float Damage);
	void DealDamage(float DamageAmount);
	float GetDamageFromBone(FName BoneName);



	UPROPERTY(BlueprintReadWrite, Category = "Locomotion")
	float SprintingSpeed ;
	UPROPERTY(BlueprintReadWrite, Category = "Locomotion")
	float WalkingSpeed ;


	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Combat")
	AActor* CurrentCombatTarget;

	UFUNCTION(BlueprintCallable)
	void SetCombatTarget(AActor* TargetActor);

	

	UPROPERTY(EditAnywhere)
	float WarpTargetDistance;
	
	UFUNCTION(BlueprintCallable)
	FVector GetTranslationWarpTarget();
	UFUNCTION(BlueprintCallable)
	FVector GetRotationWarpTarget();

	UPROPERTY(EditAnywhere, Category = "Projectiles")
	float ProjectileOffset = 50;

	UPROPERTY(EditAnywhere)
	float ProjectileSpeed = 800000.0f;

	UFUNCTION(BlueprintCallable)
	void ShootProjectiles(TSubclassOf<AProjectile> Projectile);


	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UHealthBar> HealthBarClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	UHealthBar* CharacterHealthBar;

	


	AProjectile* SpawnProjectile(TSubclassOf<AProjectile> Projectile, FVector SpawnLocation);
	
	UPROPERTY(BlueprintReadOnly)
	bool bLockedOnTarget;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* ProjectileSpawnLocation;

	float BaseBoneHitDamage;

	UPROPERTY(VisibleAnywhere)
	bool bReactingToHit = false;
	
	
	void PlayDirectionalHitReaction(AActor* HitActor);

	UFUNCTION(BlueprintCallable)
	virtual void EndReact();

	UPROPERTY(VisibleAnywhere)
	UAttributeComponent* Attributes;

	void PlayMontageSection(UAnimMontage* Montage, FName SectionName);

	UPROPERTY(EditDefaultsOnly)
	float DamageRequiredtoReact = 1 ;
private:
	

	float AttackRadius;
	
	EAttackType AttackType = EAttackType::EAT_None;

	

	
public:


	

	 UFUNCTION(BlueprintCallable)
	 bool IsLockedOnTarget() { return bLockedOnTarget; }

	 UFUNCTION(BlueprintCallable)
	 FVector GetBoneTransform(FName BoneName);

};
