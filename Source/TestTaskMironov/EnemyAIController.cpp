

#include "EnemyAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

//Возможно еще файлы чарактера и врага

AEnemyAIController::AEnemyAIController()
{
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
	
	RunBehaviorTree(MyBehaviorTree);
	UE_LOG(LogTemp, Warning, TEXT("OnPossess called"));

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (PlayerPawn)
	{
		GetBlackboardComponent()->SetValueAsObject(TEXT("PlayerTarget"), PlayerPawn);
		UE_LOG(LogTemp, Warning, TEXT("Target set"));
	}
}



