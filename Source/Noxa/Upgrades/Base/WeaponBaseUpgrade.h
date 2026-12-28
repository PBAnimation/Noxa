// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StructUtils/InstancedStruct.h"
#include "UObject/Object.h"
#include "WeaponBaseUpgrade.generated.h"

/**
 * This is base class for weapon upgrades
 */
UCLASS(Abstract, HideDropdown)
class NOXA_API UWeaponBaseUpgrade : public UObject
{
	GENERATED_BODY()
public:
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FInstancedStruct StatModifier;
	
	//----- Functions --
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool StatModifierValid();
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	AActor* GetOwner();
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UWorld* GetWorld();
	

	
};
