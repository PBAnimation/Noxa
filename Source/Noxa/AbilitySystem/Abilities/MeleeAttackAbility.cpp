// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAttackAbility.h"
#include "DrawDebugHelpers.h"
#include "Noxa/AbilitySystem/AnimNotify/MeleeAnimNotifyState.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

bool UMeleeAttackAbility::CapsuleTraceMultiBySocket(UObject* WorldContextObject, UObject* AnimStateObject, const TArray<AActor*>& ActorsToIgnore,
                                                    ECollisionChannel TraceChannel,	EDrawDebugTrace::Type DrawDebugType, float DrawTime)
{
	
	if (!WorldContextObject)
	{
		return false;
	}
	
	UWorld* World = WorldContextObject->GetWorld();
	
	if (!World)
	{
		return false;
	}
	
	if (!bCanSpawnTrace)
	{
		return false;
	}
	
	bool Result = false;
	
	TArray<FHitResult> Hits;
	
	TArray<AActor*> IgnoredActors = ActorsToIgnore;
	IgnoredActors.Add(GetAvatarActorFromActorInfo());
	
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActors(IgnoredActors);
	
	UMeleeAnimNotifyState* AnimNotifyState = Cast<UMeleeAnimNotifyState>(AnimStateObject);
	
	if (!AnimNotifyState)
	{
		return false;
	}
	
	FVector StartSocketLocation = AnimNotifyState->StartLocation;
	FVector EndSocketLocation = AnimNotifyState->EndLocation;
	FRotator Rotation = FQuat(AnimNotifyState->WeaponRotation).Rotator();
	float Radius = AnimNotifyState->Radius;
	float HalfHeight = AnimNotifyState->HalfHeight;
	
	const float DistanceStart = FVector::Distance(PeriousStartLocation, StartSocketLocation);
	const float DistanceEnd = FVector::Distance(PeriousEndLocation, EndSocketLocation);
	
	float MaxDistance = FMath::Max(DistanceStart, DistanceEnd);
	
	const float MaxSweepDistance = 100.0f; // Maximum distance for the sweep
	
	const int32 NumSteps = FMath::Max(1, FMath::CeilToInt(MaxDistance / MaxSweepDistance));
	
	for (int32 i = 0; i <= NumSteps; ++i)
	{
		const float Alpha = static_cast<float>(i) / NumSteps;
		const FVector CurrentSweepStart = FMath::Lerp(PeriousStartLocation, StartSocketLocation, Alpha);
		const FVector CurrentSweepEnd = FMath::Lerp(PeriousEndLocation, EndSocketLocation, Alpha);
		
		FQuat CurrentRotation = FQuat::Slerp(PeriousRotation, FQuat(Rotation), Alpha);
		
		bool bHit = World->SweepMultiByChannel(Hits, CurrentSweepStart, CurrentSweepEnd, CurrentRotation, TraceChannel,
		                                       FCollisionShape::MakeCapsule(Radius, HalfHeight), CollisionParams);
		FVector Center = (CurrentSweepStart + CurrentSweepEnd) * 0.5f;
		
		for (const FHitResult& Hit : Hits)
		{
			AActor* HitActor = Hit.GetActor();
			
			if (!IsValid(HitActor))
			{
				continue; //continu if hit actor in not valid (dead or something)
			}
			
			if (IsValid(HitActor))
			{
				HitActorsPerSwing.Add(HitActor);
				// You can add additional logic here to handle the hit actor, such as applying damage or triggering events
			}
		}
		
		Result = bHit;
		
		if (DrawDebugType == EDrawDebugTrace::ForDuration && bHit)
		{
			DrawDebugCapsuleBySocket(World, Center, HalfHeight, Radius, CurrentRotation, FColor::Green, false, DrawTime);
		}
		
		if (DrawDebugType == EDrawDebugTrace::ForDuration && !bHit)
		{
			DrawDebugCapsuleBySocket(World, Center, HalfHeight, Radius, CurrentRotation, FColor::Red, false, DrawTime);
		}

	}
	
	
	
	PeriousStartLocation = StartSocketLocation;
	PeriousEndLocation = EndSocketLocation;
	PeriousRotation = FQuat(Rotation);
	
	return  Result;
}


void UMeleeAttackAbility::FilterHitResults(const TArray<FHitResult> Hits, TArray<AActor*>& OutActors,
	TArray<FHitResult>& OutHitResults)
{
	
	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActorsPerSwing.Contains(HitActor))
		{
			if (IsValid(HitActor))
			{
				HitActorsPerSwing.Add(HitActor);
			}
		}
	}
}

void UMeleeAttackAbility::ClearHitActors()
{
	HitActorsPerSwing.Empty();
}

void UMeleeAttackAbility::SetAnimState(UObject* AnimStateObject)
{
	UMeleeAnimNotifyState* AnimNotifyState = Cast<UMeleeAnimNotifyState>(AnimStateObject);
	if (AnimNotifyState)
	{
		AnimState = AnimNotifyState;
	}
	else
	{
		AnimState = nullptr;
	}
}

void UMeleeAttackAbility::SetShouldSpawnTrace(bool bShouldSpawnTrace)
{
	bCanSpawnTrace = bShouldSpawnTrace;
}

void UMeleeAttackAbility::DrawDebugCapsuleBySocket(UWorld* World, const FVector& Center, float HalfHeight, float Radius,
                                                   const FQuat& Rotation, const FColor& Color, bool bPersistentLines, float LifeTime)
{
	
	DrawDebugCapsule(World, Center, HalfHeight, Radius, Rotation, Color, bPersistentLines, 5.0f);
}

void ApplyDamageToHitActors(const AActor* HitActor)
{
	if (UAbilitySystemComponent* ASC =
	UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor, true))
	{
		// Add Logic to deal dmg to hit enemy not know how uet
	}

}
