// Functions of gamebryo/corelibs/nianimation/NiFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiFloatData.h"

// @f4 0x141c1dd90  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:279
namespace ns_NiFloatInterpolator_IsEqual {

// src: RTTI (.?AVNiFloatInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiFloatInterpolator {
public:
    virtual ~NiFloatInterpolator();

    void* unk08;
    void* unk10;
    float value;         // 18
    NiFloatData* floatData;  // 20
};

bool NiKeyBasedInterpolator_IsEqual(NiFloatInterpolator* interpolator, NiFloatInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiFloatInterpolator) and RTTI. Equal when the base
// is equal, the constant value matches and both hold equal key data or neither holds any.
bool IsEqual(NiFloatInterpolator* interpolator, NiFloatInterpolator* pkObject)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, pkObject)) {
        return false;
    }
    if (interpolator->value != pkObject->value) {
        return false;
    }
    if ((interpolator->floatData && !pkObject->floatData) || (!interpolator->floatData && pkObject->floatData)) {
        return false;
    }
    if (interpolator->floatData && !interpolator->floatData->IsEqual(pkObject->floatData)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiFloatInterpolator_IsEqual

// @f4 0x141c1df80  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:192
namespace ns_NiFloatInterpolator_Update {
// src: PC_PDB_2019 0x141c1df80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members and the key types with their literal values)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, GenInterp and its parameters)
class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
                           unsigned int& uiLastIdx, unsigned char ucSize);
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiFloatData
{
public:
    NiFloatKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};


// NiInterpolator::INVALID_FLOAT (src: PDB 1.10.155), a static member the shared map does not name
extern const float NiInterpolator_INVALID_FLOAT;

// src: PDB 1.10.155 (members, the virtual destructor, TimeHasChanged)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();

    bool TimeHasChanged(float fTime) { return m_fLastTime != fTime; }

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, GetKeys, Update and its parameters)
class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    NiFloatKey* GetKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spFloatData)
        {
            return m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
        }

        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);

private:
    float m_fFloatValue;
    NiPointer<NiFloatData> m_spFloatData;
    unsigned int m_uiLastIdx;
};

// The interpolated value at fTime, from the keys when the time has moved on, otherwise the value kept from the last
// update. False while the value is invalid (no keys yet).
bool NiFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    if (!TimeHasChanged(fTime))
    {
        fValue = m_fFloatValue;
        if (m_fFloatValue == NiInterpolator_INVALID_FLOAT)
            return false;
        return true;
    }

    unsigned int keyCount;
    NiAnimationKey::KeyType keyType;
    unsigned char keySize;
    NiFloatKey* keys = GetKeys(keyCount, keyType, keySize);
    if (keyCount > 0)
    {
        m_fFloatValue = NiFloatKey::GenInterp(fTime, keys, keyType, keyCount, m_uiLastIdx, keySize);
    }

    if (m_fFloatValue == NiInterpolator_INVALID_FLOAT)
    {
        return false;
    }

    fValue = m_fFloatValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace ns_NiFloatInterpolator_Update

// @f4 0x141c1e130  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:103
class ScaleHolder {
public:
    bool IsScaleSet();

    uint8_t pad0[0x18];
    float scale;
    uint8_t pad1c[0x4];
    void* owner;
};

bool ScaleHolder::IsScaleSet()
{
    if (owner != nullptr)
    {
        return false;
    }
    if (-3.402823466e+38f == scale)
    {
        return false;
    }
    return true;
}

// @f4 0x141c1e160  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:113
namespace ns_NiFloatInterpolator_Collapse {
extern float NiInterpolator_INVALID_FLOAT;


inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct NiFloatData
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
    char pad0c[4];
    uint32_t m_uiNumKeys;             // 0x10
    char pad14[4];
    char* m_pkKeys;                 // 0x18
    uint32_t m_eType;           // 0x20
    uint8_t m_ucKeySize;            // 0x24
};

struct DataPtr
{
    NiFloatData* p;
    void Reset()
    {
        NiFloatData* old = p;
        p = 0;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

struct NiFloatInterpolator
{
    char pad00[0x18];
    float m_fFloatValue;                // 0x18
    char pad1c[4];
    DataPtr m_spFloatData;     // 0x20
};

void NiFloatInterpolator_Collapse(NiFloatInterpolator* self)
{
    NiFloatData* data = self->m_spFloatData.p;
    if (!data)
        return;
    uint32_t count = data->m_uiNumKeys;
    uint32_t type = data->m_eType;
    uint8_t size = data->m_ucKeySize;
    char* keys = data->m_pkKeys;
    if (count == 0)
    {
        self->m_spFloatData.Reset();
        self->m_fFloatValue = NiInterpolator_INVALID_FLOAT;
        return;
    }
    float first = *(float*)(keys + 4);
    if (count != 1)
    {
        if (((type - 1) & ~4u) != 0)
            return;
        bool same = true;
        uint32_t i = 1;
        do
        {
            if (i >= count)
                break;
            if (first != *(float*)(keys + size * i + 4))
                same = false;
            ++i;
        } while (same);
        if (!same)
            return;
    }
    self->m_spFloatData.Reset();
    self->m_fFloatValue = first;
}
}   // namespace ns_NiFloatInterpolator_Collapse

// @f4 0x141c1e4d0  gamebryo/corelibs/nianimation/NiInterpolator.inl:22
uint8_t NiInterpolator_TimeHasChanged(uint64_t self, float fTime)
{
    const float value1 = *reinterpret_cast<const float*>(self + 0x10);
    if (!(fTime == value1)) {
        return 1;
    } else {
        return 0;
    }
}
