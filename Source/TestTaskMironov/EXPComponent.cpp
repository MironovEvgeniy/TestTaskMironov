
#include "EXPComponent.h"

UEXPComponent::UEXPComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UEXPComponent::BeginPlay()
{
	Super::BeginPlay();
	IncreaseExpForLevelUp();
}

void UEXPComponent::AddExp(int32 Exp)
{
	CurrentExp += Exp;

	while (CurrentExp >= ExpForLevelUp)
	{
		CurrentExp -= ExpForLevelUp;
		LevelUp();
		IncreaseExpForLevelUp();
	}
	OnEXPChanged.Broadcast(CurrentExp, ExpForLevelUp);	
}

void UEXPComponent::LevelUp()
{
	CurrentLevel += 1;
	OnLevelChanged.Broadcast(CurrentLevel);
}

void UEXPComponent::IncreaseExpForLevelUp()
{
	ExpForLevelUp = (CurrentLevel + 1) * LevelModifier;
}


