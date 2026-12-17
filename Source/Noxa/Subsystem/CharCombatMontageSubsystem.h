// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "CharCombatMontageSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class NOXA_API UCharCombatMontageSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
	
public:
	
	//----- Capsule Collision -_ //
	
	UPROPERTY(BlueprintReadWrite, Category = "Collision")
	float Radius = 25.0f;
	
	UPROPERTY(BlueprintReadWrite, Category = "Collision")
	float HalfHeight = 100.0f;
	
	UPROPERTY(BlueprintReadWrite, Category = "Collision")
	FName StartSocketName = "Handle";
	
	UPROPERTY(BlueprintReadWrite, Category = "Collision")
	FName EndSocketName = "Tip";
	
	FVector PerviousStartLocation;
	FVector PerviousEndLocation;
	
	FQuat PerviousRotation;
	
	
	//----- Functions --//
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Collision")
	FVector GetTraceStartLocation();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Collision")
	FVector GetTraceEndLocation();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Collision")
	FRotator GetTraceRotation();
};

