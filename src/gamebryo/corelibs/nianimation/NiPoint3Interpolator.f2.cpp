// Functions of gamebryo/corelibs/nianimation/NiPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <math.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiPosData.h"
#include "types/NiInterpolator.h"

// @f4 0x141c42b80  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:283
namespace ns_NiPoint3Interpolator_IsEqual {

// src: RTTI (.?AVNiPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiPoint3Interpolator {
public:
    virtual ~NiPoint3Interpolator();

    void* unk08;
    void* unk10;
    float valueX;       // 18
    float valueY;       // 1C
    float valueZ;       // 20
    uint32_t unk24;
    NiPosData* posData; // 28
};

bool NiKeyBasedInterpolator_IsEqual(NiPoint3Interpolator* interpolator, NiPoint3Interpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiPoint3Interpolator) and RTTI. Equal when the
// base is equal, the constant point matches and both hold equal position data or neither holds any.
bool IsEqual(NiPoint3Interpolator* interpolator, NiPoint3Interpolator* pkObject)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, pkObject) || interpolator->valueX != pkObject->valueX ||
        interpolator->valueY != pkObject->valueY || interpolator->valueZ != pkObject->valueZ) {
        return false;
    }
    if ((interpolator->posData && !pkObject->posData) || (!interpolator->posData && pkObject->posData)) {
        return false;
    }
    if (interpolator->posData && !interpolator->posData->IsEqual(pkObject->posData)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiPoint3Interpolator_IsEqual

// @f4 0x141c42db0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:194
namespace ns_NiPoint3Interpolator_Update_NiPoint3 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }

    float x;
    float y;
    float z;
};


class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiPosKey : public NiAnimationKey {
public:
    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
                              unsigned char ucSize);
};

class NiPosData : public NiRefObject {
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiInterpolator : public NiRefObject {
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    float m_fLastTime;
};

class NiPoint3Interpolator : public NiInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);

    NiPosKey* GetKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spPoint3Data)
            return m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPosData* m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// NiPoint3Interpolator::INVALID_POINT3
extern const NiPoint3 NiInterpolator_INVALID_POINT3;

// Interpolates the position keys at the given time.  src: PC_PDB_2019 0x141c42db0
bool NiPoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (!TimeHasChanged(fTime)) {
        kValue = m_kPoint3Value;
        if (m_kPoint3Value == NiInterpolator_INVALID_POINT3)
            return false;
        return true;
    }

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiPosKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
        m_kPoint3Value = NiPosKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);

    if (m_kPoint3Value == NiInterpolator_INVALID_POINT3)
        return false;

    kValue = m_kPoint3Value;
    m_fLastTime = fTime;
    return true;
}
}   // namespace ns_NiPoint3Interpolator_Update_NiPoint3

// @f4 0x141c42fd0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:106
// Posed (any channel) when there is no key data and the value differs from the invalid point in any
// component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 NiInterpolator_INVALID_POINT3;   // the point that marks an interpolator's value as invalid


// src: RTTI (NiPoint3Interpolator)
class NiPoint3Interpolator : public NiObject
{
public:
    bool GetChannelPosed(uint16_t channel) const;

    unsigned char unknown010[0x8];
    NiPoint3 value;
    unsigned char unknown024[0x4];
    NiPosData* data;
};

bool NiPoint3Interpolator::GetChannelPosed(uint16_t channel) const
{
    if (data != NULL)
        return false;
    if (NiInterpolator_INVALID_POINT3.x != value.x || NiInterpolator_INVALID_POINT3.y != value.y || NiInterpolator_INVALID_POINT3.z != value.z)
        return true;
    return false;
}

// @f4 0x141c43010  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:116
namespace ns_NiPoint3Interpolator_Collapse {


// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
    bool operator==(const NiPoint3& kPt) const { return x == kPt.x && y == kPt.y && z == kPt.z; }
    bool operator!=(const NiPoint3& kPt) const { return !(*this == kPt); }

    float x, y, z;
};

// src: PC_PDB_2019 (class names)
class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY
    };

    float m_fTime;
};

// src: PC_PDB_2019 (class name)
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiPosKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }
    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;
};

// src: PC_PDB_2019 (class and member names)
class NiPosData : public NiRefObject {
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// NiPoint3Interpolator's invalid value (unnamed data, three floats)
extern const NiPoint3 NiInterpolator_INVALID_POINT3;


// src: PC_PDB_2019 (class and member names)
class NiPoint3Interpolator : public NiInterpolator {
public:
    virtual void Collapse();

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c43010
void NiPoint3Interpolator::Collapse()
{
    if (m_spPoint3Data) {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0) {
            m_spPoint3Data = nullptr;
            m_kPoint3Value = NiInterpolator_INVALID_POINT3;
        } else {
            NiPoint3 kValue = pkKeys->GetKeyAt(0, ucSize)->GetPos();
            bool bCollapse = false;
            if (uiNumKeys == 1) {
                bCollapse = true;
            } else if (eType == NiAnimationKey::LINKEY || eType == NiAnimationKey::STEPKEY) {
                bCollapse = true;
                for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ui++) {
                    NiPosKey* pkKey = pkKeys->GetKeyAt(ui, ucSize);
                    if (pkKey->GetPos() != kValue) {
                        bCollapse = false;
                    }
                }
            }
            if (bCollapse) {
                m_spPoint3Data = nullptr;
                m_kPoint3Value = kValue;
            }
        }
    }
}
}   // namespace ns_NiPoint3Interpolator_Collapse
