// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "VodkaGameStateBase.h"
#include "ReactorSubsystem.generated.h"
/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnControlRodFailedSignature, FString, Rod);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTurbineFailedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTurbineRepairedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMeltdownSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPauseSignature);
UCLASS(BlueprintType)
class VODKA_API UReactorSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
public:	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool canMeltDown = true;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float nuclearWaste = 0.0f;
	
	UFUNCTION(BlueprintCallable, Category = "Reactor")
	void ResetReactor();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	int controlRodStock = 3;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor")
	bool controlRodHasFailed = false;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor")
	TArray<int32> RowOffsets = { 0, 5, 12, 21, 30, 39, 48, 57, 64 };
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	TArray<bool> controlRods;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool turbineFailed = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool feedwaterSupplyFailed = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool coolantFailed = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool condenserCoolingFailed = false;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	int turbineEfficiency;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
    int coolantEffectiveness;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
    int equipmentReliability;
	
	// Read-onlys  
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	bool canFail = true;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float coreTemperature = 25.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float electricalOutput = 0.0f;
	
	// Player-controlled
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float controlRodWithdrawal = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float coolantFlow = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float condenserCoolingEffectiveness = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float feedwaterSupplyRateMultiplier = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	float turbineThrottle = 0.0f;
	
	UPROPERTY(BlueprintAssignable, Category = "Reactor|Events")
	FOnControlRodFailedSignature OnControlRodFailed;
	
	UPROPERTY(BlueprintAssignable, Category = "Reactor|Events")
	FTurbineFailedSignature OnTurbineFailed;
	
	UPROPERTY(BlueprintAssignable, Category = "Reactor|Events")
	FTurbineRepairedSignature OnTurbineRepaired;
	
	UPROPERTY(BlueprintAssignable, Category = "Reactor|Events")
	FMeltdownSignature OnMeltdown;
	
	UFUNCTION(BlueprintCallable, Category = "Reactor|Events")
	void FailControlRod(FString letter, FString number);
	
	UFUNCTION(BlueprintCallable, Category = "Reactor|Events")
	bool GetControlRod(FString letter, FString number);
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Reactor|Events")
	bool meltingDown = false;
	
	UFUNCTION(BlueprintCallable, Category = "Reactor|Events")
	void TurbineRepaired();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor|Events")
	bool powerOutage;
	
	
	// Everything else
private:
	
	float ambientTemperature = 25.0f;
	float equilibriumTemperature = 88.0f;
	float coreThermalResponseRate = 0.4f;
	float maxElectricalOutput = 2000.0f;
	float targetElectricalOutput = 0.0f;
	float electricalResponseRate = 1.2f;
	float controlFailureCounter = 0.0f;
	float counter = 0.0f;
	
	AVodkaGameStateBase* gameState = nullptr;
	
	float turbineStress = 0.0f;
	float coolantStress = 0.0f;
	float condenserCoolingStress = 0.0f;
	float feedwaterSupplyStress = 0.0f;
	float powerCounter = 0.0f;
	
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;
	
	void FailControlRod();

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
};
