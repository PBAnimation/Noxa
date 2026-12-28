// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponBaseUpgrade.h"

bool UWeaponBaseUpgrade::StatModifierValid()
{
	if (StatModifier.IsValid())
	{
		return true;
	}
	
	return false;
}

AActor* UWeaponBaseUpgrade::GetOwner()
{
	return GetOwner();
}

UWorld* UWeaponBaseUpgrade::GetWorld()
{
	return GetOwner()->GetWorld();
}

