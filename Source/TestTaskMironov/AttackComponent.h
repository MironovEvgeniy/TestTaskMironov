// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttackComponent.generated.h"


UCLASS(Blueprintable, BlueprintType, meta = (BlueprintSpawnableComponent))
class TESTTASKMIRONOV_API UAttackComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAttackComponent();

	void DoAttack();

	void SetAttackColor(FColor newColor) {AttackColor = newColor;}
	
	UPROPERTY(EditAnywhere, Category = "AttackComponent")
	float SphereCollisionRadius = 50.f;

	UPROPERTY(EditAnywhere, Category = "AttackComponent")
	float SphereOffset = 100.f;

	UPROPERTY(EditAnywhere, Category = "AttackComponent")
	float Damage = 30.0f;

	FCollisionObjectQueryParams CollisionObjectQueryParams;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	FTimerHandle AttackCooldownTimerHandle;

	float AttackCooldown = 1.5f;

	bool bCanAttack = true;

	void ResetAttack();

	FColor AttackColor = FColor::Green;
	
};
