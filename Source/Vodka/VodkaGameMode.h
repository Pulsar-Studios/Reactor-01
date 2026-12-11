// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ReactorSubsystem.h"
#include "VodkaGameStateBase.h"
#include "GameFramework/GameModeBase.h"
#include "VodkaGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class AVodkaGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVodkaGameMode();
	
	UFUNCTION(BlueprintCallable, Category = "Quota")
	void StartShift();
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Quota")
	float BaseQuota = 1000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Quota")
	float QuotaMultiplierPerDay = 1.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Quota")
	float ShiftDurationSeconds = 300.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Quota")
	float BonusRate = 0.05f;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Quota")
	void OnQuotaMet();

	UFUNCTION(BlueprintImplementableEvent, Category = "Quota")
	void OnQuotaFailed();
	
private:
	
	UPROPERTY()
	TObjectPtr<AVodkaGameStateBase> CachedGameState;
	
	UPROPERTY()
	TObjectPtr<UReactorSubsystem> CachedReactor;
	
	FTimerHandle ShiftTimerHandle;
	

	void UpdateShift();
	void EndShift();
};



