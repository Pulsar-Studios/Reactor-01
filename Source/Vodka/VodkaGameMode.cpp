// Copyright Epic Games, Inc. All Rights Reserved.

#include "VodkaGameMode.h"

#include "EconomySubsystem.h"
#include "VodkaGameStateBase.h"
#include "ReactorSubsystem.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"

AVodkaGameMode::AVodkaGameMode()
{
	GameStateClass = AVodkaGameStateBase::StaticClass();
}

void AVodkaGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	CachedGameState = GetGameState<AVodkaGameStateBase>();
	if (UGameInstance* GI = GetGameInstance())
	{
		CachedReactor = GI->GetSubsystem<UReactorSubsystem>();
	}
	
	CachedGameState->BonusRate = BonusRate;
	
	StartShift();
}

void AVodkaGameMode::StartShift()
{
	if (!CachedGameState) return;
	
	CachedGameState->CurrentPower = 0.0f;
	CachedGameState->TargetQuota = BaseQuota * FMath::Pow(QuotaMultiplierPerDay, CachedGameState->CurrentDay - 1);
	CachedGameState->TimeRemaining = ShiftDurationSeconds;
	
	GetWorldTimerManager().SetTimer(ShiftTimerHandle, this, &AVodkaGameMode::UpdateShift, 1.0f, true);
}

void AVodkaGameMode::UpdateShift()
{
	if (!CachedGameState) return;
	
	if (CachedReactor)
	{
		CachedGameState->CurrentPower += CachedReactor->electricalOutput / 120.0f;
	}
	
	CachedGameState->TimeRemaining -= 1.0f;
	if (CachedGameState->TimeRemaining <= 0.0f)
	{
		CachedGameState->TimeRemaining = 0.0f;
		GetWorldTimerManager().ClearTimer(ShiftTimerHandle);
		EndShift();
	}
}

void AVodkaGameMode::EndShift()
{
	if (!CachedGameState) return;
	
	if (CachedGameState->CurrentPower >= CachedGameState->TargetQuota)
	{
		if (UGameInstance* GI = GetGameInstance())
		{
			GI->GetSubsystem<UEconomySubsystem>()->money += (CachedGameState->CurrentDay) * 40 + ((CachedGameState->CurrentPower - CachedGameState->TargetQuota) * CachedGameState->BonusRate);
			FString str = FString::Printf(TEXT("Money made: %d"), GI->GetSubsystem<UEconomySubsystem>()->money);
			FString str1 = FString::Printf(TEXT("Money made: %d"), GI->GetSubsystem<UEconomySubsystem>()->money);
		}
		CachedGameState->CurrentDay += 1;
		OnQuotaMet();
	}
	else
	{
		OnQuotaFailed();
	}
}
