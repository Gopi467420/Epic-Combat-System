// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Enemy.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/SphereComponent.h"
#include "Characters/PlayerCharacter.h"
#include "Kismet/KismetMathLibrary.h"
#include "Widgets/HealthBar.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Blueprint/UserWidget.h"





AEnemy::AEnemy()
{
	//PawnSensingComponent = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSesingComponent"));
	//PawnSensingComponent->SightRadius = 4000.f;
	//PawnSensingComponent->SetPeripheralVisionAngle(45.f);

	//ForOverlaphit
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GetMesh()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECollisionResponse::ECR_Ignore);
	
	WalkingSpeed = 500.0f;

}
 
void AEnemy::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime);
	
	
	//UE_LOG(LogTemp, Warning, TEXT("here: %d"), AttackTimer);
	//float Distance = (CurrentCombatTarget->GetActorLocation() - GetActorLocation()).Size();
	//UE_LOG(LogTemp, Warning, TEXT("DISTANCE: %f"), Distance);


	

	

	if (EnemyState > EEnemyState::EES_Patrol)
	{
		CheckCombatTarget();
	}
	else
	{
		//if (EnemyState == EEnemyState::EES_None) { return; }
				
		if (CanAttack()) { EnemyState = EEnemyState::EES_Attack; }
		
		CheckPatrolTarget();

		if (interrotation)
		{
			FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), CurrentCombatTarget->GetActorLocation());
			LookAtRotation.Roll = 0;
			LookAtRotation.Pitch = 0;
			float InterpSpeed = 10; // Adjust this value for smoother/faster turning

			


			FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), LookAtRotation, DeltaTime, InterpSpeed);

			SetActorRotation(NewRotation);

			// Stop interpolating when close enough
			if (GetActorRotation().Equals(LookAtRotation, 1.0f))
			{
				UE_LOG(LogTemp, Warning, TEXT("facinge"));
				interrotation = false;
			}
		}


		


	}

	if (EnemyState == EEnemyState::EES_Patrol  && !interrotation && CurrentCombatTarget)
	{
		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), CurrentCombatTarget->GetActorLocation());
		LookAtRotation.Roll = 0;
		LookAtRotation.Pitch = 0;
		SetActorRotation(LookAtRotation);
	}


	




	
}



void AEnemy::GetHit_Implementation(FName BoneName, float Damage, AActor* DamageCauser)
{
	Super::GetHit_Implementation(BoneName, Damage, DamageCauser);

	
	if (DamageCauser->ActorHasTag("LightAttack"))
	{
		APlayerCharacter* Player = Cast<APlayerCharacter>(CurrentCombatTarget);
	    Player->OnEnemyHit(Damage);
	}
	
	
	
}


void AEnemy::CheckCombatTarget()
{
	if (EnemyActionState == EEnemyActionState::EEAS_Engaged) return;

	int Selection = FMath::RandRange(0, 1);

	if (Selection == 0)
	{
		SelectAttackMontageToPlay(LightAttacks);
	}
	else
	{
		SelectAttackMontageToPlay(HeavyAttacks);
	}
	
	EnemyActionState = EEnemyActionState::EEAS_Engaged;
	
	
}

void AEnemy::Lightattack()
{
	PlayMontage(LightAttackMontage);
}

void AEnemy::CheckPatrolTarget()
{
	if (InTargetRange(CurrentPatrolTarget, PatrolRadius))
	{
		UE_LOG(LogTemp, Warning, TEXT("patrolling start"));
		CurrentPatrolTarget = SelectPatrolTargets();
		//const float WaitTime = FMath::RandRange(0,1);
		//GetWorldTimerManager().SetTimer(PatrolTimer, this, &AEnemy::PatrolTimerFinished, WaitTime);
		EnemyState = EEnemyState::EES_Attack;
		
	}
}


void AEnemy::BeginPlay()
{

	Super::BeginPlay();
	EnemyController = Cast<AAIController>(GetController());
	//CurrentPatrolTarget = SelectPatrolTargets();
	//MoveToTarget(CurrentPatrolTarget);
	//PawnSensingComponent->OnSeePawn.AddDynamic(this, &AEnemy::OnPawnSeen);
	

	 BaseBoneHitDamage = 5.0f;
	
	//PlayMontage(LandMontage);


	Tags.Add("Enemy");


	//Note:Do Not Change the Sequence
	SetBoneDamageMapping("Hips", 2 * BaseBoneHitDamage);
	SetBoneDamageMapping("Spine2", 5 * BaseBoneHitDamage);
	SetBoneDamageMapping("LeftShoulder", 3 * BaseBoneHitDamage);
	SetBoneDamageMapping("LeftUpLeg", 1 * BaseBoneHitDamage);

	//Debug for printing bone damage values
	//for (auto& Elem : HitBoneDamage) { UE_LOG(LogTemp, Warning, TEXT("Bone: %s - Damage: %f"), *Elem.Key.ToString(), Elem.Value); }

	UWorld* World = GetWorld();

	if (World)
	{
		CurrentCombatTarget = UGameplayStatics::GetActorOfClass(World, APlayerCharacter::StaticClass());
		//Attack();

		
		
		
	}

	//PlayMontage(LandMontage);

	SetActorLocation(EnemyLandActor->GetActorLocation());
	PlayMontage(LandMontage);
	//const float WaitTime = FMath::RandRange(1, 2);
	//GetWorldTimerManager().SetTimer(PatrolTimer, this, &AEnemy::PatrolTimerFinished, WaitTime);
}

	



void AEnemy::EndReact()
{
	Super::EndReact();
	Teleport();
	EnemyState = EEnemyState::EES_Attack;
	EnemyActionState = EEnemyActionState::EEAS_Free;
	//UE_LOG(LogTemp, Warning, TEXT("end react"));
}

void AEnemy::AttackEnd()
{
	
	interrotation = true;

	
	if (CanAttack()) { EnemyState = EEnemyState::EES_Attack; }
	else
	{
		EnemyState = EEnemyState::EES_Patrol;
		MoveToTarget(CurrentPatrolTarget);

	}
	
	
	EnemyActionState = EEnemyActionState::EEAS_Free;

	
}

void AEnemy::Teleport()
{
	EnemyState = EEnemyState::EES_None;
	FVector Location;
	CurrentPatrolTarget = SelectPatrolTargets();
	if(CurrentPatrolTarget) { Location = CurrentPatrolTarget->GetActorLocation(); }	
	SetActorLocation(Location);
}



AActor* AEnemy::SelectPatrolTargets()
{
	TArray<AActor*> NextTargets;
	for (AActor* actor : PatrolTargets){ if (actor != CurrentPatrolTarget)	
	{ NextTargets.AddUnique(actor); }}	
	if (NextTargets.Num() > 0)
	{
		const int32 Selection = FMath::RandRange(0, NextTargets.Num() -1);
		return NextTargets[Selection];
	}
	return nullptr;
} 
void AEnemy::MoveToTarget(AActor* Target)
{
	if (EnemyController == nullptr || Target == nullptr) return;
	//UE_LOG(LogTemp, Warning, TEXT("Move request"));
	FAIMoveRequest MoveRequest;	
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(50);	
	FPathFollowingRequestResult Result = EnemyController->MoveTo(MoveRequest);
	//UE_LOG(LogTemp, Warning, TEXT("Move Result: %d"), (int32)Result.Code);
	GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
	FRotator TargetRotation = EnemyController->GetControlRotation();
	//SetActorRotation(FRotator(0, TargetRotation.Yaw, 0));

	
	
	
}



bool AEnemy::InTargetRange(AActor* Target, float Range)
{
	if (Target == nullptr) return false;
	float Distance = FVector::Distance(Target->GetActorLocation(), GetActorLocation());
	return Distance <= Range;	
}

void AEnemy::PatrolTimerFinished()
{	
	EnemyState = EEnemyState::EES_Patrol;
	MoveToTarget(CurrentPatrolTarget);
}

void AEnemy::SelectAttackMontageToPlay(UAnimMontage* Animmontage)
{	
	
	UAnimInstance* myaniminstance = GetMesh()->GetAnimInstance();
	if (myaniminstance)
	{
		const int32 Selection = FMath::RandRange(0, 3);
		FName SectionName;

		switch (Selection)
		{
		  case 0:
			  SectionName = "Attack1";
			  break;
		  case 1:
			  SectionName = "Attack2";
			  break;
		  case 2:
			  SectionName = "Attack3";
			  break;
		  case 3:
			  SectionName = "Attack4";
			  break;

		}
		CurrentAttackMontage = Animmontage;
		myaniminstance->Montage_Play(Animmontage);
		myaniminstance->Montage_JumpToSection(SectionName);
		SelectionName = SectionName;
		
	}
	
}



bool AEnemy::CanAttack()
{
	return (InTargetRange(CurrentCombatTarget, AttackRadius) && !bReactingToHit);
}

void AEnemy::Attack()
{	
	EnemyController->StopMovement();
	PlayMontage(HeavyAttackMontage);

}



  