// Functions of shared/sky/Sun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "types/NiCamera.h"
#include "types/SkyObject.h"

// @f4 0x1406599a0  shared/sky/Sun.cpp:71
namespace ns_Sun_ctor {
struct NiNode {
    virtual void Unused() = 0;
    virtual void DeleteThis() = 0;
    uint32_t m_uiRefCount;
};

struct NullRef {
    NiNode* p;
    NullRef() : p(0) {}
};

class SunBase_SkyObject_ctor {
public:
    SunBase_SkyObject_ctor();
    virtual ~SunBase_SkyObject_ctor();
};

static inline void Release(NiNode*& slot)
{
    NiNode* old = slot;
    if (old) {
        slot = 0;
        uint32_t n = _InterlockedDecrement((long*)&old->m_uiRefCount);
        if (n == 0)
            old->DeleteThis();
    }
}

class Sun : public SunBase_SkyObject_ctor {
public:
    Sun();
    virtual ~Sun();

    NiNode* texture08;
    NullRef unk10;
    NullRef unk18;
    NullRef unk20;
    NullRef unk28;
    NullRef unk30;
    NullRef unk38;
    NullRef unk40;
    uint32_t fGlareScale;
    uint8_t bDoOcclusionTests;
    NullRef unk50;
};

Sun::Sun()

{
    Release(texture08);
    Release(unk10.p);
    Release(unk18.p);
    Release(unk20.p);
    Release(unk28.p);
    Release(unk30.p);
    Release(unk38.p);
    Release(unk40.p);
    fGlareScale = 0;
    bDoOcclusionTests = 0;
}
}   // namespace ns_Sun_ctor

// @f4 0x14065b8d0  shared/sky/Sun.cpp:558
namespace ns_Sun_CalculateSunGlare {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }


class BSGeometry
{
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot2();
    virtual void Slot3();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetFlag(bool abFlag);    // 0x168
};

class BSTriShape : public BSGeometry
{
};

class BSShaderAccumulator
{
public:
    virtual ~BSShaderAccumulator();
    virtual void DeleteThis() throw();
    void DoSunOcclusionQueury(BSGeometry* apGeometry, unsigned int aiTestNumber, NiCamera* apCamera);
    volatile long refCount;           // 0x08
};

struct NiPointer_BSShaderAccumulator
{
    BSShaderAccumulator* ptr;
    NiPointer_BSShaderAccumulator& operator=(BSShaderAccumulator* p)
    {
        BSShaderAccumulator* old = ptr;
        if (old != p)
        {
            if (p)
                AtomicIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};


class Sun : public SkyObject
{
public:
    void CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera);

    char pad10[0x28 - 0x10];
    BSTriShape* spSunQuery;                     // 0x28
    char pad30[0x4c - 0x30];
    bool bDoOcclusionTests;                     // 0x4c
    char pad4d[0x50 - 0x4d];
    NiPointer_BSShaderAccumulator spSunAccumulator;   // 0x50
};

// src: PC_PDB_2019 0x14065b8d0
void Sun::CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera)
{
    ScopedMemoryContext context(0x5a);
    if (spSunQuery && bDoOcclusionTests && apAccumulator)
    {
        spSunAccumulator = apAccumulator;
        BSTriShape* query = spSunQuery;
        query->SetFlag(false);
        apAccumulator->DoSunOcclusionQueury(query, aiTestNumber, apCamera);
        query->SetFlag(true);
    }
}
}   // namespace ns_Sun_CalculateSunGlare

// @f4 0x1429dbfe0  shared/sky/Sun.cpp:62
namespace ns_init_fSunDirXExtreme {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace ns_init_fSunDirXExtreme

// @f4 0x142b71a50
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
