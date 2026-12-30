// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include "NiRefObject.h"
#include <math.h>
#include <cmath>
#include "MemoryManager.h"
#include "types/NiStream.h"
#include "types/NiFloatKey.h"
#include "types/NiBoolKey.h"
#include "types/NiFloatData.h"
#include "types/NiBoolData.h"

// @f4 0x141c5d050  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:879
namespace ns_NiPSysEmitterCtlr_CopyMembers {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern int (*imp_rand)(void);
extern const float real_38000100;
extern const float real_42c80000;

class NiInterpolator
{
public:
    virtual void v00();
    virtual void Destroy();
    volatile long refCount;           // 0x08
};

class NiObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual NiInterpolator* Get(void* arg);   // 0xd0
};

class NiPSysEmitterCtlr
{
public:
    char pad00[0x10];
    uint32_t flags;                   // 0x10
    char pad14[4];
    float m_fPhase;                      // 0x18
    char pad1c[0x44];
    NiInterpolator* m_spEmitterActiveInterpolator;            // 0x60
};

class Owner
{
public:
    char pad00[0x60];
    NiObject* source;         // 0x60

    void NiPSysEmitterCtlr_CopyMembers(NiPSysEmitterCtlr* dst, void* arg);
    void NiPSysModifierCtlr_CopyMembers(NiPSysEmitterCtlr* dst, void* arg);
};

void Owner::NiPSysEmitterCtlr_CopyMembers(NiPSysEmitterCtlr* pkDest, void* kCloning)
{
    NiPSysModifierCtlr_CopyMembers(pkDest, kCloning);
    if (source)
    {
        NiInterpolator* newRef = source->Get(kCloning);
        NiInterpolator* old = pkDest->m_spEmitterActiveInterpolator;
        if (old != newRef)
        {
            if (newRef)
                _InterlockedIncrement(&newRef->refCount);
            pkDest->m_spEmitterActiveInterpolator = newRef;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->Destroy();
        }
    }
    if (!(pkDest->flags & 6) && 0.0f == pkDest->m_fPhase)
        pkDest->m_fPhase = (float)imp_rand() * real_38000100 * real_42c80000;
}
}   // namespace ns_NiPSysEmitterCtlr_CopyMembers

// @f4 0x141c5d120  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:927
namespace ns_NiPSysEmitterCtlr_LinkObject {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void AddRef() { _InterlockedIncrement(&refCount); }
    void Release() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!count) DeleteThis();
    }
};
class NiFloatInterpolator;
class NiBoolInterpolator;
class NiPSysModifierCtlr;
extern bool NiPSysModifierCtlr_LinkObject(NiPSysModifierCtlr *self, NiStream &kStream);
extern NiObject *NiStream_GetObjectFromLinkID(NiStream *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void NiFloatInterpolator_ReplaceKeys(NiFloatInterpolator *self, NiFloatKey *pkKeys, unsigned uiNumKeys, int eType);
extern void NiBoolInterpolator_ReplaceKeys(NiBoolInterpolator *self, NiBoolKey *pkKeys, int eType, unsigned uiNumKeys);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
class NiInterpolator : public NiObject {
    char interpolatorState[0x20];
public:
    static void *operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};
class NiFloatInterpolator : public NiInterpolator {
public:
    NiFloatInterpolator(NiFloatData *) throw();
};
class NiBoolInterpolator : public NiInterpolator {
public:
    NiBoolInterpolator(NiBoolData *) throw();
};
class NiPSysEmitterCtlrData : public NiObject {
public:
    unsigned birthRateCount;
    NiFloatKey *birthRateKeys;
    int birthRateType;
    unsigned char birthRateKeySize;
    unsigned activeCount;
    NiBoolKey *activeKeys;
    int activeType;
    unsigned char activeKeySize;
};
class NiPSysModifierCtlr : public NiObject {
public:
    unsigned short m_uiFlags;
    float m_fFrequency;
    float m_fPhase;
    char modifierState[0x44];
    void SetInterpolator(NiInterpolator *interp, unsigned index) {
        struct Dispatch { void *methods[55]; void (*set)(NiPSysModifierCtlr *, NiInterpolator *, unsigned); };
        (*reinterpret_cast<Dispatch **>(this))->set(this, interp, index);
    }
};
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
    NiInterpolator *m_spEmitterActiveInterpolator;
public:
    virtual void LinkObject(NiStream &kStream);
};

// src: PC_PDB_2019 0x141c5d120
void NiPSysEmitterCtlr::LinkObject(NiStream &kStream)
{
    NiPSysModifierCtlr_LinkObject(this, kStream);
    if (kStream.m_uiNifFileVersion < 0x0a010068) {
        NiPSysEmitterCtlrData *data = static_cast<NiPSysEmitterCtlrData *>(NiStream_GetObjectFromLinkID(&kStream));
        if (!data) return;
        data->AddRef();
        NiFloatInterpolator *rate = new NiFloatInterpolator(0);
        NiFloatInterpolator_ReplaceKeys(rate, data->birthRateKeys, data->birthRateCount, data->birthRateType);
        data->birthRateCount = 0;
        data->birthRateKeys = 0;
        data->birthRateType = 0;
        data->birthRateKeySize = 0;
        SetInterpolator(rate, 0);
        NiBoolInterpolator *active = new NiBoolInterpolator(0);
        NiBoolInterpolator_ReplaceKeys(active, data->activeKeys, data->activeType, data->activeCount);
        data->activeCount = 0;
        data->activeKeys = 0;
        data->activeKeySize = 0;
        SetInterpolator(active, 1);
        data->Release();
    } else {
        if (!(m_uiFlags & 6) && m_fPhase == 0.0f)
            m_fPhase = (static_cast<float>(rand()) / RAND_MAX) * 100.0f;
        NiInterpolator *active = static_cast<NiInterpolator *>(NiStream_GetObjectFromLinkID(&kStream));
        NiInterpolator *old = m_spEmitterActiveInterpolator;
        if (old != active) {
            if (active) active->AddRef();
            m_spEmitterActiveInterpolator = active;
            if (old) old->Release();
        }
    }
}
}   // namespace ns_NiPSysEmitterCtlr_LinkObject

// @f4 0x141c5d540  gamebryo/corelibs/niparticle/NiPSysEmitterCtlr.cpp:66
namespace ns_NiPSysEmitterCtlr_Update {

// src: Gamebryo 2.6 NiMain/NiRTTI.h (NiRTTI, NiObject::IsKindOf)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiBlendBoolInterpolator::ms_RTTI and NiBlendFloatInterpolator::ms_RTTI
extern const NiRTTI NiBlendBoolInterpolator_ms_RTTI;
extern const NiRTTI NiBlendFloatInterpolator_ms_RTTI;
// NiTimeController::INVALID_TIME
extern const float NiInterpController_INVALID_TIME;
// NiBlendInterpolator::INVALID_INDEX
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;

const float NI_INFINITY = 3.402823466e+38f;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
            {
                return true;
            }
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return false;
        }
        return pkObject->IsKindOf(pkRTTI);
    }
};

class NiObjectNET : public NiObject
{
};

// src: Gamebryo 2.6 NiAnimation/NiAnimationKey.h, NiBoolKey.h, NiFloatKey.h
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP
    };

    float GetTime() const { return m_fTime; }
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    float m_fTime;
};

class NiBoolKey : public NiAnimationKey
{
public:
    static bool GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);

    bool GetBool() const { return m_bBool; }
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiBoolKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }

    bool m_bBool;
};

class NiFloatKey : public NiAnimationKey
{
public:
    NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiFloatKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }

    float m_fValue;
};

// src: Gamebryo 2.6 NiAnimation/NiBoolData.h, NiFloatData.h (GetAnim)
class NiBoolData : public NiObject
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiBoolKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiBoolKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiFloatData : public NiObject
{
public:
    NiFloatKey* GetAnim(unsigned int& uiNumKeys, NiFloatKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    unsigned int m_uiNumKeys;
    NiFloatKey* m_pkKeys;
    NiFloatKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiInterpolator : public NiObject
{
public:
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange();
    virtual void GetSequenceInterpolator();
    virtual void ResolveDependencies();
    virtual void SetUpDependencies();
    virtual void AlwaysUpdate();
    virtual void IsNiBoolInterpolator();
    virtual void GetActiveTimeRangeImpl();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual bool GetChannelPosed(unsigned short usChannel) const;

    float m_fLastTime;
    unsigned int field_14;
};

// src: Gamebryo 2.6 NiAnimation/NiBoolInterpolator.inl, NiFloatInterpolator.inl (GetKeys)
class NiBoolInterpolator : public NiInterpolator
{
public:
    NiBoolKey* GetKeys(unsigned int& uiNumKeys, NiBoolKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spBoolData)
        {
            return m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        }

        uiNumKeys = 0;
        eType = NiBoolKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    bool m_bBoolValue;
    NiBoolData* m_spBoolData;
};

class NiFloatInterpolator : public NiInterpolator
{
public:
    NiFloatKey* GetKeys(unsigned int& uiNumKeys, NiFloatKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spFloatData)
        {
            return m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
        }

        uiNumKeys = 0;
        eType = NiFloatKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    float m_fFloatValue;
    NiFloatData* m_spFloatData;
};

// src: Gamebryo 2.6 NiAnimation/NiBlendInterpolator.h/.inl (GetTime)
class NiBlendInterpolator : public NiInterpolator
{
public:
    struct InterpArrayItem
    {
        NiInterpolator* m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    void ComputeNormalizedWeights();
    unsigned char GetHighestWeightedIndex() const;

    float GetTime(unsigned char ucIndex) const
    {
        if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx)
        {
            return m_fSingleTime;
        }

        return m_pkInterpArray[ucIndex].m_fUpdateTime;
    }

    unsigned char m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
};

class NiBlendBoolInterpolator : public NiBlendInterpolator
{
};

class NiBlendFloatInterpolator : public NiBlendInterpolator
{
};

class NiParticleSystem : public NiObjectNET
{
public:
    unsigned char pad_0010[0x188];
    float m_fLastTime;
};

class NiPSysModifier : public NiObject
{
};

class NiPSysEmitter : public NiPSysModifier
{
public:
    unsigned char pad_0010[0x50];
    float m_fLifeSpan;
    float m_fLifeSpanVar;
};

class NiUpdateData
{
public:
    float fTime;
};

// src: Gamebryo 2.6 NiMain/NiTimeController.h (flags and members)
class NiTimeController : public NiObject
{
public:
    enum CycleType
    {
        LOOP
    };

    bool DontDoUpdate(float fTime);

    CycleType GetCycleType() const { return (CycleType)((m_uFlags & 0x0006) >> 1); }
    bool GetManagerControlled() const { return (m_uFlags & 0x0020) != 0; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

class NiSingleInterpController : public NiTimeController
{
public:
    NiInterpolator* m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    const char* m_kModifierName;
    NiPSysModifier* m_pkModifier;
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    virtual void Update(NiUpdateData& UpdateData);

    NiFloatInterpolator* GetBirthRateInterpolator() const;
    NiBoolInterpolator* GetEmitterActiveInterpolator() const;

protected:
    void EmitParticles(float fTime, float fCurTime, float fLastTime, float fEmitStart, float fEmitStop,
        float fBirthRate);

public:
    NiInterpolator* m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;
    float fFracParticle;
    bool m_bLastActive;
};

// src: PC_PDB_2019 0x141c5d540
// src: Gamebryo 2.6 NiParticle/NiPSEmitParticlesCtlr.cpp (Update, UpdateParticleSystem)
void NiPSysEmitterCtlr::Update(NiUpdateData& UpdateData)
{
    // Detect negative time.
    if (m_fLastTime > UpdateData.fTime)
    {
        m_fLastScaledTime = -NI_INFINITY;
    }

    if (!m_pkTarget || !m_pkModifier)
    {
        return;
    }

    if (GetManagerControlled())
    {
        m_fScaledTime = NiInterpController_INVALID_TIME;
    }

    if (m_fLastTime != -NI_INFINITY && GetCycleType() == LOOP &&
        UpdateData.fTime - m_fLastTime > static_cast<NiPSysEmitter*>(m_pkModifier)->m_fLifeSpanVar)
    {
        m_fLastTime = UpdateData.fTime;
    }

    if (DontDoUpdate(UpdateData.fTime))
    {
        return;
    }

    if (!m_spEmitterActiveInterpolator || !m_spInterpolator)
    {
        return;
    }

    float fBoolScaledTime = -NI_INFINITY;
    if (NiObject::IsKindOf(&NiBlendBoolInterpolator_ms_RTTI, m_spEmitterActiveInterpolator))
    {
        NiBlendBoolInterpolator* pkBlendBool = static_cast<NiBlendBoolInterpolator*>(m_spEmitterActiveInterpolator);
        pkBlendBool->ComputeNormalizedWeights();
        unsigned char ucIndex = pkBlendBool->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator_INVALID_INDEX)
        {
            fBoolScaledTime = pkBlendBool->GetTime(ucIndex);
        }
    }

    NiBoolInterpolator* pkBoolInterp = GetEmitterActiveInterpolator();
    bool bBoolScaledTime = (fBoolScaledTime != -NI_INFINITY);

    float fFloatScaledTime = -NI_INFINITY;
    if (NiObject::IsKindOf(&NiBlendFloatInterpolator_ms_RTTI, m_spInterpolator))
    {
        NiBlendFloatInterpolator* pkBlendFloat = static_cast<NiBlendFloatInterpolator*>(m_spInterpolator);
        pkBlendFloat->ComputeNormalizedWeights();
        unsigned char ucIndex = pkBlendFloat->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator_INVALID_INDEX)
        {
            fFloatScaledTime = pkBlendFloat->GetTime(ucIndex);
        }
    }

    NiFloatInterpolator* pkFloatInterp = GetBirthRateInterpolator();
    bool bFloatScaledTime = (fFloatScaledTime != -NI_INFINITY);

    if (!pkBoolInterp || !pkFloatInterp)
    {
        m_pkLastBirthRateInterpolator = 0;
        return;
    }

    float fScaledTime = m_fScaledTime;
    if (bBoolScaledTime || bFloatScaledTime)
    {
        fScaledTime = fFloatScaledTime;
    }

    if (GetManagerControlled() && m_pkLastBirthRateInterpolator != pkFloatInterp)
    {
        m_fLastScaledTime = fScaledTime;
        pkBoolInterp->Update(fScaledTime, m_pkTarget, m_bLastActive);
        m_pkLastBirthRateInterpolator = pkFloatInterp;
        return;
    }

    m_pkLastBirthRateInterpolator = pkFloatInterp;

    unsigned int uiNumEmitterActiveKeys;
    NiBoolKey::KeyType eEmitterActiveKeyType;
    unsigned char ucEmitterActiveSize;
    NiBoolKey* pkEmitterActiveKeys = pkBoolInterp->GetKeys(uiNumEmitterActiveKeys, eEmitterActiveKeyType,
        ucEmitterActiveSize);

    if (uiNumEmitterActiveKeys == 0 && !pkBoolInterp->GetChannelPosed(0))
    {
        return;
    }
    else if (pkBoolInterp->GetChannelPosed(0))
    {
        bool bActive;
        pkBoolInterp->Update(0.0f, m_pkTarget, bActive);
        if (!bActive)
        {
            return;
        }

        float fLastScaledTime = m_fLastScaledTime;
        float fPSysLastTime = static_cast<NiParticleSystem*>(m_pkTarget)->m_fLastTime;
        m_fLastScaledTime = fScaledTime;
        float fBirthRate;

        if (pkFloatInterp->GetChannelPosed(0))
        {
            float fDeltaTime = fScaledTime - fLastScaledTime;
            if (fLastScaledTime > fScaledTime)
            {
                fLastScaledTime = 0.0f;
                fDeltaTime = fScaledTime;
            }

            if (pkFloatInterp->Update(0.0f, m_pkTarget, fBirthRate))
            {
                EmitParticles(fPSysLastTime + fDeltaTime, fScaledTime, fLastScaledTime, 0.0f, fScaledTime,
                    fBirthRate);
            }
            return;
        }

        unsigned int uiNumBirthRateKeys;
        NiFloatKey::KeyType eBirthRateKeyType;
        unsigned char ucBirthRateSize;
        NiFloatKey* pkBirthRateKeys = pkFloatInterp->GetKeys(uiNumBirthRateKeys, eBirthRateKeyType,
            ucBirthRateSize);

        NiFloatKey* pkBeginBirthRateKey = pkBirthRateKeys->GetKeyAt(0, ucBirthRateSize);
        float fBeginKeyTime = pkBeginBirthRateKey->GetTime();

        NiFloatKey* pkEndBirthRateKey = pkBirthRateKeys->GetKeyAt(uiNumBirthRateKeys - 1, ucBirthRateSize);
        float fEndKeyTime = pkEndBirthRateKey->GetTime();

        float fLoopDeltaTime = 0.0f;
        if (fLastScaledTime > fScaledTime)
        {
            pkFloatInterp->Update(fLastScaledTime + (fEndKeyTime - fLastScaledTime) * 0.5f, m_pkTarget,
                fBirthRate);

            fLoopDeltaTime = fEndKeyTime - fLastScaledTime;

            EmitParticles(fPSysLastTime + fLoopDeltaTime, fEndKeyTime, fLastScaledTime, fBeginKeyTime,
                fEndKeyTime, fBirthRate);

            fLastScaledTime = pkBirthRateKeys->GetKeyAt(0, ucBirthRateSize)->GetTime();
        }

        float fDeltaTime = fScaledTime - fLastScaledTime;
        pkFloatInterp->Update(fLastScaledTime + fDeltaTime * 0.5f, m_pkTarget,
            fBirthRate);

        EmitParticles(fPSysLastTime + fDeltaTime + fLoopDeltaTime, fScaledTime,
            fLastScaledTime, fBeginKeyTime, fScaledTime, fBirthRate);
        return;
    }

    unsigned int uiLastEmitterActiveIdx = 0;
    bool bCurActive = NiBoolKey::GenInterp(fScaledTime, pkEmitterActiveKeys, eEmitterActiveKeyType,
        uiNumEmitterActiveKeys, uiLastEmitterActiveIdx, ucEmitterActiveSize);

    if (m_fLastScaledTime == -NI_INFINITY)
    {
        m_fLastScaledTime = fScaledTime;
        m_bLastActive = bCurActive;
        return;
    }

    float fLastScaledTime = m_fLastScaledTime;
    bool bLastActive = m_bLastActive;
    m_fLastScaledTime = fScaledTime;
    m_bLastActive = bCurActive;

    bool bDone = false;
    int iLoopCounter = 0;
    while (!bDone && iLoopCounter < 20)
    {
        bool bHasLooped = false;
        if (fLastScaledTime > fScaledTime)
        {
            bHasLooped = true;
        }

        unsigned int uiStartKey;
        if (bLastActive)
        {
            for (uiStartKey = uiNumEmitterActiveKeys; uiStartKey > 0; uiStartKey--)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey - 1, ucEmitterActiveSize);
                if (pkKey->GetTime() <= fLastScaledTime && !pkKey->GetBool())
                {
                    break;
                }
            }
        }
        else
        {
            for (uiStartKey = 0; uiStartKey < uiNumEmitterActiveKeys; uiStartKey++)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey, ucEmitterActiveSize);
                if (pkKey->GetTime() > fLastScaledTime && (bHasLooped || pkKey->GetTime() <= fScaledTime) &&
                    pkKey->GetBool())
                {
                    break;
                }
            }
            if (uiStartKey == uiNumEmitterActiveKeys)
            {
                if (bHasLooped)
                {
                    for (uiStartKey = 0; uiStartKey < uiNumEmitterActiveKeys; uiStartKey++)
                    {
                        NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey, ucEmitterActiveSize);
                        if (pkKey->GetTime() < fScaledTime && pkKey->GetBool())
                        {
                            break;
                        }
                    }

                    if (uiStartKey == uiNumEmitterActiveKeys)
                    {
                        return;
                    }
                }
                else
                {
                    return;
                }
            }
        }

        unsigned int uiStopKey;
        for (uiStopKey = uiStartKey; uiStopKey < uiNumEmitterActiveKeys; uiStopKey++)
        {
            NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey, ucEmitterActiveSize);
            if (!pkKey->GetBool())
            {
                break;
            }
        }

        if (uiStopKey == uiNumEmitterActiveKeys)
        {
            uiStopKey--;
        }

        NiBoolKey* pkStartKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey, ucEmitterActiveSize);
        NiBoolKey* pkStopKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey, ucEmitterActiveSize);

        float fCurTime, fLastTime, fEmitStart, fEmitStop, fBirthRate;

        if (bHasLooped)
        {
            if (pkStopKey->GetTime() > fLastScaledTime)
            {
                fCurTime = pkEmitterActiveKeys->GetKeyAt(uiNumEmitterActiveKeys - 1, ucEmitterActiveSize)->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                pkFloatInterp->Update(fEmitStart + (fEmitStop - fEmitStart) * 0.5f, m_pkTarget, fBirthRate);
            }
            else
            {
                fCurTime = fScaledTime;
                fLastTime = pkEmitterActiveKeys->GetKeyAt(0, ucEmitterActiveSize)->GetTime();
                fEmitStart = pkStartKey->GetTime();
                if (pkStopKey->GetTime() < fScaledTime)
                {
                    fEmitStop = pkStopKey->GetTime();
                }
                else
                {
                    fEmitStop = fScaledTime;
                }

                pkFloatInterp->Update(fEmitStart + (fEmitStop - fEmitStart) * 0.5f, m_pkTarget, fBirthRate);
            }
        }
        else
        {
            if (pkStopKey->GetTime() < fScaledTime)
            {
                fCurTime = pkStopKey->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                pkFloatInterp->Update(fEmitStart + (fEmitStop - fEmitStart) * 0.5f, m_pkTarget, fBirthRate);
            }
            else
            {
                fCurTime = fScaledTime;
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                pkFloatInterp->Update(fScaledTime, m_pkTarget, fBirthRate);
            }
        }

        float fPSysLastTime = static_cast<NiParticleSystem*>(m_pkTarget)->m_fLastTime;
        if (bHasLooped)
        {
            fPSysLastTime += m_fHiKeyTime - m_fLoKeyTime;
        }

        EmitParticles(fPSysLastTime + fScaledTime - fLastScaledTime, fCurTime, fLastTime, fEmitStart, fEmitStop,
            fBirthRate);

        if (pkStopKey->GetTime() < fScaledTime)
        {
            fLastScaledTime = fCurTime;
            bLastActive = NiBoolKey::GenInterp(fLastScaledTime, pkEmitterActiveKeys, eEmitterActiveKeyType,
                uiNumEmitterActiveKeys, uiLastEmitterActiveIdx, ucEmitterActiveSize);
        }
        else
        {
            bDone = true;
        }

        iLoopCounter++;
    }
}
}   // namespace ns_NiPSysEmitterCtlr_Update

// @f4 0x141c5eb60  gamebryo/corelibs/nimain/win32/NiMath.inl:75
// src: PC_PDB_2019 0x141c5eb60
float NiFloor(float value)
{
    return floorf(value);
}

// @f4 0x142af2500  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterCtlr = result;
}

// @f4 0x142af2520  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysEmitterCtlr;

void init_ISQRT_FACTOR_NiPSysEmitterCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysEmitterCtlr = result;
}
