
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StatsUserWidget.generated.h"

class UStatsComponent;
class UEXPComponent;
class AMainHero;

UCLASS()
class TESTTASKMIRONOV_API UStatsUserWidget : public UUserWidget
{
	GENERATED_BODY()


public:
	UFUNCTION(BlueprintCallable)
	void Init(AMainHero* MainHero);

protected:
	UPROPERTY()
	AMainHero* Hero;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UProgressBar* HealthBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UProgressBar* ManaBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UProgressBar* ExpBar;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* Level;

	UFUNCTION()
	void UpdateHealth(float NewValue);

	UFUNCTION()
	void UpdateMana(float NewValue);

	UFUNCTION()
	void UpdateEXP(int32 CurrentExp, int32 ExpForLevelUp);

	UFUNCTION()
	void UpdateLevel(int32 NewLevel);
};
