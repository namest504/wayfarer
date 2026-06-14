// Copyright (c) Wayfarer. Player character implementation.

#include "WayfarerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Net/UnrealNetwork.h"
#include "StaminaComponent.h"

DEFINE_LOG_CATEGORY(LogWayfarer);

AWayfarerCharacter::AWayfarerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Controller rotates the camera boom; the body turns toward movement.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->bOrientRotationToMovement = true;
	MoveComp->RotationRate = FRotator(0.f, 500.f, 0.f);
	MoveComp->JumpZVelocity = 600.f;
	MoveComp->AirControl = 0.35f;
	MoveComp->MaxWalkSpeed = WalkSpeed;
	MoveComp->MinAnalogWalkSpeed = 20.f;
	MoveComp->BrakingDecelerationWalking = 2000.f;
	MoveComp->GetNavAgentPropertiesRef().bCanCrouch = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = ThirdPersonArmLength;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	Stamina = CreateDefaultSubobject<UStaminaComponent>(TEXT("Stamina"));
}

void AWayfarerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AWayfarerCharacter, bIsSprinting);
}

void AWayfarerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (const APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AWayfarerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Server drives stamina drain from the authoritative sprint state.
	if (HasAuthority() && Stamina)
	{
		const bool bMovingOnGround =
			GetCharacterMovement()->IsMovingOnGround() &&
			GetVelocity().SizeSquared2D() > FMath::Square(10.f);

		Stamina->SetDraining(bIsSprinting && bMovingOnGround);

		if (bIsSprinting && !Stamina->HasStamina())
		{
			SetSprinting(false); // exhausted → stop
		}
	}
}

void AWayfarerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		UE_LOG(LogWayfarer, Error, TEXT("'%s' needs an EnhancedInputComponent."), *GetNameSafe(this));
		return;
	}

	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWayfarerCharacter::Move);
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWayfarerCharacter::Look);
	}
	if (SprintAction)
	{
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &AWayfarerCharacter::StartSprint);
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &AWayfarerCharacter::StopSprint);
	}
	if (CrouchAction)
	{
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Started, this, &AWayfarerCharacter::StartCrouch);
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AWayfarerCharacter::StopCrouch);
	}
	if (ToggleCameraAction)
	{
		EnhancedInput->BindAction(ToggleCameraAction, ETriggerEvent::Started, this, &AWayfarerCharacter::ToggleCamera);
	}
}

void AWayfarerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
}

void AWayfarerCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AWayfarerCharacter::StartSprint() { SetSprinting(true); }
void AWayfarerCharacter::StopSprint()  { SetSprinting(false); }

void AWayfarerCharacter::StartCrouch() { Crouch(); }
void AWayfarerCharacter::StopCrouch()  { UnCrouch(); }

void AWayfarerCharacter::SetSprinting(bool bNewSprinting)
{
	// Predicted gate: an exhausted character can't start sprinting.
	if (bNewSprinting && Stamina && !Stamina->HasStamina())
	{
		return;
	}

	if (IsLocallyControlled() && !HasAuthority())
	{
		ServerSetSprinting(bNewSprinting);
	}

	bIsSprinting = bNewSprinting;
	ApplySprintState();
}

void AWayfarerCharacter::ServerSetSprinting_Implementation(bool bNewSprinting)
{
	bIsSprinting = bNewSprinting;
	ApplySprintState();
}

void AWayfarerCharacter::OnRep_IsSprinting()
{
	ApplySprintState();
}

void AWayfarerCharacter::ApplySprintState()
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
	}
}

void AWayfarerCharacter::ToggleCamera()
{
	bFirstPerson = !bFirstPerson;
	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = bFirstPerson ? 0.f : ThirdPersonArmLength;
	}
}
