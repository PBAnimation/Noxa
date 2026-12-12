// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityTaskTick.h"


UAbilityTaskTick::UAbilityTaskTick(const FObjectInitializer& ObjectInitializer)
{
	bTickingTask = true;
}

UAbilityTaskTick* UAbilityTaskTick::TickTask(UGameplayAbility* OwningAbility)
{
	UAbilityTaskTick* MyObj = NewAbilityTask<UAbilityTaskTick>(OwningAbility);
	return MyObj;
}

void UAbilityTaskTick::Activate()
{
	Super::Activate();
}

void UAbilityTaskTick::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);
	
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnTick.Broadcast(DeltaTime);
	}
}

void UAbilityTaskTick::OnDestroy(bool bInOwnerFinished)
{
	bTickingTask = false;
	
	Super::OnDestroy(bInOwnerFinished);
}
