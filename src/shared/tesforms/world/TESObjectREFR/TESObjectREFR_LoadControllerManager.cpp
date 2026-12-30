// src: PC_PDB_2019 0x1403f2f60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include <float.h>
#include <new>
#include <stdlib.h>
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTMallocInterface.h"

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class BGSInventoryList;
class TESBoundObject;
class TESObjectCELL;

extern float fCellAppTime;   // fCellAppTime (src: PDB 1.10.155; the shared map has no name for it)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, the base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

class NiAVObject;
class NiCamera;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiNode;
class NiObjectGroup;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiAVObjectPalette;
class BSAnimNoteListener;

// src: PDB 1.10.155 (class, the member, the constructors, the destructor; parameter names are ours where the PDB gives none)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;  // 00
};

// src: PDB 1.10.155 (class, the members, the constructor)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags) : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;                // 00
    unsigned char unknown004[0x4];
    NiCamera* pCamera;          // 08
    unsigned int Flags;         // 10
    unsigned int RenderObjects; // 14
    unsigned int FadeNodeDepth; // 18
    unsigned char unknown01c[0x4];
};


// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 39 in descending overload order, static member, the size, 0x10)
// src: PDB 1.10.155 (base, the size, 0x48; the members used, at their offsets)
class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;  // 10
    unsigned char unknown012[0x36];
};

// src: PDB 1.10.155 (class template, the base, the destructor, the members at their offsets, the size, 0x18)
template <class T, class TAllocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    // Q14: the index parameter is int here: the game's sequence search compares its index unsigned but walks the
    // element address with a pointer (the strength-reduced form of a sign-extended index); an unsigned int parameter
    // gives [base + index * 8] addressing instead.
    T& GetAt(int iIndex) const { return m_pBase[iIndex]; }

    T* m_pBase;                    // 08
    unsigned char unknown010[0x2];
    unsigned short m_usSize;       // 12
    unsigned char unknown014[0x4];
};



// src: PDB 1.10.155 (class template, from its instance, the base, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the members at their offsets, the size, 0x10)
template <class T, class TAllocator>
class NiTSet
{
public:
    NiTSet();
    ~NiTSet();

    T* m_pBase;              // 00
    unsigned int m_uiAlloced;  // 08
    unsigned int m_uiUsed;     // 0c
};

// src: PDB 1.10.155 (class template, from its instance, the base, the size, 0x10)
template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> >
{
};

// src: PDB 1.10.155 (class template, from its instance, the base, the size, 0x10)
template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, virtual slot 40 and the overrides, the constructors, the destructor, the members used at their offsets, static members, the size, 0xb8)
class NiControllerSequence : public NiObject
{
public:
    NiControllerSequence(const BSFixedString& arName, unsigned int auiArraySize, unsigned int auiArrayGrowBy);
    virtual ~NiControllerSequence();

    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);

    bool Activate(char acType, bool abActivate, float afTime, float afLoKeyTime, NiControllerSequence* apPartnerSequence, bool abTransition);

    static const NiRTTI ms_RTTI;

    BSFixedString m_kName;               // 10
    unsigned char unknown018[0x50];
    enum AnimState { INACTIVE = 0 };
    AnimState m_eState;                  // 68
    float m_fOffset;                     // 6c
    unsigned char unknown070[0x48];
};

// src: PDB 1.10.155 (base, the members at their offsets, the size, 0xc8)
class NiControllerManager : public NiTimeController
{
public:
    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;  // 48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;          // 60 (the set at 60, its array below)
    unsigned char unknown070[0x58];
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;  // 10
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (class, the base, the methods used, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);
    void UpdateSelected(NiUpdateData& arData);

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (the struct, the member at its offset, the size, 0x28)
struct LOADED_REF_DATA
{
    unsigned char unknown000[0x8];
    NiPointer<NiAVObject> m_spData3D;  // 08
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (enum OBJECT_ACTION: the enumerators used)
enum OBJECT_ACTION
{
    OBJECT_ACTION_OPEN = 4,
    OBJECT_ACTION_OPEN_BY_DEFAULT = 8
};

// src: PDB 1.10.155 (class, the members and methods used)
class ExtraDataList
{
public:
    bool GetAction(OBJECT_ACTION aeAction) const;
    void SetAction(OBJECT_ACTION aeAction);
    void ClearAction(OBJECT_ACTION aeAction);

    unsigned char unknown000[0x28];
};

// src: PDB 1.10.155 (class, the member, the size, 0x4)
class BGSChangeFlags
{
public:
    BGSChangeFlags(int aiFlags) : iFlags(aiFlags) {}

    int iFlags;  // 00
};

// src: PDB 1.10.155 (class, the method used)
class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aChangeFlags) const;
};

// src: PDB 1.10.155 (the global: the save-load game singleton)
extern BGSSaveLoadGame* pSaveLoadGame;   // pSaveLoadGame (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (class, the static members and the method used)
class BGSOpenCloseForm
{
public:
    static bool IsOpenCloseForm(TESForm* apForm);

};

// BGSOpenCloseForm::OpenStringSC and CloseStringSC (src: PDB 1.10.155; no map names)
extern const BSFixedString BGSOpenCloseForm_OpenStringSC;
extern const BSFixedString BGSOpenCloseForm_CloseStringSC;

// TESObjectREFR::LoadControllerManager's function-local static tempNameSC, its guard and its atexit destructor
// (src: PDB 1.10.155 names; the map binds none of them)
extern BSFixedString tempNameSC;
extern unsigned int S42_TESObjectREFR;
void __cdecl atexit_TESObjectREFR_LoadControllerManager_tempNameSC();

// src: PDB 1.10.155 (class, the methods used, the members, the size, 0x28)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();

    unsigned int LoadVariableSizedValue();

    // BGSLoadGameBuffer::LoadStringA(BSFixedString &) (src: PDB 1.10.155): the shared map has no name for this copy.
    void LoadStringA(BSFixedString& arString);

    unsigned char unknown008[0x18];
    unsigned int iBufferSize;      // 20
    unsigned int iBufferPosition;  // 24
};

// src: PDB 1.10.155 (class, the method used, the members, the size, 0x28)
class BGSLoadFormData
{
public:
    TESObjectREFR* GetReference();

    unsigned int iFormID;            // 00
    unsigned int uiDataSize;         // 04
    unsigned int uiUncompressedSize; // 08
    TESForm* pForm;                  // 10
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (bases, the size, 0x50)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (class, the first eight bases, the members at their offsets, the statics, the size, 0x110; the flag-only kit header declares no new virtuals)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    static bool LoadControllerManager(NiControllerManager* apManager, BGSLoadFormBuffer* apLoadGameBuffer, float afTime);
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a();
    virtual NiAVObject* Get3D(bool abBackground) const;   // slot 0x8b (+0x458)  src: PC_PDB_2019 0x14042ad90
    virtual NiAVObject* Get3D() const;                    // slot 0x8c (+0x460)  src: PC_PDB_2019 0x140405e50

    unsigned char unknown060[0x60];
    OBJ_REFR data;                    // c0
    LOADED_REF_DATA* pLoadedData;     // f0
    BGSInventoryList* pInventoryList; // f8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    unsigned short usRefScale;        // 108
    unsigned char eModelState;        // 10a
    bool bPredestroyed;               // 10b
    unsigned char unknown10c[0x4];
};

class BSUtilities
{
public:
    static bool HasParticleSystem(NiObjectNET* apObject);
};

class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool abReset);
};

// src: PDB 1.10.155 (the thread-local statics of TESObjectREFR)
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;        // TESObjectREFR::pBackgroundLoading3D (src: PDB 1.10.155)
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;     // TESObjectREFR::pBackgroundLoadingRef (src: PDB 1.10.155)
// @f4-second-body 0x140405e50
// src: PC_PDB_2019 0x140405e50 (TESObjectREFR::Get3D; byte-exact against its kept copy; the game inlines it below)
NiAVObject* TESObjectREFR::Get3D() const
{
    NiAVObject* p3D = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        p3D = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
        p3D = pLoadedData->m_spData3D;
    return p3D;
}

// src: PDB 1.10.155 (the anonymous namespace helper of this unit, declared beside its caller)
namespace
{
    void SequenceLoadGame(NiControllerSequence& arSequence, BGSLoadGameBuffer* apLoadGameBuffer, float afTime);
}

// src: PC_PDB_2019 0x1403f2f60
bool TESObjectREFR::LoadControllerManager(NiControllerManager* apManager, BGSLoadFormBuffer* apLoadGameBuffer, float afTime)
{
    if (afTime == -1.0f)
        afTime = fCellAppTime;

    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();

    if (apManager)
    {
        for (unsigned int uiIndex = 0; uiIndex < apManager->m_kActiveSequences.m_uiUsed; ++uiIndex)
            apManager->m_kActiveSequences.m_pBase[uiIndex]->Deactivate(0.0f, false);

        if (uiCount != 0)
            apManager->m_uFlags = static_cast<unsigned short>(apManager->m_uFlags | 8);
    }

    bool bResult = false;
    TESObjectREFR* pRef = apLoadGameBuffer->GetReference();
    NiAVObject* p3D = pRef ? pRef->TESObjectREFR::Get3D() : 0;
    bool bOpenClose = pRef ? BGSOpenCloseForm::IsOpenCloseForm(pRef->data.pObjectReference) : false;

    for (unsigned int uiLoop = 0; uiLoop < uiCount; ++uiLoop)
    {
        BSFixedString seqname;
        apLoadGameBuffer->LoadStringA(seqname);

        NiControllerSequence* pSequence = 0;
        if (apManager)
        {
            for (unsigned int ui = 0; ui < apManager->m_kSequenceArray.GetSize(); ++ui)
            {
                NiControllerSequence* pCandidate = apManager->m_kSequenceArray.GetAt(ui);
                if (pCandidate && pCandidate->m_kName.pData == seqname.pData)
                {
                    pSequence = pCandidate;
                    break;
                }
            }
        }

        if (pSequence)
        {
            if (bOpenClose)
            {
                if (seqname.pData == BGSOpenCloseForm_OpenStringSC.pData)
                {
                    bool bAction;
                    if (pSaveLoadGame->GetChange(pRef, BGSChangeFlags(0x400000)))
                        bAction = !pRef->spExtraList.pPtr->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
                    else
                        bAction = pRef->spExtraList.pPtr->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
                    if (bAction)
                        pRef->RemoveChange(0x800000);
                    else
                        pRef->AddChange(0x800000);
                    pRef->spExtraList.pPtr->SetAction(OBJECT_ACTION_OPEN);
                }
                else if (seqname.pData == BGSOpenCloseForm_CloseStringSC.pData)
                {
                    bool bAction;
                    if (pSaveLoadGame->GetChange(pRef, BGSChangeFlags(0x400000)))
                        bAction = !pRef->spExtraList.pPtr->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
                    else
                        bAction = pRef->spExtraList.pPtr->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
                    if (bAction)
                        pRef->AddChange(0x800000);
                    else
                        pRef->RemoveChange(0x800000);
                    pRef->spExtraList.pPtr->ClearAction(OBJECT_ACTION_OPEN);
                }
            }

            if (pSequence->m_eState == NiControllerSequence::INACTIVE)
                pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);

            SequenceLoadGame(*pSequence, apLoadGameBuffer, afTime);

            if (p3D && BSUtilities::HasParticleSystem(p3D))
            {
                float fDuration = afTime + pSequence->m_fOffset;
                float fTime = afTime - fDuration;
                if (fTime < 0.0f)
                    fTime = 0.0f;
                float fStep = fDuration * 0.05f;
                if (fStep < 0.0166666f)
                    fStep = 0.0166666f;

                while (fTime < afTime)
                {
                    NiUpdateData UpdateData(fTime, 0);
                    p3D->UpdateSelected(UpdateData);
                    fTime += fStep;
                }
            }

            bResult = true;
        }
        else
        {
            if (!(S42_TESObjectREFR & 1))
            {
                S42_TESObjectREFR |= 1;
                new (&tempNameSC) BSFixedString("temp");
                atexit(atexit_TESObjectREFR_LoadControllerManager_tempNameSC);
            }
            NiControllerSequence tempSequence(tempNameSC, 0xc, 0xc);
            SequenceLoadGame(tempSequence, apLoadGameBuffer, -FLT_MAX);
        }
    }

    if (bResult && p3D)
    {
        bhkNPCollisionObject::ResetSim(p3D, true);
        NiUpdateData UpdateData(afTime, 1);
        p3D->Update(UpdateData);
    }

    return bResult;
}
