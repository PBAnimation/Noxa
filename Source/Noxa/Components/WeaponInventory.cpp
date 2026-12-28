// Fill out your copyright notice in the Description page of Project Settings.


#include "Noxa/AbilitySystem/Weapons/WeaponObject.h"
#include "WeaponInventory.h"


// Sets default values for this component's properties
UWeaponInventory::UWeaponInventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWeaponInventory::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UWeaponInventory::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

UWeaponObject* UWeaponInventory::CreateWeapon(TSubclassOf<UWeaponObject> WeaponClass)
{
	if (!WeaponClass)
	{
		//UE_LOG(LogTemp. Error. )
		return nullptr;
	}
	UWeaponObject* NewWeapon = NewObject<UWeaponObject>(GetOwner(), WeaponClass);

	return NewWeapon;
}

UWeaponBaseUpgrade* UWeaponInventory::CreateWeaponUpgrade(TSubclassOf<UWeaponBaseUpgrade> UpgradeClass)
{
	if (!UpgradeClass)
	{
		return nullptr;
	}

	UWeaponBaseUpgrade* NewUpgrade = NewObject<UWeaponBaseUpgrade>(GetOwner(), UpgradeClass);
	return NewUpgrade;
}

bool UWeaponInventory::AddUpgradeToEquippedWeapon(TSubclassOf<UWeaponBaseUpgrade> WeaponUpgradeClass)
{
	if (!WeaponUpgradeClass)
	{
		return false;
	}

	MainEquipedWeapon->Upgrades.Add(CreateWeaponUpgrade(WeaponUpgradeClass));
	return true;
}

bool UWeaponInventory::AddWeapon(TSubclassOf<UWeaponObject> WeaponClass)
{
	if (!WeaponClass)
	{
		return false;
	}
	UWeaponObject* NewWeapon = CreateWeapon(WeaponClass);

	MainEquipedWeapon = NewWeapon;
	return true;
}
