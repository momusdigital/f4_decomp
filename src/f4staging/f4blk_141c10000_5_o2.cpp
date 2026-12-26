// src/f4staging/f4blk_141c10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141c15000
namespace f4m_141c15000 {
class BSFixedString {
public:
    const char* QString() const;
    operator const char*() const { return QString(); }
    bool operator!() const;

    void* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            T* pOld = m_pObject;
            T* pObject = kPtr.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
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
    const char* GetName() const { return m_pcName; }
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class BSGeometry;
class NiGeometry;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry* IsGeometry();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual NiGeometry* IsNiGeometry();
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

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const { return (IsKindOf(pkRTTI) ? (NiObject*)this : 0); }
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
};

class NiTimeController;

class NiObjectNET : public NiObject {
public:
    void RemoveController(NiTimeController* pkCtlr);
    NiTimeController* GetControllers() const { return m_spControllers; }

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
};

class NiProperty : public NiObjectNET {
};

class NiAVObject : public NiObjectNET {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    void* m_spExtra;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
};

class NiGeometry : public NiAVObject {
public:
    NiPointer<NiProperty> spProperties[2];
};

class BSGeometry : public NiAVObject {
public:
    void* unk120;
    void* unk128;
    NiPointer<NiProperty> spProperties[2];
};

class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& kName);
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
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool ResolveDependents(NiAVObjectPalette* pkPalette);
};

class NiBlendInterpolator : public NiInterpolator {
};

// Q14: NiBlendInterpolator::ms_RTTI and NiInterpController::INVALID_INDEX have no names in the symbol map
extern const NiRTTI DAT_145c0aa08;
extern const unsigned short DAT_142e1cc04;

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

    NiTimeController* GetNext() const { return m_spNext; }
    void SetNext(NiTimeController* pkNext) { m_spNext = pkNext; }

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
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual void v53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex);
    virtual void v56();
    virtual const char* GetCtlrID();
    virtual void v58();
    virtual void v59();
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
        float fWeightThreshold, unsigned char ucArraySize) const;

    void SetManagerControlled(bool bManagerControlled)
    {
        if (bManagerControlled)
            m_uFlags |= 0x20;
        else
            m_uFlags &= ~0x20;
    }
};

class NiControllerManager : public NiTimeController {
public:
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    bool m_bCumulative;
    void* unkB0;
    void* unkB8;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    bool StoreTargets(NiAVObject* pkRoot);

protected:
    bool ResolveTransformInterpolators(NiAVObject* pkRoot, NiAVObjectPalette* pkPalette, unsigned int uiFlags);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15000
bool NiControllerSequence::StoreTargets(NiAVObject* pkRoot)
{
    NiAVObjectPalette* pkPalette = m_pkOwner->m_spObjectPalette;
    if (m_kAccumRootName.QString())
        m_pkAccumRoot = pkPalette->GetAVObject(m_kAccumRootName);
    bool bUpdate = ResolveTransformInterpolators(pkRoot, pkPalette, 0);
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        IDTag& kTag = m_pkIDTagArray[ui];
        if (!pkInterp->ResolveDependents(pkPalette))
            continue;
        if (m_pkInterpArray[ui].m_pkBlendInterp)
            continue;
        NiAVObject* pkAVObject = pkPalette->GetAVObject(kTag.m_kAVObjectName);
        NiObjectNET* pkTarget = pkAVObject;
        if (pkAVObject) {
            BSGeometry* pkGeom = pkAVObject->IsGeometry();
            if (kTag.m_kPropertyType.QString() && pkGeom) {
                NiProperty* pkProp = pkGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        NiGeometry* pkNiGeom = pkAVObject ? pkAVObject->IsNiGeometry() : 0;
        if (pkTarget) {
            if (kTag.m_kPropertyType.QString() && pkNiGeom) {
                NiProperty* pkProp = pkNiGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkNiGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        if (!pkTarget) {
            if (*reinterpret_cast<const unsigned short*>(kTag.m_kAVObjectName.QString()) == 0x2323)
                bRemovableObjects = true;
            continue;
        }
        NiInterpController* pkCtlr = 0;
        NiTimeController* pkTimeCtlr = pkTarget->GetControllers();
        while (pkTimeCtlr) {
            if (strcmp(pkTimeCtlr->GetRTTI()->GetName(), kTag.m_kCtlrType) == 0) {
                const char* pcCtlrID = static_cast<NiInterpController*>(pkTimeCtlr)->GetCtlrID();
                if (!pcCtlrID) {
                    if (!kTag.m_kCtlrID) {
                        pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                        break;
                    }
                } else if (kTag.m_kCtlrID.QString() && strcmp(pcCtlrID, kTag.m_kCtlrID) == 0) {
                    pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                    break;
                }
            }
            pkTimeCtlr = pkTimeCtlr->GetNext();
        }
        if (!pkCtlr) {
            pkCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (!pkCtlr)
                continue;
            pkCtlr->SetTarget(pkTarget);
            bUpdate = true;
            if (pkTarget == m_pkOwner->m_pkTarget) {
                pkTarget->RemoveController(pkCtlr);
                pkCtlr->SetNext(m_pkOwner->GetNext());
                m_pkOwner->SetNext(pkCtlr);
            }
        }
        unsigned short usIndex = pkCtlr->GetInterpolatorIndex(kTag.m_kInterpolatorID);
        if (usIndex == DAT_142e1cc04)
            continue;
        NiBlendInterpolator* pkBlendInterp = static_cast<NiBlendInterpolator*>(NiObject::DynamicCast(&DAT_145c0aa08, pkCtlr->GetInterpolator(usIndex)));
        bool bCumulative = false;
        if (m_pkAccumRoot == pkTarget && m_pkOwner->m_bCumulative)
            bCumulative = true;
        if (!pkBlendInterp) {
            pkBlendInterp = pkCtlr->CreateBlendInterpolator(usIndex, true, bCumulative, 0.0f, 2);
            pkCtlr->SetInterpolator(pkBlendInterp, usIndex);
            if (!pkBlendInterp)
                continue;
        }
        pkCtlr->SetManagerControlled(true);
        m_pkInterpArray[ui].m_spInterpCtlr = pkCtlr;
        m_pkInterpArray[ui].m_pkBlendInterp = pkBlendInterp;
    }
    if (bUpdate) {
        bool bSelectiveUpdate;
        bool bRigid;
        static_cast<NiAVObject*>(m_pkOwner->m_pkTarget)->SetSelectiveUpdateFlags(bSelectiveUpdate, true, bRigid);
    }
    return true;
}
}   // namespace f4m_141c15000

// @f4 0x141c155e0
namespace f4m_141c155e0 {
struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(float, int);
    uint8_t pad8[0x10];
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    uint8_t pad28[0x40];
    int m68;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    long m8;
};

void FUN_141c155e0(Object* seq, void* extra1, void* extra2, void* extra3)
{
    if (seq->m68 != 0)
    {
        seq->vf40(0.0f, 0);
    }
    for (unsigned int cur = 0; cur < seq->m18; cur++)
    {
        Object2* target = (Object2*)(*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x8));
        if (target != 0)
        {
            (*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x8)) = 0;
            long count = _InterlockedDecrement(&target->m8);
            if (count == 0)
            {
                target->vf1();
            }
        }
        (*(void**)((uint8_t*)seq->m20 + ((uint64_t)cur << 5) + 0x10)) = 0;
    }
}
}   // namespace f4m_141c155e0

// @f4 0x141c15670
namespace f4m_141c15670 {
// src: PC_PDB_2019 (class name).  Reasoned field.
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    uint8_t unk08[0x18 - 0x08];
    float m_fLastTime;
};

class NiTextKeyExtraData;
class NiControllerSequence;

// src: PC_PDB_2019 (class name and member)
class NiControllerManager {
protected:
    friend class NiControllerSequence;
    void NotifySequenceActivate(NiControllerSequence* pkSequence);
};
class NiAVObject;
class NiStringPalette;
class BSAnimNote;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
        INACTIVE,
        ANIMATING,
        EASINGIN,
        EASINGOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE
    };

    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                  NiControllerSequence* pkTimeSyncSeq, bool bTransition);

protected:
    bool VerifyDependencies(NiControllerSequence* pkSequence)
    {
        NiControllerSequence* pkPartner = pkSequence->m_pkPartnerSequence;
        if (pkPartner) {
            if (pkPartner == this || !VerifyDependencies(pkPartner)) {
                return false;
            }
        }
        return true;
    }
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
    void AttachInterpolators(char cPriority);

    void SetState(AnimState eState)
    {
        bool bNotify = (m_eState == INACTIVE);
        m_eState = eState;
        if (bNotify) {
            m_pkOwner->NotifySequenceActivate(this);
        }
    }

public:

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15670
bool NiControllerSequence::Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                                    NiControllerSequence* pkTimeSyncSeq, bool bTransition)
{
    if (m_eState != INACTIVE) {
        return false;
    }

    m_pkPartnerSequence = nullptr;
    if (pkTimeSyncSeq) {
        if (!VerifyDependencies(pkTimeSyncSeq) || !VerifyMatchingMorphKeys(pkTimeSyncSeq)) {
            return false;
        }
        m_pkPartnerSequence = pkTimeSyncSeq;
    }

    m_fSeqWeight = fWeight;
    AttachInterpolators(cPriority);

    if (fEaseInTime > 0.0f) {
        if (bTransition) {
            SetState(TRANSDEST);
        } else {
            SetState(EASINGIN);
        }
        m_fStartTime = -3.402823466e+38f;
        m_fEndTime = fEaseInTime;
    } else {
        SetState(ANIMATING);
        m_fStartTime = 0.0f;
    }

    if (bStartOver) {
        m_fOffset = -3.402823466e+38f;
    }
    m_fLastTime = -3.402823466e+38f;
    m_fLastScaledTime = 0.0f;
    return true;
}
}   // namespace f4m_141c15670

// @f4 0x141c15a50
namespace f4m_141c15a50 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(float, unsigned char, int);
    uint8_t pad8[0x58];
    void* m60;
    int m68;
};

struct Object2
{
    uint8_t pad0[0x30];
    float m30;
    uint8_t pad34[0x1c];
    unsigned int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    int m68;
    unsigned int m6c;
    unsigned int m70;
    float m74;
    uint8_t pad78[0x8];
    void* m80;
};

extern "C" unsigned char FUN_141c15670(Object*, unsigned char, void*, float, float, Object2*, unsigned char);
extern "C" void FUN_141c17690(Object2*, unsigned char);
extern "C" void FUN_141c1a250(void*, Object*);

bool FUN_141c15a50(Object* apArg1, Object2* apArg2, float apArg3, int apArg4, float apArg5, float apArg6)
{
    apArg1->vf40(0.0f, 1, apArg4);
    if (FUN_141c15670(apArg1, (unsigned char)apArg4, 0, apArg5, apArg3, apArg2, 1) == 0 || apArg2->m68 != 0)
    {
        return false;
    }
    apArg2->m30 = apArg6;
    apArg2->m80 = 0;
    FUN_141c17690(apArg2, (unsigned char)apArg4);
    if (apArg3 > 0.0f)
    {
        unsigned char oldState = (unsigned char)(apArg2->m68 == 0);
        apArg2->m68 = 5;
        if (oldState != 0)
        {
            FUN_141c1a250(apArg2->m60, (Object*)(apArg2));
        }
        apArg2->m74 = apArg3;
        apArg2->m70 = 0xff7fffff;
    }
    else
    {
        unsigned char oldState = (unsigned char)(apArg2->m68 == 0);
        apArg2->m68 = 1;
        if (oldState != 0)
        {
            FUN_141c1a250(apArg2->m60, (Object*)(apArg2));
        }
        apArg2->m70 = 0;
    }
    apArg2->m6c = 0xff7fffff;
    apArg2->m50 = 0xff7fffff;
    apArg2->m58 = 0;
    unsigned char oldState2 = (unsigned char)(apArg1->m68 == 0);
    apArg1->m68 = 6;
    if (oldState2 != 0)
    {
        FUN_141c1a250(apArg1->m60, apArg1);
    }
    return true;
}
}   // namespace f4m_141c15a50

// @f4 0x141c15fc0
namespace f4m_141c15fc0 {
struct Item_141c15fc0
{
    char pad00[0x80];
    void* parent;               // 0x80
};

struct Owner_141c15fc0
{
    bool FUN_141c17d30(void* parent);
    bool FUN_141c17d60(Item_141c15fc0* item);
    bool FUN_141c15fc0(Item_141c15fc0* item);
};

bool Owner_141c15fc0::FUN_141c15fc0(Item_141c15fc0* item)
{
    if (item)
    {
        void* parent = item->parent;
        if (!parent || (parent != this && FUN_141c17d30(parent)))
        {
            if (FUN_141c17d60(item))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141c15fc0
