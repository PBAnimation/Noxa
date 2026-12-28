// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Base/WeaponBaseUpgrade.h"
#include "Base/Interfaces/OnHitUpgradeInterface.h"
#include "OnHitUpgrade.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class NOXA_API UOnHitUpgrade : public UWeaponBaseUpgrade, public IOnHitUpgradeInterface
{
	GENERATED_BODY()
};
