// Functions of game/magic/ModelReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/HandleManager.h"
#include "NiObjectNET.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/NiUpdateData.h"
#include "types/NiControllerSequence.h"
#include "types/BGSLoadGameSubBuffer.h"

// @f4 0x140c75f20  game/magic/ModelReferenceEffect.cpp:172
namespace ns_ModelReferenceEffect_CheckArtReady {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};



template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class NiAVObject;
class TESFile;



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }





class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);   // guess: parameter name
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);   // guess: parameter names
    virtual bool ShouldBackgroundClone() const;
    virtual void UnknownVirtual450();   // unused placeholder
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // guess: parameter name

};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};


class NiAVObject : public NiRefObject
{
public:
    void Update(NiUpdateData& arData);

    unsigned char ucUnknown10[0x5c];   // meaning unknown
    float fScale;                      // 0x6c  src: reasoned (local scale)
};

namespace BSUtilities
{
    void ProcessSelectiveUpdate(NiAVObject* apObject);
}
void BSUtilities_ProcessSelectiveUpdate(NiAVObject* apObject);   // BSUtilities::ProcessSelectiveUpdate
namespace BSUtilities
{
}

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};



class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
    void DeactivateAll(float fEaseOutTime);

    unsigned char ucUnknown00[0x10];   // meaning unknown
    unsigned short usFlags;            // 0x10  src: reasoned
};

class BGSArtObjectCloneTask
{
public:
    virtual ~BGSArtObjectCloneTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&iRefCount);
        if (lCount == 0)
            delete this;
        return lCount;
    }
    bool PollAvailableState() const;

    unsigned char ucUnknown08[0x28];   // meaning unknown
    long iRefCount;                    // 0x30  src: reasoned
    unsigned char ucUnknown34[0x8c];   // meaning unknown
    NiPointer<NiAVObject> spClone;     // 0xc0  src: reasoned
};

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual float GetScale() const;   // guess: name
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30(); virtual void UnknownVirtual38();
    virtual void UnknownVirtual40(); virtual void UnknownVirtual48(); virtual void UnknownVirtual50(); virtual void UnknownVirtual58();
    virtual void UnknownVirtual60(); virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90(); virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8(); virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0(); virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual bool IsReadyForAttach() const;   // guess: name
};

class ReferenceEffect : public NiRefObject
{
public:
    unsigned char ucUnknown10[0x10];   // meaning unknown
    float fAge;                        // 0x20  src: reasoned
    unsigned char ucUnknown24[0x0c];   // meaning unknown
    ReferenceEffectController* pController;   // 0x30  src: reasoned
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x38  src: reasoned
    unsigned char ucUnknown3C[0x0c];   // meaning unknown
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL = 0 };   // guess: enumerator name

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    bool HasAnimationLoadingTask() const;
    bool IsAnimationLoadingComplete() const;
    bool CreateBackgroundSimpleManager(NiAVObject& arObject, IO_TASK_PRIORITY aePriority);
    bool IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(NiAVObject& arObject, bool abUnknown);   // SetAnimationGraphTargets   // IAnimationGraphManagerHolder member; guess: parameter name

    unsigned char ucUnknown08[0x10];   // meaning unknown
};

struct RefAttachTechniqueInput { unsigned char ucUnknown00[0x48]; };   // meaning unknown
class BGSArtObject;

extern unsigned __int64 appTimer_uiLastTime;   // a millisecond timer, meaning unknown

// src: PC_PDB_2019 0x140c75f20
class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent>
{
protected:
    bool CheckArtReady();
private:
    void FinishArtReady();

    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;
};

template <> NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject* apObject);

// src: PC_PDB_2019 0x140c75f20
// Function-level static name of the hit-effect sequence: guard word, object and its exit-time destructor.
extern unsigned int S19_ModelReferenceEffect;
extern BSFixedString name_ModelReferenceEffect;
void atexit_ModelReferenceEffect_CheckArtReady_name();

bool ModelReferenceEffect::CheckArtReady()
{
    bool bArtReady = (uiFlags >> 4) & 1;
    if (bArtReady)
        return true;

    bool bReady = !spCloneTask && spArtObject3D;
    if (spCloneTask && spCloneTask->PollAvailableState())
    {
        if (!HasAnimationLoadingTask())
        {
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            spArtObject3D = spCloneTask->spClone.m_pObject;
            if (spArtObject3D && sptarget && sptarget->Get3D())
            {
                if (pController)
                {
                    float fScale = pController->GetScale();
                    if (fScale != 1.0f)
                        spArtObject3D->fScale = fabsf(fScale);
                }
                if (!CreateBackgroundSimpleManager(*spArtObject3D, IO_TASK_PRIORITY_CRITICAL))
                {
                    BSUtilities_ProcessSelectiveUpdate(spArtObject3D);
                    NiUpdateData UpdateData = { appTimer_uiLastTime * 0.001f, 0, 1, 0, 0 };
                    spArtObject3D->Update(UpdateData);
                    NiControllerManager* pManager =
                        NiControllerManager::GetNiControllerManager((NiObjectNET*)(NiAVObject*)spArtObject3D);
                    if (pManager)
                    {
                        if (!(S19_ModelReferenceEffect & 1))
                        {
                            S19_ModelReferenceEffect |= 1;
                            new (&name_ModelReferenceEffect) BSFixedString("SpecialIdle_HitEffect");
                            atexit(atexit_ModelReferenceEffect_CheckArtReady_name);
                        }
                        NiControllerSequence* pSequence = pManager->GetSequenceByName(name_ModelReferenceEffect);
                        if (pSequence)
                        {
                            pManager->DeactivateAll(0.0f);
                            pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
                            pManager->usFlags |= 8;
                            if (fAge > 0.0f)
                                pSequence->SetPhase(fAge, false);
                        }
                    }
                    spCloneTask = 0;
                    bReady = true;
                }
            }
        }
        else if (IsAnimationLoadingComplete())
        {
            if (spArtObject3D)
            {
                IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(*spArtObject3D, true);
                bReady = true;
            }
            spCloneTask = 0;
        }
    }

    if (bReady && (!pController || pController->IsReadyForAttach()))
        FinishArtReady();
    else
        bReady = false;
    return bReady;
}
}   // namespace ns_ModelReferenceEffect_CheckArtReady
