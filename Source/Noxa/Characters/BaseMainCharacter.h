// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseMainCharacter.generated.h"

class UWeaponInventory;
class UWeaponObject;

UCLASS()
class NOXA_API ABaseMainCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseMainCharacter();
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Base Main Character")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Base Main Character")
	TObjectPtr<UWeaponInventory> WeaponInventory;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	 
};
