// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "PlayerCharacter.generated.h"

/**
 * 
 */
class UCameraComponent;
class USpringArmComponent;
class UAnimMontage;
class USpecialAbilityComponent;
class USpecialAbilityBar;

UCLASS()
class EPICCOMBATSYSTEM_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
public:
	APlayerCharacter();
	virtual void Tick(float DeltaTime) override;	
	virtual void  SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void OnEnemyHit(float Damage);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf <USpecialAbilityBar> SpecialAbitlityClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	USpecialAbilityBar* SpecialAbilityBar;


protected:

	virtual void BeginPlay() override;

	UAnimInstance* CurrentSpecialAbility;

	UPROPERTY(VisibleAnywhere)

	USpecialAbilityComponent* SpecialAbilities;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ESpecialAbility SpecialAbility = ESpecialAbility::ESA_None;

	void SetTopAbility();
	void SetBottomAbility();
	void SetLeftAbility();
	void SetRightAbility();

	
	UFUNCTION(BlueprintCallable)
	void EnableJumpToNextSection();
	UFUNCTION(BlueprintCallable)
	void DisableJumpToNextSection();
	int32 CurrentLightAttackMontageSectionIndex;
	UFUNCTION(BlueprintCallable)
	void AttackEnd();
	UFUNCTION(BlueprintCallable)
	void EndCombo();

	UFUNCTION(BlueprintCallable)
	void ShoorProjectiles(TSubclassOf<AProjectile> Projectile );
	


	UPROPERTY(BlueprintReadWrite, Category = "Locomotion")
	float AttackWalkSpeed = 180;
	
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ECharacterState CharacterState = ECharacterState::ECS_Idle;

	

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	UCameraComponent* Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USpringArmComponent* SpringArm;


	virtual void EndReact() override;


	UPROPERTY(BlueprintReadOnly,EditAnywhere, Category = "Attributes")
	float StaminaConsumptionOnSprint = 10.0f;
	UPROPERTY(BlueprintReadOnly,EditAnywhere, Category = "Attributes")
	float StaminaConsumptionOnDodge = 20.0f ;
	UPROPERTY(BlueprintReadOnly,EditAnywhere, Category = "Attributes")
	float StaminaConsumptionOnJump = 50.0f;
	UPROPERTY(BlueprintReadOnly,EditAnywhere, Category = "Attributes")
	float StaminaConsumptionOnAttack;

private:

	void MoveX(float AxisValue);
	void MoveY(float AxisValue);
	void Turn(float AxisValue);
	void LookUp(float AxisValue);
     void Jump() override;
     void StopJumping() override;
	void Dodge();
	void StopDodge();
	void StartSprint();
	void StopSprint();
	void SetMaxWalkSpeed(float Speed);
	void CameraLockOnTarget();
	bool CanAttack();
	bool CanDodge();
	bool CanMove();
	bool CanJump();

	void Heal();

	

	void Release();
	void LightAttack();
	void HeavyAttack();
	void SpawnActor(TSubclassOf<AActor*> ActortoSpawn, FTransform transform);

	template<typename T>
	T SelectRandomFromArray(TArray<T>& Array);
	void PLayNextSectionInMontage(UAnimMontage* animmontage, FString SectionPrefix, int32 SectionIndex);
	
	bool bCanJumpToNextSection;
	bool bContinueLightAttackCombo;
	
	
	UPROPERTY(VisibleAnywhere)
	bool bLightAttackInputBuffered;
	bool bHeavyAttackInputBuffered;
	
	
	UFUNCTION(BlueprintCallable)
	void ConsumeStamina(float StaminaConsumed);
	
	float BaseStaminaConsumption = 10;

	bool HaveEnoughStamina(float RequiredStamina);


	

	FHitResult TraceFromCameraCenter();
};

template<typename T>
inline T APlayerCharacter::SelectRandomFromArray(TArray<T>& Array)
{
	if (Array.Num()> 0)
	{
		const int32 Selection = FMath::RandRange(0, Array.Num() - 1);
		return Array[Selection];
	}
	return T();
}
