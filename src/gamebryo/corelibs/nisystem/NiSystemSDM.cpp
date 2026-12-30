// Functions of gamebryo/corelibs/nisystem/NiSystemSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b411a0  gamebryo/corelibs/nisystem/NiSystemSDM.cpp:45
namespace ns_NiSystemSDM_Init {
extern bool NiSystemSDM_ms_bInitialized;

void NiMemManager_SDMInit();
void NiSystemDesc_InitSystemDesc();

void NiSystemSDM_Init()
{
    if (!NiSystemSDM_ms_bInitialized) {
        NiSystemSDM_ms_bInitialized = true;
        NiMemManager_SDMInit();
        NiSystemDesc_InitSystemDesc();
    }
}
}   // namespace ns_NiSystemSDM_Init

// @f4 0x141b411d0  gamebryo/corelibs/nisystem/NiSystemSDM.cpp:60
extern uint8_t NiSystemSDM_ms_bInitialized;

void NiMemManager_SDMShutdown();
void NiSystemDesc_ShutdownSystemDesc();

void NiSystemSDM_Shutdown()
{
    if (NiSystemSDM_ms_bInitialized != 0) {
        NiSystemSDM_ms_bInitialized = 0;
        NiSystemDesc_ShutdownSystemDesc();
        NiMemManager_SDMShutdown();
    }
}
