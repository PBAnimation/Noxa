// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTaskTick.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTickDelegate, float, DeltaTime);

/**
 * This class represents a custom ability task that can be used within the Unreal Engine's Gameplay Ability System (GAS).
  It inherits from UAbilityTask and can be extended to implement specific functionality for ticking abilities.
 */
UCLASS()
class NOXA_API UAbilityTaskTick : public UAbilityTask
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintAssignable, Category = "Ability|Task")
	FOnTickDelegate OnTick;
	
	UAbilityTaskTick(const FObjectInitializer& ObjectInitializer);
	
	UFUNCTION(BlueprintCallable,
		Category = "Ability|Tasks",
		meta = (
			HidePin = "OwningAbility",
			DefaultToSelf = "OwningAbility",
			BlueprintInternalUseOnly = "TRUE"
		)
	)
	static UAbilityTaskTick* TickTask(UGameplayAbility* OwningAbility);
	

	
	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
private:
	
};
