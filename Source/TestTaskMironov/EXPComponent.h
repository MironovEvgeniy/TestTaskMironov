
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EXPComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEXPChanged, int32, CurrentExp, int32, ExpForLevelUp);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelChanged, int32, CurrentLevel);

UCLASS(Blueprintable, BlueprintType, meta = (BlueprintSpawnableComponent))
class TESTTASKMIRONOV_API UEXPComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	UEXPComponent();

	UPROPERTY(BlueprintAssignable)
	FOnEXPChanged OnEXPChanged;

	UPROPERTY(BlueprintAssignable)
	FOnLevelChanged OnLevelChanged;

	int32 GetCurrentExp() const {return CurrentExp;}
	int32 GetExpForLevelUp() const {return ExpForLevelUp;}
	int32 GetCurrentLevel() const {return CurrentLevel;}

	void AddExp(int32 Exp);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	int32 CurrentLevel = 1;

	int32 ExpForLevelUp = 100;

	int32 CurrentExp = 0;

	int32 LevelModifier = 100;
	
	void LevelUp();
	
	void IncreaseExpForLevelUp();
		
};
