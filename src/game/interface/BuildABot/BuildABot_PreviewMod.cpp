#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "types/BaseExtraList.h"

class BSGeometry;
class BGSConstructibleObject;
class NiAVObject;
class BGSObjectInstanceExtra;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); m_pObject = o.m_pObject; }
    NiPointer& operator=(const NiPointer& o)
    {
        if (m_pObject != o.m_pObject) {
            T* pOld = m_pObject;
            m_pObject = o.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    uint8_t pad[200 - sizeof(TESForm)];
};
}
}


class ExtraDataList : public BSIntrusiveRefCounted, public BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char acType);
    BSReadWriteLock kLock;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucAttachIdx, unsigned char aucRank, bool abRemoveInvalidMods);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIdx);
    static BGSObjectInstanceExtra* MakeCopy(const BSExtraData& arCopy);
};

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* apCreatedObject);
};


class HandleManager {
public:
    struct Entry {
        volatile uint32_t uiFlags;
        uint32_t uiPad;
        BSHandleRefObject* pObject;
    };
    static Entry* GetEntries();
};

template <class T, class HM>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class HM>
bool BSPointerHandleManagerInterface<T, HM>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut)
{
    uint32_t bits = arHandle.iBits;
    if (bits == 0) {
        arOut = NiPointer<T>();
        return false;
    }
    uint32_t idx = bits & 0x1FFFFFu;
    uint32_t age = (bits >> 21) & 0x1Fu;
    typename HM::Entry* entries = HM::GetEntries();
    if (!entries || idx >= (1u << 21)) {
        arOut = NiPointer<T>();
        return false;
    }
    typename HM::Entry& entry = entries[idx];
    uint32_t flags = entry.uiFlags;
    if ((flags & 0x1Fu) != age || !(flags & 0x20u)) {
        arOut = NiPointer<T>();
        return false;
    }
    BSHandleRefObject* obj = entry.pObject;
    if (!obj) {
        arOut = NiPointer<T>();
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        if ((entry.uiFlags & 0x1Fu) != age) {
            arOut = NiPointer<T>();
            return false;
        }
    }
    T* ptr = static_cast<T*>(obj);
    arOut = NiPointer<T>(ptr);
    return arOut.m_pObject != 0;
}


extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern void BSTArrayBase_dtor(BSTArrayBase* apBase);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    explicit BSScrapArray(uint32_t auiInitialSize)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiInitialSize, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct IterBase { ~IterBase() {} };
    struct Iterator : public IterBase {
        T* ptr;
        Iterator(T* p) : ptr(p) {}
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };
    Iterator begin() { return Iterator(size == 0 ? 0 : reinterpret_cast<T*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : reinterpret_cast<T*>(data) + size); }
};

template <class T>
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForRead();
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

template <class T, class Alloc>
unsigned int AddUnique(BSTArray<T, Alloc>& arArray, const T& arItem);

template <class T, class K>
struct DeferredEntry {
    uint64_t unk00;
    void* object;
};

extern void BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(void* apA, void* apB);

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BuildABot_hBuildRobot;
extern uint8_t BuildABot_QueueRevertMod;
extern uint8_t BuildABot_PreviousModSet;
extern uint8_t BuildABot_Inpsect3dConnectPointsForModNodes;
extern BGSObjectInstanceExtra* BuildABot_pOriginalObjectInstanceExtra;
extern const BGSMod::Attachment::Mod* BuildABot_pPreviousMod;
extern BSTArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>, BSTArrayHeapAllocator> BuildABot_ModAndIdxRemovedFromCurrentNodeA;

extern void* BuildABot_SelectionExcludedMods_pTable;
extern uint32_t BuildABot_SelectionExcludedMods_uiSize;
extern uint32_t BuildABot_SelectionExcludedMods_uiFree;
extern uint32_t BuildABot_SelectionExcludedMods_uiLastFree;
extern void* BuildABot_SelectionDirectionalExcludedMods_pTable;
extern uint32_t BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern uint32_t BuildABot_SelectionDirectionalExcludedMods_uiFree;
extern uint32_t BuildABot_SelectionDirectionalExcludedMods_uiLastFree;

namespace BuildABot {

class ModTreeNode {
public:
    void SetSelectedMod(const BGSMod::Attachment::Mod* apMod);

    uint64_t unk00[4];
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> aMods;
    uint32_t unk38[5];
    uint8_t unk4c;
};

namespace VATSHighlightUtils {
    void ClearHighlightedMod();
}

void CollectModsUnderNode(const ModTreeNode& arNode, BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >& arMods);
void UpdateSelectionExcludedMods();
void ChangeRace(Actor& arActor);
void UpdateRobot3D(Actor& arActor);
void UpdateActorModEffects(Actor& arActor);
void DetachMod3d(NiAVObject* ap3D, BGSObjectInstanceExtra* apModExtra, const BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>& arMod);
void BuildMod(bool abBuild);
void AttemptRemovedModsAttach(BGSObjectInstanceExtra* apModExtra);
void PreviewMod(const BGSMod::Attachment::Mod* apNewMod);

} // namespace BuildABot

extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;

static inline void ClearScatter(void* pEntries, uint32_t& uiCapacity, uint32_t& uiFreeCount, uint32_t& uiFreeOffset)
{
    uint32_t n;
    if (pEntries) {
        n = uiCapacity;
        if (n) {
            DeferredEntry<void*, void*>* entry = reinterpret_cast<DeferredEntry<void*, void*>*>(pEntries);
            uint32_t rem = n;
            do {
                --rem;
                if (entry->object) {
                    BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(entry, entry);
                    entry->object = 0;
                }
                ++entry;
            } while (rem);
            n = uiCapacity;
        }
    } else {
        n = 0;
        uiCapacity = 0;
    }
    uiFreeCount = n;
    uiFreeOffset = n;
}

static inline NiAVObject* GetRef3D(TESObjectREFR* apRef)
{
    typedef NiAVObject* (*Fn)(TESObjectREFR*);
    return (*reinterpret_cast<Fn**>(apRef))[0x460 / 8](apRef);
}

// src: PC_PDB_2019 0x1409ea050
void BuildABot::PreviewMod(const BGSMod::Attachment::Mod* apNewMod)
{
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRobot = BuildABot_hBuildRobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRobot, sprobot);
    Actor* pActor = (sprobot.m_pObject->cFormType == 0x41) ? static_cast<Actor*>(sprobot.m_pObject) : 0;
    if (!pActor)
        return;

    if (BuildABot_QueueRevertMod) {
        if (BuildABot_pOriginalObjectInstanceExtra) {
            pActor->spExtraList.pPtr->RemoveExtra(0x35);
            ExtraDataList* pExtras = pActor->spExtraList.pPtr;
            pExtras->AddExtra(BGSObjectInstanceExtra::MakeCopy(*BuildABot_pOriginalObjectInstanceExtra));
        }
        if (BuildABot_pCurrentModNode && BuildABot_PreviousModSet)
            BuildABot_pCurrentModNode->SetSelectedMod(BuildABot_pPreviousMod);
        AttemptRemovedModsAttach(0);
        ClearScatter(BuildABot_SelectionExcludedMods_pTable, BuildABot_SelectionExcludedMods_uiSize, BuildABot_SelectionExcludedMods_uiFree, BuildABot_SelectionExcludedMods_uiLastFree);
        ClearScatter(BuildABot_SelectionDirectionalExcludedMods_pTable, BuildABot_SelectionDirectionalExcludedMods_uiSize, BuildABot_SelectionDirectionalExcludedMods_uiFree, BuildABot_SelectionDirectionalExcludedMods_uiLastFree);
        if (BuildABot_ModAndIdxRemovedFromCurrentNodeA.data) {
            BuildABot_ModAndIdxRemovedFromCurrentNodeA.Deallocate();
            BuildABot_ModAndIdxRemovedFromCurrentNodeA.size = 0;
        }
        BuildMod(false);
        BuildABot_QueueRevertMod = 0;
        BuildABot_Inpsect3dConnectPointsForModNodes = 1;
    } else {
        typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;
        BSScrapArray<ModAndIdx> modAndIdxForRemovalA;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modAndIdxForRemovalA);
        modAndIdxForRemovalA.InitialReserve(functor, 20, sizeof(ModAndIdx));
        if (BuildABot_pCurrentModNode)
            CollectModsUnderNode(*BuildABot_pCurrentModNode, modAndIdxForRemovalA);

        ExtraDataList* pExtras = sprobot.m_pObject->spExtraList.pPtr;
        BGSObjectInstanceExtra* pModExtra = 0;
        {
            BSAutoReadLock<BSReadWriteLock> lock(pExtras->kLock);
            pModExtra = static_cast<BGSObjectInstanceExtra*>(pExtras->GetExtraData(0x35));
        }

        const BGSMod::Attachment::Mod* pModToAdd;
        ModTreeNode* pNode = BuildABot_pCurrentModNode;
        if (pNode) {
            uint32_t idx = 0xffffffff;
            for (uint32_t i = 0; i < pNode->aMods.size && idx == 0xffffffff; ++i) {
                if (reinterpret_cast<const BGSMod::Attachment::Mod**>(pNode->aMods.data)[i] == apNewMod)
                    idx = i;
            }
            pModToAdd = (idx != 0xffffffff) ? reinterpret_cast<const BGSMod::Attachment::Mod**>(pNode->aMods.data)[idx] : 0;
        } else {
            pModToAdd = 0;
        }
        if (apNewMod && !pModToAdd)
            pModToAdd = apNewMod;

        if (BuildABot_pPreviousMod) {
            VATSHighlightUtils::ClearHighlightedMod();
            BSScrapArray<ModAndIdx>::Iterator it = modAndIdxForRemovalA.begin();
            BSScrapArray<ModAndIdx>::Iterator end = modAndIdxForRemovalA.end();
            for (; it != end; ++it) {
                if (BGSConstructibleObject::FindRecipe(it->first)) {
                    AddUnique<ModAndIdx, BSTArrayHeapAllocator>(BuildABot_ModAndIdxRemovedFromCurrentNodeA, *it);
                    DetachMod3d(GetRef3D(sprobot.m_pObject), pModExtra, *it);
                    if (it->first)
                        pModExtra->RemoveMod(it->first, it->second);
                }
            }
        }

        if (pModToAdd) {
            if (BuildABot_pCurrentModNode)
                BuildABot_pCurrentModNode->SetSelectedMod(pModToAdd);
            pModExtra->AddMod(*pModToAdd, BuildABot_pCurrentModNode ? BuildABot_pCurrentModNode->unk4c : 0, 1, true);
            if (BuildABot_pCurrentModNode)
                AttemptRemovedModsAttach(pModExtra);
        }
    }

    UpdateSelectionExcludedMods();
    UpdateActorModEffects(*pActor);
    ChangeRace(*pActor);
    UpdateRobot3D(*pActor);
}
