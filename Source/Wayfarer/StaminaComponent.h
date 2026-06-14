// Copyright (c) Wayfarer. Server-authoritative, replicated stamina resource.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float, NewPercent);

/**
 * Stamina gates sprint now, and climb/glide later. The server owns the value and
 * replicates it; clients read it for UI and predicted gating. Drain/regen is driven
 * by the owning character calling SetDraining() on the server each tick.
 */
UCLASS(ClassGroup=(Wayfarer), meta=(BlueprintSpawnableComponent))
class WAYFARER_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStaminaComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Server-only: set whether stamina is currently draining (sprinting/climbing/gliding). */
	void SetDraining(bool bNewDraining);

	UFUNCTION(BlueprintPure, Category="Stamina")
	bool HasStamina() const { return Stamina > KINDA_SMALL_NUMBER; }

	UFUNCTION(BlueprintPure, Category="Stamina")
	float GetStamina() const { return Stamina; }

	UFUNCTION(BlueprintPure, Category="Stamina")
	float GetStaminaPercent() const { return MaxStamina > 0.f ? Stamina / MaxStamina : 0.f; }

	/** Fires on every stamina change (server locally + clients via OnRep) — bind UI here. */
	UPROPERTY(BlueprintAssignable, Category="Stamina")
	FOnStaminaChanged OnStaminaChanged;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category="Stamina") float MaxStamina = 100.f;
	UPROPERTY(EditAnywhere, Category="Stamina") float DrainRate = 25.f;   // per second
	UPROPERTY(EditAnywhere, Category="Stamina") float RegenRate = 18.f;   // per second
	UPROPERTY(EditAnywhere, Category="Stamina") float RegenDelay = 0.8f;  // seconds after last drain

	UPROPERTY(ReplicatedUsing=OnRep_Stamina) float Stamina = 100.f;

	UFUNCTION()
	void OnRep_Stamina();

private:
	bool bDraining = false;
	float TimeSinceDrain = 0.f;
};
