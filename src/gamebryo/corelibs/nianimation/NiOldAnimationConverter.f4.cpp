// Functions of gamebryo/corelibs/nianimation/NiOldAnimationConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "shared/NiTFlags.h"
#include "types/NiFloatData.h"
#include "types/NiQuatTransform.h"
#include "types/NiRTTI.h"
#include "types/NiPosData.h"

// @f4 0x141c30300  gamebryo/corelibs/nianimation/NiOldAnimationConverter.cpp:77
namespace ns_NiOldAnimationConverter_ConvertLookAtController {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();

    void* pData;
};

// The engine's shared empty string. Its function-local static is mapped under BSShaderDataEmptyPath, and the kept copy
// of BSFixedString::QEmptyString (0x140158810) uses that same static, so QEmptyString returns it.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

inline const BSFixedString& BSFixedString::QEmptyString() { return BSShaderDataEmptyPath(); }


class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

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

    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }

    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }
};

class NiTimeController;

class NiObjectNET : public NiObject {
public:
    void RemoveController(NiTimeController* pkCtlr);
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};


class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiPosKey;
class NiFloatKey;
class NiRotKey;
class NiPosData : public NiObject {
};

class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();

    float m_fLastTime;
};


class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// NiTransformData::SetPosAnim is bound under its FUN_ name: its symbol-map name spells NiPosKey as a struct
class NiTransformData;
void NiTransformData_SetPosAnim(NiTransformData* pkThis, NiPosKey* pkKeys, unsigned int uiNumKeys, int eType);

class NiTransformData : public NiObject {
public:
    unsigned int GetNumPosKeys() const { return m_usNumPosKeys; }
    unsigned int GetNumScaleKeys() const { return m_usNumScaleKeys; }
    NiPosKey* GetPosAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumPosKeys;
        eType = m_ePosType;
        ucSize = m_ucPosSize;
        return m_pkPosKeys;
    }
    NiFloatKey* GetScaleAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumScaleKeys;
        eType = m_eScaleType;
        ucSize = m_ucScaleSize;
        return m_pkScaleKeys;
    }
    void SetPosAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) { NiTransformData_SetPosAnim(this, pkKeys, uiNumKeys, eType); }
    void SetScaleAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    unsigned short m_usNumRotKeys;
    unsigned short m_usNumPosKeys;
    unsigned short m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType;
    NiAnimationKey::KeyType m_ePosType;
    NiAnimationKey::KeyType m_eScaleType;
    unsigned char m_ucRotSize;
    unsigned char m_ucPosSize;
    unsigned char m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;
};

class NiTransformInterpolator : public NiInterpolator {
public:
    NiTransformData* GetTransformData() const { return m_spData; }
    unsigned int GetNumPosKeys() const
    {
        if (!m_spData)
            return 0;
        return m_spData->GetNumPosKeys();
    }
    unsigned int GetNumScaleKeys() const
    {
        if (!m_spData)
            return 0;
        return m_spData->GetNumScaleKeys();
    }
    NiPosKey* GetPosData(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spData)
            return m_spData->GetPosAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }
    NiFloatKey* GetScaleData(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        if (m_spData)
            return m_spData->GetScaleAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

    NiQuatTransform m_kTransformValue;
    NiPointer<NiTransformData> m_spData;
};

class NiPoint3Interpolator : public NiInterpolator {
public:
    NiPoint3Interpolator(NiPosData* pkPosData = 0);
    void SetKeys(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

class NiFloatInterpolator : public NiInterpolator {
public:
    NiFloatInterpolator(NiFloatData* pkFloatData = 0);
    void SetKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    float m_fFloatValue;
    NiPointer<NiFloatData> m_spFloatData;
    unsigned int m_uiLastIdx;
};

template <class T, class Owner>
class NiTFlags {
public:
    void SetField(T uVal, T uMask, T uPos) { m_uFlags = (m_uFlags & ~uMask) | (uVal << uPos); }
    T GetField(T uMask, T uPos) const { return (m_uFlags & uMask) >> uPos; }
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

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };

    NiLookAtInterpolator(NiAVObject* pkLookAt = 0, Axis eAxis = X, bool bFlip = false);

    void SetLookAt(NiAVObject* pkLookAt)
    {
        m_pkLookAt = pkLookAt;
        SetLookAtName(BSFixedString::QEmptyString());
    }
    void SetFlip(bool bFlip) { m_uFlags.SetBit(bFlip, FLIP_MASK); }
    void SetAxis(Axis eAxis) { m_uFlags.SetField((unsigned short)eAxis, AXIS_MASK, AXIS_POS); }
    void SetTranslateInterpolator(NiPoint3Interpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[0] = pkInterp;
        else
            m_aspInterpolators[0] = 0;
    }
    void SetScaleInterpolator(NiFloatInterpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[2] = pkInterp;
        else
            m_aspInterpolators[2] = 0;
    }

private:
    enum { FLIP_MASK = 0x0001, AXIS_MASK = 0x0006, AXIS_POS = 1 };

    void SetLookAtName(const BSFixedString& kName);

    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
};

class NiTimeController : public NiObject {
public:
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();

    NiObjectNET* GetTarget() const { return m_pkTarget; }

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
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
public:
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0);
};

class NiTransformController : public NiInterpController {
public:
    NiTransformController();

    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiLookAtController : public NiTimeController {
public:
    enum Axis { X, Y, Z };

    NiAVObject* GetLookAt() const { return m_pkLookAt; }
    bool GetFlip() const { return m_uFlags.GetBit(FLIP_MASK); }
    Axis GetAxis() const { return (Axis)m_uFlags.GetField(AXIS_MASK, AXIS_POS); }

    enum { FLIP_MASK = 0x0001, AXIS_MASK = 0x0006, AXIS_POS = 1 };

    NiTFlags<unsigned short, NiLookAtController> m_uFlags;
    NiAVObject* m_pkLookAt;
};

// Q14: RTTI objects without names in the symbol map (NiTransformController, NiTransformInterpolator)
extern const NiRTTI NiTransformController_ms_RTTI;
extern const NiRTTI NiTransformInterpolator_ms_RTTI;

class NiOldAnimationConverter {
protected:
    static void SynchronizeTimeControllers(const NiTimeController* pkSrc, NiTimeController* pkDest);
    static void ConvertLookAtController(NiLookAtController* pkController);
};

// src: PC_PDB_2019 0x141c30300
void NiOldAnimationConverter::ConvertLookAtController(NiLookAtController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();
    bool bNewController = false;
    NiTransformController* pkTransformController = (NiTransformController*)pkTarget->GetController(&NiTransformController_ms_RTTI);
    if (!pkTransformController || !NiObject::IsKindOf(&NiTransformInterpolator_ms_RTTI, pkTransformController->GetInterpolator())) {
        bNewController = true;
        pkTransformController = new NiTransformController;
        SynchronizeTimeControllers(pkController, pkTransformController);
    }

    NiLookAtInterpolator* pkLookAtInterp = new NiLookAtInterpolator;
    pkLookAtInterp->SetLookAt(pkController->GetLookAt());
    pkLookAtInterp->SetFlip(pkController->GetFlip());
    pkLookAtInterp->SetAxis((NiLookAtInterpolator::Axis)pkController->GetAxis());

    NiInterpolator* pkInterp = pkTransformController->GetInterpolator();
    NiPointer<NiInterpolator> spInterp = pkInterp;
    if (NiObject::IsKindOf(&NiTransformInterpolator_ms_RTTI, pkInterp)) {
        NiTransformInterpolator* pkTransformInterp = (NiTransformInterpolator*)pkInterp;
        if (pkTransformInterp->GetNumPosKeys() != 0) {
            NiPoint3Interpolator* pkTranslateInterp = new NiPoint3Interpolator;
            unsigned int uiNumKeys;
            NiAnimationKey::KeyType eType;
            unsigned char ucSize;
            NiPosKey* pkKeys = pkTransformInterp->GetPosData(uiNumKeys, eType, ucSize);
            pkTranslateInterp->SetKeys(pkKeys, uiNumKeys, eType);
            pkTransformInterp->GetTransformData()->SetPosAnim(0, 0, NiAnimationKey::NOINTERP);
            pkLookAtInterp->SetTranslateInterpolator(pkTranslateInterp);
        }
        if (pkTransformInterp->GetNumScaleKeys() != 0) {
            NiFloatInterpolator* pkScaleInterp = new NiFloatInterpolator;
            unsigned int uiNumKeys;
            NiAnimationKey::KeyType eType;
            unsigned char ucSize;
            NiFloatKey* pkKeys = pkTransformInterp->GetScaleData(uiNumKeys, eType, ucSize);
            pkScaleInterp->SetKeys(pkKeys, uiNumKeys, eType);
            pkTransformInterp->GetTransformData()->SetScaleAnim(0, 0, NiAnimationKey::NOINTERP);
            pkLookAtInterp->SetScaleInterpolator(pkScaleInterp);
        }
    }

    pkTransformController->SetInterpolator(pkLookAtInterp);
    pkLookAtInterp->Collapse();
    if (bNewController)
        pkTransformController->SetTarget(pkTarget);
    if (pkTarget)
        pkTarget->RemoveController(pkController);
}
}   // namespace ns_NiOldAnimationConverter_ConvertLookAtController

// @f4 0x141c306f0  gamebryo/corelibs/nianimation/NiOldAnimationConverter.cpp:160
namespace ns_NiOldAnimationConverter_ConvertRollController {

class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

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

    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }

    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }
};

class NiTimeController;

class NiObjectNET : public NiObject {
public:
    void RemoveController(NiTimeController* pkCtlr);
    NiTimeController* GetControllers() const;

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
};

inline NiTimeController* NiObjectNET::GetControllers() const
{
    return m_spControllers;
}



class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

    void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime, bool bRecurse) const;

    float m_fLastTime;
};



class NiFloatInterpolator : public NiInterpolator {
public:
    NiFloatInterpolator(NiFloatData* pkFloatData = 0);

    float m_fFloatValue;
    NiPointer<NiFloatData> m_spFloatData;
    unsigned int m_uiLastIdx;
};


class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };

    void SetRollInterpolator(NiFloatInterpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[1] = pkInterp;
        else
            m_aspInterpolators[1] = 0;
    }

private:
    enum { FLIP_MASK = 0x0001, AXIS_MASK = 0x0006, AXIS_POS = 1 };

    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
};

class NiTimeController : public NiObject {
public:
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();

    NiObjectNET* GetTarget() const { return m_pkTarget; }
    NiTimeController* GetNext() const { return m_spNext; }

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
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
public:
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0);
    virtual void ResetTimeExtrema();
};

class NiTransformController : public NiInterpController {
public:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiFloatController : public NiTimeController {
public:
    NiFloatData* GetFloatData() const { return m_spFloatData; }

    unsigned int m_uiLastIdx;
    NiPointer<NiFloatData> m_spFloatData;
};

class NiRollController : public NiFloatController {
};

// Q14: RTTI objects without names in the symbol map (NiTransformController, NiLookAtInterpolator)
extern const NiRTTI NiTransformController_ms_RTTI;
extern const NiRTTI NiLookAtInterpolator_ms_RTTI;

class NiOldAnimationConverter {
protected:
    static void SynchronizeTimeControllers(const NiTimeController* pkSrc, NiTimeController* pkDest);
    static void ConvertRollController(NiRollController* pkController);
};

// src: PC_PDB_2019 0x141c306f0
void NiOldAnimationConverter::ConvertRollController(NiRollController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();
    NiTimeController* pkCtlr = pkTarget->GetControllers();
    while (pkCtlr) {
        if (NiObject::IsKindOf(&NiTransformController_ms_RTTI, pkCtlr)) {
            NiTransformController* pkTransformController = (NiTransformController*)pkCtlr;
            NiInterpolator* pkInterp = pkTransformController->GetInterpolator();
            if (NiObject::IsKindOf(&NiLookAtInterpolator_ms_RTTI, pkInterp)) {
                NiLookAtInterpolator* pkLookAtInterp = (NiLookAtInterpolator*)pkInterp;
                NiFloatData* pkFloatData = pkController->GetFloatData();
                NiFloatInterpolator* pkRollInterp = new NiFloatInterpolator(pkFloatData);
                pkLookAtInterp->SetRollInterpolator(pkRollInterp);
                SynchronizeTimeControllers(pkController, pkTransformController);
                float fStart;
                float fEnd;
                pkLookAtInterp->GetActiveTimeRange(fStart, fEnd, true);
                pkLookAtInterp->GuaranteeTimeRange(fStart, fEnd);
                pkTransformController->ResetTimeExtrema();
                pkLookAtInterp->Collapse();
                break;
            }
        }
        pkCtlr = pkCtlr->GetNext();
    }
    pkTarget->RemoveController(pkController);
}
}   // namespace ns_NiOldAnimationConverter_ConvertRollController

// @f4 0x141c30890  gamebryo/corelibs/nianimation/NiOldAnimationConverter.cpp:207
namespace ns_NiOldAnimationConverter_ConvertPathController {
class NiObjectNET;
class NiTimeController;
class NiInterpolator;

extern const NiRTTI NiTransformController_ms_RTTI;


template <class T, class Owner>
class NiTFlags {
public:
    bool GetField(T uMask, T uPos) const
    {
        return ((m_uFlags & uMask) >> uPos) != 0;
    }

    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= static_cast<T>(~uMask);
        }
    }

    T m_uFlags;
};

class NiObject : public NiRefObject {
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    virtual const NiRTTI* GetRTTI() const; // 2 (+0x10)
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
};

class NiObjectNET : public NiObject {
public:
    void SetControllers(NiTimeController* pkController);
    void RemoveController(NiTimeController* pkController);
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiTimeController : public NiObject {
public:
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void SetTarget(NiObjectNET* pkTarget); // 43 (+0x158)

    NiObjectNET* GetTarget() const { return m_pkTarget; }
    NiTimeController* GetNext() const { return m_spNext; }
    void SetNext(NiTimeController* pkNext) { m_spNext = pkNext; }

    uint16_t m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;               // +0x38
    NiPointer<NiTimeController> m_spNext;  // +0x40
};

class NiInterpController : public NiTimeController {
public:
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual NiInterpolator* GetInterpolator(uint16_t usIndex = 0) const; // 54 (+0x1b0)
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, uint16_t usIndex = 0); // 55 (+0x1b8)
};

class NiSingleInterpController : public NiInterpController {
public:
    NiPointer<NiInterpolator> m_spInterpolator; // +0x48
};

class NiTransformController : public NiSingleInterpController {
public:
    NiTransformController();
};


class NiPathController : public NiTimeController {
public:
    enum BankDir {
        NEGATIVE = -1,
        POSITIVE = 1
    };

    enum {
        OPENCURVE_MASK = 0x0002,
        OPENCURVE_POS = 1,
        ALLOWFLIP_MASK = 0x0004,
        ALLOWFLIP_POS = 2,
        BANK_MASK = 0x0008,
        BANK_POS = 3,
        CVELOCITY_MASK = 0x0010,
        CVELOCITY_POS = 4,
        FOLLOW_MASK = 0x0020,
        FOLLOW_POS = 5,
        FLIP_MASK = 0x0040,
        FLIP_POS = 6
    };

    bool GetOpenCurve() const { return m_uFlags.GetField(OPENCURVE_MASK, OPENCURVE_POS); }
    bool GetAllowFlip() const { return m_uFlags.GetField(ALLOWFLIP_MASK, ALLOWFLIP_POS); }
    bool GetBank() const { return m_uFlags.GetField(BANK_MASK, BANK_POS); }
    bool GetConstVelocity() const { return m_uFlags.GetField(CVELOCITY_MASK, CVELOCITY_POS); }
    bool GetFollow() const { return m_uFlags.GetField(FOLLOW_MASK, FOLLOW_POS); }
    bool GetFlip() const { return m_uFlags.GetField(FLIP_MASK, FLIP_POS); }

    NiPosData* GetPathData() const { return m_spPathData; }
    NiFloatData* GetPctData() const { return m_spPctData; }
    float GetMaxBankAngle() const { return m_fMaxBankAngle; }
    float GetSmoothing() const { return m_fSmoothing; }
    int16_t GetFollowAxis() const { return m_sFollowAxis; }
    BankDir GetBankDir() const { return m_eBankDir; }

    NiTFlags<uint16_t, NiPathController> m_uFlags; // +0x48
    uint32_t m_uiLastPathIdx;                      // +0x4C
    uint32_t m_uiLastPctIdx;                       // +0x50
    NiPointer<NiPosData> m_spPathData;             // +0x58
    NiPointer<NiFloatData> m_spPctData;            // +0x60
    float* m_pfPartialLength;                      // +0x68
    float m_fTotalLength;                          // +0x70
    float m_fMaxBankAngle;                         // +0x74
    float m_fSmoothing;                            // +0x78
    int16_t m_sFollowAxis;                         // +0x7C
    float m_fMaxCurvature;                         // +0x80
    BankDir m_eBankDir;                            // +0x84
};

class NiInterpolator : public NiObject {
public:
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void Collapse(); // 52 (+0x1a0)

    float m_fLastTime;
};

class NiKeyBasedInterpolator : public NiInterpolator {
};

class NiPathInterpolator : public NiKeyBasedInterpolator {
public:
    enum {
        OPENCURVE_MASK = 0x0002,
        ALLOWFLIP_MASK = 0x0004,
        BANK_MASK = 0x0008,
        CVELOCITY_MASK = 0x0010,
        FOLLOW_MASK = 0x0020,
        FLIP_MASK = 0x0040
    };

    NiPathInterpolator(NiPosData* pkPathData, NiFloatData* pkPctData);

    void SetOpenCurve(bool bOpenCurve) { m_uFlags.SetBit(bOpenCurve, OPENCURVE_MASK); }
    void SetAllowFlip(bool bAllowFlip) { m_uFlags.SetBit(bAllowFlip, ALLOWFLIP_MASK); }
    void SetBank(bool bBank) { m_uFlags.SetBit(bBank, BANK_MASK); }
    void SetConstVelocity(bool bCVelocity)
    {
        m_uFlags.SetBit(bCVelocity, CVELOCITY_MASK);
        if (bCVelocity) {
            SetConstantVelocityData();
        }
    }
    void SetFollow(bool bFollow) { m_uFlags.SetBit(bFollow, FOLLOW_MASK); }
    void SetFlip(bool bFlip) { m_uFlags.SetBit(bFlip, FLIP_MASK); }

    void SetBankDir(NiPathController::BankDir eDir) { m_eBankDir = eDir; }
    void SetMaxBankAngle(float fAngle) { m_fMaxBankAngle = fAngle; }
    void SetSmoothing(float fSmooth) { m_fSmoothing = fSmooth; }
    void SetFollowAxis(int16_t sAxis) { m_sFollowAxis = sAxis; }

private:
    void SetConstantVelocityData();

public:
    NiTFlags<uint16_t, NiPathInterpolator> m_uFlags; // +0x18
    uint32_t m_uiLastPathIdx;                        // +0x1C
    uint32_t m_uiLastPctIdx;                         // +0x20
    NiPointer<NiPosData> m_spPathData;               // +0x28
    NiPointer<NiFloatData> m_spPctData;              // +0x30
    float* m_pfPartialLength;                        // +0x38
    float m_fTotalLength;                            // +0x40
    float m_fMaxBankAngle;                           // +0x44
    float m_fSmoothing;                              // +0x48
    int16_t m_sFollowAxis;                           // +0x4C
    float m_fMaxCurvature;                           // +0x50
    NiPathController::BankDir m_eBankDir;            // +0x54
    float m_kPositionX;                              // +0x58
    float m_kPositionY;                              // +0x5C
    float m_kPositionZ;                              // +0x60
    float m_kRotationW;                              // +0x64
    float m_kRotationX;                              // +0x68
    float m_kRotationY;                              // +0x6C
    float m_kRotationZ;                              // +0x70
    float m_fLastPct;                                // +0x74
};

class NiOldAnimationConverter {
protected:
    static void ConvertPathController(NiPathController* pkController);
    static void SynchronizeTimeControllers(const NiTimeController* pkSrc, NiTimeController* pkDest);
};

// src: PC_PDB_2019 0x141c30890
void NiOldAnimationConverter::ConvertPathController(NiPathController* pkController)
{
    NiObjectNET* pkTarget = pkController->GetTarget();

    NiTransformController* pkTransformCtlr =
        static_cast<NiTransformController*>(pkTarget->GetController(&NiTransformController_ms_RTTI));
    NiPointer<NiTransformController> spTransformCtlr = pkTransformCtlr;

    NiPathInterpolator* pkInterp =
        new NiPathInterpolator(pkController->GetPathData(), pkController->GetPctData());

    pkInterp->SetAllowFlip(pkController->GetAllowFlip());
    pkInterp->SetBank(pkController->GetBank());
    pkInterp->SetBankDir(pkController->GetBankDir());
    pkInterp->SetConstVelocity(pkController->GetConstVelocity());
    pkInterp->SetFollow(pkController->GetFollow());
    pkInterp->SetMaxBankAngle(pkController->GetMaxBankAngle());
    pkInterp->SetSmoothing(pkController->GetSmoothing());
    pkInterp->SetFollowAxis(pkController->GetFollowAxis());
    pkInterp->SetFlip(pkController->GetFlip());
    pkInterp->SetOpenCurve(pkController->GetOpenCurve());

    if (pkTransformCtlr && !pkTransformCtlr->GetInterpolator(0)) {
        pkTransformCtlr->SetInterpolator(pkInterp, 0);
        SynchronizeTimeControllers(pkController, pkTransformCtlr);
    } else {
        spTransformCtlr = new NiTransformController();
        spTransformCtlr->SetInterpolator(pkInterp, 0);
        spTransformCtlr->SetTarget(pkTarget);
        SynchronizeTimeControllers(pkController, spTransformCtlr);

        pkTarget->SetControllers(spTransformCtlr->GetNext());
        spTransformCtlr->SetNext(pkController->GetNext());
        pkController->SetNext(spTransformCtlr);
    }

    pkInterp->Collapse();
    if (pkTarget) {
        pkTarget->RemoveController(pkController);
    }
}
}   // namespace ns_NiOldAnimationConverter_ConvertPathController
