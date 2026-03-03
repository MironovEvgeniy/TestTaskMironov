
#include "MainHero.h"

#include "AttackComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "StatsComponent.h"
#include "EXPComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AMainHero::AMainHero()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PlayerCamera"));
	FollowCamera->SetupAttachment(RootComponent);
	FollowCamera->bUsePawnControlRotation = true;

	HealthComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("HealthComponent"));
	ManaComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("ManaComponent"));
	ExpComponent = CreateDefaultSubobject<UEXPComponent>(TEXT("ExpComponent"));
	AttackComponent = CreateDefaultSubobject<UAttackComponent>(TEXT("AttackComponent"));
}

void AMainHero::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (GetController() != InstigatedBy)
	{
		if (HealthComponent != nullptr)
		{
			HealthComponent->ApplyChange(-Damage);
		}
	}
}

void AMainHero::BeginPlay()
{
	Super::BeginPlay();
	OnTakeAnyDamage.AddDynamic(this, &AMainHero::HandleTakeAnyDamage);
}

void AMainHero::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AMainHero::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AMainHero::UseAbility()
{
	if (ManaComponent != nullptr && HealthComponent != nullptr)
	{
		ManaComponent->ApplyChange(-AbilityCostValue);
		HealthComponent->ApplyChange(AbilityHealingValue);
	}
}

void AMainHero::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AMainHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMainHero::Move);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMainHero::Look);

		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, AttackComponent, &UAttackComponent::DoAttack);

		EnhancedInputComponent->BindAction(AbilityAction, ETriggerEvent::Started, this, &AMainHero::UseAbility);
	}
}

