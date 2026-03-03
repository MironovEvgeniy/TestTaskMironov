#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStatChanged, float, NewValue);

UCLASS(Blueprintable, BlueprintType, meta = (BlueprintSpawnableComponent))
class TESTTASKMIRONOV_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UStatsComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatsComponent")
	float MaxStatValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatsComponent")
	float RegenInterval;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatsComponent")
	float DelayBeforeRegen;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatsComponent")
	float RegenAmount;

	UPROPERTY(BlueprintAssignable)
	FOnStatChanged OnStatChanged;

	UPROPERTY(BlueprintAssignable)
	FOnDeath OnDeath;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatsComponent")
	uint8 bCanRegenerate:1 = false;

	void ApplyChange(float Value);

	float GetCurrentValue() const {return CurrentStatValue;}
	
protected:
	virtual void BeginPlay() override;

	float CurrentStatValue = 100.f;
	
	FTimerHandle RegenTimerHandle;
	FTimerHandle RegenDelayTimerHandle;
	
	void RegenerationSystem();
	void StopRegen();
	void StartRegenDelay();
	void StartRegen();
};
