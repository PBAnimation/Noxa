// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAttributeSet.h"
#include "GameplayEffectExtension.h"

void UBaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
}

void UBaseAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	// Handle health changes
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		float NewHealth = GetHealth();
		NewHealth = FMath::Clamp(NewHealth, 0.0f, GetMaxHealth());
		SetHealth(NewHealth);
	}

	// Handle magic changes
	if (Data.EvaluatedData.Attribute == GetMagicAttribute())
	{
		float NewMagic = GetMagic();
		NewMagic = FMath::Clamp(NewMagic, 0.0f, GetMaxMagic());
		SetMagic(NewMagic);
	}

	// Handle damage application
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		float DamageDone = GetDamage();
		UE_LOG(LogTemp, Warning, TEXT("Damage Before: %f"), GetDamage());
		if (DamageDone > 0.0f)
		{
			float NewHealth = GetHealth() - DamageDone;
			NewHealth = FMath::Clamp(NewHealth, 0.0f, GetMaxHealth());
			SetHealth(NewHealth);
		
		}
	
		SetDamage(0.0f);
	}
}
