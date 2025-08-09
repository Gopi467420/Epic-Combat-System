// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/PlayerProjectile.h"
#include "Interface/HitInterface.h"
#include "Actors/EnemyProjectile.h"

void APlayerProjectile::OnColliderOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == GetOwner()) { return; }
	if (OtherActor->IsA(AEnemyProjectile::StaticClass()) && OtherActor->GetClass()->ImplementsInterface(UHitInterface::StaticClass()))
	{
		IHitInterface::Execute_GetHit(OtherActor, NAME_None, Damage, this);
	}
	else
	{
	   Super::OnColliderOverlap(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

	}


}
