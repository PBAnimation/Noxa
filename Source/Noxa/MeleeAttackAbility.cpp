// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAttackAbility.h"
#include "DrawDebugHelpers.h"

bool UMeleeAttackAbility::CapsuleTraceMultiBySocket(UObject* WorldContextObject, const FVector& Start,
	const FVector& End, float Radius, float HalfHeight, const TArray<AActor*>& ActorsToIgnore, const FRotator& Rotation,
	TArray<FHitResult>& OutHits, ECollisionChannel TraceChannel, bool bTraceComplex,
	EDrawDebugTrace::Type DrawDebugType, float DrawTime)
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
	
	bool Result = false;
	
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActors(ActorsToIgnore);

	const float DistanceStart = FVector::Distance(PeriousStartLocation, Start);
	const float DistanceEnd = FVector::Distance(PeriousEndLocation, End);
	
	float MaxDistance = FMath::Max(DistanceStart, DistanceEnd);
	
	const float MaxSweepDistance = 100.0f; // Maximum distance for the sweep
	
	const int32 NumSteps = FMath::Max(1, FMath::CeilToInt(MaxDistance / MaxSweepDistance));
	
	for (int32 i = 0; i <= NumSteps; ++i)
	{
		const float Alpha = static_cast<float>(i) / NumSteps;
		const FVector CurrentSeepStart = FMath::Lerp(PeriousStartLocation, Start, Alpha);
		const FVector CurrentSweepEnd = FMath::Lerp(PeriousEndLocation, End, Alpha);
		
		FQuat CurrentRotation = FQuat::Slerp(PeriousRotation, FQuat(Rotation), Alpha);
		
		const bool bHit = World->SweepMultiByChannel(OutHits, CurrentSeepStart, CurrentSweepEnd, CurrentRotation, TraceChannel,
		                                       FCollisionShape::MakeCapsule(Radius, HalfHeight), CollisionParams);
		FVector Cecnter = (CurrentSeepStart + CurrentSweepEnd) * 0.5f;
		
		
		if (bHit)
		{
			Result = true;
			if (DrawDebugType == EDrawDebugTrace::ForDuration)
			{
				DrawDebugCapsuleBySocket(World, Cecnter, HalfHeight, Radius, CurrentRotation, FColor::Green, false, DrawTime);
			}
		}
		else
		{
			Result = false;
			if (DrawDebugType == EDrawDebugTrace::ForDuration)
			{
				DrawDebugCapsuleBySocket(World, Cecnter, HalfHeight, Radius, CurrentRotation, FColor::Red, false, DrawTime);
			}
		}
	}
	
	
	
	PeriousStartLocation = Start;
	PeriousEndLocation = End;
	PeriousRotation = FQuat(Rotation);
	
	return  Result;
}

void UMeleeAttackAbility::SetupSockets(const FVector& StartLocation, const FVector& EndLocation,
	const FRotator& Rotation)
{
	PeriousStartLocation = StartLocation;
	PeriousEndLocation = EndLocation;
	PeriousRotation = FQuat(Rotation);
	

}

void UMeleeAttackAbility::DrawDebugCapsuleBySocket(UWorld* World, const FVector& Center, float HalfHeight, float Radius,
                                                   const FQuat& Rotation, const FColor& Color, bool bPersistentLines, float LifeTime)
{
	
	DrawDebugCapsule(World, Center, HalfHeight, Radius, Rotation, Color, bPersistentLines, 5.0f);
}
