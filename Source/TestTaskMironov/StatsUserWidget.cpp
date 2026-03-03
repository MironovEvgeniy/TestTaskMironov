
#include "StatsUserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "StatsComponent.h"
#include "EXPComponent.h"
#include "MainHero.h"

void UStatsUserWidget::Init(AMainHero* MainHero)
{
	if (!MainHero) return;
	
	Hero = MainHero;
	
	if (Hero->GetHealthComponent())
	{
		Hero->GetHealthComponent()->OnStatChanged.AddDynamic(this, &UStatsUserWidget::UpdateHealth);
		UpdateHealth(Hero->GetHealthComponent()->GetCurrentValue());
	}
		
	if (Hero->GetManaComponent())
	{
		Hero->GetManaComponent()->OnStatChanged.AddDynamic(this, &UStatsUserWidget::UpdateMana);
		UpdateMana(Hero->GetManaComponent()->GetCurrentValue());
	}

	if (Hero->GetEXPComponent())
	{
		Hero->GetEXPComponent()->OnEXPChanged.AddDynamic(this, &UStatsUserWidget::UpdateEXP);
		Hero->GetEXPComponent()->OnLevelChanged.AddDynamic(this, &UStatsUserWidget::UpdateLevel);

		UpdateLevel(Hero->GetEXPComponent()->GetCurrentLevel());
		UpdateEXP(Hero->GetEXPComponent()->GetCurrentExp(), Hero->GetEXPComponent()->GetExpForLevelUp());
	}
		
		
}

void UStatsUserWidget::UpdateHealth(float NewValue)
{
	if (!HealthBar) return;
	
	float Max = Hero->GetHealthComponent()->MaxStatValue;
	HealthBar->SetPercent(NewValue/ Max);
}

void UStatsUserWidget::UpdateMana(float NewValue)
{
	if (!ManaBar) return;
	float Max = Hero->GetManaComponent()->MaxStatValue;
	ManaBar->SetPercent(NewValue / Max);
}

void UStatsUserWidget::UpdateEXP(int32 CurrentExp, int32 ExpForLevelUp)
{
	if (!ExpBar) return;
	ExpBar->SetPercent((float)CurrentExp / (float)ExpForLevelUp);
}

void UStatsUserWidget::UpdateLevel(int32 NewLevel)
{
	if (!Level) return;
	Level->SetText(FText::FromString("CurrentLevel: " + FString::FromInt(NewLevel)));
}
