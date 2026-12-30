// src: PC_PDB_2019 0x1409ec7c0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BaseExtraList.h"

class ActorValueInfo;
namespace BGSMod { namespace Attachment { class Mod; } }

template <class T1, class T2> struct BSTTuple { T1 first; T2 second; };
typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

// The engine's intrusive smart pointer.
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};


class ActorValue
{
public:
    unsigned char pad_000[0xd8];
    ActorValueInfo* pCarryWeight;   // 0xd8
};


// Read lock held for a scope.
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() { if (pLock) BSReadWriteLock_UnlockRead(pLock); }
    static void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
    static void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);
    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock kLock(&ExtraLock);
        return Extras.GetExtraData(aeType);
    }
    unsigned int uiRefCount;   // 0x0
    BaseExtraList Extras;      // 0x8
    mutable BSReadWriteLock ExtraLock;   // 0x20
};

class ModTreeNode;
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int uiRefCount;
};

// A scrap-heap array with an initial reservation.
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    class iterator
    {
    public:
        iterator(T* ap) : p(ap) {}
        iterator(const iterator& a) : p(a.p) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& a) const { return p != a.p; }
        T* p;
    };
    BSScrapArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    iterator begin() { return iterator(this->size ? this->data : 0); }
    iterator end() { return iterator(this->size ? this->data + this->size : 0); }
};
struct ModLambda { NiPointer<TESObjectREFR>* psprobot; BGSObjectInstanceExtra** ppobjectInstanceExtra; };
struct LooseInner { BGSObjectInstanceExtra** ppobjectInstanceExtra; };
struct LooseOuter { bool* pbFound; LooseInner* pInner; };
struct LooseWrap { LooseOuter* pOuter; };

int BuildABot_lambda_7de3b4a7_operator_call(ModLambda* apThis, ModAndIndex* apEntry);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(BGSObjectInstanceExtra* apThis, LooseWrap* apFunc);
template<class It> __forceinline void ForEachIt(It first, uint32_t uiSize, ModAndIndex* pData, ModLambda& rFunc)
{
    ModAndIndex* pEnd = !uiSize ? 0 : pData + (size_t)uiSize;
    for (; first != It(pEnd); ++first)
        if (BuildABot_lambda_7de3b4a7_operator_call(&rFunc, &*first) != 1)
            break;
}
float Actor_GetMaxCarryWeight(Actor* apActor);
void BuildABot_CollectModsUnderNode(const ModTreeNode* apNode, BSScrapArray<ModAndIndex>* apMods);

extern unsigned char BuildABot_bModSlotListDirty;
extern volatile int BuildABot_SelectionExcludedMods_uiSize;
extern int BuildABot_SelectionExcludedMods_uiFree;
extern void* BuildABot_pPreviousMod;
extern bool BuildABot_PreviousModSet;
extern TBO_InstanceData* BuildABot_spOriginalInstanceData;
extern BSTArray<void*, BSTArrayHeapAllocator> BuildABot_ModAndIdxRemovedFromCurrentNodeA;
extern float BuildABot_OriginalHealth;
extern float BuildABot_OriginalCarryWeight;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > BuildABot_hBuildRobot;
extern ModTreeNode* BuildABot_pModRootNode;
extern BGSObjectInstanceExtra* BuildABot_pOriginalObjectInstanceExtra;

namespace BuildABot
{
void BuildMod(bool aGiveLooseModsToPlayer)
{
    BuildABot_bModSlotListDirty = 1;
    BuildABot_pPreviousMod = 0;
    BuildABot_PreviousModSet = false;
    TBO_InstanceData* pOld = BuildABot_spOriginalInstanceData;
    if (pOld)
    {
        BuildABot_spOriginalInstanceData = 0;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }
    BuildABot_OriginalHealth = 0.0f;
    BuildABot_OriginalCarryWeight = 0.0f;
    if (BuildABot_ModAndIdxRemovedFromCurrentNodeA.data)
    {
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.Deallocate();
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.size = 0;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hrobot = BuildABot_hBuildRobot;
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrobot, sprobot);
    if (sprobot)
    {
        Actor* pactor = sprobot->cFormType == 0x41 ? static_cast<Actor*>(sprobot.m_pObject) : 0;
        if (pactor)
        {
            const ActorValueInfo& rCarryWeight = *BSTSingletonImplicit<ActorValue>::QInstance().pCarryWeight;
            BuildABot_OriginalHealth = pactor->GetActorValue(rCarryWeight);
            BuildABot_OriginalCarryWeight = Actor_GetMaxCarryWeight(pactor);
        }
        BGSObjectInstanceExtra* pobjectInstanceExtra = reinterpret_cast<BGSObjectInstanceExtra*>(sprobot->spExtraList.pPtr->GetByType(0x35));

        int iState = BuildABot_SelectionExcludedMods_uiSize;
        if (iState != BuildABot_SelectionExcludedMods_uiFree && BuildABot_pModRootNode)
        {
            BSScrapArray<ModAndIndex> currentModsAndIndx(0x14);
            BuildABot_CollectModsUnderNode(BuildABot_pModRootNode, &currentModsAndIndx);

            ModLambda kLambda = { &sprobot, &pobjectInstanceExtra };
            uint32_t uiSize = currentModsAndIndx.size;
            ModAndIndex* pIter = !uiSize ? 0 : static_cast<ModAndIndex*>(currentModsAndIndx.data);
            ForEachIt(BSScrapArray<ModAndIndex>::iterator(pIter), uiSize, static_cast<ModAndIndex*>(currentModsAndIndx.data), kLambda);
        }

        if (aGiveLooseModsToPlayer && BuildABot_pOriginalObjectInstanceExtra)
        {
            bool bFound = false;
            LooseInner kInner = { &pobjectInstanceExtra };
            LooseOuter kOuter = { &bFound, &kInner };
            LooseWrap kWrap = { &kOuter };
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(BuildABot_pOriginalObjectInstanceExtra, &kWrap);
        }
    }
    delete BuildABot_pOriginalObjectInstanceExtra;
    BuildABot_pOriginalObjectInstanceExtra = 0;
}
}
