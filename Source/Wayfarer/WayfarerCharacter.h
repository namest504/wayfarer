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
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogWayfarer, Log, All);

/**
 * The Wayfarer — player avatar.
 *
 * Movement replicates "for free" via the engine's CharacterMovementComponent
 * (server-authoritative with client prediction). Custom traversal (climb/glide)
 * will be layered on later via a UWayfarerMovementComponent subclass; see
 * docs/02-technical-design.md for the network-prediction plan.
 */
UCLASS()
class WAYFARER_API AWayfarerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AWayfarerCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Movement input (forward/right, camera-relative). */
	void Move(const FInputActionValue& Value);

	/** Look input (mouse / right stick). */
	void Look(const FInputActionValue& Value);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Default input mapping context, assigned in the BP subclass. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;
};
