// Fill out your copyright notice in the Description page of Project Settings.


#include "ReactorSubsystem.h"


void UReactorSubsystem::Tick(float DeltaTime)
{
	if (DeltaTime <= 0.0f)
	{
		return;
	}
	
	counter += DeltaTime;
	
	int count = 0;
	for (int i = 0; i < controlRods.Num(); ++i)
	{
			if (!controlRods[i])
			{
				count++;
			}
	}
	
	float control = controlRodWithdrawal * 2000.0f;
	control += (control / 69) * count; 
	
	const float rawTargetTemp = (control)
	- ((coolantFlow + static_cast<float>(coolantEffectiveness) / 5) * 400.0f)
	- (feedwaterSupplyRateMultiplier * 200.0f)
	- (condenserCoolingEffectiveness * 150.0f);

	equilibriumTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), rawTargetTemp);


	const float coreAlpha = 1.0f - FMath::Exp(-coreThermalResponseRate * DeltaTime);
	coreTemperature += (equilibriumTemperature - coreTemperature) * coreAlpha;
	coreTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), coreTemperature);

	float rawTargetPower = 0.0f;
	if (coreTemperature > 100.0f)
	{
		rawTargetPower = (FMath::Pow(coreTemperature, 1.05f) * (1.0f + turbineThrottle + (float)turbineEfficiency / 5));

	}

	targetElectricalOutput = FMath::Clamp(rawTargetPower, 0.0f, maxElectricalOutput);

	const float electricityAlpha = 1.0f - FMath::Exp(-electricalResponseRate * DeltaTime);
	electricalOutput += (targetElectricalOutput - electricalOutput) * electricityAlpha;
	electricalOutput = FMath::Clamp(electricalOutput, 0.0f, maxElectricalOutput);
	
	if (counter >= 5.0f)
	{
		int32 ControlRodFailure = FMath::RandRange(0, 9*static_cast<int>(controlRodWithdrawal) + equipmentReliability);
		
		if (ControlRodFailure == 0)
		{
			FailControlRod();
		}
		
		counter = 0.0f;
	}
}

void UReactorSubsystem::FailControlRod()
{
		char letter = 64 + FMath::RandRange(1, 9);
		char num;
		if (letter == 'A' || letter == 'I')
		{
			num = '0' + FMath::RandRange(1, 5);
		} 
		else if (letter == 'B' || letter == 'H')
		{
			num = '0' + FMath::RandRange(1, 7);
		}
		else
		{
			num = '0' + FMath::RandRange(1, 9);
		}
	
		int32 L = letter - 'A';
        int32 numVal = num - '0';
        int32 baseOffset = 5 * FMath::Min(L, 1) + 7 * FMath::Max(FMath::Min(L - 1, 1), 0) + 9 * FMath::Max(FMath::Min(L - 2, 5), 0) + 7 * FMath::Max(L - 7, 0) - 7 * FMath::Max(L - 8, 0);
        int32 index = baseOffset + (numVal - 1);
	
		if (!controlRods[index])
		{
			FailControlRod();
		}
	
		controlRods[index] = false;
	
		FString failed = FString::Printf(TEXT("%c%c"), letter, num);
		OnControlRodFailed.Broadcast(failed);
}

bool UReactorSubsystem::IsTickable() const
{
	return !IsTemplate();
}

void UReactorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	controlRods.Init(true, 69);
}

TStatId UReactorSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UReactorSubsystem, STATGROUP_Tickables);
}
