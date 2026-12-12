// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MeleeAttackAbility.generated.h"

class UMeleeAnimNotifyState;
/**
 * Custom Gameplay Ability class for melee attacks in the game.
 * This class provides functionality for performing melee attacks, including capsule tracing for hit detection.
 */
UCLASS()
class NOXA_API UMeleeAttackAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	
	FVector PeriousStartLocation;
	FVector PeriousEndLocation;
	
	FQuat PeriousRotation;
	
	// Perform trace using the tick task
	UPROPERTY(BlueprintReadWrite, Category = "Collision")
	bool bCanTrace = false;
	
	// Contains all data need for the capsule trace to detect hits during a melee attack
	UPROPERTY(BlueprintReadOnly, Category = "Collision")
	TObjectPtr<UMeleeAnimNotifyState> AnimState;
	
	// Contains the actors that have been hit during the current melee attack
	UPROPERTY(BlueprintReadOnly, Category = "Collision")
	TSet<TObjectPtr<AActor>> HitActorsPerSwing;
	
	// If ture collision detection can be perform
	UPROPERTY(BlueprintReadOnly, Category = "Collision")
	bool bCanSpawnTrace;
	
	// ----- Functions -----
	
	UFUNCTION(BlueprintCallable, Category = "Collision")
	bool CapsuleTraceMultiBySocket(
		UObject* WorldContextObject,
		UObject* AnimStateObject,
		const TArray<AActor*>& ActorsToIgnore,
		ECollisionChannel TraceChannel = ECC_Visibility,
		EDrawDebugTrace::Type DrawDebugType = EDrawDebugTrace::None,
		float DrawTime = 5.0f
		);
	

	UFUNCTION(BlueprintCallable, Category = "Collision")
	void FilterHitResults(const TArray<FHitResult> Hits, TArray<AActor*>& OutActors, TArray<FHitResult>& OutHitResults);
	
	// Clear the list of hit actors after one melee attck
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void ClearHitActors();
	
	//Set object in AnimState variable
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void SetAnimState(UObject* AnimStateObject);
	
	// Set variable CanSpawnTrace
	UFUNCTION(BlueprintCallable, Category = "Collision")
	void SetShouldSpawnTrace(bool bShouldSpawnTrace);
	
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

	void ApplyDamageToHitActors(const AActor* HitActor);
