// Functions of game/interface/menus/ContainerMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "types/ScrapHeap.h"

// @f4 0x141266150  game/interface/menus/ContainerMenu.cpp:757
namespace ns_ContainerMenu_TakeAllItems {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}


// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};

// The inline-storage allocator of BSTSmallArray: N bytes of items live inside the object until it outgrows them.
// src: RTTI (class key, template argument)
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() const { return local ? (void*)buffer : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};
// A BSTArray that keeps up to N items inside the object.  src: modding community (Buffout 4 PDB)
template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    __forceinline ~BSTSmallArray()
    {
        if (Allocator::GetData()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        ~Handle();
        unsigned int id;
    };
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name and field names)
class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;           // +00
    BSTSmallArray<uint16_t, 4> usStackIndexA;        // +08
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // Visits each entry while the functor goes on and the list has not changed.  src: reasoned
    template <class F>
    void ForEachEntry(const F& functor) const
    {
        InventoryUserUIInterfaceEntry* it = entryCount == 0 ? 0 : entries;
        InventoryUserUIInterfaceEntry* last = entryCount == 0 ? 0 : entries + entryCount;
        for (; it != last && !listChanged; ++it) {
            if (functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// Whether the container menu is taking every item.  src: reasoned
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;      // +1A0
    InventoryUserUIInterface ContainerInv;   // +220
    uint8_t pad2A0[0x190];
};

class ContainerMenu;

// The lambda that collects the entries to take, written as a class named after its type (lambda types cannot be
// named); its body is out of line.  src: PC_PDB_2019 (class name)
struct _lambda_7c9e9eadacbf389f7d71a481e8312eb9_ {
    explicit _lambda_7c9e9eadacbf389f7d71a481e8312eb9_(BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv) : tempInv(tempInv) {}
    BSScrapArray<InventoryUserUIInterfaceEntry>& tempInv;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return ContainerMenu_lambda_7c9e9ead_operator_call(entry); }
    // _lambda_7c9e9eadacbf389f7d71a481e8312eb9_::operator()  // src: PC_PDB_2019 0x141266ec0
    BSContainer::ForEachResult ContainerMenu_lambda_7c9e9ead_operator_call(const InventoryUserUIInterfaceEntry& entry) const;
};
// The lambda that takes one collected entry, written as a class named after its type.  src: PC_PDB_2019 (class name)
struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_ {
    explicit _lambda_22f1914c3f3dfb16fe491be57ef60eec_(ContainerMenu* menu) : menu(menu) {}
    ContainerMenu* menu;
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& entry) const { return ContainerMenu_lambda_22f1914c_operator_call(entry); }
    // _lambda_22f1914c3f3dfb16fe491be57ef60eec_::operator()  // src: PC_PDB_2019 0x141266fb0
    BSContainer::ForEachResult ContainerMenu_lambda_22f1914c_operator_call(const InventoryUserUIInterfaceEntry& entry) const;
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void TakeAllItems();
};

// Takes every item of the container: collects its entries first (the list changes while items move), takes each one
// and closes the menu.
// src: PC_PDB_2019 0x141266150
void ContainerMenu::TakeAllItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    ContainerInv.ForEachEntry(_lambda_7c9e9eadacbf389f7d71a481e8312eb9_(tempInv));
    tempInv.ForEach(_lambda_22f1914c3f3dfb16fe491be57ef60eec_(this));
    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
}
}   // namespace ns_ContainerMenu_TakeAllItems

// @f4 0x1412662f0  game/interface/menus/ContainerMenu.cpp:819
namespace ns_ContainerMenu_StoreAllMiscItems {
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool abSendMessages, bool abForceSend);
        ~ScopedInventoryChangeMessageContext();

        bool bSendMessages;
        bool bForceSend;
    };
};

namespace InventoryInterface {
class Handle {
public:
    ~Handle();

    uint32_t uiHandleID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (data()) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* data() { return (this->uiAllocSize & 0x80000000) ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
};

struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    BSTSmallArray<uint32_t, 2> stackIndex;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBasePart {
public:
    ~BSScrapArray()
    {
        T* pItems = (T*)this->data;
        if (pItems) {
            const uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                pItems[i].~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    T* begin() { T* p = (T*)this->data; return !size ? 0 : p; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
};

extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;
extern const char str_PlayerHasJunk[];
extern const char str_InvalidateLists[];

struct ItemListPart {
    InventoryUserUIInterfaceEntry* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
    uint32_t unk14;
    bool bStop;
};

class ContainerMenu;

struct StoreAllMiscCollect {
    int ContainerMenu_lambda_418c70d6_operator_call(const InventoryUserUIInterfaceEntry& arEntry);

    BSScrapArray<InventoryUserUIInterfaceEntry>* pTempInv;
};

struct StoreAllMiscTransfer {
    int ContainerMenu_lambda_93da2d36_operator_call(InventoryUserUIInterfaceEntry& arEntry);

    ContainerMenu* pMenu;
};

class ContainerMenuBase {
public:
    virtual ~ContainerMenuBase();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer();
    virtual void GetDisplayBarterValues();
    virtual void GetCanEquipItem();
    virtual void GetIsItemEquipped();
    virtual void ToggleItemEquipped();
    virtual void GetItemValue();
    virtual void GetInventoryItemByListIndex();
    virtual void PopulateMenuObj();
    virtual void SetMenuSuppressed();
    virtual void UpdateList(bool abPlayer, bool abReset);
    virtual void UpdateItemPickpocketInfo();
    virtual void UpdateEncumbrance(bool abPlayer);

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    char pad40[0x1c0];
    ItemListPart playerItems;
};

class ContainerMenu : public ContainerMenuBase {
protected:
    void StoreAllMiscItems();
};

// src: PC_PDB_2019 0x1412662f0
void ContainerMenu::StoreAllMiscItems()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    BSScrapArray<InventoryUserUIInterfaceEntry> tempInv;
    {
        StoreAllMiscCollect collect = { &tempInv };
        InventoryUserUIInterfaceEntry* it = !playerItems.uiSize ? 0 : playerItems.pData;
        InventoryUserUIInterfaceEntry* itEnd = !playerItems.uiSize ? 0 : playerItems.pData + playerItems.uiSize;
        for (; it != itEnd; ++it) {
            if (playerItems.bStop || !collect.ContainerMenu_lambda_418c70d6_operator_call(*it))
                break;
        }
    }
    {
        StoreAllMiscTransfer transfer = { this };
        InventoryUserUIInterfaceEntry* it = tempInv.begin();
        InventoryUserUIInterfaceEntry* itEnd = tempInv.end();
        for (; it != itEnd; ++it) {
            if (transfer.ContainerMenu_lambda_93da2d36_operator_call(*it) != 1)
                break;
        }
    }
    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    UpdateEncumbrance(false);
    UpdateEncumbrance(true);
    menuObj.SetMember(str_PlayerHasJunk, Scaleform::GFx::Value(false));
    menuObj.Invoke(str_InvalidateLists);
    UpdateList(false, false);
    UpdateList(true, false);
}
}   // namespace ns_ContainerMenu_StoreAllMiscItems

// @f4 0x141267f60  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator {
struct Handle;
struct EntryList;

void InventoryInterface_Handle_ctor_BGSInventoryInterface(Handle* name, const Handle* other);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_CopyTo_ushort_8(const EntryList* from, EntryList* to);

struct Handle
{
    void* data;

    Handle(const Handle& other) { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, &other); }
};

struct EntryListAllocator
{
    uint32_t capacity;
    void* storage;
};

struct EntryList
{
    EntryListAllocator allocator;
    BSTArrayBase base;

    EntryList(const EntryList& other)
    {
        allocator.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
        BSTArray_CopyTo_ushort_8(&other, this);
    }
};

struct InventoryUserUIInterfaceEntry
{
    Handle name;
    EntryList list;

    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& other) : name(other.name), list(other.list) {}
};

struct NamedEntryArray
{
    void* unk00;
    InventoryUserUIInterfaceEntry* data;
    uint32_t capacity;
    uint32_t size;

    void BSTArray_ConstructItems_InventoryUserUIInterfaceEntry(uint32_t index, uint32_t count, const InventoryUserUIInterfaceEntry& value);
};

void NamedEntryArray::BSTArray_ConstructItems_InventoryUserUIInterfaceEntry(uint32_t aiStartIndex, uint32_t aiCount, const InventoryUserUIInterfaceEntry& aP0)
{
    InventoryUserUIInterfaceEntry* entry = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (entry) InventoryUserUIInterfaceEntry(aP0);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator

// @f4 0x1412698d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_ContainerMenu {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

namespace InventoryInterface {

class Handle;

}

// InventoryInterface::Handle::Handle(const Handle&).  src: PC_PDB_2019 0x1401a3480
void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryInterface::Handle* handle, const InventoryInterface::Handle& aruiCopy);

namespace InventoryInterface {

// A counted handle to an inventory item.  src: PC_PDB_2019 InventoryInterface::Handle
class Handle {
public:
    Handle(const Handle& aruiCopy) { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, aruiCopy); }

    uint32_t uiHandle;
};

}

// The allocator of a BSTSmallArray with room for 8 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<8>
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint16_t localData[4];
    };
};

// A BSTSmallArray<unsigned short, 4>.  src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown_SmallArray {
public:
    Unknown_SmallArray(const Unknown_SmallArray& aRHS)
    {
        allocator.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
        aRHS.BSTArray_CopyTo_ushort_8(*this);
    }

    // BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo  src: f4decomp_symbols.json
    bool BSTArray_CopyTo_ushort_8(Unknown_SmallArray& arCopy) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// An inventory item shown by a menu and its stack indices.  src: PC_PDB_2019 InventoryUserUIInterfaceEntry
struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    Unknown_SmallArray usStackIndexA;
};

static_assert(sizeof(InventoryUserUIInterfaceEntry) == 32, "InventoryUserUIInterfaceEntry");

// A BSScrapArray<InventoryUserUIInterfaceEntry>.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends a copy of the entry and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1412698d0 (BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_ContainerMenu(const InventoryUserUIInterfaceEntry& aValue);
};

uint32_t Unknown_Array::BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_ContainerMenu(const InventoryUserUIInterfaceEntry& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(InventoryUserUIInterfaceEntry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<InventoryUserUIInterfaceEntry*>(data) + index) InventoryUserUIInterfaceEntry(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_ContainerMenu

// @f4 0x141269a60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu {
// src: PC_PDB_2019 0x141269a60
// void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
// (Game/Interface/Menus/ContainerMenu.cpp): destroys the entries (small array, then inventory handle) and, when
// asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is InventoryInterface_Handle_dtor)
struct Handle
{
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_dtor();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu

// @f4 0x141269ba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ContainerMenu {
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141269ba0
void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InventoryUserUIInterfaceEntry();
}
}   // namespace ns_BSTArray_DestructItems_ContainerMenu
