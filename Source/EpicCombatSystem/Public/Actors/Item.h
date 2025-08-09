// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

class UStaticMeshComponent;
class UCapsuleComponent;


UCLASS()
class EPICCOMBATSYSTEM_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	

	AItem();
	virtual void Tick(float DeltaTime) override;

     UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	 UStaticMeshComponent* StaticMesh;

	 UPROPERTY(BlueprintReadWrite,VisibleAnywhere)
	 UCapsuleComponent* Collider;
protected:
	

     

private:



	 
	

};
