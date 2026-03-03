
#include "TestEnemy.h"

#include "AttackComponent.h"
#include "EXPComponent.h"
#include "MainHero.h"
#include "StatsComponent.h"

ATestEnemy::ATestEnemy()
{
	EnemyAttackComponent = CreateDefaultSubobject<UAttackComponent>(TEXT("EnemyAttackComponent"));
	EnemyAttackComponent->SetAttackColor(FColor::Red);

	EnemyHealthComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("EnemyStatsComponent"));
}

void ATestEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (EnemyHealthComponent)
		EnemyHealthComponent->OnDeath.AddDynamic(this, &ATestEnemy::EnemyDeath);

	OnTakeAnyDamage.AddDynamic(this, &ATestEnemy::HandleTakeAnyDamage);
}

void ATestEnemy::Attack()
{
	if (EnemyAttackComponent)
		EnemyAttackComponent->DoAttack();
}

void ATestEnemy::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (GetController() != InstigatedBy)
	{
		LastInstigator = InstigatedBy;
		
		if (EnemyHealthComponent != nullptr)
		{
			EnemyHealthComponent->ApplyChange(-Damage);
		}
	}
}

void ATestEnemy::EnemyDeath()
{
	if (!IsValid(LastInstigator)) return;

	if (AMainHero* Hero = Cast<AMainHero>(LastInstigator->GetPawn()))
	{
		Hero->GetEXPComponent()->AddExp(ExpValue);
	}
	Destroy();
}

void ATestEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

