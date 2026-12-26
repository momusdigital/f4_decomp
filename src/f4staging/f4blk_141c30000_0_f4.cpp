// src/f4staging/f4blk_141c30000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x141c30300
namespace f4m_141c30300 {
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

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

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
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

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

class NiAVObject;

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiPosKey;
class NiFloatKey;
class NiRotKey;
class NiPosData : public NiObject {
};
class NiFloatData : public NiObject {
};

class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void Collapse();

    float m_fLastTime;
};

class NiQuaternion {
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// NiTransformData::SetPosAnim is bound under its FUN_ name: its symbol-map name spells NiPosKey as a struct
class NiTransformData;
void FUN_141c2f600(NiTransformData* pkThis, NiPosKey* pkKeys, unsigned int uiNumKeys, int eType);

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
    void SetPosAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) { FUN_141c2f600(this, pkKeys, uiNumKeys, eType); }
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();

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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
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
extern const NiRTTI DAT_145c0a960;
extern const NiRTTI DAT_145c0a8c8;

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
    NiTransformController* pkTransformController = (NiTransformController*)pkTarget->GetController(&DAT_145c0a960);
    if (!pkTransformController || !NiObject::IsKindOf(&DAT_145c0a8c8, pkTransformController->GetInterpolator())) {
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
    if (NiObject::IsKindOf(&DAT_145c0a8c8, pkInterp)) {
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
}   // namespace f4m_141c30300

// @f4 0x141c306f0
namespace f4m_141c306f0 {
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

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
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();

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

class NiAVObject;

class NiFloatData : public NiObject {
};

class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

    void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime, bool bRecurse) const;

    float m_fLastTime;
};

class NiQuaternion {
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiFloatInterpolator : public NiInterpolator {
public:
    NiFloatInterpolator(NiFloatData* pkFloatData = 0);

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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();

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
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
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
extern const NiRTTI DAT_145c0a960;
extern const NiRTTI DAT_145c0bab0;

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
        if (NiObject::IsKindOf(&DAT_145c0a960, pkCtlr)) {
            NiTransformController* pkTransformController = (NiTransformController*)pkCtlr;
            NiInterpolator* pkInterp = pkTransformController->GetInterpolator();
            if (NiObject::IsKindOf(&DAT_145c0bab0, pkInterp)) {
                NiLookAtInterpolator* pkLookAtInterp = (NiLookAtInterpolator*)pkInterp;
                NiFloatData* pkFloatData = pkController->GetFloatData();
                NiFloatInterpolator* pkRollInterp = new NiFloatInterpolator(pkFloatData);
                pkLookAtInterp->SetRollInterpolator(pkRollInterp);
                SynchronizeTimeControllers(pkController, pkTransformController);
                float fBeginKeyTime;
                float fEndKeyTime;
                pkLookAtInterp->GetActiveTimeRange(fBeginKeyTime, fEndKeyTime, true);
                pkLookAtInterp->GuaranteeTimeRange(fBeginKeyTime, fEndKeyTime);
                pkTransformController->ResetTimeExtrema();
                pkLookAtInterp->Collapse();
                break;
            }
        }
        pkCtlr = pkCtlr->GetNext();
    }
    pkTarget->RemoveController(pkController);
}
}   // namespace f4m_141c306f0

// @f4 0x141c30890
namespace f4m_141c30890 {
class NiRTTI;
class NiObjectNET;
class NiTimeController;
class NiInterpolator;
class NiPosData;
class NiFloatData;

extern const NiRTTI DAT_145c0a960;

template <class T>
class NiPointer {
public:
    NiPointer(T* pkObject = 0)
        : m_pObject(pkObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const
    {
        return m_pObject;
    }

    T* operator->() const
    {
        return m_pObject;
    }

    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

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

class NiPosData : public NiObject {};
class NiFloatData : public NiObject {};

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
        static_cast<NiTransformController*>(pkTarget->GetController(&DAT_145c0a960));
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
}   // namespace f4m_141c30890
