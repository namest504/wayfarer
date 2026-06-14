// Copyright (c) Wayfarer. Player character — third/first-person, networked.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "WayfarerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UStaminaComponent;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogWayfarer, Log, All);

/**
 * The Wayfarer — player avatar.
 *
 * Base locomotion replicates "for free" via the engine CharacterMovementComponent
 * (server-authoritative with client prediction). Sprint is layered on top with a
 * replicated flag + stamina; custom traversal (climb/glide) comes later via a
 * UWayfarerMovementComponent subclass (see docs/02-technical-design.md).
 */
UCLASS()
class WAYFARER_API AWayfarerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AWayfarerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// --- Input handlers ---
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void StartCrouch();
	void StopCrouch();
	void ToggleCamera();

	// --- Sprint (networked) ---
	void SetSprinting(bool bNewSprinting);
	void ApplySprintState();

	UFUNCTION(Server, Reliable)
	void ServerSetSprinting(bool bNewSprinting);

	UFUNCTION()
	void OnRep_IsSprinting();

	// --- Components ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Traversal")
	TObjectPtr<UStaminaComponent> Stamina;

	// --- Tunables ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement") float WalkSpeed = 500.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement") float SprintSpeed = 850.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Camera") float ThirdPersonArmLength = 400.f;

	// --- State ---
	UPROPERTY(ReplicatedUsing=OnRep_IsSprinting)
	bool bIsSprinting = false;

	bool bFirstPerson = false;

	// --- Input assets (assign in the BP subclass; see docs/05) ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputMappingContext> DefaultMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> SprintAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> CrouchAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input") TObjectPtr<UInputAction> ToggleCameraAction;
};
