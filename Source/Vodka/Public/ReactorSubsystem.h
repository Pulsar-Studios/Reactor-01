// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "ReactorSubsystem.generated.h"
/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnControlRodFailedSignature, FString, Rod);
UCLASS(BlueprintType)
class VODKA_API UReactorSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()
	
public:	
	
	TArray<bool> controlRods;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
	int turbineEfficiency;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
    int coolantEffectiveness;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Reactor")
    int equipmentReliability;
	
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
	
	UPROPERTY(BlueprintAssignable, Category = "Reactor|Events")
	FOnControlRodFailedSignature OnControlRodFailed;
	
	// Everything else
private:
	
	float ambientTemperature = 25.0f;
	float equilibriumTemperature = 88.0f;
	float coreThermalResponseRate = 0.4f;
	float maxElectricalOutput = 2000.0f;
	float targetElectricalOutput = 0.0f;
	float electricalResponseRate = 1.2f;
	float counter = 0.0f;
	
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool IsTickable() const override;
	
	void FailControlRod();

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
};
