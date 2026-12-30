#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/MiddleHighProcessData.h"
#include "shared/TESPackageData.h"
#include "types/PackageLocation.h"
#include "types/PackageTarget.h"

// AIProcess::PickPackageIdles (AIProcess_High.obj)  // src: PC_PDB_2019 0x140e4b420
// Picks the idle the running package plays.  A package of idle type that the actor still has to
// run hands out its idle collection; a random collection picks any of the actor's idles and keeps
// the previous one unless it is the only one, a sequential collection steps to the next one and
// flags the package done once the list is used up.  The chosen idle is then started through the
// special idle procedure.

class BGSIdleCollection;
class ExtraDataList;
class TESPackage;
class TESIdleForm;

// src: PDB 1.10.155 (BGSIdleCollection; only the flag byte and the two members this step calls)
class BGSIdleCollection
{
public:
    enum PICK_TYPE
    {
        kPickRandom = 0,
        kPickSequential = 1,
    };

    PICK_TYPE GetPickType();                                                                                        // 0x140140520
    unsigned int GetIdlesForActor(Actor* apActor, TESObjectREFR* apTarget, BSScrapArray<TESIdleForm*>* papIdles);   // 0x140140990

    unsigned char pad_0000[0x8];
    unsigned char cIdleFlags;   // 0x8: bit 2 = the package is done once every idle was played
};


// src: PDB 1.10.155 (TESPackage; the members this step walks are the pack type, the idle
// collection and the idle of the begin event)
class TESPackage : public TESForm
{
public:
    unsigned int iPackFlags;   // 0x20
    char cPackType;   // 0x24
    unsigned char pad_0025[0x3];
    unsigned char pad_0028[0x8];
    TESPackageData* pPackData;   // 0x30
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;   // 0x40
    BGSIdleCollection* pIdleCollection;   // 0x48
    unsigned char pad_0050[0x28];
    TESIdleForm* pBeginIdle;   // 0x78: OnBegin.pIdle
};

// src: PDB 1.10.155 (ExtraDataList; only the package lookup this step calls)
class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;   // 0x14008b6a0
};

// src: PDB 1.10.155 (BSRandom)
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiUpperBound);   // 0x141b12c80
}

// src: PDB 1.10.155 (BSScrapArray<T> is BSTArray<T,BSScrapArrayAllocator>; the members this step uses)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    void Init(const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserve)
    {
        size = 0;
        InitialReserve(arFunctor, auiReserve, sizeof(T));
    }
    BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        size = 0;
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};


// src: PDB 1.10.155 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T0, class T1>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T0, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T0>& aspResult);   // 0x14000ab60
};

template<class T> inline T GetArg(const T& r) { return r; }
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);                                                                                // AIProcess::GetPackageThatIsRunning  // src: PDB 1.10.155
void AIProcess_SetPackageIdleDone(AIProcess* apProcess, bool abDone);                                                                          // AIProcess::SetPackageIdleDone  // src: PDB 1.10.155
bool AIProcess_SetupSpecialIdle(AIProcess* apProcess, Actor& arActor, int aeObject, TESIdleForm* apIdle, bool abCheckTarget, TESObjectREFR* apTarget);   // AIProcess::SetupSpecialIdle  // src: PDB 1.10.155

void AIProcess_PickPackageIdles(AIProcess* this_, Actor* apActor)
{
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(this_);
    if (pPackage && pPackage->cPackType == 28)
        pPackage = apActor->spExtraList.pPtr->GetPackageExtra();

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(this_->hTarget, sptarget);
    TESObjectREFR* pTarget = sptarget;

    if (pPackage)
    {
        BGSIdleCollection* pIdles = pPackage->pIdleCollection;
        if (pIdles && ((unsigned char)(*reinterpret_cast<const unsigned int*>(apActor->m_uFlags) >> 31) & 1) == 0)
        {

            TESIdleForm* pOldIdle = this_->pMiddleHigh->pCurrentIdle;
            this_->pMiddleHigh->pCurrentIdle = nullptr;
            BGSIdleCollection::PICK_TYPE ePickType = pIdles->GetPickType();

            BSScrapArray<TESIdleForm*> idlearray;
            {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(&idlearray);
            if (pOldIdle) idlearray.Init(kFunctor, 10); else idlearray.Init(kFunctor, 10);
            }
            unsigned int uiNumIdles = pIdles->GetIdlesForActor(apActor, pTarget, &idlearray);
            if (!uiNumIdles)
                return;

            switch (ePickType)
            {
            case BGSIdleCollection::kPickSequential:
            {
                if (this_->pMiddleHigh->iPackageIdleNumber == -1 || this_->pMiddleHigh->iPackageIdleNumber + 1 >= (int)uiNumIdles)
                    this_->pMiddleHigh->iPackageIdleNumber = 0;
                else
                    ++this_->pMiddleHigh->iPackageIdleNumber;

                this_->pMiddleHigh->pCurrentIdle = idlearray[this_->pMiddleHigh->iPackageIdleNumber];
                if (pPackage->pBeginIdle == this_->pMiddleHigh->pCurrentIdle)
                    this_->pMiddleHigh->pCurrentIdle = nullptr;

                if (this_->pMiddleHigh->iPackageIdleNumber + 1 >= (int)uiNumIdles && (pIdles->cIdleFlags & 4) != 0)
                    AIProcess_SetPackageIdleDone(this_, true);

                this_->pMiddleHigh->fPackageIdleTimer = -1.0f;
                break;
            }
            case BGSIdleCollection::kPickRandom:
            {
                this_->pMiddleHigh->pCurrentIdle = pOldIdle;
                if (pOldIdle == nullptr)
                {
                    unsigned int uiIndex = BSRandom::UnsignedInt(uiNumIdles);
                    this_->pMiddleHigh->pCurrentIdle = idlearray[uiIndex];
                    this_->pMiddleHigh->iPackageIdleNumber = uiIndex;
                }
                else
                {
                    while (pOldIdle == this_->pMiddleHigh->pCurrentIdle)
                    {
                        if (uiNumIdles <= 1)
                            break;
                        unsigned int uiNext = BSRandom::UnsignedInt(uiNumIdles);
                        this_->pMiddleHigh->pCurrentIdle = idlearray[uiNext];
                        this_->pMiddleHigh->iPackageIdleNumber = uiNext;
                    }
                }

                if (pPackage->pBeginIdle == this_->pMiddleHigh->pCurrentIdle)
                    this_->pMiddleHigh->pCurrentIdle = nullptr;

                if (this_->pMiddleHigh->pCurrentIdle != nullptr)
                {
                    this_->pMiddleHigh->fPackageIdleTimer = 0.8f;
                    if ((pIdles->cIdleFlags & 4) != 0)
                        AIProcess_SetPackageIdleDone(this_, true);
                }
                break;
            }
            }

            if (this_->pMiddleHigh->pCurrentIdle)
                AIProcess_SetupSpecialIdle(this_, *apActor, 53, this_->pMiddleHigh->pCurrentIdle, true, nullptr);

        }

    }
}
