
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "StatsUserWidget.h"
#include "MainHeroHUD.generated.h"

class UStatsUserWidget;

UCLASS()
class TESTTASKMIRONOV_API AMainHeroHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UStatsUserWidget> StatsUserWidgetClass;

	UPROPERTY()
	UStatsUserWidget* StatsUserWidget;
};
