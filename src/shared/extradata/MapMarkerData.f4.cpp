// Functions of shared/extradata/MapMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "shared/BGSLocalizedString.h"

// @f4 0x1400de9f0  shared/extradata/MapMarkerData.cpp:233
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetLocationName(const char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetLocationName(const char* apName)
{
    MemoryContextScope context(98);
    bGSLocalizedString.SetString(apName);
}
