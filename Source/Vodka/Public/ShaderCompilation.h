// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ShaderCompilation.generated.h"

/**
 * 
 */
UCLASS()
class VODKA_API UShaderCompilation : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category = "Shaders")
	static int32 GetRemainingShaderCompiles();
	
	UFUNCTION(BlueprintCallable, Category = "Shaders")
	static void SetFast();
};
