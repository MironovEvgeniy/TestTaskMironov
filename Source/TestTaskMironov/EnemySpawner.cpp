

#include "EnemySpawner.h"

AEnemySpawner::AEnemySpawner()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	Sphere = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sphere"));
	Sphere->SetupAttachment(RootComponent);
	Sphere->SetCollisionProfileName(TEXT("NoCollision"));
}

void AEnemySpawner::SpawnEnemy()
{
	if (EnemyClass)
    {
    	if (UWorld* World = GetWorld())
    	{
    		FVector SpawnerLocation = GetActorLocation();
			FVector LocationToSpawn;
    		LocationToSpawn.X = FMath::FRandRange(SpawnerLocation.X - SpawnBounds, SpawnerLocation.X + SpawnBounds);
    		LocationToSpawn.Y = FMath::FRandRange(SpawnerLocation.Y - SpawnBounds, SpawnerLocation.Y + SpawnBounds);
    		LocationToSpawn.Z = SpawnerLocation.Z;
    		
    		FActorSpawnParameters SpawnParams;
    		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    		World->SpawnActor<AActor>(EnemyClass, LocationToSpawn, GetActorRotation(), SpawnParams);
    	}
    }	
}

void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(SpawnerTimer, this, &AEnemySpawner::SpawnEnemy, SpawnInterval, true);
	}
}


