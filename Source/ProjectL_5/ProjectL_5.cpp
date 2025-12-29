// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectL_5.h"
#include "Modules/ModuleManager.h"

void FProjectL_5Module::StartupModule()
{
	const FString ShaderDir = FPaths::Combine(FPaths::ProjectDir(), TEXT("Shaders"));
	AddShaderSourceDirectoryMapping(TEXT("/ProjectL_5"), ShaderDir);
}

void FProjectL_5Module::ShutdownModule()
{
}

IMPLEMENT_PRIMARY_GAME_MODULE(FProjectL_5Module, ProjectL_5, "ProjectL_5");
