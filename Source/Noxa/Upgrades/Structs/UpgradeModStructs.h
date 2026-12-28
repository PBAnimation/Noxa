#pragma once

#include "CoreMinimal.h"
#include "UpgradeModStructs.generated.h"

/*
 * This is collection of struct that are ues for creating modifiers upgrades (only stats)
 */

//Base structure only for inheritence. Have base data that all struct have
USTRUCT(BlueprintType)
struct FUpgradeWeaponBaseMod
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Base Stats")
	FName UpgradeName;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Base Stats")
	FText UpgradeText;
};

USTRUCT(BlueprintType)
struct FWeaponUpgradeDamageMod : public FUpgradeWeaponBaseMod
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Damage Stats")
	float Damage;
};

USTRUCT(BlueprintType)
struct FWeaponUpgradeCritMod : public FUpgradeWeaponBaseMod
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Base Stats")
	float CritDamage;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Base Stats")
	float CritChance;
};
