
#include "AttackComponent.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"

UAttackComponent::UAttackComponent()
{
	
}


void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();
	CollisionObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);
	CollisionObjectQueryParams.AddObjectTypesToQuery(ECC_WorldDynamic);
}

void UAttackComponent::ResetAttack()
{
	bCanAttack = true;
}

void UAttackComponent::DoAttack()
{
	if (!bCanAttack || !IsValid(GetOwner())) return;

	bCanAttack = false;
	
	FVector SphereCollisionSpawnLocation = GetOwner()->GetActorLocation() + GetOwner()->GetActorForwardVector() * SphereOffset;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());

	TArray<struct FOverlapResult> OutOverlaps;
	GetWorld()->OverlapMultiByObjectType(OutOverlaps, SphereCollisionSpawnLocation, FQuat::Identity, CollisionObjectQueryParams, FCollisionShape::MakeSphere(SphereCollisionRadius), QueryParams);

	DrawDebugSphere(GetWorld(), SphereCollisionSpawnLocation, SphereCollisionRadius, 12, AttackColor, false, 2.0f, 0, 2.0f);

	for (FOverlapResult& OverlapResult : OutOverlaps)
	{
		if (AActor* Victim = OverlapResult.GetActor())
		{
			UGameplayStatics::ApplyDamage(Victim, Damage, GetOwner()->GetInstigatorController(), GetOwner(), UDamageType::StaticClass());
		}
	}

	GetWorld()->GetTimerManager().SetTimer(AttackCooldownTimerHandle, this, &UAttackComponent::ResetAttack, AttackCooldown, false);
	
}




