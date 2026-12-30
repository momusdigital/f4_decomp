// Functions of shared/formcomponents/BGSMod_Container in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include "BSTArray_inst.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/INSTANCE_FILTER.h"

// @f4 0x14004a8d0  shared/formcomponents/BGSMod_Container.cpp:751
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMod_Container_MakeInstance {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_ATTACH_POINT = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

// BSScrapArray<T>: a BSTArray on the scrap-heap allocator.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }

    // Q14: stand-in for the array's inline remove at an index
    void RemoveFast(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class T, class F, class V>
unsigned int Find(const BSScrapArray<T>& arArray, const V& arValue, unsigned int auiStartIndex, const F& arFunctor)
{
    const unsigned int uiCount = arArray.size;
    unsigned int uiResult = 0xFFFFFFFF;
    for (unsigned int i = auiStartIndex; i < uiCount && uiResult == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiResult = i;
    }
    return uiResult;
}

template <class T, class V>
unsigned int Find(const BSScrapArray<T>& arArray, const V& arValue, unsigned int auiStartIndex = 0)
{
    return Find(arArray, arValue, auiStartIndex, ArrayEqualFunctor<T, V>());
}

struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

class BSDataBufferHeapAllocator
{
public:
    static void* Allocate(uint32_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

// One block header of a data buffer: the block's length and its id (255 ends the list).
struct BSDataBufferBlockHeader
{
    uint32_t uiLength : 24;
    uint32_t uiID : 8;
};

template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    static void* operator new(size_t auiSize) { return Allocator::Allocate(static_cast<uint32_t>(auiSize)); }

    explicit BSTDataBuffer(uint32_t auiSize) : pBuffer(0), uiSize(0)
    {
        if (auiSize)
        {
            uiSize = auiSize;
            pBuffer = static_cast<char*>(Allocator::Allocate(uiSize + N * static_cast<uint32_t>(sizeof(BSDataBufferBlockHeader))));
            BSDataBufferBlockHeader* pHeader = GetHeaders();
            for (unsigned int i = 0; i < N; ++i)
            {
                if (pHeader)
                {
                    pHeader[i].uiLength = 0;
                    pHeader[i].uiID = 255;
                }
            }
        }
    }

    BSDataBufferBlockHeader* GetHeaders() const
    {
        return pBuffer ? reinterpret_cast<BSDataBufferBlockHeader*>(pBuffer + uiSize) : 0;
    }

    // Q14: stand-in for the buffer's inline block lookup (data pointer and element count by reference)
    template <class T>
    void GetBlock(unsigned char aucID, T*& arpData, uint32_t& auiCount) const
    {
        BSDataBufferBlockHeader* pHeader = GetHeaders();
        if (pHeader)
        {
            uint32_t uiOffset = 0;
            for (unsigned int i = 0; i < N; ++i, ++pHeader)
            {
                if (pHeader->uiID == aucID)
                {
                    arpData = reinterpret_cast<T*>(pBuffer + uiOffset);
                    auiCount = pHeader->uiLength / sizeof(T);
                    return;
                }
                if (pHeader->uiID == 255)
                    break;
                uiOffset += pHeader->uiLength;
            }
        }
        arpData = 0;
        auiCount = 0;
    }

    // Q14: public inline entry to the private block allocator the function calls
    template <class T>
    T* AllocateBlock(unsigned char aucID, uint32_t auiCount)
    {
        return reinterpret_cast<T*>(_AllocateBlock(aucID, static_cast<uint32_t>(auiCount * sizeof(T))));
    }

private:
    char* _AllocateBlock(unsigned char aucID, uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiSize;
};


template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    // Q14: stand-in for the arena's inline add, written from the page handling the function shows
    Page* GetNewPage()
    {
        Page* pPage = pAvail;
        if (pPage)
            pAvail = pPage->pNext;
        else
            pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
        if (pPage)
        {
            pPage->pNext = 0;
            *ppTail = pPage;
            ppTail = &pPage->pNext;
            pCurr = pPage;
            return pPage;
        }
        pCurr = 0;
        return 0;
    }

    void* AllocateItem()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->kItems + N))
        {
            GetNewPage();
            pCurrAddPos = reinterpret_cast<char*>(pCurr->kItems);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        ++Size;
        char* pItem = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pItem;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pArray;
    unsigned int uiSize;
};

// The attach-parent component ('APPA') of a form.
class BGSAttachParentArray : public BaseFormComponent
{
public:
    BGSTypedKeywordValueArray<2> kKeywords;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;

        struct Instance
        {
            Mod* pMod;
            unsigned char ucIndex;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;
        };
    }

    // One entry of an instance's object-index block.
    struct ObjectIndexData
    {
        unsigned int uiFormID;
        unsigned char ucIndex;
        unsigned char ucRank;
        unsigned char ucDisabled;
    };

    struct Property
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        static BSTDataBuffer<1, BSDataBufferHeapAllocator>* MakeInstance(
            const BSScrapArray<const Container*>& arContA,
            BSTObjectArena<Attachment::Instance, BSTObjectArenaScrapAlloc, 32>* apModsA,
            TESForm* apParentForm,
            const INSTANCE_FILTER& arFilter);
    };

    namespace Attachment
    {
        class Mod : public TESForm
        {
        public:
            // Q14: stand-in for the form-flag test the function inlines
            bool GetFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }

            static unsigned char CalculateModRank(TESForm* apParentForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic);

            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            Container kContainer;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            unsigned short usAttachPoint;
        };
    }
}

typedef BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32> ModInstanceArena;

extern BGSKeyword* EpicLootEpicKeyword_pForm;
extern BGSAttachParentArray* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiComponentType);
extern unsigned int AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(BSScrapArray<const BGSKeyword*>& arArray, const BGSKeyword* const& arItem);
extern void BGSMod_CollectModsFromModInstance(const BGSMod::Attachment::Instance& arInstance, const INSTANCE_FILTER& arFilter,
                          BSScrapArray<BGSMod::Attachment::Instance>& arAttachmentA,
                          BSScrapArray<const BGSKeyword*>& arParentA,
                          BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentA,
                          BGSKeyword* apParentKeyword, int aiIndex);
extern void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d8d906d4(BGSTypedKeywordValueArray<2>* apKeywords, const void* apFunctor);

// The functor passed to the keyword walk: it holds the array the parents are removed from.
struct RemoveParentFunctor
{
    RemoveParentFunctor(BSScrapArray<const BGSKeyword*>& arParentA) : rParentA(arParentA) {}

    BSScrapArray<const BGSKeyword*>& rParentA;
};

// src: PC_PDB_2019 0x14004a8d0
BSTDataBuffer<1, BSDataBufferHeapAllocator>* BGSMod::Container::MakeInstance(
    const BSScrapArray<const Container*>& arContA,
    ModInstanceArena* apModsA,
    TESForm* apParentForm,
    const INSTANCE_FILTER& arFilter)
{
    ModInstanceArena tmpUseModsA;
    ModInstanceArena* pModsA = apModsA;
    if (!pModsA)
    {
        BSScrapArray<Attachment::Instance> attachmentA;
        if (arContA.size)
        {
            BSScrapArray<const BGSKeyword*> parentA;
            if (apParentForm)
            {
                BGSAttachParentArray* pParents = TESForm_GetFormComponent_2(apParentForm, 'APPA');
                if (pParents)
                {
                    for (unsigned int i = 0; i < pParents->kKeywords.uiSize; ++i)
                    {
                        const BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pParents->kKeywords.pArray[i]);
                        if (pKeyword)
                            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(parentA, pKeyword);
                    }
                }
            }
            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> > usedparentA;
            for (unsigned int i = 0; i < arContA.size; ++i)
            {
                Attachment::Instance* pInstances;
                uint32_t uiCount;
                arContA[i]->GetBlock(0, pInstances, uiCount);
                for (uint32_t j = 0; j < uiCount; ++j)
                    BGSMod_CollectModsFromModInstance(pInstances[j], arFilter, attachmentA, parentA, usedparentA, 0, -1);
            }
            for (unsigned int i = 0; i < attachmentA.size;)
            {
                const Attachment::Instance& inst = attachmentA[i];
                const BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, inst.pMod->usAttachPoint);
                if (pKeyword)
                {
                    if (Find(parentA, pKeyword) == 0xFFFFFFFF)
                    {
                        TESForm* pModForm = inst.pMod;
                        BGSAttachParentArray* pParents = TESForm_GetFormComponent_2(pModForm, 'APPA');
                        RemoveParentFunctor kRemoveParent(parentA);
                        BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_d8d906d4(&pParents->kKeywords, &kRemoveParent);
                        attachmentA.RemoveFast(i);
                        i = 0;
                        continue;
                    }
                }
                ++i;
            }
        }
        for (unsigned int i = 0; i < attachmentA.size; ++i)
        {
            // Q14: the buffer is read at the top of each pass, before the arena add
            const Attachment::Instance* pAttachments = static_cast<const Attachment::Instance*>(attachmentA.QBuffer());
            new (tmpUseModsA.AllocateItem()) Attachment::Instance(pAttachments[i]);
        }
        pModsA = &tmpUseModsA;
    }

    uint32_t uiContainerCount = 0;
    for (unsigned int i = 0; i < arContA.size; ++i)
    {
        Property* pProperties;
        uint32_t uiCount;
        arContA[i]->GetBlock(1, pProperties, uiCount);
        uiContainerCount += uiCount;
    }
    // Q14: the mods' count continues from the containers' total in a variable of its own
    uint32_t uiPropertyCount = uiContainerCount;
    for (ModInstanceArena::Iterator it = pModsA->begin(); it != pModsA->end(); ++it)
    {
        Property* pProperties;
        uint32_t uiCount;
        it->pMod->kContainer.GetBlock(1, pProperties, uiCount);
        uiPropertyCount += uiCount;
    }

    BSTDataBuffer<1, BSDataBufferHeapAllocator>* pInstance =
        new BSTDataBuffer<1, BSDataBufferHeapAllocator>(pModsA->Size * static_cast<uint32_t>(sizeof(ObjectIndexData)));
    ObjectIndexData* pIndexData = pInstance->AllocateBlock<ObjectIndexData>(0, pModsA->Size);
    bool bEpic = false;
    if (EpicLootEpicKeyword_pForm)
        bEpic = arFilter.GetKeywordChance(EpicLootEpicKeyword_pForm) != 0;
    int iExclusiveIndex = -1;
    for (ModInstanceArena::Iterator it = pModsA->begin(); it != pModsA->end(); ++pIndexData, ++it)
    {
        Attachment::Instance inst = *it;
        pIndexData->uiFormID = inst.pMod->GetFormID();
        // Q14: the index as one conditional expression
        pIndexData->ucIndex = static_cast<unsigned char>(iExclusiveIndex >= 0 ? iExclusiveIndex : inst.ucIndex);
        pIndexData->ucRank = Attachment::Mod::CalculateModRank(apParentForm, *inst.pMod, arFilter, bEpic);
        pIndexData->ucDisabled = 0;
        if (inst.bChildrenExclusive)
        {
            if (inst.pMod->GetFormFlag(7))
            {
                if (iExclusiveIndex == -1)
                    iExclusiveIndex = inst.ucIndex;
            }
            else
            {
                iExclusiveIndex = -1;
            }
        }
        else
        {
            iExclusiveIndex = -1;
        }
    }
    return pInstance;
}
}   // namespace ns_BGSMod_Container_MakeInstance
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14004baa0  shared/formcomponents/BGSMod_Container.cpp:491
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMod_CollectModsFromModInstance {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword {
  public:
    enum KeywordType { AttachPoint = 2 };
    static BGSKeyword *GetTypedKeywordByIndex(KeywordType, unsigned short);
};

struct BGSAttachParentArray : BaseFormComponent {
    unsigned short *pArray;
    unsigned uiSize;
};

template <class T, class U> struct BSTTuple {
    T First;
    U Second;
    bool operator==(const BSTTuple &rhs) const { return First == rhs.First && Second == rhs.Second; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    explicit BSScrapArray(unsigned count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        InitialReserve(allocator, count, sizeof(T));
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const T &item) {
        unsigned i =
            AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (i != ~0u)
            new (static_cast<T *>(data) + i) T(item);
    }
    unsigned Find(const T &item) const {
        unsigned index = ~0u;
        for (unsigned i = 0; i < size && index == ~0u; ++i)
            if (static_cast<const T *>(data)[i] == item)
                index = i;
        return index;
    }
};

namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
int Int(int aMin, int aMax);
}

namespace BGSMod {
namespace Attachment {
class Mod;
struct Instance {
    Mod *pMod;
    unsigned char ucIndex;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};
}
struct Container {
    struct BlockHeader {
        unsigned length : 24;
        unsigned id : 8;
    };
    char *pBuffer;
    unsigned uiSize;
    struct Data {
        Attachment::Instance *items;
        unsigned count;
        Data(Attachment::Instance *p, unsigned n) : items(p), count(n) {}
    };
    Data GetInstances() const {
        BlockHeader *header = pBuffer ? reinterpret_cast<BlockHeader *>(pBuffer + uiSize) : 0;
        if (header) {
            unsigned offset = 0;
            for (unsigned i = 0; i < 2; ++i, ++header) {
                if (header->id == 0) {
                    return Data(reinterpret_cast<Attachment::Instance *>(pBuffer + offset),
                                header->length / sizeof(Attachment::Instance));
                }
                if (header->id == 255)
                    break;
                offset += header->length;
            }
        }
        return Data(0, 0);
    }
};

namespace Attachment {
class Mod : public TESForm {
  public:
    char nameDescriptionAndModel[0x88 - sizeof(TESForm)];
    Container modData;
    BGSAttachParentArray AttachParents;
    char FilterKeywords[16];
    unsigned short pAttachPoint;
    unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
    bool HasFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
    unsigned GetFilterChance(const INSTANCE_FILTER &, const Mod *, bool &) const;
};
}
}

typedef BSTTuple<const BGSKeyword *, unsigned> ParentData;
typedef BGSMod::Attachment::Instance ModInstance;
struct PickIndexFromArray {
    const INSTANCE_FILTER &filter;
    const ModInstance *const &mods;
};

template <class T, class Allocator> unsigned AddUnique(BSTArray<T, Allocator> &, const T &);
extern unsigned BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Add(BSTArray<ModInstance, BSScrapArrayAllocator> &, const ModInstance &);
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *, unsigned);
extern unsigned BGSMod_Container_lambda_bb911f9f_operator_call(const PickIndexFromArray *, const BSScrapArray<unsigned> &);

namespace BGSMod {
// Both recursive calls enter this function directly. External linkage keeps the entry visible.
// src: PC_PDB_2019 0x14004baa0
void CollectModsFromModInstance(const Attachment::Instance &arInstance, const INSTANCE_FILTER &arFilter,
                                BSScrapArray<Attachment::Instance> &arOutModA,
                                BSScrapArray<const BGSKeyword *> &arOutParentA,
                                BSScrapArray<ParentData> &arUsedParentA, BGSKeyword *apParentKeyword,
                                int aiOverrideIndex) {
    if (!arInstance.pMod)
        return;

    BGSKeyword *attachPoint =
        BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint, arInstance.pMod->pAttachPoint);
    const unsigned index = aiOverrideIndex >= 0 ? aiOverrideIndex : arInstance.ucIndex;
    {
        const ParentData thisdata = {attachPoint, index};
        if (attachPoint) {
            if (attachPoint != apParentKeyword && arUsedParentA.Find(thisdata) != ~0u)
                return;
            if (!arInstance.pMod->HasFlag(7))
                AddUnique(arUsedParentA, thisdata);
        }
    }

    if (aiOverrideIndex >= 0) {
        Attachment::Instance addinst = arInstance;
        addinst.ucIndex = static_cast<unsigned char>(aiOverrideIndex);
        arOutModA.Add(addinst);
    } else {
        BSTArray_BGSMod_Attachment_Instance_BSScrapArrayAllocator_Add(arOutModA, arInstance);
    }
    BGSAttachParentArray *parents =
        static_cast<BGSAttachParentArray *>(TESForm_GetFormComponent_2(arInstance.pMod, 0x41505041));
    if (parents) {
        for (unsigned i = 0; i < parents->uiSize; ++i) {
            const BGSKeyword *keyword =
                BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint, parents->pArray[i]);
            if (keyword)
                AddUnique(arOutParentA, keyword);
        }
    }

    const Container::Data data = arInstance.pMod->modData.GetInstances();
    const ModInstance *pmoddata = data.items;
    const unsigned count = data.count;
    if (!count)
        return;
    if (!arInstance.bChildrenExclusive && !arInstance.pMod->bChildrenExclusive) {
        for (unsigned i = 0; i < count; ++i) {
            if (!arFilter.uiLevelOverride || pmoddata[i].ucIndex <= arFilter.uiLevelOverride)
                CollectModsFromModInstance(pmoddata[i], arFilter, arOutModA, arOutParentA, arUsedParentA,
                                           attachPoint, -1);
        }
        return;
    }

    // Exclusive children share a single roll.
    BSScrapArray<unsigned> mustpickA(count);
    BSScrapArray<unsigned> pickA(count);
    BSScrapArray<unsigned> etcA(count);
    BSScrapArray<unsigned> lvlkeyvalidA(count);
    BSScrapArray<unsigned> lvlvalidA(count);
    {
        unsigned roll = BSRandom::UnsignedInt(100);
        for (unsigned i = 0; i < count; ++i) {
            if (arFilter.uiLevelOverride && pmoddata[i].ucIndex > arFilter.uiLevelOverride)
                continue;
            lvlvalidA.Add(i);
            bool bdefault = false;
            if (pmoddata[i].pMod) {
                unsigned chance = pmoddata[i].pMod->GetFilterChance(arFilter, arInstance.pMod, bdefault);
                if (bdefault && !arInstance.bOptional) {
                    etcA.Add(i);
                } else if (chance) {
                    lvlkeyvalidA.Add(i);
                    if (roll <= chance)
                        pickA.Add(i);
                    if (chance >= 100)
                        mustpickA.Add(i);
                }
            }
        }
    }
    const ModInstance *child = 0;
    {
        const PickIndexFromArray pickindexfromarrayfunc = {arFilter, pmoddata};
        if (mustpickA.size)
            child = &pmoddata[BGSMod_Container_lambda_bb911f9f_operator_call(&pickindexfromarrayfunc, mustpickA)];
        else if (pickA.size)
            child = &pmoddata[BGSMod_Container_lambda_bb911f9f_operator_call(&pickindexfromarrayfunc, pickA)];
        else if (!arInstance.bOptional) {
            if (etcA.size)
                child = &pmoddata[BGSMod_Container_lambda_bb911f9f_operator_call(&pickindexfromarrayfunc, etcA)];
            else if (lvlkeyvalidA.size)
                child = &pmoddata[BGSMod_Container_lambda_bb911f9f_operator_call(&pickindexfromarrayfunc, lvlkeyvalidA)];
            else if (lvlvalidA.size)
                child = &pmoddata[BGSMod_Container_lambda_bb911f9f_operator_call(&pickindexfromarrayfunc, lvlvalidA)];
            else
                child = &pmoddata[static_cast<unsigned>(BSRandom::Int(0, count))];
        }
    }
    if (child)
        CollectModsFromModInstance(*child, arFilter, arOutModA, arOutParentA, arUsedParentA, attachPoint,
                                   index);
}
}
}   // namespace ns_BGSMod_CollectModsFromModInstance
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
