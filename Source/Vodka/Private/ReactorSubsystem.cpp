// Fill out your copyright notice in the Description page of Project Settings.


#include "ReactorSubsystem.h"
  
void UReactorSubsystem::Tick(float DeltaTime)
{
	if (DeltaTime <= 0.0f)
	{
		return;
	}
	
	const float rawTargetTemp = (controlRodWithdrawal * 2000.0f)
	- (coolantFlow * 400.0f)
	- (feedwaterSupplyRateMultiplier * 200.0f)
	- (condenserCoolingEffectiveness * 150.0f);

	equilibriumTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), rawTargetTemp);


	const float coreAlpha = 1.0f - FMath::Exp(-coreThermalResponseRate * DeltaTime);
	coreTemperature += (equilibriumTemperature - coreTemperature) * coreAlpha;
	coreTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), coreTemperature);

	float rawTargetPower = 0.0f;
	if (coreTemperature > 100.0f)
	{
		rawTargetPower = (FMath::Pow(coreTemperature, 1.1f) + (150.0f * turbineThrottle));

	}

	targetElectricalOutput = FMath::Clamp(rawTargetPower, 0.0f, maxElectricalOutput);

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
