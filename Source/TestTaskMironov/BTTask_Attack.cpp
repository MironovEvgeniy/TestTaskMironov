// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Attack.h"
#include "AIController.h"
#include "TestEnemy.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = "Attack";
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Controller = OwnerComp.GetAIOwner();
	
	if (!Controller) return EBTNodeResult::Failed;

	ATestEnemy* Enemy = Cast<ATestEnemy>(Controller->GetPawn());

	if (!Enemy) return EBTNodeResult::Failed;

	Enemy->Attack();
	
	return EBTNodeResult::Succeeded;
}
