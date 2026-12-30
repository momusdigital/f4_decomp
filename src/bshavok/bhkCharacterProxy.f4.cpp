// Functions of bshavok/bhkCharacterProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x141e1cf30  bshavok/bhkCharacterProxy.cpp:67
// src: PC_PDB_2019 0x141e1cf30

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct hknpCharacterProxyCinfo;
class bhkCharacterProxy;


class hknpCharacterProxy : public hkReferencedObject {
public:
    hknpCharacterProxy(const hknpCharacterProxyCinfo& arInfo);

    unsigned char unknown10[0xd0 - 0x10];
    hkVector4f kVectorD0;                     // 0xd0
    unsigned char unknownE0[0x130 - 0xe0];
};

class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
    hknpBSCharacterProxy(const hknpCharacterProxyCinfo& arInfo) : hknpCharacterProxy(arInfo), pOwner(0)
    {
        kVectorD0.set(0.0f, 0.0f, 1.0f, 0.0f);
        bFlag = false;
    }
    virtual ~hknpBSCharacterProxy();

    bhkCharacterProxy* pOwner;   // 0x130
    bool bFlag;                  // 0x138
};

class bhkCharacterProxy : public NiObject {
public:
    void Init(const hknpCharacterProxyCinfo& arInfo);

    hkRefPtr<hkReferencedObject> spProxyNP;   // 0x10
};

void bhkCharacterProxy::Init(const hknpCharacterProxyCinfo& arInfo)
{
    MemoryContextScope Context(0x38);
    hknpBSCharacterProxy* pProxy = new hknpBSCharacterProxy(arInfo);
    pProxy->pOwner = this;
    spProxyNP.setAndDontIncrementRefCount(pProxy);
}
