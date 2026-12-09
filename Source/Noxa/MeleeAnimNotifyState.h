// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "MeleeAnimNotifyState.generated.h"

/**
 * 
 */
UCLASS(abstract)
class NOXA_API UMeleeAnimNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	
	///The name of the socket on weapon mesh form player char
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	FName StartSocketName = "MeleeAttackStart";
	
	///The name of the socket on weapon mesh form player char
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	FName EndSocketName = "MeleeAttackEnd";
	
	///Enable debug draw for the capsule trace
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	bool bDrawDebug = false;
	
	///The time for which the debug draw will be visible in the game world
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float DebugDrawTime = 0.1f;
	
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float Radius = 10.0f;
	
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float HalfHeight = 10.0f;
	
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float MaxSweepDistance = 25.0f
	
	;
	
	virtual void NotifyBegin(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, const FAnimNotifyEventReference& EventReference) override;
	
private:
	
	FVector StartSocketLocation;
	FVector EndSocketLocation;
	FQuat WeaponRotation;
	
	const bool GetSocketLocations(USkeletalMeshComponent* MeshComp, FVector& OutStartLocation, FVector& OutEndLocation) const;
	
};
