// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseUpgrade.h"
#include "WeaponBaseUpgrade.h"
#include "Interfaces/OnAttackUpgradeInterface.h"
#include "OnAttackUpgrade.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, Blueprintable)
class NOXA_API UOnAttackUpgrade : public UWeaponBaseUpgrade, public IOnAttackUpgradeInterface
{
	GENERATED_BODY()
};
