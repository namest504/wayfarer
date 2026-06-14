// Copyright (c) Wayfarer. Stamina component implementation.

#include "StaminaComponent.h"
#include "Net/UnrealNetwork.h"

UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	Stamina = MaxStamina;
}

void UStaminaComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UStaminaComponent, Stamina);
}

void UStaminaComponent::SetDraining(bool bNewDraining)
{
	bDraining = bNewDraining;
}

void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Stamina is server-authoritative; clients just receive the replicated value.
	if (GetOwnerRole() != ROLE_Authority)
	{
		return;
	}

	const float Previous = Stamina;

	if (bDraining)
	{
		Stamina = FMath::Max(0.f, Stamina - DrainRate * DeltaTime);
		TimeSinceDrain = 0.f;
	}
	else
	{
		TimeSinceDrain += DeltaTime;
		if (TimeSinceDrain >= RegenDelay && Stamina < MaxStamina)
		{
			Stamina = FMath::Min(MaxStamina, Stamina + RegenRate * DeltaTime);
		}
	}

	if (!FMath::IsNearlyEqual(Previous, Stamina))
	{
		// OnRep won't fire on the server, so broadcast here for a listen-server host.
		OnStaminaChanged.Broadcast(GetStaminaPercent());
	}
}

void UStaminaComponent::OnRep_Stamina()
{
	OnStaminaChanged.Broadcast(GetStaminaPercent());
}
