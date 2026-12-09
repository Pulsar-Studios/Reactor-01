// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "VodkaGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class VODKA_API AVodkaGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly, Category = "Quota")
	float CurrentPower = 0.0f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Quota")
	float TargetQuota = 1000.0f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Quota")
	float TimeRemaining = 300.0f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Quota")
	int32 CurrentDay = 1;
	
	UPROPERTY(BlueprintReadOnly, Category = "Quota")
	float BonusRate = 0.05f;
};
