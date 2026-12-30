// Functions of gamebryo/corelibs/nianimation/NiPathInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/NiRTTI.h"
#include "types/NiFloatData.h"

// @f4 0x141c21de0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:201
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiPathInterpolator_ReplacePathKeys {
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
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

protected:
    NiObject();                                                     // 0x141b94ee0
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }
};

// src: PC_PDB_2019 (NiTFlags<T, Owner>)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

// src: PC_PDB_2019 (NiAnimationKey)
class NiAnimationKey
{
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    float m_fTime;
};

extern const unsigned char NiAnimationKey_ms_keysizes_6[];      // the position key sizes by key type (no map name)

// src: PC_PDB_2019 (NiPosKey: the time, then the position)
class NiPosKey : public NiAnimationKey
{
public:
    typedef float (*CurvatureFunction)(NiAnimationKey* pkKeys, unsigned int uiNumKeys);

    static unsigned char GetKeySize(KeyType eType) { return NiAnimationKey_ms_keysizes_6[eType]; }
    static CurvatureFunction GetCurvatureFunction(KeyType eType);
    NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) { return (NiPosKey*)((char*)this + uiIndex * ucKeySize); }
    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;
};

extern NiPosKey::CurvatureFunction NiAnimationKey_ms_curves_6[];     // the curvature functions by key type (no map name)
inline NiPosKey::CurvatureFunction NiPosKey::GetCurvatureFunction(KeyType eType) { return NiAnimationKey_ms_curves_6[eType]; }

// src: PC_PDB_2019 (NiPosData, 0x28 bytes)
class NiPosData : public NiObject
{
public:
    NiPosData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    virtual ~NiPosData();

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    unsigned int m_uiNumKeys;           // 0x10
    NiPosKey* m_pkKeys;                 // 0x18
    NiAnimationKey::KeyType m_eType;    // 0x20
    unsigned char m_ucKeySize;          // 0x24
};


// src: PC_PDB_2019 (NiPathInterpolator, 0x78 bytes; only what this function touches)
class NiPathInterpolator
{
public:
    enum
    {
        CVDATA_DIRTY_MASK = 0x0001,     // src: reasoned names
        OPENCURVE_MASK = 0x0002,
        CONSTVELOCITY_MASK = 0x0010
    };

    void ReplacePathKeys(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    float GetTotalPathLength() const;

    void SetOpenCurve(bool bOpen) { m_uFlags.SetBit(bOpen, OPENCURVE_MASK); }
    void SetCVDataNeedsUpdate(bool bUpdate) { m_uFlags.SetBit(bUpdate, CVDATA_DIRTY_MASK); }
    bool GetCVDataNeedsUpdate() const { return m_uFlags.GetBit(CVDATA_DIRTY_MASK); }
    bool GetConstVelocity() const { return m_uFlags.GetBit(CONSTVELOCITY_MASK); }
    void SetConstantVelocityData()
    {
        if (GetCVDataNeedsUpdate())
        {
            m_fTotalLength = GetTotalPathLength();
            SetCVDataNeedsUpdate(false);
        }
    }

    char pad00[0x18];
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;     // 0x18
    unsigned int m_uiLastPathIdx;                               // 0x1c
    unsigned int m_uiLastPctIdx;                                // 0x20
    NiPointer<NiPosData> m_spPathData;                          // 0x28
    NiPointer<NiFloatData> m_spPctData;                         // 0x30
    float* m_pfPartialLength;                                   // 0x38
    float m_fTotalLength;                                       // 0x40
    float m_fMaxBankAngle;                                      // 0x44
    float m_fSmoothing;                                         // 0x48
    short m_sFollowAxis;                                        // 0x4c
    float m_fMaxCurvature;                                      // 0x50
};

// src: PC_PDB_2019 0x141c21de0
void NiPathInterpolator::ReplacePathKeys(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!m_spPathData)
        m_spPathData = new NiPosData;
    m_spPathData->ReplaceAnim(pkKeys, uiNumKeys, eType);

    // a curve whose last key sits on its first one is closed
    unsigned char ucSize = NiPosKey::GetKeySize(eType);
    m_uiLastPathIdx = 0;
    SetOpenCurve(pkKeys->GetPos() != pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetPos());

    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    m_fMaxCurvature = NiPosKey::GetCurvatureFunction(eType)(pkKeys, uiNumKeys);
}
}   // namespace ns_NiPathInterpolator_ReplacePathKeys
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
