// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NiTMapItem.h"
#include "shared/TESMagicTargetForm.h"
#include "BaseFormComponent.h"
#include "shared/DFALL.h"
#include "BSHandleRefObject.h"
#include "shared/BSTScatterTableEntry.h"

// @f4 0x1404902c0  shared/tesforms/world/TESWorldSpace.cpp:194
namespace ns_TESWorldSpace_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSLocationRefType;
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    BGSLocationRefType* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    BGSTerminal* terminal;
};

// A form's texture.  src: PC_PDB_2019 (class name)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    void* textureName;
};
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};
// Gamebryo's heap.  src: PC_PDB_2019 (bound name)
void* NiMalloc(size_t size);

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct WorldArray {
    WorldArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    // One slot: key, value and the next slot of its chain (0 when the slot is free).  src: reasoned
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    // Starts with room for at least 16 entries (a power of two).
    __forceinline explicit BSTHashMap(uint32_t minCapacity)
    {
        uint32_t size = 1;
        uint32_t bits = 31;
        do {
            if (bits-- == 0)
                break;
            size *= 2;
        } while (size < minCapacity);
        capacity = size;
        free = size;
        lastFree = size;
        sentinel = Sentinel;
        entries = static_cast<Entry*>(MemoryManager::GetSingleton().Allocate(size * sizeof(Entry), 0, false));
        if (entries) {
            Entry* entry = entries;
            for (uint32_t i = capacity; i; --i, ++entry)
                entry->next = 0;
        }
    }

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    Entry* entries;
};
// The end marks of the world space's maps.  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_int_TESObjectCELL;
extern uint32_t BSTScatterTableKernel_deadbeef_BSTArray_NiPointer;
extern uint32_t BSTScatterTableKernel_deadbeef_BSSimpleList_TESObjectREFR;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BGSLocation;

// Gamebryo's chained hash map.  src: PC_PDB_2019 (class name); layout and constructor src: modding community
// (CommonLibF4, Gamebryo's NiTMapBase)
template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase {
public:
    typedef NiTMapItem<TKEY, TVAL> ItemType;
    NiTMapBase(unsigned int uiHashSize = 37)
    {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        unsigned int uiSize = sizeof(ItemType*) * m_uiHashSize;
        m_ppkHashTable = static_cast<ItemType**>(NiMalloc(uiSize));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(ItemType*));
    }
    virtual ~NiTMapBase();

    unsigned int m_uiHashSize;     // +08
    ItemType** m_ppkHashTable;     // +10
    unsigned int m_uiCount;        // +18
};
// A Gamebryo map with the default allocator.  src: PC_PDB_2019 (class name)
template <class TKEY, class TVAL>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL> {
public:
    NiTMap(unsigned int uiHashSize = 37) : NiTMapBase<DFALL<NiTMapItem<TKEY, TVAL> >, TKEY, TVAL>(uiHashSize) {}
    virtual ~NiTMap();
};
// The persistent references of a world space.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLargeRefData();
    ~BGSLargeRefData();
    void* data00;
    uint8_t pad08[0x58];
};

// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

class TESFile;
class TESObjectCELL;
class BGSTerrainManager;
class TESClimate;
class BSPortalGraph;
class BSMultiBoundNode;
class NiNode;
class BGSLightingTemplate;
class TESWaterForm;
class BGSMusicType;
class BGSEncounterZone;
class BGSLocation;
// A world space.  src: PC_PDB_2019 (class name, bases and layout)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019 (bound name)
    TESWorldSpace();
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // Where a file's records for this world space are.  src: PC_PDB_2019 (struct name)
    struct OFFSET_DATA;
    // A cell position.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ShortPoint {
        ShortPoint() : x(0), y(0) {}
        int16_t x;
        int16_t y;
    };
    // The world map's size and corners.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_DATA {
        uint8_t data[0x10];
    };
    // The world map's offset and scale.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets)
    struct WORLD_MAP_OFFSET_DATA {
        uint8_t data[0x14];
    };

    BSTHashMap<&BSTScatterTableKernel_deadbeef_int_TESObjectCELL> CellMap;                     // +40   (int to TESObjectCELL*)
    TESObjectCELL* pPersistentCell;                         // +70
    BGSTerrainManager* pTerrainManager;                     // +78
    TESClimate* pClimate;                                   // +80
    uint8_t cFlags;                                         // +88
    uint16_t sParentUseFlags;                               // +8A
    uint8_t cWorldFlags;                                    // +8C
    ShortPoint FixedCenter;                                 // +8E
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTArray_NiPointer> FixedPersistentRefMap;       // +98   (uint32_t to a reference array)
    WorldArray MobilePersistentRefs;                        // +C8
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSSimpleList_TESObjectREFR> OverlappedMultiboundMap;     // +E0   (uint32_t to a reference list)
    TESObjectCELL* pSkyCell;                                // +110
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BGSLocation> LocationMap;                 // +118  (uint32_t to BGSLocation*)
    WorldArray TeleportDoorCache;                           // +148
    NiPointer<BSPortalGraph> spPortalGraph;                 // +160
    void* pMultiboundRefMap;                                // +168
    void* pRefMultiboundMap;                                // +170
    NiPointer<NiNode> spMultiboundNode;                     // +178
    NiPointer<NiNode> spPortalSharedNode;                   // +180
    TESWorldSpace* pParentWorld;                            // +188
    BGSLightingTemplate* pLightingTemplate;                 // +190
    TESWaterForm* pWorldWater;                              // +198
    TESWaterForm* pLODWater;                                // +1A0
    float fLODWaterHeight;                                  // +1A8
    WORLD_MAP_DATA WorldMapData;                            // +1AC
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;               // +1BC
    BGSMusicType* pMusicType;                               // +1D0
    NiPoint2 MinimumCoords;                                 // +1D8
    NiPoint2 MaximumCoords;                                 // +1E0
    NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;           // +1E8
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID; // +208
    float fDefaultLandHeight;                               // +218
    float fDefaultWaterHeight;                              // +21C
    float fDistantLODMult;                                  // +220
    BGSEncounterZone* pEncounterZone;                       // +228
    BGSLocation* pLocation;                                 // +230
    TESTexture CanopyShadowTexture;                         // +238
    TESTexture WaterEnvMap;                                 // +248
    BGSLargeRefData LargeRefData;                           // +258
    float fNorthRotation;                                   // +2B8
    char LvlDataCellStartX;                                 // +2BC
    char LvlDataCellStartY;                                 // +2BD
    uint8_t LvlDataCellWidthX;                              // +2BE
    uint8_t LvlDataCellWidthY;                              // +2BF
    uint8_t* pLvlDataCellA;                                 // +2C0
    uint8_t* pMaxHeightData;                                // +2C8
};

// Builds an empty world space with an unbounded area, then sets the data defaults.
// src: PC_PDB_2019 0x1404902c0
TESWorldSpace::TESWorldSpace()
    : CellMap(16), pPersistentCell(0), pTerrainManager(0), pSkyCell(0), pMaxHeightData(0)
{
    formType = 0x4a;
    MinimumCoords.y = 3.402823466e+38f;
    MinimumCoords.x = 3.402823466e+38f;
    MaximumCoords.y = -3.402823466e+38f;
    MaximumCoords.x = -3.402823466e+38f;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESWorldSpace::InitializeData();
}
}   // namespace ns_TESWorldSpace_ctor

// @f4 0x140490540  shared/tesforms/world/TESWorldSpace.cpp:206
namespace ns_TESWorldSpace_dtor {
// Destroys a worldspace: clears its references, cells and terrain under the worldspace memory context, then its
// members and base components.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT {
    MC_UNK_68 = 0x68
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext {
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 0x141b3d920
void NiFree(void* memory);

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        // The game keeps the decremented count in a local; testing the call result directly gives a different frame.
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};


// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    const char* data;
};

// Destructors of the shared array types (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

// The engine's array destructor, written out from the template (defined outside the class, as the game's header does:
// the compiler inlines it for plain elements and calls it for NiPointer elements).
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    if (allocator.data) {
        T* items = static_cast<T*>(allocator.data);
        for (uint32_t i = 0; i < base.size; ++i) {
            items[i].~T();
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};


// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    typename Traits::EntryType* sentinel;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    // src: PC_PDB_2019 (one instantiation per table: 0x14049b0d0, 0x14049b190, 0x14049b250, 0x14049b310)
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// src: PC_PDB_2019 (Gamebryo)
template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key key;
    Value value;
};

// src: PC_PDB_2019 (Gamebryo)
template <class T>
class DFALL {
};

// src: RTTI
template <class TheAllocator, class Key, class Value>
class NiTMapBase {
public:
    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(hashTable);
    }

    // src: PC_PDB_2019 0x14049dd30 (this instantiation)
    void RemoveAll();

protected:
    virtual uint32_t KeyToHashCode(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* item, Key key, Value value);
    virtual void ClearValue(NiTMapItem<Key, Value>* item);
    virtual NiTMapItem<Key, Value>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<Key, Value>* item) = 0;

public:
    uint32_t hashSize;
    NiTMapItem<Key, Value>** hashTable;
    uint32_t count;
};

// src: RTTI
template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value> {
public:
    virtual ~NiTMap() { this->RemoveAll(); }

protected:
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* item);
};

class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class BGSLocation;

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};

// src: RTTI
class TESForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140152030
    virtual ~TESForm();
    // src: PC_PDB_2019 0x140152220
    virtual void ClearData();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint64_t unk18;
};

// src: RTTI (first two bases; the event sinks and interfaces that follow are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI
class TESFullName : public BaseFormComponent {
public:
    BSFixedStringCS fullName;
};

// src: RTTI
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x1401690c0
    virtual ~TESTexture();

    BSFixedStringCS textureName;
};

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    // The engine's heap operator delete, which the class declares.
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    // src: PC_PDB_2019 0x1407c1640
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 (class name)
class BGSLargeRefData {
public:
    // src: PC_PDB_2019 0x140374640
    ~BGSLargeRefData();

    uint64_t unk00;
};

// An object the worldspace owns through a pointer (deleted through its virtual destructor); the class is not
// identified yet.
class TESObjectCELL {
public:
    virtual ~TESObjectCELL();
};

// A heap block the worldspace owns; the member's type is not identified yet, so this stands in for it with the
// destructor the game inlines here.
struct Unknown_Block {
    ~Unknown_Block()
    {
        // The game reads the pointer once and frees that value.
        void* block = memory;
        if (block) {
            MemoryManager::Instance().Deallocate(block, false);
            memory = 0;
        }
    }

    void* memory;
};

// src: RTTI
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    // src: PC_PDB_2019
    struct OFFSET_DATA;

    // src: PC_PDB_2019 0x140490540
    virtual ~TESWorldSpace();
    // src: PC_PDB_2019 0x140490910
    virtual void ClearData();

    // src: PC_PDB_2019 0x1404956d0
    void ClearPersistentRefData();
    // src: PC_PDB_2019 0x1404948c0
    void ClearMultiBoundRefs();
    // src: PC_PDB_2019 0x140494260
    void ClearCellMap();

protected:
    // src: PC_PDB_2019 0x140498410
    void FreeOffsetData();

public:
    uint64_t unk040;
    BSTHashMap<int, TESObjectCELL*> cellMap;                                                // 048
    TESObjectCELL* pPersistentCell;                                                         // 070
    BGSTerrainManager* terrainManager;                                                      // 078
    uint64_t pClimate;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    BSTHashMap<uint32_t, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>*> unk0a0;  // 0a0
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> unk0c8;                       // 0c8
    uint64_t unk0e0;
    BSTHashMap<uint32_t, BSSimpleList<TESObjectREFR*>*> unk0e8;                             // 0e8
    TESObjectCELL* pSkyCell;                                                         // 110
    uint64_t unk118;
    BSTHashMap<uint32_t, BGSLocation*> unk120;                                              // 120
    BSTArray<uint32_t, BSTArrayHeapAllocator> unk148;                                       // 148
    NiPointer<NiRefObject> unk160;                                                          // 160
    uint64_t pMultiboundRefMap;
    uint64_t pRefMultiboundMap;
    NiPointer<NiRefObject> unk178;                                                          // 178
    NiPointer<NiRefObject> unk180;                                                          // 180
    uint64_t pParentWorld;
    uint64_t pLightingTemplate;
    uint64_t pWorldWater;
    uint64_t pLODWater;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t pMusicType;
    uint64_t unk1d8;
    uint64_t unk1e0;
    NiTMap<TESFile*, OFFSET_DATA*> offsetMap;                                              // 1e8
    Unknown_Block unk208;                                                           // 208
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pEncounterZone;
    uint64_t pLocation;
    TESTexture unk238;                                                                      // 238
    TESTexture unk248;                                                                      // 248
    BGSLargeRefData largeRefData;                                                           // 258
};

// The worldspace the game is in.  src: reasoned name
extern TESWorldSpace* pLastFoundWorld;

// src: PC_PDB_2019 0x140490540
TESWorldSpace::~TESWorldSpace()
{
    AutoMemContext context(MC_UNK_68, false, 0, 0);
    ClearPersistentRefData();
    ClearMultiBoundRefs();
    delete pSkyCell;
    pSkyCell = 0;
    if (terrainManager) {
        delete terrainManager;
        terrainManager = 0;
    }
    TESWorldSpace::ClearData();
    ClearCellMap();
    delete pPersistentCell;
    pPersistentCell = 0;
    if (pLastFoundWorld == this) {
        pLastFoundWorld = 0;
    }
    FreeOffsetData();
}
}   // namespace ns_TESWorldSpace_dtor

// @f4 0x140496a30  shared/tesforms/world/TESWorldSpace.cpp:681
namespace ns_TESWorldSpace_SaveAllSkyCellIDs {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  void Deallocate();
  ScrapHeap* pHeap;
  void *data;
  uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[]; // BSTArrayBase::IAllocatorFunctor vtable

extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

class TESForm {
public:
  char pad00[0x14];
  uint32_t formID;
};
class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {
public:
  char pad18[0x8a - 0x18];
  unsigned short sParentUseFlags;
  TESObjectCELL *GetSkyCell();
  static void SaveAllSkyCellIDs(class BGSSaveGameBuffer *apSaveGameBuffer);
};

struct FormArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  TESForm **begin() {
    TESForm **p = 0;
    if (base.size)
      p = static_cast<TESForm **>(allocator.data);
    return p;
  }
  TESForm **end() {
    TESForm **p;
    if (!base.size)
      p = 0;
    else
      p = static_cast<TESForm **>(allocator.data) + base.size;
    return p;
  }
};
class TESDataHandler {
public:
  char pad00[0x68];
  FormArray formArrays[0x80];
  unsigned int GetSizeOfFormList(unsigned char aeType);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveGameBuffer {
public:
  void SaveVariableSizedValue(unsigned int aiVariableValue);
  void SaveFormID(const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
  void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
};

struct SkyCellSaveData {
  TESWorldSpace *pWorldSpace;
  uint32_t uiSkyCellID;
  SkyCellSaveData() : pWorldSpace(0), uiSkyCellID(0) {}
};

struct SkyCellSaveArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  SkyCellSaveData *Data() const { return static_cast<SkyCellSaveData *>(allocator.data); }
  explicit SkyCellSaveArray(unsigned int auiCount) {
    allocator.pHeap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    ScrapArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    base.size = 0;
    if (BSTArrayBase_InitialReserve(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), auiCount, sizeof(SkyCellSaveData)) && auiCount) {
      SkyCellSaveData *p = Data();
      for (unsigned int i = 0; i < auiCount; ++i)
        new (&p[i]) SkyCellSaveData;
      base.size = auiCount;
    }
  }
  ~SkyCellSaveArray() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
  void Push(const SkyCellSaveData &arItem) {
    ScrapArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), allocator.capacity, sizeof(SkyCellSaveData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (&Data()[index]) SkyCellSaveData(arItem);
  }
};

// src: PC_PDB_2019 0x140496a30
void TESWorldSpace::SaveAllSkyCellIDs(BGSSaveGameBuffer *apSaveGameBuffer) {
  SkyCellSaveArray savedataA(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetSizeOfFormList(0x4a));
  FormArray &worlds = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[0x4a];
  for (TESForm **pIter = worlds.begin(), **pEnd = worlds.end(); pIter != pEnd; ++pIter) {
    TESWorldSpace *pWorldSpace = static_cast<TESWorldSpace *>(*pIter);
    if (pWorldSpace) {
      TESObjectCELL *pSkyCell = pWorldSpace->GetSkyCell();
      if (pSkyCell && !(pWorldSpace->sParentUseFlags & 0x40)) {
        SkyCellSaveData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->formID;
        savedataA.Push(data);
      }
    }
  }
  unsigned int uiCount = savedataA.base.size;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned int i = 0; i < uiCount; ++i) {
    SkyCellSaveData *pData = savedataA.Data();
    apSaveGameBuffer->SaveFormID(pData[i].pWorldSpace, 0);
    apSaveGameBuffer->SaveFormID(pData[i].uiSkyCellID, 0);
  }
}
}   // namespace ns_TESWorldSpace_SaveAllSkyCellIDs

// @f4 0x140496c20  shared/tesforms/world/TESWorldSpace.cpp:696
namespace ns_TESWorldSpace_LoadAllSkyCellIDs {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
    void Deallocate() throw();
};

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern bool BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(void* self, unsigned aiNewSize) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    bool SetSize(unsigned aiNewSize) { return BSTArray_WorldSkyCellSaveData_BSScrapArrayAllocator_SetSize(this, aiNewSize); }
    T* GetData() { return static_cast<T*>(pBuffer); }
    T& operator[](unsigned aiIndex) { return GetData()[aiIndex]; }
};

class TESForm {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Pad03();
    virtual void Pad04();
    virtual void Pad05();
    virtual void Pad06();
    virtual void Pad07();
    virtual void Pad08();
    virtual void Pad09();
    virtual void Pad0a();
    virtual void Pad0b();
    virtual void Pad0c();
    virtual void Pad0d();
    virtual void Pad0e();
    virtual void Pad0f();
    virtual void Pad10();
    virtual void Pad11();
    virtual void Pad12();
    virtual void Pad13();
    virtual void Pad14();
    virtual void Pad15();
    virtual void Pad16();
    virtual void Pad17();
    virtual void Pad18();
    virtual void Pad19();
    virtual void Pad1a();
    virtual void Pad1b();
    virtual void Pad1c();
    virtual void Pad1d();
    virtual void Pad1e();
    virtual void Pad1f();
    virtual void Pad20();
    virtual void Pad21();
    virtual void Pad22();
    virtual void Pad23();
    virtual void Pad24();
    virtual void Pad25();
    virtual void Pad26();
    virtual void Pad27();
    virtual void Pad28();
    virtual void Pad29();
    virtual void Pad2a();
    virtual void Pad2b();
    virtual void Pad2c();
    virtual void Pad2d();
    virtual void Pad2e();
    virtual void Pad2f();
    virtual void Pad30();
    virtual void Pad31();
    virtual void Pad32();
    virtual void Pad33();
    virtual void Pad34();
    virtual void Pad35();
    virtual void Pad36();
    virtual void Pad37();
    virtual void Pad38();
    virtual void Pad39();
    virtual void Pad3a();
    virtual void Pad3b();
    virtual void Pad3c();
    virtual void Pad3d();
    virtual void Pad3e();
    virtual void Pad3f();
    virtual void Pad40();
    virtual void SetFormID(unsigned aiFormID, bool abUpdateFile);
    static TESForm* GetFormByNumericID(unsigned aiSearchID) throw();
};
class TESObjectCELL : public TESForm {
};
class BGSLoadGameBuffer {
public:
    unsigned LoadVariableSizedValue() throw();
    bool LoadFormID(unsigned& aiFormID) throw();
};
class BGSSaveLoadGame {
public:
    void ClearFormID(unsigned aiFormID) throw();
    void ClearChanges(unsigned aiFormID) throw();
};
extern BGSSaveLoadGame* pSaveLoadGame;

class TESWorldSpace : public TESForm {
public:
    char pad08[0x80];
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    TESObjectCELL* GetSkyCell() throw();
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer);
};

namespace {
struct WorldSkyCellSaveData {
    TESWorldSpace* pWorld;
    unsigned uiSkyCellID;
};
}

// src: PC_PDB_2019 0x140496c20
void TESWorldSpace::LoadAllSkyCellIDs(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTArray<WorldSkyCellSaveData, BSScrapArrayAllocator> savedataA;
    unsigned uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    savedataA.SetSize(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        WorldSkyCellSaveData& data = savedataA[i];
        unsigned uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        data.pWorld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(uiFormID));
        apLoadGameBuffer->LoadFormID(data.uiSkyCellID);
    }
    unsigned uiSize = savedataA.size;
    for (unsigned i = 0; i < uiSize; ++i) {
        TESWorldSpace* pWorld = savedataA[i].pWorld;
        if (pWorld && !(pWorld->sParentUseFlags & 0x40))
            pWorld->GetSkyCell()->SetFormID(0, true);
    }
    for (unsigned i = 0; i < uiSize; ++i) {
        if (savedataA[i].pWorld && !(savedataA[i].pWorld->sParentUseFlags & 0x40)) {
            pSaveLoadGame->ClearFormID(savedataA[i].uiSkyCellID);
            pSaveLoadGame->ClearChanges(savedataA[i].uiSkyCellID);
            savedataA[i].pWorld->GetSkyCell()->SetFormID(savedataA[i].uiSkyCellID, true);
        }
    }
}
}   // namespace ns_TESWorldSpace_LoadAllSkyCellIDs

// @f4 0x1404976f0  shared/tesforms/world/TESWorldSpace.cpp:4976
namespace ns_TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap* scrapHeap;
  void *data;
  unsigned capacity;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray() {
    scrapHeap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  unsigned size() const { return elements.size; }
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void append(const T &value) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class TESObjectCELL {
public:
  void FindQualifyingMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, BSScrapArray<NiPoint3> &) const;
};
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromKey(unsigned) const;
  bool GetFlightMaxHeightAtPoint(const NiPoint3 &, float, float &) const;
  void FindQualifyingFlightMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, float,
      BSScrapArray<NiPoint3> &) const;
};
inline short worldCell(float coord) {
  float whole = float(int(coord));
  return short(int(coord - whole >= 0 ? whole : whole - 1.0f) >> 12);
}
// src: PC_PDB_2019 0x1404976f0
void TESWorldSpace::FindQualifyingFlightMaxHeightLocationsFromPoint(
    const NiPoint3 &arPointC, float afEntityRadiusC, float afRadiusMinC,
    float afRadiusMaxC, float afHeightMaxC,
    BSScrapArray<NiPoint3> &arLocationsA) const {
  short minX = worldCell(arPointC.x - afRadiusMaxC),
        maxX = worldCell(arPointC.x + afRadiusMaxC);
  short minY = worldCell(arPointC.y - afRadiusMaxC),
        maxY = worldCell(arPointC.y + afRadiusMaxC);
  float ceiling = afHeightMaxC - afEntityRadiusC;
  for (short x = minX; x <= maxX; ++x) {
    for (short y = minY; y <= maxY; ++y) {
      TESObjectCELL *cell =
          GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
      if (!cell)
        continue;
      BSScrapArray<NiPoint3> locationsA;
      cell->FindQualifyingMaxHeightLocationsFromPoint(
          arPointC, afRadiusMinC, afRadiusMaxC, ceiling, locationsA);
      for (unsigned i = 0; i < locationsA.size(); ++i) {
        NiPoint3 loc = locationsA[i];
        float fmaxHeight = -3.402823466e38F;
        const NiPoint3 point(loc);
        GetFlightMaxHeightAtPoint(point, afEntityRadiusC, fmaxHeight);
        if (!(fmaxHeight > ceiling)) {
          loc.z = fmaxHeight + afEntityRadiusC;
          arLocationsA.append(loc);
        }
      }
    }
  }
}
}   // namespace ns_TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint
