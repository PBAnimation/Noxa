// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NetworkReplayStreaming.h"
#include "Noxa/Upgrades/Base/WeaponBaseUpgrade.h"
#include "UObject/Object.h"
#include "WeaponObject.generated.h"

class UGameplayEffect;
/**
 * This is master class for weapon contains custom logic 
 */
UCLASS(Blueprinttype, Blueprintable)
class NOXA_API UWeaponObject : public UObject
{
	GENERATED_BODY()

	UWeaponObject();

public:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Weapon Data")
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Weapon Description")
	FName WeaponName;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Weapon Description")
	FText WeaponDescription;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Description")
	UTexture2D* WeaponIcon;

	UPROPERTY(BlueprintReadOnly, Category="Weapon Data")
	TArray<TObjectPtr<UWeaponBaseUpgrade>> Upgrades;
	
	

	//Temp
	AActor* OwningPlayer;
	//-----Functions--//


};
