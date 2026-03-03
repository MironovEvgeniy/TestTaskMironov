#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TestEnemy.generated.h"

class UAttackComponent;
class UStatsComponent;

UCLASS()
class TESTTASKMIRONOV_API ATestEnemy : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UAttackComponent* EnemyAttackComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Components, meta = (AllowPrivateAccess = "true"))
	UStatsComponent* EnemyHealthComponent;
	
public:
	ATestEnemy();
	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void BeginPlay() override;

	void Attack();
	
	UFUNCTION()
	void HandleTakeAnyDamage( AActor* DamagedActor,
	float Damage,
	const UDamageType* DamageType,
	AController* InstigatedBy,
	AActor* DamageCauser);
	
protected:
	int32 ExpValue = 80;

	UFUNCTION()
	void EnemyDeath();

	UPROPERTY()
	AController* LastInstigator;
};
