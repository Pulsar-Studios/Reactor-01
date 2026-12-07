// Fill out your copyright notice in the Description page of Project Settings.


#include "ReactorSubsystem.h"
  
void UReactorSubsystem::Tick(float DeltaTime)
{
	if (DeltaTime <= 0.0f)
	{
		return;
	}
	
	targetThermal = controlRodWithdrawal * maxThermalOutput;
	activeCoolingTempPull = coolantFlow * maxHeatRemoval;
	currentCondenserBackheatOffset = FMath::Max(0.0f, (1.0f - condenserCoolingEffectiveness) * maxExtraCoreHeat);
	


	float baseEquilibrium = FMath::Max(
		ambientTemperature,
		ambientTemperature + (targetThermal * coreTemperatureGain) + currentCondenserBackheatOffset - activeCoolingTempPull
	);
	
	const float overheatAmount = FMath::Max(0.0f, coreTemperature - 600.0f);
	const float coolingDeficit = FMath::Clamp(1.0f - coolantFlow, 0.0f, 1.0f);
	
	
	const float gradualRunawayTarget = overheatAmount * 1.1f * coolingDeficit;

	equilibriumTemperature = FMath::Clamp(
		baseEquilibrium + gradualRunawayTarget,
		ambientTemperature,
		2500.0f
	);

	const float coreAlpha = 1.0f - FMath::Exp(-coreThermalResponseRate * DeltaTime);
	coreTemperature += (equilibriumTemperature - coreTemperature) * coreAlpha;
	coreTemperature = FMath::Max(ambientTemperature, coreTemperature);
	
	const float tempAboveBoil = FMath::Max(0.0f, coreTemperature - boilTemperature);
	const float steamRatio = (fullSteamRateTemperature > 0.0f) ? (tempAboveBoil / fullSteamRateTemperature) : 0.0f;
	targetSteamOutputRate = FMath::Clamp(steamRatio * maxSteamOutputRate * feedwaterSupplyRateMultiplier, 0.0f, maxSteamOutputRate);
	
	const float steamAlpha = 1.0f - FMath::Exp(-steamLoopResponseRate * DeltaTime);
	steamGeneration += (targetSteamOutputRate - steamGeneration) * steamAlpha;
	steamGeneration = FMath::Clamp(steamGeneration, 0.0f, maxSteamOutputRate);
	
	targetElectricalOutput = FMath::Clamp(steamGeneration * efficiency * turbineThrottle, 0.0f, maxElectricalOutput);
	
	const float electricityAlpha = 1.0f - FMath::Exp(-electricalResponseRate * DeltaTime);
	electricalOutput += (targetElectricalOutput - electricalOutput) * electricityAlpha;
	electricalOutput = FMath::Clamp(electricalOutput, 0.0f, maxElectricalOutput);
}

bool UReactorSubsystem::IsTickable() const
{
	return !IsTemplate();
}

TStatId UReactorSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UReactorSubsystem, STATGROUP_Tickables);
}
