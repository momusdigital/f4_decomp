// src/f4staging/f4blk_1409e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include "BSTArray_inst.h"

// @f4 0x1409e9110
namespace f4m_1409e9110 {
extern "C" {
extern const unsigned char DAT_142c49db8[];
extern unsigned DAT_143759a9c;
extern unsigned DAT_143759aa0;
extern unsigned DAT_143759aa4;
extern unsigned __int64 DAT_143759ab8;
extern unsigned DAT_143759acc;
extern unsigned DAT_143759ad0;
extern unsigned DAT_143759ad4;
extern unsigned __int64 DAT_143759ae8;
extern unsigned __int64 DAT_145a5f8a8;
extern unsigned __int64 DAT_145a5f940;
extern unsigned DAT_145a5f950;
}

extern "C" void FUN_1409f5820(void* a, void* b);
extern "C" void FUN_1409e8db0(void* root, void* array);
extern "C" int FUN_1409ed120(void* set, const void* element);
extern "C" void FUN_14018e110(void* map);
extern "C" void FUN_14024c670(void* map, const void* key, const void* value);
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" bool FUN_141b10d50(BSTArrayBase* base, void* functor, unsigned count, unsigned elemSize);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b114b0(void* array);
extern "C" void FUN_141b13830(void* arena);
extern "C" void* FUN_141b138a0(void* arena, unsigned size);

// BSTScatterTableEntry<BGSMod::Attachment::Mod const*, ...>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* Item;
    ScatterEntry* pNext;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct __declspec(align(8)) BSScrapArrayAllocator
{
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const*, unsigned char>, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    void* pAllocator;
};

// BSTObjectArenaScrapAllocBase  // src: PDB 1.10.155
struct BSTObjectArenaScrapAllocBase
{
    void* pScrapHeap;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node  // src: PDB 1.10.155
struct ModSetNode
{
    unsigned int Entries[8];
    ModSetNode* pNodes[9];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>  // src: PDB 1.10.155
struct ModSetPolicy : BSTObjectArenaScrapAllocBase
{
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    ModSetNode* pRoot;
    ModSetNode* pAvailNodes;
};

// BSTScrapSet<unsigned int>  // src: PDB 1.10.155
struct ModSet
{
    ModSetPolicy Map;
};

// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct UIntTuple
{
    unsigned int First;
    unsigned int Second;
};

// Shared stack slot: the insertion key and the set pointer have disjoint lifetimes.
union KeyOrSet
{
    UIntTuple key;
    void* pSet;
};

class BuildABot
{
public:
    static void UpdateSelectionExcludedMods();  // src: PC_PDB_2019 0x1409e9110
};

void BuildABot::UpdateSelectionExcludedMods()
{
    if (DAT_145a5f8a8 != 0)
    {
        ScatterEntry* pTable = reinterpret_cast<ScatterEntry*>(DAT_143759ab8);
        unsigned int uiSize;
        if (pTable != nullptr)
        {
            uiSize = DAT_143759a9c;
            if (uiSize != 0)
            {
                do
                {
                    --uiSize;
                    if (pTable->pNext != nullptr)
                    {
                        FUN_1409f5820(&pTable->Item, &pTable->Item);
                        pTable->pNext = nullptr;
                    }
                    ++pTable;
                } while (uiSize != 0);
                uiSize = DAT_143759a9c;
            }
        }
        else
        {
            uiSize = 0;
            DAT_143759a9c = 0;
        }
        DAT_143759aa0 = uiSize;
        DAT_143759aa4 = uiSize;

        ScatterEntry* dirTable = reinterpret_cast<ScatterEntry*>(DAT_143759ae8);
        unsigned int dirSize;
        if (dirTable != nullptr)
        {
            dirSize = DAT_143759acc;
            if (dirSize != 0)
            {
                do
                {
                    --dirSize;
                    if (dirTable->pNext != nullptr)
                    {
                        FUN_1409f5820(&dirTable->Item, &dirTable->Item);
                        dirTable->pNext = nullptr;
                    }
                    ++dirTable;
                } while (dirSize != 0);
                dirSize = DAT_143759acc;
            }
        }
        else
        {
            dirSize = 0;
            DAT_143759acc = 0;
        }
        DAT_143759ad0 = dirSize;
        DAT_143759ad4 = dirSize;

        ModScrapArray currentModsAndIndx;
        currentModsAndIndx.pScrapHeap = nullptr;
        currentModsAndIndx.pBuffer = nullptr;
        currentModsAndIndx.uiAllocSize = 0;
        FUN_141b10d00(static_cast<BSTArrayBase*>(&currentModsAndIndx));

        AllocatorFunctorStorage arFunctor;
        arFunctor.vftable = DAT_142c49db8;
        arFunctor.pAllocator = &currentModsAndIndx;
        FUN_141b10d50(static_cast<BSTArrayBase*>(&currentModsAndIndx), &arFunctor, 0x14u, 0x10u);

        FUN_1409e8db0(reinterpret_cast<void*>(DAT_145a5f8a8), &currentModsAndIndx);

        ModSet currentMods;
        FUN_141b13830(&currentMods.Map);
        currentMods.Map.uiActiveEntry = 0;
        currentMods.Map.uiAllocatedSize = 8;
        currentMods.Map.pRoot = nullptr;
        currentMods.Map.pAvailNodes = nullptr;
        ModSetNode* rootNode = static_cast<ModSetNode*>(FUN_141b138a0(&currentMods.Map, 0x80u));
        rootNode->uiUsedEntries = 0;
        rootNode->pNodes[0] = nullptr;
        currentMods.Map.pRoot = rootNode;

        KeyOrSet arKey;
        char* pBuffer = static_cast<char*>(currentModsAndIndx.pBuffer);
        unsigned int count = currentModsAndIndx.size;
        char* cur = count == 0 ? nullptr : pBuffer;
        char* bufferEnd;
        if (count == 0)
            bufferEnd = nullptr;
        else
            bufferEnd = pBuffer + 16 * static_cast<__int64>(count);
        for (; cur != bufferEnd; cur += 16)
        {
            const void* mod = *reinterpret_cast<const void* const*>(cur);
            if (mod != nullptr)
            {
                arKey.key.First = *reinterpret_cast<const unsigned int*>(static_cast<const char*>(mod) + 0x14);
                FUN_14024c670(&currentMods.Map, &arKey.key, &arKey.key);
            }
        }

        arKey.pSet = &currentMods;
        char* exBuffer = reinterpret_cast<char*>(DAT_145a5f940);
        char* exEnd = nullptr;
        unsigned int exCount = DAT_145a5f950;
        char* exCur = exCount == 0 ? nullptr : exBuffer;
        if (exCount != 0)
            exEnd = exBuffer + 8 * static_cast<__int64>(exCount);
        for (; exCur != exEnd; exCur += 8)
        {
            if (FUN_1409ed120(&arKey, exCur) != 1)
                break;
        }

        FUN_14018e110(&currentMods.Map);
        if (currentModsAndIndx.pBuffer != nullptr)
        {
            FUN_141b114b0(&currentModsAndIndx);
            currentModsAndIndx.size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(&currentModsAndIndx));
    }
}
}   // namespace f4m_1409e9110

// @f4 0x1409e9350
namespace f4m_1409e9350 {
class BGSKeyword;

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return GetData()[i]; }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }
    bool Contains(const T& aItem) const { return Find(aItem) != 0xFFFFFFFF; }
};

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        uint32_t SelectedModIdx;
        unsigned char ucIndex;
    };

    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx);

    // src: PC_PDB_2019 0x1409e9350
    // Depth-first search for the node with this index whose available mods include apMod.
    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx)
    {
        ModTreeNode* pResult = 0;
        if (arNode.ucIndex == ucIdx && arNode.AvailableModA.Contains(apMod))
            pResult = &arNode;
        else
        {
            for (uint32_t i = 0; i < arNode.ChildrenA.QSize() && !pResult; ++i)
            {
                if (arNode.ChildrenA[i])
                    pResult = FindModTreeNode(*arNode.ChildrenA[i], apMod, ucIdx);
            }
        }
        return pResult;
    }
}
}   // namespace f4m_1409e9350

// @f4 0x1409e94b0
namespace f4m_1409e94b0 {
struct Node;

struct NodeList : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(Node* const& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Node*));
        new (&static_cast<Node**>(data)[index]) Node*(value);
    }
};

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Node {
    void FUN_1409e94b0(NodeList& list);

    uint64_t unk00;
    Array<Node*> children;
};

// Appends this node and all descendants to list.
void Node::FUN_1409e94b0(NodeList& list) {
    list.push_back(this);
    for (Array<Node*>::It it = children.begin(), last = children.end(); it != last; ++it) {
        Node* child = *it;
        if (child) {
            child->FUN_1409e94b0(list);
        }
    }
}
}   // namespace f4m_1409e94b0

// @f4 0x1409e9560
namespace f4m_1409e9560 {
// src: PC_PDB_2019 0x1409e9560
// Game/Interface/BuildABot.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);
}

// the slot index each mod is restricted to, by mod form ID
extern BSTHashMap<unsigned int, unsigned char, BSTDefaultScatterTable> DAT_143759a60;

bool BuildABot::CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx)
{
    unsigned char ucIdx;
    return !DAT_143759a60.GetValue(arMod.GetFormID(), ucIdx) || ucIdx == aucIdx;
}
}   // namespace f4m_1409e9560

// @f4 0x1409e9620
namespace f4m_1409e9620 {
uint64_t FUN_140569070(uint32_t, uint32_t);
uint64_t FUN_1402e8480(uint64_t);
uint64_t FUN_1409e9560(uint64_t, uint32_t);
uint64_t FUN_1409ee650(uint64_t, uint64_t);

uint32_t FUN_1409e9620(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0xc2);
    if (value1 != 0x2d) {
        return 1;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc0);
    const uint64_t callResult1 = FUN_140569070(2, static_cast<uint32_t>(value2));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    if (callResult1 != value4) {
        return 1;
    }
    const uint64_t callResult2 = FUN_1402e8480(arg2);
    if (callResult2 == 0) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    const uint64_t callResult3 = FUN_1409e9560(arg2, static_cast<uint32_t>(value7));
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_1409ee650((value9 + 0x20), arg2);
    return 1;
}
}   // namespace f4m_1409e9620

// @f4 0x1409e9710
namespace f4m_1409e9710 {
class NiExtraData;
// The NiExtraData subclass behind DAT_146542bd8; only its +0x20 pointer is read here.
class BuildABotExtraData_1409e9710
{
public:
    char pad_00[0x20];
    void* pData;   // +0x20
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

class NiAVObject : public NiObjectNET
{
};

enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class BuildABotExtraDataCollector_1409e9710;

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class BuildABotExtraDataCollector_1409e9710;
    void* FUN_1409f6710();   // Reserve (this instantiation has no name in the shared symbol map)
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString DAT_146542bd8;

class BuildABotExtraDataCollector_1409e9710
{
public:
    BSVisitControl FUN_1409e9710(NiAVObject* apObj) const;

    BSTObjectArena<BuildABotExtraData_1409e9710*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: Game/Interface/BuildABot.cpp (sibling of 0x140e87a90)
BSVisitControl BuildABotExtraDataCollector_1409e9710::FUN_1409e9710(NiAVObject* apObj) const
{
    if (apObj) {
        BuildABotExtraData_1409e9710* pExtra = (BuildABotExtraData_1409e9710*)apObj->GetExtraData(DAT_146542bd8);
        if (pExtra && pExtra->pData && kArena.Find(pExtra) == (unsigned int)-1) {
            void* pSlot = kArena.FUN_1409f6710();
            if (pSlot)
                *(BuildABotExtraData_1409e9710**)pSlot = pExtra;
        }
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_1409e9710

// @f4 0x1409e9860
namespace f4m_1409e9860 {
struct ModNode
{
    uint8_t pad0[0x20];
    void*    extra;
    uint32_t formID;
    uint8_t  attachIndex;
};

struct LambdaCtx
{
    void* tree;
    void* field;
};

struct ModList
{
    uint8_t pad0[0x18];
    void**   data;
    uint8_t pad20[0x8];
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? nullptr : data; }
    void** end() { return empty() ? nullptr : data + count; }
};

struct ApplyFrame
{
    void** pmod;
    void** pnode;
    void*  field;
};

extern unsigned char DAT_146542bc0[];

void* FUN_140152c90(unsigned int);
void* FUN_1409e9350(void*, void*, unsigned char);
void* FUN_141b97a10(void*, void*);
int   FUN_1409e9960(void*, void*);

int FUN_1409e9860(LambdaCtx* ctx, ModNode* node)
{
    void* pmod = FUN_140152c90(node->formID);
    void* pnode = FUN_1409e9350(ctx->tree, pmod, node->attachIndex);
    if (pnode != 0)
    {
        void* extra = node->extra;
        if (extra != 0)
        {
            ModList* list = (ModList*)FUN_141b97a10(extra, DAT_146542bc0);
            if (list != 0)
            {
                ApplyFrame frame;
                frame.pmod = &pmod;
                frame.pnode = &pnode;
                frame.field = ctx->field;

                for (void* ap : *list)
                {
                    if (ap != 0)
                        _InterlockedIncrement((long*)ap);
                    if (FUN_1409e9960(&frame, &ap) != 1)
                        return 1;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409e9860

// @f4 0x1409e9960
namespace f4m_1409e9960 {
class MemoryManager;
uint64_t FUN_1409e9960(uint64_t *a1,int64_t *a2);
class MemoryManager {
    friend uint64_t FUN_1409e9960(uint64_t *a1,int64_t *a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint8_t FUN_1409f0890(int64_t, char * *);

void FUN_141b41e60(uint8_t *);

uint64_t FUN_1409e9960(uint64_t *a1,int64_t *a2)
{
    int *v1;
    uint32_t v2;
    char *v3;
    char *v4;
    uint64_t v5;
    int id;
    struct { char *f0; uint64_t f1; int *f2; uint64_t f3; } m_s138;
    char s118 [256];

    v2 = ((BSFixedString *)((uint8_t *)(*a2 + 0x10)))->QLength();
    if (2 < v2) {
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(*a2 + 0x10)))->QString()));
        v3 = v3 + 2;
        v4 = strrchr(v3,0x7c);
        if (v4 != (char *)0x0) {
            v5 = strlen(v4);
            if ((1 < v5) && (id = atoi(v4 + 1), id != 0)) {
                s118[0] = '\0';
                memset(s118 + 1,0,0xff);
                strcpy_s(s118,0x100,v3);
                s118[v4 - v3] = '\0';
                m_s138.f0 = s118;
                m_s138.f1 = a1[1];
                m_s138.f2 = &id;
                m_s138.f3 = a1[2];
                FUN_1409f0890(*(int64_t *)*a1 + 0xa0,&m_s138.f0);
            }
        }
    }
    v1 = (int *)*a2;
    if (v1 != (int *)0x0) {
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            FUN_141b41e60((uint8_t *)(v1 + 4));
            FUN_141b41e60((uint8_t *)(v1 + 2));
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v1)), false);
        }
    }
    return 1;
}
}   // namespace f4m_1409e9960

// @f4 0x1409e9b00
namespace f4m_1409e9b00 {
struct SceneObject;
struct ObjectRegistry;
struct RegistryEntry;

struct SceneObjectDispatch
{
    void (*precedingMethods[0x1d0 / sizeof(void*)])();
    const char* (*GetName)(SceneObject* object);
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;

    const char* GetName()
    {
        return dispatch->GetName(this);
    }
};

const char* FUN_140053f30(const char* text, const char* pattern);
RegistryEntry* FUN_1409e9410(ObjectRegistry* registry, SceneObject* object, uint8_t kind);
RegistryEntry* FUN_1409e8740(ObjectRegistry* registry, SceneObject* object, uint8_t kind, bool create);

struct NamedObjectVisitor
{
    const char* pattern;
    ObjectRegistry*& registry;
    const uint8_t& kind;
    bool& inserted;

    uint32_t FUN_1409e9b00(SceneObject* object);
};

uint32_t NamedObjectVisitor::FUN_1409e9b00(SceneObject* object)
{
    if (FUN_140053f30(strrchr(object->GetName(), '_'), pattern))
    {
        const uint8_t entryKind = kind;
        ObjectRegistry* entries = registry;
        if (!FUN_1409e9410(entries, object, entryKind))
        {
            FUN_1409e8740(entries, object, entryKind, true);
            inserted = true;
        }
    }
    return 1;
}
}   // namespace f4m_1409e9b00

// @f4 0x1409e9bc0
namespace f4m_1409e9bc0 {
struct Node;
struct TESForm;

struct TESForm {
    uint8_t pad0[0xa0];
    uint16_t* mA0;
    uint32_t mA8;
    uint8_t padac[0x14];
    uint16_t mC0;
};

struct Form {
    TESForm* m0;
    uint8_t m8;
};

struct Holder {
    Node** m0;
};

struct Node {
    uint8_t pad0[0x20];
    TESForm** m20;
    uint8_t pad28[0x8];
    uint32_t m30;
    uint8_t pad34[0x14];
    int m48;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459de200;
extern void* DAT_1459de238;
void* FUN_140569070(int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_1402e8480(void*);
Node* FUN_1409f24d0(void*);
Node* FUN_1409e8740(Node*, void*, uint8_t, bool);

int FUN_1409e9bc0(Holder* holder, Form* form)
{
    if (FUN_140569070(2, form->m0->mC0) == DAT_1459de200 ||
        FUN_140569070(2, form->m0->mC0) == DAT_1459de238)
    {
        if (*holder->m0 == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x50, 0, 0);
            *holder->m0 = memory != nullptr ? FUN_1409f24d0(memory) : nullptr;
        }
        if (FUN_1402e8480(form->m0) != nullptr)
        {
            void* keyword = FUN_140569070(2, form->m0->mC0);
            Node* child = FUN_1409e8740(*holder->m0, keyword, form->m8, false);
            int index = -1;
            uint32_t count = child->m30;
            for (uint32_t j = 0; j < count && index == -1; ++j)
            {
                if (child->m20[j] == form->m0)
                    index = (int)j;
            }
            if (index != -1)
                child->m48 = index;
            TESForm* tesForm = form->m0;
            for (uint32_t i = 0; i < tesForm->mA8; ++i)
            {
                void* childKeyword = FUN_140569070(2, tesForm->mA0[i]);
                if (childKeyword != nullptr)
                    FUN_1409e8740(child, childKeyword, 0, true);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409e9bc0

// @f4 0x1409e9d70
namespace f4m_1409e9d70 {
class TESForm;
class BGSKeyword;

template <class T0, class T1> struct BSTTuple {
  T0 first;
  T1 second;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
  char pad00[0xa0];
  unsigned short *attachParents;  // BGSAttachParentArray: keyword indices
  unsigned int attachParentCount;
  char padac[0xc0 - 0xac];
  unsigned short attachPoint;  // BGSTypedKeywordValue<KeywordType 2>
};
} // namespace Attachment
} // namespace BGSMod

typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;

class BGSConstructibleObject {
public:
  static BGSConstructibleObject *FindRecipe(const TESForm *apForm);
};

class BGSKeyword {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short aIndex);
};

namespace BuildABot {
class ModTreeNode {
public:
  BSFixedString Name;
  BSTArray<ModTreeNode *, BSTArrayHeapAllocator> ChildrenA;
  BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> AvailableModA;
  ModTreeNode *pParent;
  const BGSKeyword *pKeyword;
  unsigned int SelectedModIdx;
  unsigned char ucIndex;
  // private in the game; the lambda is defined inside a ModTreeNode scope there
  ModTreeNode *AddChild(const BGSKeyword &arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);
};
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSMod::Attachment::Mod *apMod, unsigned char ucIdx);
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSKeyword *apKeyword, unsigned char ucIdx);
} // namespace BuildABot

// Find<const Mod*, BSTArrayHeapAllocator, const Mod*>
extern unsigned int FUN_1409eec70(const BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> &arArray,
                                  const BGSMod::Attachment::Mod *const &arValue);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// the lambda's captures, by reference, in capture order
struct Closure {
  BuildABot::ModTreeNode *&rpRoot;
  bool &rbChanged;
};

// src: PC_PDB_2019 0x1409e9d70
// <lambda_83eccdfc1702795ec98f7af9c1c9ac2b>::operator(), written as the closure's call function
BSContainer::ForEachResult FUN_1409e9d70(Closure *self, const ModAndIndex &arModAndIdx) {
  using namespace BuildABot;
  if (BGSConstructibleObject::FindRecipe(reinterpret_cast<const TESForm *>(arModAndIdx.first))) {
    const BGSMod::Attachment::Mod *pmod = arModAndIdx.first;
    ModTreeNode *pnode = FindModTreeNode(*self->rpRoot, pmod, arModAndIdx.second);
    if (!pnode || pnode->ChildrenA.size == 0) {
      if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->attachPoint)) {
        ModTreeNode *ptarget =
            pnode ? pnode
                  : FindModTreeNode(*self->rpRoot,
                                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT,
                                                                       arModAndIdx.first->attachPoint),
                                    arModAndIdx.second);
        if (!ptarget) {
          const BGSKeyword *pkeyword =
              BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, arModAndIdx.first->attachPoint);
          ModTreeNode *proot = self->rpRoot;
          ModTreeNode *pparent = 0;
          if (proot->pKeyword == pkeyword) {
            pparent = proot;
          } else {
            for (unsigned int i = 0, count = proot->ChildrenA.size; i < count && !pparent; ++i) {
              ModTreeNode *pchild = static_cast<ModTreeNode **>(proot->ChildrenA.data)[i];
              if (pchild)
                pparent = FindModTreeNode(*pchild, pkeyword, 0xff);
            }
          }
          if (pparent) {
            ptarget = pparent->pParent->AddChild(*pparent->pKeyword, arModAndIdx.second, true);
            self->rbChanged = true;
          }
        }
        if (ptarget) {
          unsigned int idx = FUN_1409eec70(ptarget->AvailableModA, arModAndIdx.first);
          if (idx != 0xffffffff)
            ptarget->SelectedModIdx = idx;
          const BGSMod::Attachment::Mod *pattachMod = arModAndIdx.first;
          // the game loads this capture once before the loop (likely an inner lambda's by-reference capture);
          // without the alias it is reloaded after every AddChild
          bool &rbChanged = self->rbChanged;
          for (unsigned int i = 0; i < pattachMod->attachParentCount; ++i) {
            if (BGSKeyword *pkeyword =
                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pattachMod->attachParents[i])) {
              ptarget->AddChild(*pkeyword, ptarget->ucIndex, true);
              rbChanged = true;
            }
          }
        }
      }
    }
  }
  return self->rbChanged ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409e9d70

// @f4 0x1409e9f80
namespace f4m_1409e9f80 {
void FUN_1409e8740(void* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context held two levels
// down, mode 0 and true, when there is one; asks to continue.
uint32_t FUN_1409e9f80(void** const* functor, void* item)
{
    if (item) {
        FUN_1409e8740(**functor, item, 0, true);
    }
    return 1;
}
}   // namespace f4m_1409e9f80

// @f4 0x1409e9fd0
namespace f4m_1409e9fd0 {
class AppliedItem;

// src: reasoned name. The object items are applied to; its byte at +0x4c is passed along as a mode.
class ApplyTarget {
public:
    void FUN_1409e8740(AppliedItem* item, uint8_t mode, bool flag);  // applies one item

    char unk00[0x4c];
    uint8_t mode;  // 4c
};

// src: reasoned name. A visitor that applies each item to its target and records that something was applied.
struct ApplyItemVisitor {
    uint32_t FUN_1409e9fd0(AppliedItem* item);

    ApplyTarget** target;  // 00
    bool* applied;         // 08
};

// Applies a non-null item to the target with the target's mode and the flag set, marks the visit as having
// applied something, and asks for the next item.
uint32_t ApplyItemVisitor::FUN_1409e9fd0(AppliedItem* item)
{
    if (item) {
        ApplyTarget* to = *target;
        to->FUN_1409e8740(item, to->mode, true);
        *applied = true;
    }
    return 1;
}
}   // namespace f4m_1409e9fd0
