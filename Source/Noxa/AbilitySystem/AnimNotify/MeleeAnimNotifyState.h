// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "MeleeAnimNotifyState.generated.h"

/**
 * This class is use to define a custom animation notify state for melee attacks in the game.
 * This notify state is finding proper sockets on the player skeletal mesh and get data for it to sane it (in bp) to attack gameplay ability
 */
UCLASS(abstract)
class NOXA_API UMeleeAnimNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	
	///The name of the socket on weapon mesh form player char
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	FName StartSocketName = "Handle";
	
	///The name of the socket on weapon mesh form player char
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	FName EndSocketName = "Tip";
	
	//The name of the socket on Char Mesh where the weapon is attached, this is used to get the weapon mesh location and rotation
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	FName WeaponSocketName = "Weapon_Holder";
	
	//Radius of the capsule used for the melee attack trace
	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "MeleeAnimNotifyState")
	float Radius = 10.0f;
	
	//Half height of the capsule used for the melee attack trace
	UPROPERTY(EditAnywhere, BlueprintReadOnly,Category = "MeleeAnimNotifyState")
	float HalfHeight = 10.0f;
	
	///Enable debug draw for the capsule trace
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	bool bDrawDebug = false;
	
	///The time for which the debug draw will be visible in the game world
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float DebugDrawTime = 0.1f;
	
	
	UPROPERTY(EditAnywhere, Category = "MeleeAnimNotifyState")
	float MaxSweepDistance = 25.0f;
	
	UPROPERTY(BlueprintReadOnly,Category = "MeleeAnimNotifyState")
	FVector StartLocation = FVector::ZeroVector;
	
	UPROPERTY(BlueprintReadOnly,Category = "MeleeAnimNotifyState")
	FVector EndLocation = FVector::ZeroVector;
	
	UPROPERTY(BlueprintReadOnly,Category = "MeleeAnimNotifyState")
	FQuat WeaponRotation = FQuat::Identity;
	
	
	//_____ Functions _____//
	
	
	virtual void NotifyBegin(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, const FAnimNotifyEventReference& EventReference) override;
	
	
	
};
