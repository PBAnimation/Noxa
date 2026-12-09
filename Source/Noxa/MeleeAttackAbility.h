// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MeleeAttackAbility.generated.h"

/**
 * 
 */
UCLASS()
class NOXA_API UMeleeAttackAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	
	FVector PeriousStartLocation;
	FVector PeriousEndLocation;
	
	FQuat PeriousRotation;
	
	
	
	UFUNCTION(BlueprintCallable, Category = "Collision")
	bool CapsuleTraceMultiBySocket(
		UObject* WorldContextObject,
		const FVector& Start,
		const FVector& End,
		float Radius,
		float HalfHeight,
		const TArray<AActor*>& ActorsToIgnore,
		const FRotator& Rotation,
		TArray<FHitResult>& OutHits,
		ECollisionChannel TraceChannel = ECC_Visibility,
		bool bTraceComplex = false,
		EDrawDebugTrace::Type DrawDebugType = EDrawDebugTrace::None,
		float DrawTime = 5.0f
		);
	
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void SetupSockets(const FVector& StartLocation, const FVector& EndLocation, const FRotator& Rotation);
	
private:
	
	void DrawDebugCapsuleBySocket(
		UWorld* World,
		const FVector& Center,
		float HalfHeight,
		float Radius,
		const FQuat& Rotation,
		const FColor& Color,
		bool bPersistentLines,
		float LifeTime);
};
