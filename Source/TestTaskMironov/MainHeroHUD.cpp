#include "MainHeroHUD.h"
#include "StatsUserWidget.h"
#include "MainHero.h"


void AMainHeroHUD::BeginPlay()
{
	Super::BeginPlay();
	if (StatsUserWidgetClass)
	{
		StatsUserWidget = CreateWidget<UStatsUserWidget>(GetWorld(), StatsUserWidgetClass);

		if (StatsUserWidget)
		{
			StatsUserWidget->AddToViewport();
			
			if (AMainHero* MainHero = Cast<AMainHero>(GetOwningPlayerController()->GetPawn()))
			{
				StatsUserWidget->Init(MainHero);
			}
		}
	}
}
