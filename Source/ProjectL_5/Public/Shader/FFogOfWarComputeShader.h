#pragma once

#include "CoreMinimal.h"
#include "GlobalShader.h"
#include "ShaderParameterStruct.h"
#include "RenderGraphResources.h"

class PROJECTL_5_API FFogOfWarComputeShader : public FGlobalShader
{
public:
    DECLARE_GLOBAL_SHADER(FFogOfWarComputeShader);
    SHADER_USE_PARAMETER_STRUCT(FFogOfWarComputeShader, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER(uint32, GridWidth)
        SHADER_PARAMETER(uint32, GridHeight)

        SHADER_PARAMETER_RDG_BUFFER_SRV(Buffer<uint>, CellStates)
        SHADER_PARAMETER_RDG_BUFFER_SRV(StructuredBuffer<FFogObserverData>, Observers)
        SHADER_PARAMETER(uint32, NumObservers)
        SHADER_PARAMETER_RDG_TEXTURE_UAV(RWTexture2D<float4>, OutFogTexture)
    END_SHADER_PARAMETER_STRUCT()
};
