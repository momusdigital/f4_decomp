#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <memory>
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "NiAVObject.h"
#include "types/BGSBodyPart.h"

// src: PC_PDB_2019 0x140bda210 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)
// src: f4decomp symbol map (fVATSTargetUpdateSec)

class TESBoundObject;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace VATSMenuPrivate
{
    enum MenuStateIndex
    {
        STATE_INTRO_DELAY = 0,
        STATE_SIGHTED_RELEASE = 1,
        STATE_TO_TARGET_SELECT = 2,
        STATE_TARGET_SELECT = 3,
        STATE_FREE_LOOK = 4,
        STATE_PLAYBACK = 5,
        STATE_TO_EXIT = 6,
        STATE_TO_EXIT_FROM_PLAYBACK = 7,
        STATE_EXIT = 8,
        STATE_COUNT = 9
    };

    struct ActionInfo;
    struct PotentialVATSTarget;
    struct TargetHeading
    {
        unsigned int uiTargetIndex;  // 00
        float fHeadingOffset;        // 04
    };

    void CollectPotentialTargets(bool abOnlyAccumulated) throw();
    bool ProcessPotentialTargets() throw();
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahREFR, bool abCheckAccumulated) throw();
}

// src: PDB 1.10.155 (BGSBodyPart)

// src: PDB 1.10.155 (ActionPoints::Action)
namespace ActionPoints
{
    enum Action
    {
    };
}

class TESObjectREFR;


namespace VATSMenuPrivate
{
    class VatsMenuObj;
}

struct UpdateTargetsVisit;

// src: PDB 1.10.155 (class template, member, QSize, operator[] and the member template ConditionalRemove with its parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

    // BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>,BSTSmallArrayHeapAllocator<2944> >::ConditionalRemove over the closure of
    // UpdateTargets's lambda (src: PDB 1.10.155): the one instance this unit calls; the shared map has no name for it.
    void ConditionalRemove(const UpdateTargetsVisit& aFunctor, bool abRemoveFast) throw();
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (members, the size, 0x38)
struct VATSMenuPrivate::ActionInfo
{
    NiPointer<TESObjectREFR> spTarget;  // 00
    const BGSBodyPart* pPart;           // 08
    NiPointer<NiAVObject> spAimObj;     // 10
    ActionPoints::Action eAction;       // 18
    unsigned int uiNumRoundsToFire;     // 1c
    unsigned int uiLoadedAmmoCount;     // 20
    float fActionPointCost;             // 24
    float fChanceToHit;                 // 28
    float fDamageMult;                  // 2c
    bool bAttackSuccess;                // 30
    bool bCritical;                     // 31
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// Its ConditionalRemove instance has no shared-map name, so it is reached through the non-template overload ConditionalRemove above; its
// call operator is declared only: it runs only inside that instance.
struct UpdateTargetsVisit
{
    VATSMenuPrivate::VatsMenuObj* __this;
    bool& bremovedAction;

    BSContainer::ForEachResult operator()(const BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>&, bool&) const;
};


// src: PDB 1.10.155 (bases, GetHandle and the member data; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();

    uint8_t unknown030[0x90];
    OBJ_REFR data;  // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (QueueVATSEffectDisable)
class TaskQueueInterface
{
public:
    void QueueVATSEffectDisable() throw();
};

// TaskQueueInterface::pInstance (src: PDB 1.10.155), the instance pointer read through its placeholder.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// VATSMenuPrivate::PotentialTargets (src: PDB 1.10.155), the accumulated potential targets read through its placeholder.
extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> VATSMenuPrivate_PotentialTargets;

// src: f4decomp symbol map
extern SettingT<INISettingCollection> fVATSTargetUpdateSec;

// src: PDB 1.10.155 (SetAlpha with its parameters arMovieClips and alpha)
class BSGFxDisplayObjectScopedUpdate
{
public:
    template <class T>
    static void SetAlpha(T& arMovieClips, float alpha) throw();
};

namespace VATSMenuPrivate
{
    // src: PDB 1.10.155 (class, the nested class FXPartInfo, members, the member functions used; the size, 0x15e0)
    class VatsMenuObj
    {
    public:
        class FXPartInfo;

        void SetMenuState(MenuStateIndex) throw();

    private:
        void UpdateTargets(float afTimeDelta);
        __declspec(noalias) bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget) throw();
        void CollectTargets() throw();
        void CollectTargetableParts() throw();
        void SelectTarget(unsigned int auiTargetIndex) throw();
        void RefreshActions(bool abAddAttack) throw();
        void RefreshActionPointMeter() throw();

    public:

        uint8_t unknown000[0x220];
        BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;                    // 220
        BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;                      // 238
        uint8_t unknown250[0x30];
        BSTSmallArray<std::unique_ptr<FXPartInfo, std::default_delete<FXPartInfo> >, 16> FXPartsA;  // 280
        uint8_t unknown310[0x390];
        BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;  // 6a0
        unsigned int uiHeadingTargetIndex;                              // 1230
        unsigned int uiSelectedPartIndex;                               // 1234
        uint8_t unknown1238[0x380];
        float fUpdateTargetsTimer;  // 15b8
        uint8_t unknown15bc[0x12];
        bool bCameraFocusedOnPart;  // 15ce
        uint8_t unknown15cf[0x11];
    };
}

// src: PC_PDB_2019 0x140bda210
void VATSMenuPrivate::VatsMenuObj::UpdateTargets(float afTimeDelta)
{

    fUpdateTargetsTimer += afTimeDelta;
    if (fUpdateTargetsTimer >= fVATSTargetUpdateSec.uValue.f)
    {
        fUpdateTargetsTimer = 0.0f;
        if (VATSMenuPrivate_PotentialTargets.QSize() == 0) CollectPotentialTargets(false);
    }
    if (VATSMenuPrivate_PotentialTargets.QSize() == 0 && fUpdateTargetsTimer != 0.0f) return;
    if (ProcessPotentialTargets()) return;

    NiPointer<TESObjectREFR> spcurrentTarget;
    GetCurrentTarget(spcurrentTarget);
    CollectTargets();
    TESObjectREFR* pcurrentTarget = spcurrentTarget;
    if (pcurrentTarget && IsValidVATSTarget(pcurrentTarget->GetHandle(), false))
    {
        for (unsigned int uiIndex = 0; uiIndex < TargetsA.QSize() && uiHeadingTargetIndex == -1; ++uiIndex)
        {
            if (pcurrentTarget == TargetsA[TargetsByHeadingA[uiIndex].uiTargetIndex]) uiHeadingTargetIndex = uiIndex;
        }
    }

    if (uiHeadingTargetIndex == -1)
    {
        if (TargetsByHeadingA.QSize() == 0)
        {
            SetMenuState(STATE_FREE_LOOK);
            BSGFxDisplayObjectScopedUpdate::SetAlpha(FXPartsA, 0.0f);
            TaskQueueInterface_pInstance->QueueVATSEffectDisable();
            CollectTargetableParts();
        }
        else
        {
            SelectTarget(TargetsByHeadingA[0].uiTargetIndex);
        }
    }

    bool bremovedAction = false;
    const UpdateTargetsVisit actionVisit = { this, bremovedAction };
    QueuedActions.ConditionalRemove(actionVisit, false);
    if (bremovedAction)
    {
        RefreshActions(true);
        RefreshActionPointMeter();
    }
}
