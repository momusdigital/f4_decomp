#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/IAIWorldLocation.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/AIWorldLocationContext.h"
#include "types/LOADED_REF_DATA.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle<21, 5> &arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle<21, 5> &arOther) const { return iBits == arOther.iBits; }
    unsigned int iBits;
};
template<class T0, class T1> class BSPointerHandle : public T1
{
public:
};
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <intrin.h>

class TESObjectREFR;
class TESActorBase;
class TESBoundObject;
class TESFaction;
class ExtraDataList;
class TESObjectCELL;
class TESQuest;
class AITargetContext;
class BGSProcedureActivateExecState;

enum FIGHT_REACTION {};
enum PACK_TARG_TYPE {};

template<class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};
template<class Manager> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

struct FACTION_RANK {
    TESFaction *faction;
    int rank;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore (bscore/bstsmallarray.h:32; size 16: the two bit fields, then
// "Buffer" of an unnamed type at 8). The member names inside the unnamed type are not in the symbols.
class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() { uiAllocSize = 0; uiUsingInternalBuffer = 1; }
    void Deallocate();                                             // 0x141b11be0
    void *QBuffer() { return uiUsingInternalBuffer ? Buffer.Local : Buffer.pHeap; }
    const void *QBuffer() const { return uiUsingInternalBuffer ? Buffer.Local : Buffer.pHeap; }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        void *pHeap;
        char Local[8];   // the real inline element storage (its address is the buffer)
    } Buffer;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<N> (bscore/bstsmallarray.h:92; size N + 8, no base, one field
// "ExtendedBuffer" of an unnamed type at 0; Deallocate kept at 0x14014bc00)
// proven body, kept copy 0x14014c170 (QBuffer)
template<int N> class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() {}
    void *QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void *QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    struct {
        BSTSmallArrayHeapAllocatorCore Core;
        char Extension[N - 8];   // the rest of the real inline element storage
    } ExtendedBuffer;
};



// src: PC_PDB_2019 0x14007c720, 0x14007c740 (BSTArray<T, Allocator>::begin, ::end; the shared BSTArray carries
// no members, so they are written as free functions that range-for finds). Only the const overloads are needed here
// (0x140026f80 / 0x140026fa0); the non-const ones are members of the specialization below.
// proven body, kept copy 0x14007c720 / 0x14007c740 (the buffer is read through the allocator's QBuffer here)
template <class T, class Allocator>
inline bool empty(const BSTArray<T, Allocator>& arArray)
{
    return arArray.size == 0;
}

template <class T, class Allocator>
inline BSTArrayConstIterator<T> begin(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(empty(arArray) ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class Allocator>
inline BSTArrayConstIterator<T> end(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(empty(arArray) ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// src: PC_PDB_2019 0x140515730 (~BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024> >)
// proven body, kept copy 0x140515730 (destructor), 0x140516970 (Clear), 0x1406c37a0 (InitialReserve)
template<class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    ~BSTArray() { Clear(true); }
    // src: PC_PDB_2019 0x14002e9c0 (DestructItems of the BSFixedString instance: buffer + start, then one destructor
    // call per item)
    void DestructItems(unsigned int auiStart, unsigned int auiCount) {
        T* pItem = static_cast<T*>(this->QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }
    // src: PC_PDB_2019 0x140516970 (Clear of this instance: buffer test, optional Deallocate, size = 0)
    void Clear(bool abFreeMemory) {
        if (this->QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
    explicit BSTArray(unsigned int auiCount) { InitialReserve(auiCount); }
    bool InitialReserve(unsigned int auiCount) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N> > functor(this);
        return BSTArrayBase::InitialReserve(functor, auiCount, sizeof(T));
    }
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PC_PDB_2019 0x1406c32f0 (constructor: reserves N through the BSTArray(count) constructor 0x1406c3270),
// 0x1405158a0 (destructor: implicit, same bytes as ~BSTArray)
template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
public:
    BSTSmallArray() : BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >(N) {}
};

class TESReactionForm : public BaseFormComponent {
public:
    FIGHT_REACTION GetFactionCombatRelation(TESForm *apForm);
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString sFullName;
};

class TESFaction : public TESForm {
public:
    TESFullName fullName;
    TESReactionForm reaction;
};

class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESBoundAnimObject : public TESBoundObject {};

class TESLevItem;
class BGSVoiceType;
class TESGlobal;

// src: PC_PDB_2019 TESActorBaseData (size 0x68; actorData is an ACTOR_BASE_DATA of 0x14 bytes, members not used here)
class TESActorBaseData : public BaseFormComponent {
public:
    unsigned int uiUnknownActorData08;   // meaning unknown
    unsigned int uiUnknownActorData0C;   // meaning unknown
    unsigned int uiUnknownActorData10;   // meaning unknown
    unsigned int uiUnknownActorData14;   // meaning unknown
    unsigned int uiUnknownActorData18;   // meaning unknown
    int iChangeFlags;   // 0x1c
    TESLevItem *pDeathItem;   // 0x20
    BGSVoiceType *pVoiceType;   // 0x28
    TESForm *pBaseTemplateForm;   // 0x30
    TESForm **ppTemplateFormA;   // 0x38
    TESGlobal *pLegendChance;   // 0x40
    TESForm *pLegendTemplate;   // 0x48
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;   // 0x50
};

// src: PC_PDB_2019 TESActorBase (TESBoundAnimObject at 0, TESActorBaseData at 0x68; later bases not used here)
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

class TESNPC : public TESActorBase {};

class Actor;
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
    struct Event;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;

// src: include/TESObjectREFR.h (bases and fields; its virtual list is not in the shared header)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450(), UnknownVirtual458();
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8();
    virtual void UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518();
    virtual void UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548();
    virtual void UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578();
    virtual void UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(), UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8();
    virtual void UnknownVirtual5E0(), UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
    bool GetHasOwner() const;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

class Actor : public TESObjectREFR {
public:
    bool GetShouldAttackActor(Actor *apTarget, char acLastTurn);
    TESActorBase *GetActorBase() const;
};

class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction *pCrimeFaction;
};

BSExtraData *GetFactionChangesExtraData(const ExtraDataList *apExtras);

namespace FactionUtil {
    void IntegrateFactionArrays(BSTSmallArray<TESFaction *, 128> &arFactions, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &arBaseFactions, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &arChangedFactions);
    void CopyFactionArray(BSTSmallArray<TESFaction *, 128> &arFactions, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &arBaseFactions);
}

TESNPC *TESObjectREFR_GetOwnerAsNPC(const TESObjectREFR *apRef);   // TESObjectREFR::GetOwnerAsNPC (name guessed)
TESFaction *TESObjectREFR_GetOwnerAsFaction(const TESObjectREFR *apRef); // TESObjectREFR::GetOwnerAsFaction (name guessed)

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};



class BGSPackageDataRef : public IAIWorldLocationHandle, public IPackageData {
public:
    const char *pName;   // 0x10: name inferred
    PackageTarget *pTarget;   // 0x18: name inferred
};

class PackageLocation;
class IAITarget {
public:
    virtual ~IAITarget();
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &arContext) const = 0;
    virtual const PackageLocation *GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &arContext, TESObjectREFR *apRef) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext &arContext) const = 0;
    virtual TESBoundObject *GetObjectA(AITargetContext &arContext) const = 0;
    virtual unsigned int GetAcquireType() const = 0;
};

class AITargetContext {
public:
    TESObjectREFR &rUser;
    const TESQuest *pQuest;
};

class BGSProcedureAcquireExecState {
public:
    virtual ~BGSProcedureAcquireExecState();
    unsigned int uiAcquireCount;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAcquireRef;
    unsigned int uiAcquireType;
    TESBoundObject *pAcquireObject;
    BGSProcedureActivateExecState *pActivateExecState;
    BGSPackageDataRef TargetWrapper;
    bool SetTargetIfValid(IAITarget &arAcquireItem, AITargetContext &arTargContext, bool abAllowStealGround, bool abAllowPickpocket, bool abAllowKill);
};


struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}


// src: PC_PDB_2019 0x1406c2650
bool BGSProcedureAcquireExecState::SetTargetIfValid(IAITarget &arAcquireItem, AITargetContext &arTargContext, bool abAllowStealGround, bool abAllowPickpocket, bool abAllowKill)
{
    bool bValid = false;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = arAcquireItem.GetRefOrContainer(arTargContext);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref) {
        unsigned int acquireType = arAcquireItem.GetAcquireType();
        bool bAllow = false;
        switch (acquireType) {
        case 0:
        case 1:
        case 2:
            bValid = true;
            break;
        case 3:
            bAllow = abAllowStealGround;
            break;
        case 4:
            bAllow = abAllowKill || abAllowPickpocket;
            break;
        case 5:
            bAllow = abAllowKill;
            break;
        }
        if (bAllow) {
            bValid = true;
            TESObjectREFR &rUser = arTargContext.rUser;
            Actor *pActor = rUser.cFormType == 0x41 ? static_cast<Actor *>(&rUser) : 0;   // kFormType ACHR
            if (pActor) {
                Actor *pTarget = spref->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(spref)) : 0;
                if (pTarget && !pTarget->IsDead(false)) {
                    bValid = pActor->GetShouldAttackActor(pTarget, -1);
                } else if (spref->GetHasOwner()) {
                    TESActorBase *pBase = pActor->GetActorBase();
                    const ExtraDataList *pExtraList = pActor->spExtraList.pPtr;   // Q14: the list is read into a local before the call
                    ExtraFactionChanges *pChanges = static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pExtraList));
                    BSTSmallArray<TESFaction *, 128> myfactionsA;
                    if (pChanges)
                        FactionUtil::IntegrateFactionArrays(myfactionsA, pBase->FactionsA, pChanges->FactionChangesA);
                    else
                        FactionUtil::CopyFactionArray(myfactionsA, pBase->FactionsA);
                    const TESActorBase *pOwnerBase = TESObjectREFR_GetOwnerAsNPC(spref);
                    if (pOwnerBase) {
                        for (TESFaction *pFaction : myfactionsA) {
                            if (!bValid)
                                break;
                            for (const FACTION_RANK &arRank : pOwnerBase->FactionsA) {
                                int iRelation = static_cast<int>(pFaction->reaction.GetFactionCombatRelation(arRank.faction));
                                if (iRelation == 2 || iRelation == 3) {
                                    bValid = false;
                                    break;
                                }
                                bValid = true;
                            }
                        }
                    } else {
                        TESFaction *pOwnerFaction = TESObjectREFR_GetOwnerAsFaction(spref);
                        if (pOwnerFaction) {
                            for (TESFaction *pFaction : myfactionsA) {
                                int iRelation = static_cast<int>(pFaction->reaction.GetFactionCombatRelation(pOwnerFaction));
                                bValid = !(iRelation == 2 || iRelation == 3);
                                if (!bValid)
                                    break;
                            }
                        }
                    }
                }
            }
        }
        if (bValid) {
            hAcquireRef = hRef;
            pAcquireObject = arAcquireItem.GetObjectA(arTargContext);
            uiAcquireType = acquireType;
            PackageTarget *pTarget = TargetWrapper.pTarget;
            pTarget->SetTargType(static_cast<PACK_TARG_TYPE>(0));
            pTarget->SetTargReference(hRef);
        }
    }
    return bValid;
}
