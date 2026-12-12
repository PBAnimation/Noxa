// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAnimNotifyState.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "HAL/IConsoleManager.h"


void UMeleeAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                        float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	const TArray<USceneComponent*>& AttachedComponents =
		
		//This should be only called once on begin, we need to exclude thhis from tick in shiped //
			
	MeshComp->GetAttachChildren();

	for (USceneComponent* Component : AttachedComponents)
	{
		if (Component->GetAttachSocketName() == WeaponSocketName)
		{
			UStaticMeshComponent* WeaponMesh =
				Cast<UStaticMeshComponent>(Component);

			if (IsValid(WeaponMesh))
			{
				StartLocation = WeaponMesh->GetSocketLocation(StartSocketName);
				EndLocation = WeaponMesh->GetSocketLocation(EndSocketName);
				WeaponRotation = FQuat(WeaponMesh->GetComponentRotation());
			}
		}
	}
}

void UMeleeAnimNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
#if !UE_BUILD_SHIPPING
	
	if (!IsValid(MeshComp))
	{
		return;
	}
	
	const UWorld* World = MeshComp->GetWorld();
	
	if (!IsValid(World))
	{
		return;
	}
	
	
	const TArray<USceneComponent*>& AttachedComponents =
	MeshComp->GetAttachChildren();

	for (USceneComponent* Component : AttachedComponents)
	{
		if (Component->GetAttachSocketName() == WeaponSocketName)
		{
			UStaticMeshComponent* WeaponMesh =
				Cast<UStaticMeshComponent>(Component);

			if (IsValid(WeaponMesh))
			{
				StartLocation = WeaponMesh->GetSocketLocation(StartSocketName);
				EndLocation = WeaponMesh->GetSocketLocation(EndSocketName);
				WeaponRotation = FQuat(WeaponMesh->GetComponentRotation());
			}
		}
	}
	
	const FVector Center = (StartLocation + EndLocation) * 0.5f;
	//World->WorldType returns 1 Game, 2 Editor, 3 PIE, 4 EditorPreview, 5 GamePreview
	if (World->WorldType == EWorldType::EditorPreview && bDrawDebug)
	{
		DrawDebugCapsule(World, Center, HalfHeight, Radius, WeaponRotation, FColor::Red, false, DebugDrawTime);
	}
	
	if (World->WorldType == EWorldType::PIE && bDrawDebug)
	{
		DrawDebugCapsule(World, Center, HalfHeight, Radius, WeaponRotation, FColor::Red, false, DebugDrawTime);
	}
	
	// Console command to enable melee debug drawing in the game world
	static TAutoConsoleVariable<bool> CVarMeleeDebug(
	TEXT("Melee.Debug"),
	false,
	TEXT("Enable melee debug drawing"),
	ECVF_Cheat
	);
	
	if (CVarMeleeDebug.GetValueOnGameThread())
	{
		DrawDebugCapsule(World, Center, HalfHeight, Radius, WeaponRotation, FColor::Red, false, DebugDrawTime);
	}

	
#endif
	
}

void UMeleeAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}




