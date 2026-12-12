// Fill out your copyright notice in the Description page of Project Settings.


#include "ShaderCompilation.h"
#include "ShaderPipelineCache.h"

int32 UShaderCompilation::GetRemainingShaderCompiles()
{
	return FShaderPipelineCache::NumPrecompilesRemaining();
}

void UShaderCompilation::SetFast()
{
	FShaderPipelineCache::SetBatchMode(FShaderPipelineCache::BatchMode::Fast);
}
