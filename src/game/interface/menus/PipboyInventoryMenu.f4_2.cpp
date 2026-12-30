// Functions of game/interface/menus/PipboyInventoryMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include "shared/PipboyValue.h"
#include "BSTArray_inst.h"

// @f4 0x140b8e5e0  game/interface/menus/PipboyInventoryMenu.cpp:455
namespace ns_PipboyInventoryMenu_DropCurrentItem {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A BSTArray<uint32_t> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_IDArray {
    Unknown_IDArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_IDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// src: PC_PDB_2019 PipboyPrimitiveValue<unsigned int>
class Unknown_UIntValue : public PipboyValue {
public:
    uint32_t Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }

    Unknown_MemberMap MemberMap;
};

// src: PC_PDB_2019 PipboyArray
class PipboyArray : public PipboyValue {
public:
    uint32_t GetSize() const;

    PipboyValue** Data() const { return static_cast<PipboyValue**>(Elements.allocator.data); }

    struct ElementArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } Elements;
};

// A position in the sorted items.
class Unknown_ItemIterator {
public:
    explicit Unknown_ItemIterator(PipboyObject** item) : item(item) {}
    PipboyObject*& operator*() const { return *item; }
    Unknown_ItemIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_ItemIterator& other) const { return item != other.item; }

    PipboyObject** item;
};

// A BSTArray<PipboyObject*>.  src: PC_PDB_2019 (PipboyInventoryData::SortedItems)
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    PipboyObject* GetItem(int aiIndex)
    {
        uint32_t uiIndex = 0;
        for (auto it = begin(); it != end(); ++it) {
            if (uiIndex == aiIndex) {
                return *it;
            }
            ++uiIndex;
        }
        return nullptr;
    }

    Unknown_ItemIterator begin() const    {
        PipboyObject** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<PipboyObject**>(data);
        }
        return Unknown_ItemIterator(first);
    }
    Unknown_ItemIterator end() const
    {
        PipboyObject** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<PipboyObject**>(data) + size;
        }
        return Unknown_ItemIterator(last);
    }
};

// The Pipboy's data model; the inventory's sorted items lie at 0x4a8.  src: PC_PDB_2019 (PipboyDataManager, PipboyInventoryData::SortedItems)
struct Unknown_DataManager {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    Unknown_ItemArray SortedItems;
};

extern Unknown_DataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

// The keys of an inventory entry's handle id and stack ids.
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;

// src: PC_PDB_2019 TESForm
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (BGSInventoryInterface::RequestInventoryItem)
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& arHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: PC_PDB_2019 PipboyInventoryMenu
class PipboyInventoryMenu {
public:
    virtual ~PipboyInventoryMenu();

    // PipboyInventoryMenu::DropItem.  src: PC_PDB_2019 0x140b8f370
    static void DropItem(uint32_t auiHandleID, Unknown_IDArray& arStackIDs, uint32_t auiCount);
    void UpdateItem3D(int aiSelectedIndex);
    void DropCurrentItem(int aiSelectedIndex, uint32_t auiCount);

    uint64_t rDataObj;
    uint64_t rMenuObj;
};

// Drops auiCount of the selected inventory entry, from all of its stacks, and updates the shown model when the
// entry is gone or a single weapon is left.
// src: PC_PDB_2019 0x140b8e5e0
void PipboyInventoryMenu::DropCurrentItem(int aiSelectedIndex, uint32_t auiCount)
{
    PipboyObject* pItem = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->SortedItems.GetItem(aiSelectedIndex);
    uint32_t handleID = pItem->GetMember<Unknown_UIntValue>(PipboyInventoryData_HandleIDKeySC)->Value;
    PipboyArray* pStacks = pItem->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const BGSInventoryItem* pInvItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleID);
    uint32_t uiTotal = 0;
    Unknown_IDArray stackIDs;
    for (uint32_t i = 0; i < pStacks->GetSize(); ++i) {
        uint32_t uiStackID = static_cast<Unknown_UIntValue*>(pStacks->Data()[i])->Value;
        const BGSInventoryItem::Stack* pStack = pInvItem->GetStackAt(uiStackID);
        if (pStack) {
            uiTotal += pStack->uiCount;
            stackIDs.Add(uiStackID);
        }
    }
    DropItem(handleID, stackIDs, auiCount);
    uint32_t uiRemaining = uiTotal - auiCount;
    if (uiRemaining == 0 || (pInvItem->pObject && pInvItem->pObject->formType == 0x2c && uiRemaining == 1)) {
        UpdateItem3D(aiSelectedIndex);
    }
}
}   // namespace ns_PipboyInventoryMenu_DropCurrentItem

// @f4 0x140b8f370  game/interface/menus/PipboyInventoryMenu.cpp:834
namespace ns_PipboyInventoryMenu_DropItem {
// src: PC_PDB_2019 0x140b8f370
class TESForm { public: char formData[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
class BGSInventoryItem { public: TESBoundObject* object; };
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long refCount; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*,TBO_InstanceData*);
    TESForm* form;
    TBO_InstanceData* instance;
    ~BGSObjectInstance() { TBO_InstanceData* data = instance; if (data && !_InterlockedDecrement(&data->refCount)) delete data; }
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity:31, local:1;
    union { void* heap; unsigned inlineValues[4]; };
    void Deallocate();
};
class StackData : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    StackData() { capacity = 0; local = 1; BSTArrayBase_ctor(this); }
    ~StackData() { if (local || heap) { Deallocate(); size = 0; } BSTArrayBase_dtor(this); }
};
typedef BSTArray<unsigned,BSTArrayHeapAllocator> StackIDs;
struct StackVisitor { StackData& output; };
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(StackIDs&,const StackVisitor&);
struct DropHandle { unsigned value; };
class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        bool previous[2];
        ScopedInventoryChangeMessageContext(bool,bool);
        ~ScopedInventoryChangeMessageContext();
    };
    struct Methods {
        void* preceding[235];
        DropHandle* (*Drop)(PlayerCharacter*,DropHandle*,const BGSObjectInstance&,StackData&,unsigned,void*,void*);
    }* methods;
};
class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned&) const;
    bool IsItemQuestObject(const unsigned&,unsigned) const;
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern PlayerCharacter* pPlayer_2;
extern const char* sDropQuestItemWarning_uValue_str;
extern const char* sNoKeyDropWarning_uValue_str;
namespace SendHUDMessage { void ShowHUDMessage(const char*,const char*,bool,bool); }
class PipboyInventoryMenu {
public: static void DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount);
};
void PipboyInventoryMenu::DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true,false);
    TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(handleID);
    if (object) {
        if (stackIDs.size && BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->IsItemQuestObject(handleID,static_cast<unsigned*>(stackIDs.data)[0])) {
            SendHUDMessage::ShowHUDMessage(sDropQuestItemWarning_uValue_str,0,true,true);
        } else if (object->formType == 0x2f) {
            SendHUDMessage::ShowHUDMessage(sNoKeyDropWarning_uValue_str,0,true,true);
        } else {
            const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleID);
            if (item) {
                StackData stackDataA;
                StackVisitor visitor = {stackDataA};
                BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(stackIDs,visitor);
                BGSObjectInstance instance(item->object,0);
                DropHandle result;
                pPlayer_2->methods->Drop(pPlayer_2,&result,instance,stackDataA,auiCount,0,0);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_DropItem
