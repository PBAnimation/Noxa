// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAnimNotifyState.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Components/StaticMeshComponent.h"

void UMeleeAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	
	GetSocketLocations(MeshComp, StartSocketLocation, EndSocketLocation);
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
	//World->WorldType returns 1 Game, 2 Editor, 3 PIE, 4 Editor Preview, 5 GamePreview
	if (World->WorldType == EWorldType::Editor && bDrawDebug)
	{
		FVector Center = (StartSocketLocation + EndSocketLocation) * 0.5f;
	}
	

}

void UMeleeAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}

const bool UMeleeAnimNotifyState::GetSocketLocations(USkeletalMeshComponent* MeshComp, FVector& OutStartLocation,
	FVector& OutEndLocation) const
{
	if (!IsValid(MeshComp))
	{
		return false;
	}
	
	const AActor* Owner = MeshComp->GetOwner();
	TArray<UStaticMeshComponent*> MeshComponents;
	Owner->GetComponents<UStaticMeshComponent>(MeshComponents);
	for (UStaticMeshComponent* MeshComponent : MeshComponents)
	{
		if (MeshComponent->DoesSocketExist(StartSocketName) && MeshComponent->DoesSocketExist(EndSocketName))
		{
			OutStartLocation = MeshComponent->GetSocketLocation(StartSocketName);
			OutEndLocation = MeshComponent->GetSocketLocation(EndSocketName);
			WeaponRotation = MeshComponent->GetComponentRotation();
			return true;
		}
	}
	

	
	return true;
}
