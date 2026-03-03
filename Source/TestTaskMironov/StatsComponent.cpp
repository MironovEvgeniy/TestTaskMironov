#include "StatsComponent.h"

UStatsComponent::UStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UStatsComponent::ApplyChange(float Value)
{
	if (bCanRegenerate)
	{
		if (Value < 0.f)
		{
			StopRegen();
			StartRegenDelay();
		}	
	}
	
	CurrentStatValue = FMath::Clamp(CurrentStatValue + Value, 0.f, MaxStatValue);
	
	OnStatChanged.Broadcast(CurrentStatValue);

	if (CurrentStatValue <= 0.f)
	{
		OnDeath.Broadcast();
		return;
	}
}

void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentStatValue = MaxStatValue;
}

void UStatsComponent::RegenerationSystem()
{
	if (!bCanRegenerate) return;
	
	CurrentStatValue = FMath::Clamp(CurrentStatValue + RegenAmount, 0.f, MaxStatValue);
	
	OnStatChanged.Broadcast(CurrentStatValue);
	
	if (CurrentStatValue >= MaxStatValue)
	{
		StopRegen();
	}
}

void UStatsComponent::StopRegen()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RegenTimerHandle);
	}
}

void UStatsComponent::StartRegenDelay()
{
	if (DelayBeforeRegen <= 0.f)
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RegenDelayTimerHandle);
		World->GetTimerManager().SetTimer(RegenDelayTimerHandle,this,&UStatsComponent::StartRegen,DelayBeforeRegen,false);
	}
}

void UStatsComponent::StartRegen()
{
	if (RegenInterval <= 0.f || RegenAmount <= 0.f)
	{
		return;
	}
	
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(RegenTimerHandle, this, &UStatsComponent::RegenerationSystem, RegenInterval, true);
	}
}

