// Functions of gamebryo/corelibs/nianimation/NiPathController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiFloatData.h"
#include "types/NiTimeController.h"

// @f4 0x141c40e20  gamebryo/corelibs/nianimation/NiPathController.cpp:57
namespace ns_NiPathController_ReplacePathData {
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class NiPoint3
{
public:
    float x, y, z;

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }
};


class NiObject : public NiRefObject
{
protected:
    NiObject();
};


template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINEAR,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef float (*CurvatureFunction)(NiAnimationKey* pkKeys, unsigned int uiNumKeys);

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiAnimationKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
public:
    NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return static_cast<NiPosKey*>(NiAnimationKey::GetKeyAt(uiIndex, ucKeySize));
    }
    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;
};

// Curvature functions per key type (data symbol not bound in the symbol map).
extern NiAnimationKey::CurvatureFunction NiAnimationKey_ms_curves_6[];

class NiPosData : public NiObject
{
public:
    NiPosData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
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



class NiPathController : public NiTimeController
{
public:
    enum
    {
        CVDATACHANGED_MASK = 0x0001,
        OPENCURVE_MASK = 0x0002,
        CONSTVELOCITY_MASK = 0x0010
    };

    void ReplacePathData(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    float GetTotalPathLength() const;

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* pkKeys;
        if (m_spPathData)
        {
            pkKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        }
        else
        {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            pkKeys = 0;
            ucSize = 0;
        }
        return pkKeys;
    }
    void SetOpenCurve(bool bOpen) { m_uFlags.SetBit(bOpen, OPENCURVE_MASK); }
    void SetCVDataChanged(bool bChanged) { m_uFlags.SetBit(bChanged, CVDATACHANGED_MASK); }
    bool GetCVDataChanged() const { return m_uFlags.GetBit(CVDATACHANGED_MASK); }
    bool GetConstVelocity() const { return m_uFlags.GetBit(CONSTVELOCITY_MASK); }

    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
};

// src: PC_PDB_2019 0x141c40e20
void NiPathController::ReplacePathData(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!m_spPathData)
        m_spPathData = new NiPosData;

    m_spPathData->ReplaceAnim(pkKeys, uiNumKeys, eType);
    m_uiLastPathIdx = 0;

    unsigned char ucSize;
    pkKeys = GetPathKeys(uiNumKeys, eType, ucSize);

    NiPosKey* pkLastKey = pkKeys->GetKeyAt(uiNumKeys - 1, ucSize);
    SetOpenCurve(pkKeys->GetPos() != pkLastKey->GetPos());

    SetCVDataChanged(true);
    if (GetConstVelocity() && GetCVDataChanged())
    {
        m_fTotalLength = GetTotalPathLength();
        SetCVDataChanged(false);
    }

    NiAnimationKey::CurvatureFunction pfnCurvature = NiAnimationKey_ms_curves_6[eType];
    m_fMaxCurvature = pfnCurvature(pkKeys, uiNumKeys);
}
}   // namespace ns_NiPathController_ReplacePathData
