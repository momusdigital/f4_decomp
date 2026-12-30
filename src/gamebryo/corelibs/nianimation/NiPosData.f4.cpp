// Functions of gamebryo/corelibs/nianimation/NiPosData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "types/NiPosKey.h"

// @f4 0x141c2fea0  gamebryo/corelibs/nianimation/NiPosData.cpp:24
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects
// NiPosData's key delete functions, indexed by key type
typedef void (*NiKeyDeleteFunction)(void* keys) throw();
extern NiKeyDeleteFunction NiAnimationKey_ms_deletes_6[];

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// src: RTTI (NiPosData): animation keys of one key type
class NiPosData : public NiRefObject {
public:
    virtual ~NiPosData();

    uint32_t m_uiNumKeys;
    NiPosKey* m_pKeys;
    int32_t m_eType;
};

// src: RTTI (NiPosData vtable, then NiRefObject's)
NiPosData::~NiPosData()
{
    if (m_pKeys)
        NiAnimationKey_ms_deletes_6[m_eType](m_pKeys);
}
