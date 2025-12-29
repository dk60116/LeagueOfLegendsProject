#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FProjectL_5Module : public FDefaultGameModuleImpl
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};

