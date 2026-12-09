// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAnimNotifyState.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/StaticMeshComponent.h"

void UMeleeAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	
}

void UMeleeAnimNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	
	if (!IsValid(MeshComp))
	{
		return;
	}
	
	UWorld* World = MeshComp->GetWorld();
	
	if (!IsValid(World))
	{
		return;
	}
	
	FVector StartLocation;
	FVector EndLocation;
	FQuat MeshRotation;
	
	if (!GetSocketLocationRotation(MeshComp, StartLocation, EndLocation, MeshRotation))
	{
		return;
	}
	FVector Center = (StartLocation + EndLocation) * 0.5f;
	//World->WorldType returns 1 Game, 2 Editor, 3 PIE, 4 EditorPreview, 5 GamePreview
	if (World->WorldType == EWorldType::EditorPreview && bDrawDebug)
	{
		DrawDebugCapsule(World, Center, HalfHeight, Radius, MeshRotation, FColor::Red, false, DebugDrawTime);
	}
	
	
	

}

void UMeleeAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}

bool UMeleeAnimNotifyState::GetSocketLocationRotation(USkeletalMeshComponent* MeshComp, FVector& OutStartLocation,
	FVector& OutEndLocation,  FQuat& MeshRotation) const
{
	if (!IsValid(MeshComp))
	{
		return false;
	}
	
	const AActor* Owner = MeshComp->GetOwner();
	
	if (!Owner)
	{
		return false;
	}
	
	TArray<UStaticMeshComponent*> MeshComponents;
	Owner->GetComponents<UStaticMeshComponent>(MeshComponents);
	for (UStaticMeshComponent* MeshComponent : MeshComponents)
	{
		if (MeshComponent->DoesSocketExist(StartSocketName) && MeshComponent->DoesSocketExist(EndSocketName))
		{
			OutStartLocation = MeshComponent->GetSocketLocation(StartSocketName);
			OutEndLocation = MeshComponent->GetSocketLocation(EndSocketName);
			MeshRotation = FQuat(MeshComponent->GetComponentRotation());
			return true;
		}
	}
	

	
	return false;
}
