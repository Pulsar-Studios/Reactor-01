// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "ReactorSubsystem.generated.h"
/**
 * 
 */
UCLASS()
class VODKA_API UReactorSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
public:	
	
	
	// Read-onlys  
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor")
	float coreTemperature = 25.0f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor")
	float steamGeneration = 0.0f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor")
	float electricalOutput = 0.0f;
	
	// Player-controlled
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float controlRodWithdrawal = 0.4f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float coolantFlow = 0.7f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float condenserCoolingEffectiveness = 0.5f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float feedwaterSupplyRateMultiplier = 0.5f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float turbineThrottle = 0.5f;
	
	// Everything else
private:
	
	float maxThermalOutput = 1000.0f; // MW
	float targetThermal = 0.0f;
	float maxHeatRemoval = 420.0f;
	float activeCoolingTempPull = 182.0f;
	float maxExtraCoreHeat = 250.0f;
	float currentCondenserBackheatOffset = 45.0f;
	float ambientTemperature = 25.0f;
	float coreTemperatureGain = 0.65f;
	float equilibriumTemperature = 88.0f;
	float coreThermalResponseRate = 0.4f;
	float boilTemperature = 100.0f;
	float fullSteamRateTemperature = 200.0f;
	float maxSteamOutputRate = 1500.f;
	float targetSteamOutputRate = 0.0f;
	float steamLoopResponseRate = 0.6f;
	float efficiency = 0.6f;
	float maxElectricalOutput = 2000.0f;
	float targetElectricalOutput = 0.0f;
	float electricalResponseRate = 1.2f;
	
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;
};
