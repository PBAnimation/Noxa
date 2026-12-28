// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponInventory.generated.h"


class UWeaponObject;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class NOXA_API UWeaponInventory : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWeaponInventory();
	
	UPROPERTY(BlueprintReadOnly, Category = "Weapon Data")
	TObjectPtr<UWeaponObject> MainEquipedWeapon;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UWeaponObject* CreateWeapon(TSubclassOf<UWeaponObject> WeaponClass);
	
	UWeaponBaseUpgrade* CreateWeaponUpgrade(TSubclassOf<UWeaponBaseUpgrade> UpgradeClass);
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Data")
	bool AddUpgradeToEquippedWeapon(TSubclassOf<UWeaponBaseUpgrade> WeaponUpgradeClass);
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Data")
	bool AddWeapon(TSubclassOf<UWeaponObject> WeaponClass);
	
	
};
