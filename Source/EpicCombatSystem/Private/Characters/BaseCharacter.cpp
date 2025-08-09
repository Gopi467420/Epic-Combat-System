// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Actors/Projectile.h"
#include "Blueprint/UserWidget.h"
#include "AttributeComponent.h"
#include "Widgets/HealthBar.h"
#include "Kismet/KismetMathLibrary.h"



// Sets default values
ABaseCharacter::ABaseCharacter()
{
	
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	//bUseControllerRotationYaw = true;

	Attributes = CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));
	
	ProjectileSpawnLocation = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileLocation"));
	ProjectileSpawnLocation->SetupAttachment(GetRootComponent());
	ProjectileSpawnLocation->SetCollisionEnabled(ECollisionEnabled::NoCollision);


	
}



void ABaseCharacter::GetHit_Implementation(FName BoneName, float Damage, AActor* DamageCasuser)
{

	if (Attributes->GetHealthPercent() <= 0.1f) { PlayMontage(Deadmontage); }
	
	DealDamage(GetDamageFromBone(BoneName) + Damage);
	//UE_LOG(LogTemp, Warning, TEXT("HITT: %f"), GetDamageFromBone(BoneName));	
	if (Damage > DamageRequiredtoReact)
	{
		PlayDirectionalHitReaction(DamageCasuser);
	}
	



}






void ABaseCharacter::PlayMontage(UAnimMontage* MontagetoPlay)
{
	UAnimInstance* myaniminstance = GetMesh()->GetAnimInstance();
	if (myaniminstance)
	{
		myaniminstance->Montage_Play(MontagetoPlay);
	}
}

void ABaseCharacter::SetBoneDamageMapping(FName BoneNameToStart, float Damage)
{
	int32 StartingBone = GetMesh()->GetBoneIndex(BoneNameToStart);
	int32 NumofBones = GetMesh()->GetNumBones();
	//For each bone add base Damage
	for (int i = StartingBone; i < NumofBones; i++)
	{
		HitBoneDamage.Add(GetMesh()->GetBoneName(i), Damage);
	}
}

void ABaseCharacter::DealDamage(float DamageAmount)
{
	Attributes->TakeDamage(DamageAmount);
	if (CharacterHealthBar) { CharacterHealthBar->SetHealthBarPercent(Attributes->GetHealthPercent()); }
	

}

float ABaseCharacter::GetDamageFromBone(FName BoneName)
{
	if (HitBoneDamage.Find(BoneName))
	{
		float* Damage = HitBoneDamage.Find(BoneName);
		return *Damage;
	}
	
	return 0;
}



void ABaseCharacter::SetCombatTarget(AActor* TargetActor)
{
	CurrentCombatTarget = TargetActor;
}

FVector ABaseCharacter::GetTranslationWarpTarget()
{
	if (CurrentCombatTarget == nullptr) return FVector();

	FVector TargetLocation = CurrentCombatTarget->GetActorLocation();
	FVector CurrentActorLocation = GetActorLocation();

	FVector DirectionTowardTarget = (CurrentActorLocation - TargetLocation).GetSafeNormal();
	float Distance = FVector::Distance(CurrentActorLocation, TargetLocation);

	if (Distance > WarpTargetDistance)
	{
		DirectionTowardTarget *= WarpTargetDistance;
	}
	else
	{
		DirectionTowardTarget *= Distance;
	}

	//Add the distance to move to the current location
	return TargetLocation + DirectionTowardTarget;
}

FVector ABaseCharacter::GetRotationWarpTarget()
{
	if (CurrentCombatTarget)
	{
		return CurrentCombatTarget->GetActorLocation();
	}
	return FVector();
}

void ABaseCharacter::ShootProjectiles(TSubclassOf<AProjectile> Projectile)
{
	FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 500;
	AProjectile* SpawnedProjectile = SpawnProjectile(Projectile, SpawnLocation);
	
	FVector FireDirection = CurrentCombatTarget->GetActorLocation() - GetActorLocation();
	//if (!bLockedOnTarget) { FireDirection = DefaultFireDirection; }
	//else { FireDirection = CurrentCombatTarget->GetActorLocation() - GetActorLocation(); }

	
	 
	if (SpawnedProjectile)
	{
		SpawnedProjectile->SetOwner(this);
		SpawnedProjectile->Move(FireDirection.GetSafeNormal(), CurrentCombatTarget, this);
	}

}

AProjectile* ABaseCharacter::SpawnProjectile(TSubclassOf<AProjectile> Projectile,FVector SpawnLocation)
{
	UWorld* World = GetWorld();
	if (World)
	{		
		FTransform SpawnTransform = GetActorTransform();	       
		SpawnTransform.SetLocation(SpawnLocation);
		AProjectile* SpawnedProjectile = World->SpawnActor<AProjectile>(Projectile, SpawnTransform);
		
		return SpawnedProjectile;
	}
	return nullptr;
	
}
                                                                                                                                                                
void ABaseCharacter::PlayDirectionalHitReaction(AActor* HitActor)
{
	
	if (bReactingToHit) { return; }

	bReactingToHit = true;
	const FVector Forward = GetActorForwardVector();

	FVector ImpactPoint = HitActor->GetActorLocation();

	// Lower Impact Point to the Enemy's Actor Location Z
	const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, GetActorLocation().Z);
	const FVector ToHit = (ImpactLowered - GetActorLocation()).GetSafeNormal();

	const double CosTheta = FVector::DotProduct(Forward, ToHit);
	// Take the inverse cosine (arc-cosine) of cos(theta) to get theta
	double Theta = FMath::Acos(CosTheta);
	// convert from radians to degrees
	Theta = FMath::RadiansToDegrees(Theta);

	


	// if CrossProduct points down, Theta should be negative
	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.f;
	}

	FName Section("FromBack");

	if (Theta >= -45.f && Theta < 45.f)
	{
		Section = FName("FromFront");
	}
	else if (Theta >= -135.f && Theta < -45.f)
	{
		Section = FName("FromLeft");
	}
	else if (Theta >= 45.f && Theta < 135.f)
	{
		Section = FName("FromRight");
	}

	PlayMontageSection(HitReactMontage, Section);
	

}

void ABaseCharacter::EndReact()
{	
	bReactingToHit = false;
}

void ABaseCharacter::PlayMontageSection(UAnimMontage* Montage, FName SectionName)
{

	UAnimInstance* myaniminstance = GetMesh()->GetAnimInstance();
	if (myaniminstance && Montage)
	{
		myaniminstance->Montage_Play(Montage);
		myaniminstance->Montage_JumpToSection(SectionName);
	}

}

FVector ABaseCharacter::GetBoneTransform(FName BoneName)
{
	return GetMesh()->GetBoneLocation(BoneName);
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
   
	Attributes->SetHealth();

	UWorld* World = GetWorld();
	if (World)
	{
		
		CharacterHealthBar = CreateWidget<UHealthBar>(World, HealthBarClass);
		CharacterHealthBar->AddToViewport();
		
	}

}

void ABaseCharacter::FaceTarget()
{
	
	FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);
	SetActorRotation(YawRotation);

}








