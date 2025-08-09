// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Projectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "Interface/HitInterface.h"
#include "Kismet/KismetSystemLibrary.h"

AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
	
	//ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));		
	//ProjectileMovement->UpdatedComponent = StaticMesh;
	//ProjectileMovement->InitialSpeed = 0;
	//ProjectileMovement->MaxSpeed = 0;
	//ProjectileMovement->bRotationFollowsVelocity = true;
	//ProjectileMovement->bShouldBounce = false;
	//ProjectileMovement->ProjectileGravityScale = 0.0f; 
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	Collider->OnComponentBeginOverlap.AddDynamic(this, &AProjectile::OnColliderOverlap);
	//Collider->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);
	
}




void AProjectile::Explode(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{

	
	if (FractureActorClass)
	{
		FTransform SpawnTransform = GetActorTransform();
		AActor* FractureObject = GetWorld()->SpawnActor<AGeometryCollectionActor>(FractureActorClass, SpawnTransform);
		
	}

	SetLifeSpan(.1);
}

void AProjectile::OnColliderOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
	
	
	IHitInterface* IHitInterfaceObject = Cast<IHitInterface>(OtherActor);
	

	if (IHitInterfaceObject )
	{
		if (OtherActor == GetOwner()) { return; }
		
		FVector Start = GetActorLocation();
		FVector End = (GetActorForwardVector() * 10) + Start;
		FHitResult HitResults;
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(GetOwner());
		UKismetSystemLibrary::SphereTraceSingle(this, Start, End, 10.0f, ETraceTypeQuery::TraceTypeQuery1, false, ActorsToIgnore, EDrawDebugTrace::None, HitResults, true, FLinearColor::Red, FLinearColor::Green, 5.0f);


		IHitInterfaceObject->Execute_GetHit(OtherActor, HitResults.BoneName, Damage, this);

		Destroy();

	}
	
	
}



void AProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	

	IHitInterface* IHitInterfaceObject = Cast<IHitInterface>(OtherActor);
	if (IHitInterfaceObject)
	{
		FName HitBoneName = Hit.BoneName;
		//UE_LOG(LogTemp, Warning, TEXT("Hit Bone: %s"), *HitBoneName.ToString());

		IHitInterfaceObject->Execute_GetHit(OtherActor, HitBoneName, 1.0f, this);
	}

	

	
}

void AProjectile::EnableCollision()
{
	Collider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void AProjectile::DisableCollision()
{
	Collider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

