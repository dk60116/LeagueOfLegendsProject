#include "Shader/FFogOfWarComputeShader.h"
#include "RenderGraphUtils.h"

IMPLEMENT_GLOBAL_SHADER(FFogOfWarComputeShader, "/ProjectL_5/ComputeShader/FogOfWarCS.usf", "MainCS", SF_Compute);
