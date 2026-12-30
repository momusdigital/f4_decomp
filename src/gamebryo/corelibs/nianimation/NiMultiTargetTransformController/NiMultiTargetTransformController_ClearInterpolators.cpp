#include "f4_common.h"
#include <intrin.h>
#include "types/MemoryManager.h"
#include "NiAVObject.h"
#include "types/NiInterpController.h"
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);

class NiBlendTransformInterpolator {
    long m_uiRefCount;
    char interpolatorState[60];
public:
    NiBlendTransformInterpolator();
    virtual ~NiBlendTransformInterpolator();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};
extern void operator_delete_array(void *apPtr);
inline void operator delete[](void *apPtr) { operator_delete_array(apPtr); }
inline void *operator new[](size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 0, false);
}
class NiMultiTargetTransformController : public NiInterpController {
    NiBlendTransformInterpolator *m_pkBlendInterps;
    NiAVObject **m_ppkTargets;
    unsigned short m_usNumInterps;
public:
    void ClearInterpolators();
};

// src: PC_PDB_2019 0x141c1ca00
void NiMultiTargetTransformController::ClearInterpolators() {
    if (!m_usNumInterps || !m_pkBlendInterps)
        return;
    delete[] m_pkBlendInterps;
    m_pkBlendInterps = new NiBlendTransformInterpolator[m_usNumInterps];
    for (unsigned short us = 0; us < m_usNumInterps; ++us)
        m_pkBlendInterps[us].IncRefCount();
    memset(m_ppkTargets, 0, m_usNumInterps * sizeof(*m_ppkTargets));
}
