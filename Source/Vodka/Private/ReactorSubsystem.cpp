// Fill out your copyright notice in the Description page of Project Settings.


#include "ReactorSubsystem.h"

#include "Kismet/GameplayStatics.h"


void UReactorSubsystem::FailControlRod(FString letter, FString number)
{
	int32 L = FMath::Clamp(letter[0] - 'A', 0, 8);
	int32 index = RowOffsets[L] + (number[0] - '0') - 1;
		
	
	if (!controlRods[index])
	{
		FailControlRod();
	}
	
	controlRods[index] = false;
	
	FString failed = FString::Printf(TEXT("%c%c"), letter[0], number[0]);

	OnControlRodFailed.Broadcast(failed);
}

bool UReactorSubsystem::GetControlRod(FString letter, FString number)
{
	int32 L = FMath::Clamp(letter[0] - 'A', 0, 8);
	int32 index = RowOffsets[L] + (number[0] - '0') - 1;
	
	return controlRods[index];
}

void UReactorSubsystem::TurbineRepaired()
{
	OnTurbineRepaired.Broadcast();
}

void UReactorSubsystem::ResetReactor()
{
	canFail = true;
	canMeltDown = true;
	controlFailureCounter = 0;
	counter = 0;
	feedwaterSupplyFailed = false;
	condenserCoolingFailed = false;
	coolantFailed = false;
	turbineFailed = false;
	
	feedwaterSupplyStress = 0.0f;
	condenserCoolingStress = 0.0f;
	coolantStress = 0.0f;
	turbineStress = 0.0f;
	
	controlRodHasFailed = false;
	
	controlRodWithdrawal = 0.0f;
	turbineThrottle = 0.0f;
	condenserCoolingEffectiveness = 0.0f;
	coolantEffectiveness = 0.0f;
	feedwaterSupplyRateMultiplier = 0.0f;
	
	powerOutage = false;
	
	for (auto& rod : controlRods)
	{
		rod = true;
	}
	
	meltingDown = false;
	electricalOutput = 0.0f;
	coreTemperature = 25.0f;
	
	nuclearWaste = 0.0f;
	
	gameState = GetWorld()->GetGameState<AVodkaGameStateBase>();
}

void UReactorSubsystem::Tick(float DeltaTime)
{
	if (UGameplayStatics::GetCurrentLevelName(this, true) == "Lvl_GraphicsMenu") return;
	if (DeltaTime <= 0.0f)
	{
		return;
	}
	
	nuclearWaste += DeltaTime / 120.0f;
	if (nuclearWaste >= 1.0f)
	{
		nuclearWaste = 1.0f;
	}
	
	controlFailureCounter += DeltaTime;
	counter += DeltaTime;
	
	if (!feedwaterSupplyFailed) feedwaterSupplyStress += DeltaTime * FMath::Pow(1 + feedwaterSupplyRateMultiplier, 2.0f);
		
	if (!turbineFailed) turbineStress += DeltaTime * FMath::Pow(1 + turbineThrottle, 2.0f);
	if (!condenserCoolingFailed) condenserCoolingStress += DeltaTime * FMath::Pow(1 + condenserCoolingEffectiveness, 2.0f);
	if (!coolantFailed) coolantStress += DeltaTime * FMath::Pow(1 + coolantEffectiveness, 2.0f);
	
	
	
	int count = 0;
	for (int i = 0; i < controlRods.Num(); ++i)
	{
			if (!controlRods[i])
			{
				count++;
			}
	}
	controlRodHasFailed = (count > 0);
	
	float control = controlRodWithdrawal * 2000.0f;
	control += (control / 69) * count; 
	

	
	float rawTargetTemp = (control)
	- ((coolantFlow + static_cast<float>(coolantEffectiveness) / 5 * !coolantFailed * !meltingDown) * 400.0f)
	- (feedwaterSupplyRateMultiplier * 200.0f * !feedwaterSupplyFailed * !meltingDown)
	- (condenserCoolingEffectiveness * 150.0f * !condenserCoolingFailed * !meltingDown);
	
	if (controlRodWithdrawal >= 0.7)
	{
		control += (1 - controlRodWithdrawal) * (rawTargetTemp / 300) * 20; 
	}
	
	rawTargetTemp = (control)
	- ((coolantFlow + static_cast<float>(coolantEffectiveness) / 5 * !coolantFailed * !meltingDown) * 400.0f)
	- (feedwaterSupplyRateMultiplier * 200.0f * !feedwaterSupplyFailed * !meltingDown)
	- (condenserCoolingEffectiveness * 150.0f * !condenserCoolingFailed * !meltingDown);

	equilibriumTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), rawTargetTemp);


	const float coreAlpha = 1.0f - FMath::Exp(-coreThermalResponseRate * DeltaTime);
	coreTemperature += (equilibriumTemperature - coreTemperature) * coreAlpha;
	coreTemperature = FMath::Max(FMath::Max(0.0f, ambientTemperature), coreTemperature);
	
	if (coreTemperature >= 1800.0f && !meltingDown && canMeltDown)
	{
		meltingDown = true;
		powerOutage = true;
		OnMeltdown.Broadcast();
	}

	float rawTargetPower = 0.0f;
	if (coreTemperature > 100.0f)
	{
		rawTargetPower = (FMath::Pow(coreTemperature, 1.05f) * ((1.0f + turbineThrottle + (float)turbineEfficiency / 5) * !turbineFailed)) / 2;
		if (nuclearWaste >= 0.75f)
		{
			rawTargetPower /= (nuclearWaste * 4);
		}
		
	}

	targetElectricalOutput = FMath::Clamp(rawTargetPower, 0.0f, 99999);

	const float electricityAlpha = 1.0f - FMath::Exp(-electricalResponseRate * DeltaTime);
	electricalOutput += (targetElectricalOutput - electricalOutput) * electricityAlpha;
	electricalOutput = FMath::Clamp(electricalOutput, 0.0f, 99999);
	
	if (controlFailureCounter >= 25.0f && canFail)
	{
		int32 ControlRodFailure = FMath::RandRange(0, 9*static_cast<int>(controlRodWithdrawal) + equipmentReliability);
		
		if (ControlRodFailure == 0)
		{
			FailControlRod();
		}
		
		controlFailureCounter = 0.0f;
	}
	
	if (counter >= FMath::Clamp((7.0f - gameState->CurrentDay), 0, 9999) && canFail)
	{
		int toFail = FMath::RandRange(0, 3);

		switch (toFail)
		{
		case 0:
			{
				if (turbineStress >= 60.0f) turbineFailed = true;
				int num = FMath::RandRange(FMath::RoundToInt(turbineStress), 60);
				if (num == 60) turbineFailed = true;
				OnTurbineFailed.Broadcast();
				turbineStress = 0.0f;
				// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Turbine Failed"));
			break;
			}
		case 1:
			{
				if (coolantStress >= 70.0f) coolantFailed = true;
				int num = FMath::RandRange(FMath::RoundToInt(coolantStress), 70);
				if (num == 70) coolantFailed = true;
				coolantStress = 0.0f;
				// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Coolant Failed"));
				break;
			}
		case 2:
			{
				if (feedwaterSupplyStress >= 50.0f) feedwaterSupplyFailed = true;
				int num = FMath::RandRange(FMath::RoundToInt(feedwaterSupplyStress), 50);
				if (num == 50) feedwaterSupplyFailed = true;
				feedwaterSupplyStress = 0.0f;
				// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Feedwater Failed"));
				break;
			}
		case 3:
			{
				if (condenserCoolingStress >= 80.0f) condenserCoolingFailed = true;
				int num = FMath::RandRange(FMath::RoundToInt(condenserCoolingStress), 80);
				if (num == 80) condenserCoolingFailed = true;
				condenserCoolingStress = 0.0f;
				// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Condenser Failed"));
				break;
			}
		}
		counter = 0.0f;
	}
	powerCounter += DeltaTime;
	if (powerCounter >= 70.0f && canFail)
	{
		powerCounter = 0.0f;
		int32 PowerOutage = FMath::RandRange(0, 1);
		if (PowerOutage == 0)
		{
			powerOutage = true;

		}
	}
	
}

void UReactorSubsystem::FailControlRod()
{
		bool bah = true;
		for (int i = 0; i < 69; i++)
		{
			if (controlRods[i] == true)
			{
				bah = false;
			}
		}
	if (bah) return;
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
	
		int32 L = FMath::Clamp(letter - 'A', 0, 8);
		int32 index = RowOffsets[L] + (num - '0') - 1;
		
	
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
