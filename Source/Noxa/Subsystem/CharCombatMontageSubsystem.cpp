// Fill out your copyright notice in the Description page of Project Settings.


#include "CharCombatMontageSubsystem.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameSession.h"
#include "Kismet/GameplayStatics.h"

FVector UCharCombatMontageSubsystem::GetTraceStartLocation()
{
	APlayerController* PC = GetLocalPlayer()->GetPlayerController(GetWorld());
	ACharacter* PlayerChar = PC->GetCharacter();
	
	
	USkeletalMeshComponent* PlayerMesh = PlayerChar->GetMesh();
	const TArray<USceneComponent*>& Components = PlayerMesh->GetAttachChildren();
	for (const USceneComponent* Component : Components)
	{
		if (const UStaticMeshComponent* WeaponMesh = Cast<UStaticMeshComponent>(Component))
		{
			if (WeaponMesh->DoesSocketExist(StartSocketName))
			{
				const FVector Location = WeaponMesh->GetSocketLocation(StartSocketName);
				PerviousStartLocation = Location;
				return Location;
			};
		}
	}
	return FVector::ZeroVector;
}

FVector UCharCombatMontageSubsystem::GetTraceEndLocation()
{
	APlayerController* PC = GetLocalPlayer()->GetPlayerController(GetWorld());
	ACharacter* PlayerChar = PC->GetCharacter();
	
	
	USkeletalMeshComponent* PlayerMesh = PlayerChar->GetMesh();
	const TArray<USceneComponent*>& Components = PlayerMesh->GetAttachChildren();
	for (const USceneComponent* Component : Components)
	{
		if (const UStaticMeshComponent* WeaponMesh = Cast<UStaticMeshComponent>(Component))
		{
			if (WeaponMesh->DoesSocketExist(EndSocketName))
			{
				const FVector Location = WeaponMesh->GetSocketLocation(EndSocketName);
				PerviousEndLocation = Location;
				return Location;
			}
		}
	}
	return FVector::ZeroVector;
}

FRotator UCharCombatMontageSubsystem::GetTraceRotation()
{
	APlayerController* PC = GetLocalPlayer()->GetPlayerController(GetWorld());
	ACharacter* PlayerChar = PC->GetCharacter();
	
	
	USkeletalMeshComponent* PlayerMesh = PlayerChar->GetMesh();
	const TArray<USceneComponent*>& Components = PlayerMesh->GetAttachChildren();
	for (const USceneComponent* Component : Components)
	{
		if (const UStaticMeshComponent* WeaponMesh = Cast<UStaticMeshComponent>(Component))
		{
			if (WeaponMesh->DoesSocketExist(StartSocketName))
			{
				const FRotator Rotation = WeaponMesh->GetComponentRotation();
				PerviousRotation = Rotation.Quaternion();
				return Rotation;
			};
		}
	}
	return FRotator();

}
