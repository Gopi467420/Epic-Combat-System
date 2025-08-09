#pragma once

#include "CoreMinimal.h"  
#include "Enums.generated.h" 

UENUM(BlueprintType)
enum class ECharacterState : uint8
{
	ECS_Idle UMETA(DisplayName = "Idle"),
	ECS_Walk UMETA(DisplayName = "Walk"),
	ECS_Sprint UMETA(DisplayName = "Sprint"),
	ECS_Dodge UMETA(DisplayName = "Dodge"),
	ECS_Jump UMETA(DisplayName = "Jump"),	
	ECS_LightAttack UMETA(DisplayName = "LightAttack"),
	ECS_HeavyAttack UMETA(DisplayName = "HeavyAttack")
};

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	EES_None UMETA(DisplayName = "None"),
	EES_Idle UMETA(DisplayName = "Idle"),
	EES_Patrol UMETA(DisplayName = "Patrol"),
	EES_Engaged UMETA(DisplayName = "Engaged"),
	EES_Chase UMETA(DisplayName = "Chase"),
	EES_Attack UMETA(DisplayName = "Attack")
};

UENUM(BlueprintType)
enum class EEnemyActionState : uint8
{
	EEAS_Engaged UMETA(DisplayName = "Engaged"),
	EEAS_Free UMETA(DisplayName = "Free")
};

UENUM(BlueprintType)
enum class EAttackType : uint8
{
	EAT_None UMETA(DisplayName = "None"),
	EAT_Heavy UMETA(DisplayName = "Heavy")
	



};



UENUM(BlueprintType)
enum class ESpecialAbility :uint8
{
	ESA_None UMETA(DisplayName = "None"),
	ESA_SkyFall UMETA(DisplayName = "SkyFall"),
	ESA_GroundKick UMETA(DisplayName = "GroundKick"),
	ESA_FallingStars UMETA(DisplayName = "FallingStars"),
	ESA_PowerBlast UMETA(DisplayName = "PowerBlast")
};

USTRUCT(BlueprintType)
struct FSpecialAbilityData
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESpecialAbility AbilityType = ESpecialAbility::ESA_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FName SpecialAbilityName = "None";

	UPROPERTY(EditDefaultsOnly)
	bool CanUse = false;

public:
	ESpecialAbility GetAbilityType() { return AbilityType; }

};
