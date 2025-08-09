// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Actors/Projectile.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Characters/Enemy.h"
#include "AttributeComponent.h"
#include "Widgets/HealthBar.h"
#include "SpecialAbilityComponent.h"
#include "Widgets/SpecialAbilityBar.h"
#include "Widgets/SpecialAbility.h"


APlayerCharacter::APlayerCharacter()
{
	GetCharacterMovement()->MaxWalkSpeed = 0;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));


	SpringArm->SetupAttachment(GetRootComponent());
	Camera->SetupAttachment(SpringArm);
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bInheritYaw = true;
	SpringArm->bInheritPitch = true;

    SprintingSpeed = 400;
	WalkingSpeed = 200;

	SpecialAbilities = CreateDefaultSubobject<USpecialAbilityComponent>(TEXT("SpecialAbilities"));



}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//Debug
	//Reacting to Hit
	//UE_LOG(LogTemp, Warning, TEXT("bExample is: %s"), bReactingToHit ? TEXT("true") : TEXT("false"));
	//UE_LOG(LogTemp, Warning, TEXT("inputheavy  is: %s"), bHeavyAttackInputBuffered ? TEXT("true") : TEXT("false"));
	Attributes->RecoverStamina(DeltaTime);
	CharacterHealthBar->SetStaminaBarPercent(Attributes->GetStaminaPercent());

	if (CharacterState < ECharacterState::ECS_Dodge)
	{
	

		const FVector CurrentInput = GetLastMovementInputVector();

		// Determine character movement state
		if (!CurrentInput.IsNearlyZero())
		{
			// If sprinting input is active and stamina is enough, stay in sprint
			if (CharacterState == ECharacterState::ECS_Sprint && HaveEnoughStamina(StaminaConsumptionOnSprint))
			{
				CharacterState = ECharacterState::ECS_Sprint;
			}
			else
			{
				CharacterState = ECharacterState::ECS_Walk;
			}
		}
		else
		{
			CharacterState = ECharacterState::ECS_Idle;
		}
	}
	

}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{

	
   //Locomotion
	PlayerInputComponent->BindAxis(FName("MoveY"), this, &APlayerCharacter::MoveY);
	PlayerInputComponent->BindAxis(FName("MoveX"), this, &APlayerCharacter::MoveX);
	PlayerInputComponent->BindAction(FName("Run"), IE_Pressed, this, &APlayerCharacter::StartSprint);
	PlayerInputComponent->BindAction(FName("Run"), IE_Released, this, &APlayerCharacter::StopSprint);
	PlayerInputComponent->BindAction(FName("Jump"), IE_Pressed, this, &APlayerCharacter::Jump);
	PlayerInputComponent->BindAction(FName("Jump"), IE_Released, this, &APlayerCharacter::StopJumping);
	PlayerInputComponent->BindAction(FName("LightAttack"), IE_Pressed, this, &APlayerCharacter::LightAttack);
	PlayerInputComponent->BindAction(FName("HeavyAttack"), IE_Pressed, this, &APlayerCharacter::HeavyAttack);
	PlayerInputComponent->BindAction(FName("Dodge"), IE_Pressed, this, &APlayerCharacter::Dodge);
	PlayerInputComponent->BindAction(FName("Dodge"), IE_Released, this, &APlayerCharacter::StopDodge);

	//Special Ability
	PlayerInputComponent->BindAction(FName("SpecialAbilityUp"), IE_Pressed, this, &APlayerCharacter::SetTopAbility);
	PlayerInputComponent->BindAction(FName("SpecialAbilityDown"), IE_Pressed, this, &APlayerCharacter::SetBottomAbility);
	PlayerInputComponent->BindAction(FName("SpecialAbilityLeft"), IE_Pressed, this, &APlayerCharacter::SetLeftAbility);
	PlayerInputComponent->BindAction(FName("SpecialAbilityRight"), IE_Pressed, this, &APlayerCharacter::SetRightAbility);
  
	PlayerInputComponent->BindAxis(FName("Turn"), this, &APlayerCharacter::Turn);
	PlayerInputComponent->BindAxis(FName("LookUp"), this, &APlayerCharacter::LookUp);	
	PlayerInputComponent->BindAction(FName("LightAttack"), IE_Released, this, &APlayerCharacter::Release);
	PlayerInputComponent->BindAction(FName("LockOnTarget"), IE_Pressed, this, &APlayerCharacter::CameraLockOnTarget);

	

}

void APlayerCharacter::OnEnemyHit(float Damage)
{
	if (!SpecialAbilityBar) return;

	for (USpecialAbility* Ability : SpecialAbilityBar->GetAbilityPanel())
	{
		if (Ability )
		{
			// Print the ability name (assuming it's called AbilityName and is an FString or FName)
			UE_LOG(LogTemp, Warning, TEXT("Ability Widget Name: %s"), *Ability->GetName());

			// Update mana
			Ability->UpdateMana(Damage);
		}
	}

}


void APlayerCharacter::EndReact()
{
	Super::EndReact();
	CharacterState = ECharacterState::ECS_Idle;

	if (bLightAttackInputBuffered)
	{
		bLightAttackInputBuffered = false;
	}

	if (bHeavyAttackInputBuffered)
	{
		bHeavyAttackInputBuffered = false;
	}

}

void APlayerCharacter::MoveX(float AxisValue)
{
	
	if (!CanMove()) { return; }
	if (GetController() && AxisValue != 0)
	{
	    if(CharacterState == ECharacterState::ECS_LightAttack)
		{
			SetMaxWalkSpeed(AttackWalkSpeed);
			bUseControllerRotationYaw = false;
			GetCharacterMovement()->bOrientRotationToMovement = false; // Important: Turn off auto-rotation
			AddMovementInput(GetActorForwardVector(), AxisValue);			
			FRotator TargetRotation = Controller->GetControlRotation();
			SetActorRotation(FRotator(0, TargetRotation.Yaw, 0));
			
		}
		else
		{
			


			if (CharacterState == ECharacterState::ECS_Sprint) { SetMaxWalkSpeed(SprintingSpeed); }
			else { SetMaxWalkSpeed(WalkingSpeed); }
			const FRotator ControllerAngle = GetControlRotation();
			const FRotator YawRotation(0, ControllerAngle.Yaw, 0);
			const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
			AddMovementInput(Direction, AxisValue);
			GetCharacterMovement()->bOrientRotationToMovement = true;

		}
	}

}

void APlayerCharacter::MoveY(float AxisValue)
{
	if (!CanMove()) { return; }
	if (GetController() && AxisValue != 0)
	{
		if (CharacterState == ECharacterState::ECS_LightAttack)
		{
			SetMaxWalkSpeed(AttackWalkSpeed);
			bUseControllerRotationYaw = false;
			GetCharacterMovement()->bOrientRotationToMovement = false; 
			AddMovementInput(GetActorRightVector(), AxisValue);
			 
			
			
			
		}
		else
		{
			

			if (CharacterState == ECharacterState::ECS_Sprint){ SetMaxWalkSpeed(SprintingSpeed); }
			else { SetMaxWalkSpeed(WalkingSpeed); }			
			const FRotator ControllerAngle = GetControlRotation();
			const FRotator YawRotation(0, ControllerAngle.Yaw, 0);
			FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
			AddMovementInput(Direction, AxisValue);				
			GetCharacterMovement()->bOrientRotationToMovement = true;
		}
	}

	
}
void APlayerCharacter::Turn(float AxisValue)
{
	if (!bLockedOnTarget)
	{
		AddControllerYawInput(AxisValue);
	}
	else if (CurrentCombatTarget)
	{
		// Lock-on camera behavior	
				
		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(Camera->GetComponentLocation(), CurrentCombatTarget->GetActorLocation());
		LookAtRotation.Pitch = 0.0f;
		LookAtRotation.Roll = 0.0f;
		float speed = 10.0f;
		FRotator SpringArmRotation = FMath::RInterpTo(SpringArm->GetComponentRotation(), LookAtRotation, GetWorld()->GetDeltaSeconds(), speed);
		FRotator ControllerRotation = FMath::RInterpTo(GetControlRotation(), LookAtRotation, GetWorld()->GetDeltaSeconds(), speed);
		SpringArm->SetWorldRotation(SpringArmRotation);
		GetController()->SetControlRotation(ControllerRotation);
	}
}


void APlayerCharacter::LookUp(float AxisValue)
{
	AddControllerPitchInput(AxisValue);
}

void APlayerCharacter::Jump()
{
	if (!CanJump()) { return; }
	Super::Jump();
	CharacterState = ECharacterState::ECS_Jump;
}

void APlayerCharacter::StopJumping()
{
	if (bReactingToHit) { return;}
	if (CharacterState == ECharacterState::ECS_Jump)
	{
		CharacterState = ECharacterState::ECS_Walk;
	}
	Super::StopJumping();
}



void APlayerCharacter::Dodge()
{ 
	if (!CanDodge()) { return; }
	bLightAttackInputBuffered = false;
	FVector InputVector = GetLastMovementInputVector();
	if (!InputVector.IsNearlyZero())
	{
		InputVector.Normalize();
		FRotator DesiredRotation = InputVector.Rotation();
		SetActorRotation(DesiredRotation);
		PlayMontage(DodgeMontage);		
	    CharacterState = ECharacterState::ECS_Dodge;

		if (CharacterState == ECharacterState::ECS_LightAttack)
		{
			bLightAttackInputBuffered = false;
		}
	}
	
}

void APlayerCharacter::StopDodge()
{
	

	if (bReactingToHit) { return; }	
	if (CharacterState == ECharacterState::ECS_Dodge)
	{
		CharacterState = ECharacterState::ECS_Walk;
	}
}




void APlayerCharacter::StartSprint()
{
	if (bReactingToHit || !HaveEnoughStamina(StaminaConsumptionOnSprint)) { return; }
	CharacterState = ECharacterState::ECS_Sprint;	
}

void APlayerCharacter::StopSprint()
{
	if (bReactingToHit) { return; }
	if (CharacterState == ECharacterState::ECS_Sprint)
	{
		CharacterState = ECharacterState::ECS_Walk;
	}
}

void APlayerCharacter::SetMaxWalkSpeed(float Speed)
{
	GetCharacterMovement()->MaxWalkSpeed = Speed;
}

void APlayerCharacter::CameraLockOnTarget()
{
	if (!bLockedOnTarget)
	{
	
		bLockedOnTarget = true;
	}
	else 
	{
		bLockedOnTarget = false;

	}
	
}

bool APlayerCharacter::CanAttack()
{

	return CharacterState > ECharacterState::ECS_Dodge;
}

bool APlayerCharacter::CanDodge()
{

	return((!bReactingToHit) && HaveEnoughStamina(StaminaConsumptionOnJump) && CharacterState != ECharacterState::ECS_HeavyAttack);
}

bool APlayerCharacter::CanMove()
{
	
	return ((!bReactingToHit) && CharacterState != ECharacterState::ECS_HeavyAttack);
}

bool APlayerCharacter::CanJump()
{
	return ((!bReactingToHit) && HaveEnoughStamina(StaminaConsumptionOnJump) && CharacterState != ECharacterState::ECS_HeavyAttack);
}

void APlayerCharacter::Heal()
{
	
}





void APlayerCharacter::Release()
{
	//UE_LOG(LogTemp, Warning, TEXT("release"));
	//UE_LOG(LogTemp, Warning, TEXT("bool value %d"), bLightAttackInputBuffered);
}

void APlayerCharacter::LightAttack()
{	
	if (bReactingToHit) { return; }
	if (bLightAttackInputBuffered) { return; }
	bLightAttackInputBuffered = true;
	if (true)
	{
		FaceTarget();
		UAnimInstance* myaniminstance = GetMesh()->GetAnimInstance();
		if (myaniminstance->Montage_IsPlaying(LightAttackMontage))
		{
			bCanJumpToNextSection = true;
		}
		else
		{
			CharacterState = ECharacterState::ECS_LightAttack;
			PlayMontage(LightAttackMontage);			
			bCanJumpToNextSection = false;
		}
	}	
}

void APlayerCharacter::HeavyAttack()
{
	if (bReactingToHit || bHeavyAttackInputBuffered) { return; }
	
	if (true)
	{
		
		FName SectionName;
		USpecialAbility* AbilityUI = nullptr;
		if (GetCharacterMovement()->IsFalling())
		{
			switch (SpecialAbilities->GetSelectedAbility().GetAbilityType())
			{	
			case ESpecialAbility::ESA_SkyFall:
				SectionName = "SkyFall";
				AbilityUI = SpecialAbilityBar->SkyFall;
				break;
			default:
				break;			
			}		
			
		}
		else
		{
			switch (SpecialAbilities->GetSelectedAbility().GetAbilityType())
			{			
			case ESpecialAbility::ESA_GroundKick:
				SectionName = "GroundKick";
				AbilityUI = SpecialAbilityBar->GroundKick;
				break;
			case ESpecialAbility::ESA_FallingStars:
				SectionName = "FallingStars";
				AbilityUI = SpecialAbilityBar->FallingStars;
				break;
			case ESpecialAbility::ESA_PowerBlast:
				SectionName = "PowerBlast";
				AbilityUI = SpecialAbilityBar->PowerBlast;
				break;
			default:
				break;
			}
			
		}
		//PowerBlast
		//FallingStars
		//GroundKick
		if (SpecialAbilities->GetSelectedAbility().GetAbilityType() != ESpecialAbility::ESA_None && AbilityUI &&  AbilityUI->HaveEnoughMana())
		{
			FaceTarget();
			PlayMontageSection(HeavyAttackMontage, SectionName);
			bHeavyAttackInputBuffered = true;
			CharacterState = ECharacterState::ECS_HeavyAttack;
			AbilityUI->ConsumeMana();

		}
		else
		{
			bHeavyAttackInputBuffered = false;
			CharacterState = ECharacterState::ECS_Idle;
		}
		
		
	}

}




//Not using this 
void APlayerCharacter::PLayNextSectionInMontage(UAnimMontage* animmontage,FString SectionPrefix, int32 SectionIndex)
{
	if (animmontage)
	{
		UAnimInstance* myaniminstance =  GetMesh()->GetAnimInstance();
		if (myaniminstance)
		{
			FName CurrentSectionName = FName(SectionPrefix + FString::FromInt(SectionIndex-1));
			
			FName NextSectionName = FName(SectionPrefix + FString::FromInt(SectionIndex));			
			myaniminstance->Montage_SetNextSection(CurrentSectionName, NextSectionName, animmontage);
			
		}
		 
	}
}



void APlayerCharacter::ConsumeStamina(float StaminaConsumed)
{
	Attributes->SetStamina(StaminaConsumed);
	if (CharacterHealthBar)
	{
	  CharacterHealthBar->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	}

}

bool APlayerCharacter::HaveEnoughStamina(float RequiredStamina)
{
	return Attributes->GetStamina() > RequiredStamina;
}

FHitResult APlayerCharacter::TraceFromCameraCenter()
{

	FHitResult HitResult;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PlayerController) return HitResult;

	// Get screen center
	int32 ViewportSizeX, ViewportSizeY;
	PlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);
	float ScreenX = ViewportSizeX / 2.0f;
	float ScreenY = ViewportSizeY / 2.0f;

	// Deproject to world
	FVector WorldLocation;
	FVector WorldDirection;
	if (PlayerController->DeprojectScreenPositionToWorld(ScreenX, ScreenY, WorldLocation, WorldDirection))
	{
		FVector TraceStart = WorldLocation;
		FVector TraceEnd = TraceStart + (WorldDirection * 10000.0f);

		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		GetWorld()->LineTraceSingleByChannel(
			HitResult,
			TraceStart,
			TraceEnd,
			ECC_Pawn,
			Params
		);
	}

	return HitResult;
	
}

void APlayerCharacter::AttackEnd()
{	
	CharacterState = ECharacterState::ECS_Idle;
	bHeavyAttackInputBuffered = false;
	
}

void APlayerCharacter::EndCombo()
{ 
	CharacterState = ECharacterState::ECS_Idle;
	bLightAttackInputBuffered = false;
    //UE_LOG(LogTemp, Warning, TEXT("Endcombo"));

}

void APlayerCharacter::ShoorProjectiles(TSubclassOf<AProjectile> Projectile )
{
	FHitResult ImpactPoint = TraceFromCameraCenter();

	// Calculate spawn location manually (same as inside SpawnProjectile)
	
	FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * ProjectileOffset;
	AProjectile* SpawnedProjectile = SpawnProjectile(Projectile, SpawnLocation);
	
	FVector FireDirection;
	if (SpawnedProjectile)
	{
		//
		if (ImpactPoint.bBlockingHit)//&& ImpactPoint.GetActor() == CurrentCombatTarget)
		{
			//debug damage path
			//DrawDebugLine(GetWorld(), SpawnedProjectile->GetActorLocation(), ImpactPoint.ImpactPoint, FColor::Green, false, 2.0f, 0, 1.0f);
			FireDirection = (ImpactPoint.ImpactPoint - SpawnedProjectile->GetActorLocation()).GetSafeNormal();
		}
		else if (ImpactPoint.bBlockingHit)
		{
			//FireDirection = (ImpactPoint.ImpactPoint - SpawnLocation).GetSafeNormal();
			//SpawnedProjectile->DisableCollision();
		}
		else
		{
			FireDirection = this->GetActorForwardVector().GetSafeNormal();
			//SpawnedProjectile->DisableCollision();

		}

		if (!bLockedOnTarget)
		{
			FireDirection = GetActorForwardVector().GetSafeNormal();

		}
		else
		{
			FireDirection = (CurrentCombatTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		}



		SpawnedProjectile->SetOwner(this);
	

		SpawnedProjectile->CombatTarget = CurrentCombatTarget;
		SpawnedProjectile->Move(FireDirection, CurrentCombatTarget, this);
	}

}

void APlayerCharacter::EnableJumpToNextSection()
{
	
	bLightAttackInputBuffered = false;

}

void APlayerCharacter::DisableJumpToNextSection()
{
	if (!bLightAttackInputBuffered)
	{
		UAnimInstance* myaniminstance = GetMesh()->GetAnimInstance();
		myaniminstance->Montage_Stop(0.25f, LightAttackMontage);
		CharacterState = ECharacterState::ECS_Idle;

	}
}






void APlayerCharacter::BeginPlay()
{ 
	Super::BeginPlay();


	UWorld* World = GetWorld();
	if (World)
	{
		CurrentCombatTarget = UGameplayStatics::GetActorOfClass(World, AEnemy::StaticClass());		

		if (SpecialAbilityBar)
		{
			SpecialAbilityBar = CreateWidget<USpecialAbilityBar>(World, SpecialAbitlityClass);
			SpecialAbilityBar->AddToViewport();

		}


	}

	BaseBoneHitDamage = 5.0f;	


	//Note:Do Not Change the Sequence
	SetBoneDamageMapping("Hips", 1 * BaseBoneHitDamage);
	

	
}

void APlayerCharacter::SetTopAbility()
{
	SpecialAbilities->SelectAbility(SpecialAbilities->GetSpecialAbility(0));
	SpecialAbilityBar->SkyFall->SelectAbility();
	SpecialAbilityBar->GroundKick->DeselectAbility();
	SpecialAbilityBar->PowerBlast->DeselectAbility();
	SpecialAbilityBar->FallingStars->DeselectAbility();
	//SpecialAbility = ESpecialAbility::ESA_SkyFall;
}

void APlayerCharacter::SetBottomAbility()
{
	SpecialAbilities->SelectAbility(SpecialAbilities->GetSpecialAbility(1));
	SpecialAbilityBar->SkyFall->DeselectAbility();
	SpecialAbilityBar->GroundKick->SelectAbility();
	SpecialAbilityBar->PowerBlast->DeselectAbility();
	SpecialAbilityBar->FallingStars->DeselectAbility();
	//SpecialAbility = ESpecialAbility::ESA_GroundKick;
}

void APlayerCharacter::SetLeftAbility()
{
	SpecialAbilities->SelectAbility(SpecialAbilities->GetSpecialAbility(2));
	SpecialAbilityBar->SkyFall->DeselectAbility();
	SpecialAbilityBar->GroundKick->DeselectAbility();
	SpecialAbilityBar->PowerBlast->DeselectAbility();
	SpecialAbilityBar->FallingStars->SelectAbility();
	//SpecialAbility = ESpecialAbility::ESA_FallingStars;
}

void APlayerCharacter::SetRightAbility()
{
	SpecialAbilities->SelectAbility(SpecialAbilities->GetSpecialAbility(3));
	SpecialAbilityBar->SkyFall->DeselectAbility();
	SpecialAbilityBar->GroundKick->DeselectAbility();
	SpecialAbilityBar->PowerBlast->SelectAbility();
	SpecialAbilityBar->FallingStars->DeselectAbility();
	//SpecialAbility = ESpecialAbility::ESA_PowerBlast;
}


