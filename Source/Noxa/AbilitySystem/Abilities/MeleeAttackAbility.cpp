// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAttackAbility.h"
#include "DrawDebugHelpers.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AssetSelection.h"
#include "Noxa/Subsystem/CharCombatMontageSubsystem.h"

bool UMeleeAttackAbility::CapsuleTraceMultiBySocket(UObject* WorldContextObject, const TArray<AActor*>& ActorsToIgnore,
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
	
	UCharCombatMontageSubsystem* CharSubsystem = nullptr;

	APawn* PlayerPawn = Cast<APawn>(GetAvatarActorFromActorInfo());
	
	if (!PlayerPawn)
	{
		return false;
	}
	
	APlayerController* PC = Cast<APlayerController>(PlayerPawn->GetController());
	
	if (!PC)
	{
		return  false;
	}
	
	ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
	
	if (!LocalPlayer)
	{
		return  false;
	}
	
	CharSubsystem = LocalPlayer->GetSubsystem<UCharCombatMontageSubsystem>();
	
	if (!CharSubsystem)
	{
		return  false;
	}

	
	
	FVector StartSocketLocation = CharSubsystem->GetTraceStartLocation();
	FVector EndSocketLocation = CharSubsystem->GetTraceEndLocation();
	FRotator Rotation = CharSubsystem->GetTraceRotation();
	float Radius = CharSubsystem->Radius;
	float HalfHeight = CharSubsystem->HalfHeight;
	
	const float DistanceStart = FVector::Distance(CharSubsystem->PerviousStartLocation, StartSocketLocation);
	const float DistanceEnd = FVector::Distance(CharSubsystem->PerviousEndLocation, EndSocketLocation);
	
	float MaxDistance = FMath::Max(DistanceStart, DistanceEnd);
	
	const float MaxSweepDistance = 100.0f; // Maximum distance for the sweep
	
	const int32 NumSteps = FMath::Max(1, FMath::CeilToInt(MaxDistance / MaxSweepDistance));
	
	
	UE_LOG(LogTemp, Warning, TEXT("Returned: %s"),
		*StartSocketLocation.ToString());

	FVector PerviousStartLocation = StartSocketLocation;

	UE_LOG(LogTemp, Warning, TEXT("Assigned: %s"),
		*PerviousStartLocation.ToString());
	
	for (int32 i = 0; i <= NumSteps; ++i)
	{
		const float Alpha = static_cast<float>(i) / NumSteps;
		const FVector CurrentSweepStart = FMath::Lerp(CharSubsystem->PerviousStartLocation, StartSocketLocation, Alpha);
		const FVector CurrentSweepEnd = FMath::Lerp(CharSubsystem->PerviousEndLocation, EndSocketLocation, Alpha);
		
		FQuat CurrentRotation = FQuat::Slerp(CharSubsystem->PerviousRotation, FQuat(Rotation), Alpha);
		
		//Hits.Reset();
		
		bool bHit = World->SweepMultiByChannel(Hits, CurrentSweepStart, CurrentSweepEnd, CurrentRotation, TraceChannel,
		                                       FCollisionShape::MakeCapsule(Radius, HalfHeight), CollisionParams);
		FVector Center = (CurrentSweepStart + CurrentSweepEnd) * 0.5f;
		
		UE_LOG(LogTemp, Warning, TEXT("Sweep Result: %d | Hits: %d"),
	bHit, Hits.Num());
		
		for (const FHitResult& Hit : Hits)
		{
			AActor* HitActor = Hit.GetActor();
			
			if (!IsValid(HitActor))
			{
				continue; //continu if hit actor in not valid (dead or something)
			}
			
			if (IsValid(HitActor) && !HitActorsPerSwing.Contains(HitActor))
			{
				HitActorsPerSwing.Add(HitActor);
				
				ApplyDamageToHitActor(HitActor);
			}
		}
		
		Result |= bHit;
		
		if (DrawDebugType == EDrawDebugTrace::ForDuration && bHit)
		{
			DrawDebugCapsuleBySocket(World, Center, HalfHeight, Radius, CurrentRotation, FColor::Green, false, DrawTime);
		}
		
		if (DrawDebugType == EDrawDebugTrace::ForDuration && !bHit)
		{
			DrawDebugCapsuleBySocket(World, Center, HalfHeight, Radius, CurrentRotation, FColor::Red, false, DrawTime);
		}
		
	}
	
	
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

void UMeleeAttackAbility::SetShouldSpawnTrace(bool bShouldSpawnTrace)
{
	bCanSpawnTrace = bShouldSpawnTrace;
}

void UMeleeAttackAbility::DrawDebugCapsuleBySocket(const UWorld* World, const FVector& Center, float HalfHeight, float Radius,
                                                   const FQuat& Rotation, const FColor& Color, bool bPersistentLines, float LifeTime)
{
	
	DrawDebugCapsule(World, Center, HalfHeight, Radius, Rotation, Color, bPersistentLines, 5.0f);
}

void UMeleeAttackAbility::ApplyDamageToHitActor(AActor* HitActor)
{
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor, true);
	
	if (!SourceASC || !TargetASC)
	{
		return;
	}
	
	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
	ContextHandle.AddSourceObject(this); // can be change to other object like player weapon etc.
	
	FGameplayEffectSpecHandle EffectSpecHandle = SourceASC->MakeOutgoingSpec(
		DamageEffect,
		GetAbilityLevel(),
		ContextHandle);
	
	if (EffectSpecHandle.IsValid())
	{
		FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
		
		EffectSpecHandle.Data->SetSetByCallerMagnitude(DamageTag, DamageValue);
	}
	
	SourceASC->ApplyGameplayEffectSpecToTarget(*EffectSpecHandle.Data.Get(), TargetASC);
}




