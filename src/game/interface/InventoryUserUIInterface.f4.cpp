// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BGSInventoryItem.h"
#include "types/InventoryUserUIInterfaceEntry.h"
#include "types/BGSKeyword.h"
#include "types/TESWaterForm.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"
#include "types/TESObject.h"
#include "types/TESContainer.h"

// @f4 0x140aec980  game/interface/InventoryUserUIInterface.cpp:199
namespace ns_InventoryUserUIInterfaceEntry_GetEquipState {
class TESForm;

// src: PC_PDB_2019 (EQUIP_TYPE)
// src: reasoned name (the enumerators: 0 is not equipped, 1 is equipped)
enum EQUIP_TYPE
{
    EQUIP_TYPE_NONE = 0,
    EQUIP_TYPE_EQUIPPED = 1
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (the reference as an actor, or null when it is no actor; 41 is the actor form type)
    Actor* AsActor();
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 (TBO_InstanceData)
// src: reasoned name (a virtual destructor, the count at 08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>)
// Drops its reference when it goes out of scope; the last reference deletes the object.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        // Q14: the pointer is read into a local once; testing and deleting through the member reads it again
        // after the count is dropped and is 10 bytes longer.
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->m_uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;                 // 00
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack;

    // src: PC_PDB_2019 0x1401a7c70
    const Stack* GetStackAt(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    // src: PC_PDB_2019 (BGSInventoryInterface::EquippedItemData, 0x20 bytes)
    // src: reasoned name (the members after the instance: a count, the equipped slots and two flags)
    struct EquippedItemData
    {
        EquippedItemData() : Instance(0, 0), uiCount(0), uiSlots(0), bEquipLocked(false), bTempUnequipped(false) {}

        BGSObjectInstance Instance;     // 00
        uint32_t uiCount;               // 10
        uint32_t uiSlots;               // 14
        bool bEquipLocked;              // 18
        bool bTempUnequipped;           // 19
    };

    // src: PC_PDB_2019 0x1401a3650
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    // src: PC_PDB_2019 0x1401a3b70
    void GetEquippedItemData(const unsigned int& arHandleID, unsigned int auiStackIndex,
        EquippedItemData& arData);
};

// src: PC_PDB_2019 (BGSInventoryInterface* BGSInventoryInterface::pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: PC_PDB_2019 (PipboyInventoryUtils)
namespace PipboyInventoryUtils
{
    // src: PC_PDB_2019 0x140c0b4a0
    EQUIP_TYPE GetEquipState(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size and the internal-buffer flag at 00,
// the external block or the internal elements at 08)
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements, inside the object or on the heap)
    const T* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return static_cast<const T*>(Buffer.pExternal);
    }

    uint32_t uiAllocSize : 31;              // 00
    uint32_t uiUsingInternalBuffer : 1;     // 00, bit 31
    union BufferUnion
    {
        void* pExternal;                    // 08
        T InternalA[N];                     // 08
    } Buffer;
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned short,4>: the allocator at 00, the element count at 10)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    // src: reasoned name (the element at an index)
    const T& operator[](uint32_t auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 (InventoryInterface::Handle)
namespace InventoryInterface
{
    struct Handle
    {
        unsigned int id;        // 00
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 0x20 bytes)
class InventoryUserUIInterfaceEntry
{
public:
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
        bool aCheckTempUnequippedItems) const;

    InventoryInterface::Handle hInvHandle;              // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 08
};

// src: PC_PDB_2019 0x140aec980
// Tells whether the item of this entry is equipped by the reference whose inventory is shown. Only actors equip
// items; with aCheckTempUnequippedItems an item that is unequipped for the moment counts as equipped.
EQUIP_TYPE InventoryUserUIInterfaceEntry::GetEquipState(const BSPointerHandle<TESObjectREFR>& ahInventoryRef,
    bool aCheckTempUnequippedItems) const
{
    EQUIP_TYPE eState = EQUIP_TYPE_NONE;
    // Look the inventory owner up; the reference is dropped on the way out.
    // Q14: the lookup goes through an inline helper into a second holder; one owning holder handed straight to
    // the lookup is re-read from the stack at the end and keeps one saved register less (333 bytes).
    BSScopedHandleRef<TESObjectREFR> spInventoryRef(LookupRefByHandle(ahInventoryRef));
    // The item of the entry and its first stack.
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle.id);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(usStackIndexA[0]);
        if (pStack && spInventoryRef) {
            Actor* pActor = spInventoryRef->AsActor();
            if (pActor) {
                if (aCheckTempUnequippedItems) {
                    // An item taken off for the moment still counts as equipped.
                    BGSInventoryInterface::EquippedItemData equippedItemData;
                    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetEquippedItemData(hInvHandle.id, usStackIndexA[0], equippedItemData);
                    if (equippedItemData.bTempUnequipped)
                        eState = EQUIP_TYPE_EQUIPPED;
                }
                // Otherwise the stack itself tells.
                if (eState == EQUIP_TYPE_NONE)
                    eState = PipboyInventoryUtils::GetEquipState(pItem, pStack);
            }
        }
    }
    return eState;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetEquipState

// @f4 0x140aed280  game/interface/InventoryUserUIInterface.cpp:305
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIInterface_UpdateInventory_Full {
#define BSTARRAY_SPECIAL_MEMBERS

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

// no special members: the game keeps the looked-up pointer in a register with no copy or null store
template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    __forceinline T* begin() const {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    __forceinline T* end() const {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    void Clear(bool abFreeMemory);
};

struct ItemIter { BGSInventoryItem* ptr; };

struct BGSInventoryList {
    char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    char pad70[0x8];
    BSReadWriteLock rwLock;
};

class FormBase { public: virtual void FormVf00(); char pad08[0x18]; };
class TESObjectREFR : public FormBase, public BSHandleRefObject {
public:
    char pad30[0xf8 - 0x30];
    BGSInventoryList* pInventoryList;
};

namespace InventoryUserUIUtils {
class ItemChangeComparator {
public:
    ItemChangeComparator();
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> items;
    char pad18[0x98 - 0x18];
    bool bFlag;
};
}


class InventoryUserUIInterface {
public:
    char pad00[0x58];
    uint32_t hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    void UpdateInventory_Full();
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t *handle, NiPointer<TESObjectREFR> *out);

// Q14: the owning wrapper around a by-value NiPointer is chosen for its register allocation (a struct-typed value)
struct OwnedRef {
    NiPointer<TESObjectREFR> ref;
    __forceinline ~OwnedRef() { if (ref.ptr) ref.ptr->DecRefCount(); }
};
static __forceinline NiPointer<TESObjectREFR> LookupRef(uint32_t &handle)
{
    NiPointer<TESObjectREFR> found = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &found);
    return found;
}

struct UpdateFullFunctor {
    bool *pbChanged;
    InventoryUserUIInterface *pInterface;
    InventoryUserUIUtils::ItemChangeComparator *pSorter;
};
extern int InventoryUserUIInterface_lambda_446b67ed_operator_call(const UpdateFullFunctor *self, const BGSInventoryItem *apItem);

// src: PC_PDB_2019 0x140aed280
void InventoryUserUIInterface::UpdateInventory_Full()
{
    InventoryUserUIUtils::ItemChangeComparator sorter;
    sorter.bFlag = false;
    bool bChanged;   // Q14: cleared with memset (the game stores it from a zeroed register)
    memset(&bChanged, 0, sizeof(bChanged));
    StackedEntriesA.Clear(true);
    {
        OwnedRef spRef = { LookupRef(hInventoryRef) };
        if (spRef.ref.ptr) {
            BGSInventoryList *list = spRef.ref.ptr->pInventoryList;
            if (list) {
                UpdateFullFunctor functor = { &bChanged, this, &sorter };
                BSAutoReadLock lock(&list->rwLock);
                ItemIter it = { list->data.begin() };
                BGSInventoryItem *end = list->data.end();
                for (; it.ptr != end; ++it.ptr) {
                    if (InventoryUserUIInterface_lambda_446b67ed_operator_call(&functor, it.ptr) != 1)
                        break;
                }
            }
        }
    }
    bEntriesInvalid = false;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Full
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aed6d0  game/interface/InventoryUserUIInterface.cpp:484
namespace ns_InventoryUserUIUtils_PopulateMenuObj {

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    uint32_t iHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace Scaleform { namespace GFx { class Value; } }

class InventoryUserUIInterfaceEntry {
public:
    uint32_t hInvHandle;
    uint32_t pad04;
    char usStackIndexA[0x18];
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    void* data;
};

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry);
    void PopulateFlashObject(Scaleform::GFx::Value& arMenuObj) const;

    BSFixedStringCS sName;
    char pad[0x18];
};

namespace InventoryUserUIUtils {
    void PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj);
}

// src: PC_PDB_2019 0x140aed6d0
void InventoryUserUIUtils::PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle)) {
        InventoryItemDisplayData displayData(ahInventoryRef, arEntry);
        displayData.PopulateFlashObject(arMenuObj);
    }
}
}   // namespace ns_InventoryUserUIUtils_PopulateMenuObj

// @f4 0x140aef450  game/interface/InventoryUserUIInterface.cpp:516
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_GetIsBetterThanEquipped {
// The lists are built in the thread's scrap heap; the game constructs and destroys the element-count base of those
// arrays with its own out-of-line copies.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSInventoryInterface;

// src: PC_PDB_2019 (BSTTuple)
template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 (BSScrapArray: BSTArray over the scrap-heap allocator)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    bool empty() const { return size == 0; }
};

// The form types this comparison covers.  src: modding community (ENUM_FORM_ID values)
enum
{
    FORM_ID_ARMOR = 0x1d,
    FORM_ID_WEAPON = 0x2b,
};

// src: modding community (WEAPON_TYPE values)
enum WEAPON_TYPE
{
    WEAPON_TYPE_GRENADE = 10,
    WEAPON_TYPE_MINE = 11,
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle)
    struct Handle
    {
        unsigned int id;
    };
}

// src: modding community (BSTSmallArray: N inline items or a heap block, then the count)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    const T* QBuffer() const { return (uiCapacityAndLocal & 0x80000000) ? aLocal : pHeap; }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    unsigned int uiCapacityAndLocal;   // 0x00: the top bit is set while the inline buffer is in use
    union
    {
        T* pHeap;                      // 0x08
        T aLocal[N];                   // 0x08
    };
    unsigned int uiSize;               // 0x10
};

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 0x20 bytes)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle hInvHandle;              // 0x00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 0x08
};

// The keyword list of a form, seen through its IKeywordFormBase part.  src: modding community (vtable slot 1)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: modding community (TESBoundObject vtable slots 74-87)
class TESBoundObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType();
    virtual bool IsAutoCalc();
    virtual void SetAutoCalc(bool abVal);
    virtual void Clone3D(TESObjectREFR* apReplace, NiPointer<NiAVObject>* apClone, bool abDeepClone);
    virtual void UnClone3D(TESObjectREFR* apReplace);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apReplace);
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apInstanceData);
    virtual const TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)
};

// src: modding community (TESObjectWEAP: the weapon type inside its data)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData;

    bool IsThrown() const { return cWeaponType == WEAPON_TYPE_GRENADE || cWeaponType == WEAPON_TYPE_MINE; }

    char cComponents[0x2cf - 0x20];   // 0x20: the form components and the weapon data ahead of the type
    unsigned char cWeaponType;        // 0x2cf
};

// src: modding community (TESObjectARMO: its keyword list)
class TESObjectARMO : public TESBoundObject
{
public:
    char cComponents[0x210 - 0x20];   // 0x20: the form components ahead of the keywords
    BGSKeywordForm keywords;          // 0x210
};


// src: PC_PDB_2019 (BGSInventoryItem and its stacks)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;    // 0x08
        Stack* pNextStack;          // 0x10
        ExtraDataList* pExtra;      // 0x18
        unsigned int uiCount;       // 0x20
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;    // 0x00
    Stack* pStackData;          // 0x08
};

// src: PC_PDB_2019 (BGSInventoryInterface::RequestInventoryItem)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& aruiHandleID) const;
};

// src: PC_PDB_2019 (CombatFormulas::GetWeaponDisplayRateOfFire)
class CombatFormulas
{
public:
    static float GetWeaponDisplayRateOfFire(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData);
};

typedef BSTTuple<const BGSInventoryItem*, unsigned int> ComparisonItem;
typedef BSTTuple<unsigned int, float> TypeInfo;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace PipboyInventoryUtils
{
    bool DoSlotsOverlap(const TESObjectARMO* apArmor, const TESObjectARMO* apOtherArmor);
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<TypeInfo>& arInfo);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<TypeInfo>& arInfo, float afScale);
}

// PowerArmor::GetFrameKeyword
BGSKeyword* PowerArmor_GetArmorKeyword();
namespace
{
    // The equipped items an object is compared with.
    void GetComparisonItems(const TESBoundObject* apObject, BSScrapArray<ComparisonItem>& arItems);
}

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // the inventory interface
extern Actor* pPlayer_2;                   // the player

// The instance data a weapon stack fires with: the stack's own, or the weapon's base data.
__forceinline const TESObjectWEAP::InstanceData* GetWeaponInstanceData(const TESObjectWEAP* apWeapon, const BGSInventoryItem::Stack* apStack)
{
    const TBO_InstanceData* pdata = apStack ? apStack->pExtra->GetInstanceData() : 0;
    if (!pdata)
        pdata = apWeapon->GetBaseInstanceData();
    return reinterpret_cast<const TESObjectWEAP::InstanceData*>(pdata);
}

namespace InventoryUserUIUtils
{
    // src: PC_PDB_2019 0x140aef450
    bool GetIsBetterThanEquipped(const InventoryUserUIInterfaceEntry& arEntry)
    {
        float fdifference = 0.0f;
        const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle.id);
        // Q14: the object is stored through a reference, which keeps its null case apart from the test below.
        TESBoundObject* pobject;
        TESBoundObject*& rpobject = pobject;
        rpobject = pitem ? pitem->pObject : 0;
        if (pobject && (pobject->cFormType == FORM_ID_WEAPON || pobject->cFormType == FORM_ID_ARMOR))
        {
            BSScrapArray<ComparisonItem> comparisonItems;
            GetComparisonItems(pobject, comparisonItems);
            const int eformType = pobject->cFormType;
            switch (eformType)
            {
            case FORM_ID_WEAPON:
            {
                const BGSInventoryItem* pcompareItem = 0;
                unsigned int uicompareStack = 0;
                const bool bthrown = static_cast<TESObjectWEAP*>(pobject)->IsThrown();
                for (BSScrapArray<ComparisonItem>::const_iterator it = comparisonItems.begin(), itEnd = comparisonItems.end(); it != itEnd; ++it)
                {
                    const ComparisonItem equipped(*it);
                    const TESObjectWEAP* pequippedWeapon = static_cast<TESObjectWEAP*>(equipped.first->pObject);
                    if (pequippedWeapon)
                    {
                        if ((bthrown && pequippedWeapon->IsThrown()) || (!bthrown && !pequippedWeapon->IsThrown()))
                        {
                            pcompareItem = equipped.first;
                            uicompareStack = equipped.second;
                        }
                    }
                }

                float fcompareRate = 1.0f;
                BSScrapArray<TypeInfo> itemDamageInfo;
                const BGSInventoryItem::Stack* pstack = pitem->GetStackAt(arEntry.usStackIndexA[0]);
                PipboyInventoryUtils::FillDamageTypeInfo(*pitem, pstack, itemDamageInfo);
                float fitemRate = 1.0f;
                const TESObjectWEAP* pweapon = static_cast<TESObjectWEAP*>(pitem->pObject);
                if (pweapon)
                    fitemRate = CombatFormulas::GetWeaponDisplayRateOfFire(*pweapon, GetWeaponInstanceData(pweapon, pstack));

                BSScrapArray<TypeInfo> compareDamageInfo;
                if (!comparisonItems.empty() && pcompareItem)
                {
                    const BGSInventoryItem::Stack* pcompareStack = pcompareItem->GetStackAt(uicompareStack);
                    PipboyInventoryUtils::FillDamageTypeInfo(*pcompareItem, pcompareStack, compareDamageInfo);
                    const TESObjectWEAP* pcompareWeapon = static_cast<TESObjectWEAP*>(pcompareItem->pObject);
                    if (pcompareWeapon)
                        fcompareRate = CombatFormulas::GetWeaponDisplayRateOfFire(*pcompareWeapon, GetWeaponInstanceData(pcompareWeapon, pcompareStack));
                }

                for (BSScrapArray<TypeInfo>::const_iterator it = itemDamageInfo.begin(), itEnd = itemDamageInfo.end(); it != itEnd; ++it)
                {
                    const unsigned int uitype = it->first;
                    float fdamage = fitemRate * it->second;
                    for (BSScrapArray<TypeInfo>::const_iterator itCompare = compareDamageInfo.begin(), itCompareEnd = compareDamageInfo.end(); itCompare != itCompareEnd; ++itCompare)
                    {
                        const TypeInfo compareDamage(*itCompare);
                        if (compareDamage.first == uitype)
                            fdamage -= compareDamage.second * fcompareRate;
                    }
                    fdifference += fdamage;
                }
                break;
            }
            case FORM_ID_ARMOR:
            {
                TESObjectARMO* parmor = static_cast<TESObjectARMO*>(pobject);
                if (!parmor->keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0))
                {
                    if (PowerArmor::QActorInPowerArmor(*pPlayer_2))
                        break;
                }
                else if (!PowerArmor::QActorInPowerArmor(*pPlayer_2))
                {
                    break;
                }

                BSScrapArray<TypeInfo> itemResistInfo;
                PipboyInventoryUtils::FillResistTypeInfo(*pitem, pitem->GetStackAt(arEntry.usStackIndexA[0]), itemResistInfo, 1.0f);
                BSScrapArray<TypeInfo> compareResistInfo;
                for (BSScrapArray<ComparisonItem>::const_iterator it = comparisonItems.begin(), itEnd = comparisonItems.end(); it != itEnd; ++it)
                {
                    const ComparisonItem equipped(*it);
                    if (PipboyInventoryUtils::DoSlotsOverlap(parmor, static_cast<TESObjectARMO*>(equipped.first->pObject)))
                        PipboyInventoryUtils::FillResistTypeInfo(*equipped.first, equipped.first->GetStackAt(equipped.second), compareResistInfo, 1.0f);
                }

                for (BSScrapArray<TypeInfo>::const_iterator it = itemResistInfo.begin(), itEnd = itemResistInfo.end(); it != itEnd; ++it)
                {
                    const unsigned int uitype = it->first;
                    float fresist = it->second;
                    for (BSScrapArray<TypeInfo>::const_iterator itCompare = compareResistInfo.begin(), itCompareEnd = compareResistInfo.end(); itCompare != itCompareEnd; ++itCompare)
                    {
                        if (itCompare->first == uitype)
                            fresist -= itCompare->second;
                    }
                    fdifference += fresist;
                }
                break;
            }
            }
        }
        return fdifference > 0.0f;
    }
}
}   // namespace ns_InventoryUserUIUtils_GetIsBetterThanEquipped
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aef920  game/interface/InventoryUserUIInterface.cpp:1170
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_GetTotalDamageTypesInfo {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140aef920 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types, the local names DamageValuesPerType and tempVal)


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: its constructor, destructor and const begin() / end())
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (TAllocator::QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    bool empty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(TAllocator::data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(TAllocator::data) + size); }
};

// src: PC_PDB_2019 (class BSScrapArray, struct BSTTuple); src: PDB 1.10.155 (BSScrapArray's constructor, BSTTuple's members)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}

    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ebf0 (RefCountImpl::AddRef); src: PDB 1.10.155 (the base chain; RefCountImpl's own base is not written)
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    template <class TBase, int iStatId>
    class RefCountBaseStatImpl : public TBase
    {
    };

    template <class TObject, int iStatId>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, iStatId>
    {
    };

    // src: PDB 1.10.155 (class Ptr: the counted pointer; the members the function uses)
    template <class TObject>
    class Ptr
    {
    public:
        Ptr(TObject* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator TObject*() const { return pObject; }

    protected:
        TObject* pObject;
    };

    namespace GFx
    {
        class Value;

        // src: PC_PDB_2019 0x142107210 (Movie::Release); src: PDB 1.10.155 (class Movie and its base)
        class Movie : public RefCountBase<Movie, 327>
        {
        public:
            void Release();
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                bool RemoveElements(void*, unsigned int, int);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_UInt = 4,
                VT_Number = 5,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

            bool RemoveElements(unsigned int auiIndex, int aiCount = -1)
            {
                return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount);
            }

            bool ClearElements()
            {
                return RemoveElements(0);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                unsigned long UIValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);


// src: PDB 1.10.155 (enum BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct FillEquippedDamageTypesFunctor;

// The call operator of this function's lambda (src: PDB 1.10.155): the shared map has no name at this address.
BSContainer::ForEachResult InventoryUserUIInterface_lambda_232f0e82_operator_call(const FillEquippedDamageTypesFunctor* apClosure, const BGSInventoryItem& arItem);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PC_PDB_2019 0x140af6110 (the closure's name); src: PDB 1.10.155 (its capture DamageValuesPerType)
struct FillEquippedDamageTypesFunctor
{
    FillEquippedDamageTypesFunctor(BSScrapArray<BSTTuple<unsigned int, float> >& arDamageValuesPerType) : DamageValuesPerType(arDamageValuesPerType) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return InventoryUserUIInterface_lambda_232f0e82_operator_call(this, arItem); }

    BSScrapArray<BSTTuple<unsigned int, float> >& DamageValuesPerType;
};

// src: PC_PDB_2019 0x140af6110 (class TESObjectREFR: only the member the code calls)
class TESObjectREFR
{
public:
    void ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const;
};

namespace InventoryUserUIUtils
{
    void GetTotalDamageTypesInfo(Scaleform::GFx::Value& aInfoArray);
}

// a .data global with no name in the shared map: the reference whose equipped items are walked
extern TESObjectREFR* pPlayer_2;

// src: PC_PDB_2019 0x140aef920
void InventoryUserUIUtils::GetTotalDamageTypesInfo(Scaleform::GFx::Value& aInfoArray)
{
    if (aInfoArray.IsArray())
    {
        BSScrapArray<BSTTuple<unsigned int, float> > DamageValuesPerType;
        pPlayer_2->ForEachEquippedItem(FillEquippedDamageTypesFunctor(DamageValuesPerType));

        aInfoArray.ClearElements();

        Scaleform::Ptr<Scaleform::GFx::Movie> pMovie = aInfoArray.GetMovie();
        Scaleform::GFx::Value tempVal;
        for (BSTTuple<unsigned int, float> damage : DamageValuesPerType)
        {
            Scaleform_GFx_Movie_CreateObject(pMovie, &tempVal, 0, 0, 0);
            tempVal.SetMember("type", static_cast<unsigned long>(damage.First));
            tempVal.SetMember("value", damage.Second);
            aInfoArray.PushBack(tempVal);
        }
    }
}
}   // namespace ns_InventoryUserUIUtils_GetTotalDamageTypesInfo
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aefb70  game/interface/InventoryUserUIInterface.cpp:1221
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_GetTotalResistTypesInfo {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140aefb70 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types, the local names TotalResistanceValues,
// SlotResistanceValues, tempArray and tempVal)


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: its constructor, destructor and const begin() / end())
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (TAllocator::QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data) + size); }
};

// src: PC_PDB_2019 (class BSScrapArray, struct BSTTuple); src: PDB 1.10.155 (BSScrapArray's constructor, BSTTuple's members and its declared copy constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arOther);

    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ebf0 (RefCountImpl::AddRef); src: PDB 1.10.155 (the base chain; RefCountImpl's own base is not written)
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    template <class TBase, int iStatId>
    class RefCountBaseStatImpl : public TBase
    {
    };

    template <class TObject, int iStatId>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, iStatId>
    {
    };

    // src: PDB 1.10.155 (class Ptr: the counted pointer; the members the function uses)
    template <class TObject>
    class Ptr
    {
    public:
        Ptr(TObject* apObject)
        {
            if (apObject)
                apObject->AddRef();
            pObject = apObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator TObject*() const { return pObject; }
        TObject* operator->() const { return pObject; }

    protected:
        TObject* pObject;
    };

    namespace GFx
    {
        class Value;

        // src: PC_PDB_2019 0x142107210 (Movie::Release); src: PDB 1.10.155 (class Movie and its base)
        class Movie : public RefCountBase<Movie, 327>
        {
        public:
            void CreateArray(Value* apValue);
            void Release();
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                bool RemoveElements(void*, unsigned int, int);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_UInt = 4,
                VT_Number = 5,
                VT_Array = 9,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsArray() const { return GetType() == VT_Array; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

            bool RemoveElements(unsigned int auiIndex, int aiCount = -1)
            {
                return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount);
            }

            bool ClearElements()
            {
                return RemoveElements(0);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                unsigned long UIValue;
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);


// src: PDB 1.10.155 (enum BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct FillEquippedResistTypesClosure;

// The call operator of this function's lambda (src: PDB 1.10.155): the shared map has no name at this address.
BSContainer::ForEachResult InventoryUserUIInterface_lambda_18b00a79_operator_call(const FillEquippedResistTypesClosure* apClosure, const BGSInventoryItem& arItem);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The struct's name is our own word: the shared map names no type for this closure.
// src: PDB 1.10.155 (its captures TotalResistanceValues and SlotResistanceValues)
struct FillEquippedResistTypesClosure
{
    FillEquippedResistTypesClosure(BSScrapArray<BSTTuple<unsigned int, float> >& arTotalResistanceValues,
                                   BSScrapArray<BSTTuple<unsigned int, float> > (&arSlotResistanceValues)[9])
        : TotalResistanceValues(arTotalResistanceValues), SlotResistanceValues(arSlotResistanceValues)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return InventoryUserUIInterface_lambda_18b00a79_operator_call(this, arItem); }

    BSScrapArray<BSTTuple<unsigned int, float> >& TotalResistanceValues;
    BSScrapArray<BSTTuple<unsigned int, float> > (&SlotResistanceValues)[9];
};

// src: PDB 1.10.155 (class TESObjectREFR: only the member the code calls)
class TESObjectREFR
{
public:
    // TESObjectREFR::ForEachEquippedItem (src: PDB 1.10.155), this lambda's instance: the shared map has no real name at
    // this address.
    void ForEachEquippedItem(const FillEquippedResistTypesClosure& arFunctor) const;
};

namespace InventoryUserUIUtils
{
    void GetTotalResistTypesInfo(Scaleform::GFx::Value& aTotalInfoArray, Scaleform::GFx::Value& aSlotInfoArray);
}

// a .data global with no name in the shared map: the player reference, whose equipped items are walked (pPlayer, src: PDB 1.10.155)
extern TESObjectREFR* pPlayer_2;

// src: PC_PDB_2019 0x140aefb70
void InventoryUserUIUtils::GetTotalResistTypesInfo(Scaleform::GFx::Value& aTotalInfoArray, Scaleform::GFx::Value& aSlotInfoArray)
{
    if (aTotalInfoArray.IsArray() && aSlotInfoArray.IsArray())
    {
        BSScrapArray<BSTTuple<unsigned int, float> > TotalResistanceValues;
        BSScrapArray<BSTTuple<unsigned int, float> > SlotResistanceValues[9];
        pPlayer_2->ForEachEquippedItem(FillEquippedResistTypesClosure(TotalResistanceValues, SlotResistanceValues));

        aTotalInfoArray.ClearElements();

        Scaleform::Ptr<Scaleform::GFx::Movie> pMovie = aTotalInfoArray.GetMovie();
        Scaleform::GFx::Value tempVal;
        for (const BSTTuple<unsigned int, float>& resist : TotalResistanceValues)
        {
            Scaleform_GFx_Movie_CreateObject(pMovie, &tempVal, 0, 0, 0);
            tempVal.SetMember("type", static_cast<unsigned long>(resist.First));
            tempVal.SetMember("value", resist.Second);
            aTotalInfoArray.PushBack(tempVal);
        }

        aSlotInfoArray.ClearElements();
        Scaleform::GFx::Value tempArray;
        for (unsigned int uiSlot = 0; uiSlot < 9; ++uiSlot)
        {
            pMovie->CreateArray(&tempArray);
            for (const BSTTuple<unsigned int, float>& resist : SlotResistanceValues[uiSlot])
            {
                Scaleform_GFx_Movie_CreateObject(pMovie, &tempVal, 0, 0, 0);
                tempVal.SetMember("type", static_cast<unsigned long>(resist.First));
                tempVal.SetMember("value", resist.Second);
                tempArray.PushBack(tempVal);
            }
            aSlotInfoArray.PushBack(tempArray);
        }
    }
}
}   // namespace ns_InventoryUserUIUtils_GetTotalResistTypesInfo
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af2dd0  game/interface/InventoryUserUIInterface.cpp:1394
namespace ns_nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo;

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {};

class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char weapData[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char weapPad[0x198 - 0x1b];
  InstanceData weaponData; // +0x198: the base form's own instance data
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};


class BGSInventoryItem {
public:
  class Stack : public RefCounted {
  public:
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const throw();
  const Stack *GetStackAt(unsigned int auiIndex) const throw();
};

class CombatFormulas {
public:
  static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
                                      float aCondition) throw();
};

namespace nsInventoryUserUIInterface {
float GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID);
}

// src: PC_PDB_2019 0x140af2dd0
float nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID) {
  TESBoundObject *pObject = arItem.pObject;
  BGSObjectInstance objInst(pObject, arItem.GetInstanceData(aStackID));
  BGSObjectInstanceT<TESObjectWEAP> weapInst(arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(objInst) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  const TESAmmo *pAmmo = arItem.pObject->formType == 0x2c ? reinterpret_cast<TESAmmo *>(objInst.pObject) : 0;
  float fCondition = arItem.GetStackAt(aStackID) ? arItem.GetStackAt(aStackID)->pExtra->GetHealthPerc() : 1.0f;
  if (weapInst.pObject && !pAmmo) {
    if (weapInst.pInstanceData)
      pAmmo = static_cast<TESObjectWEAP::InstanceData *>(weapInst.pInstanceData)->pAmmo;
    else
      pAmmo = static_cast<TESObjectWEAP *>(weapInst.pObject)->weaponData.pAmmo;
  }
  return CombatFormulas::GetWeaponDisplayDamage(weapInst, pAmmo, fCondition);
}
}   // namespace ns_nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper

// @f4 0x140af49d0  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_lambda_670a1832 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_670a1832acc6ac568eab64bde5e07ede> validation lambda.
class lambda_670a1832acc6ac568eab64bde5e07ede;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_aca54ab589a798452c1dc4fdbea8c1f1>;
// InventoryUserUIInterface_lambda_aca54ab5_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult InventoryUserUIInterface_lambda_aca54ab5_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_670a1832acc6ac568eab64bde5e07ede& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return InventoryUserUIInterface_lambda_aca54ab5_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140af49d0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_670a1832acc6ac568eab64bde5e07ede& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_670a1832

// @f4 0x140af4ac0  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_lambda_e104b686 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

class InventoryUserUIUtils
{
public:
    class ItemSorter;
};
class InvInterfaceStateChangeEvent;
// Stands for the anonymous <lambda_e104b686c95ec0310a24d1706b4a9499> validation lambda.
class lambda_e104b686c95ec0310a24d1706b4a9499;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Name is ours: the original is the anonymous <lambda_446b67ed2d85c90a522e68b9d09ebc57>;
// InventoryUserUIInterface_lambda_446b67ed_operator_call is its operator().
struct EntryVisitor;
BSContainer::ForEachResult InventoryUserUIInterface_lambda_446b67ed_operator_call(const EntryVisitor&, BGSInventoryItem&);

struct EntryVisitor
{
    const lambda_e104b686c95ec0310a24d1706b4a9499& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;

    BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        return InventoryUserUIInterface_lambda_446b67ed_operator_call(*this, item);
    }
};

// src: PC_PDB_2019 0x140af4ac0
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_e104b686c95ec0310a24d1706b4a9499& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            EntryVisitor visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            list->Items.ForEach(visitor);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_e104b686

// @f4 0x140af4bc0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_991ba1a3 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

private:
    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }

public:
    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (Allocator::data + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    __forceinline BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle: the id of an inventory entry)
    struct Handle
    {
        ~Handle() throw();

        unsigned int uiID;
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the entry's handle and its stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle invHandle;
    BSTSmallArray<unsigned int, 2> stackIndex;   // 0x08
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface; windows.h renames GetObject to GetObjectA)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // the inventory interface singleton

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent)
struct InvInterfaceStateChangeEvent
{
    unsigned int uiType;    // 1: an entry was removed
    unsigned int uiIndex;   // its index
};

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

// The lambda that drops the entries whose object no longer exists, reporting each removed entry's index to the event
// source (the index counts the entries kept so far).
class lambda_991ba1a3c25ac6997a3602c3df3670ca
{
public:
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry, bool& rbRemove) const
    {
        rbRemove = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(arEntry.invHandle.uiID) == 0;
        if (rbRemove)
        {
            const unsigned int uiIndex = *puiIndex;
            const InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            pEventSource->Notify(kEvent);
        }
        else
            ++*puiIndex;
        return BSContainer::Continue;
    }

    void* pOwner;
    unsigned int* puiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>* pEventSource;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140af4bc0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<InventoryUserUIInterfaceEntry>::ConditionalRemove<lambda_991ba1a3c25ac6997a3602c3df3670ca>(const lambda_991ba1a3c25ac6997a3602c3df3670ca& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_991ba1a3
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af5590  bscore/BSTArray.h:712
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one GetComparisonItems, a file-static function of this unit, passes to this ForEach instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter name; class, base, member, method, parameter and enumerator names, the
// closure's members, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.



// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, begin, end, ForEach, Add and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them; an empty
// array gives null iterators, as the game's own copies of begin and end do (0x140709390, 0x1407093b0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    BSTArrayConstIterator<T> begin() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;

    template <class FirstArgument, class SecondArgument>
    unsigned int Add(FirstArgument aP0, SecondArgument aP1)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructItems<FirstArgument, SecondArgument>(index, 1, aP0, aP1);
        return index;
    }

private:
    template <class FirstArgument, class SecondArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, FirstArgument aP0, SecondArgument aP1)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members, the constructor from the two values)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& aFirst, const SecondType& aSecond) : First(aFirst), Second(aSecond) {}

    FirstType First;
    SecondType Second;
};



// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESBoundObject : public TESObject
{
};

// src: PDB 1.10.155 (member, GetEquippedStackID, IsEquipped and its parameter); a private stand-in until include/ has
// it
class BGSInventoryItem
{
public:
    unsigned int GetEquippedStackID() const;
    bool IsEquipped(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the closure's members, in its order, and its call operator; the closure's name and the call
// operator's parameter name are ours)
struct ComparisonItemFilter
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->cFormType == apObject->cFormType && arItem.IsEquipped(0))
            aComparisonItems.Add(&arItem, arItem.GetEquippedStackID());
        return BSContainer::Continue;
    }

    const TESBoundObject*& apObject;
    BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> >& aComparisonItems;
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member template; the body is the template's. Each inventory item is passed to the functor, and the
// walk stops early when the functor asks it to.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ComparisonItemFilter>(
    const ComparisonItemFilter& functor) const
{
    for (const BGSInventoryItem& item : *this)
    {
        if (functor(item) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af6110  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_232f0e82 {

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCur) : pCur(apCur) {}
        const_iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pCur != arRHS.pCur; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }
        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

template <class T>
class BSScrapArray;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


class BGSInventoryItem
{
public:
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t auiStackID) const;

    TESForm* pObject;
    Stack* pStackData;
};

bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* apItem, uint32_t auiIndex);

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
                            BSScrapArray<BSTTuple<uint32_t, float> >& arDamageTypes);
}

struct BGSInventoryList
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> aData;
    uint64_t unk70;
    BSReadWriteLock kLock;
};

struct FillEquippedDamageTypesFunctor
{
    void operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->cFormType == 0x2b)
        {
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *pDamageTypes);
        }
    }

    BSScrapArray<BSTTuple<uint32_t, float> >* pDamageTypes;
};

class TESObjectREFR
{
public:
    void ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140af6110
void TESObjectREFR::ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kReadLock(pList->kLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
        BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
        for (; it != itEnd; ++it)
        {
            if (BGSInventoryItem_IsEquipped_uint(&(*it), 0))
            {
                arFunctor(*it);
            }
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_232f0e82

// @f4 0x140af61d0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_446b67ed {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_7438e4e3(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_7438e4e3(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_446b67ed

// @f4 0x140af6260  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0c8daead {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_5ea149dd(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_5ea149dd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0c8daead

// @f4 0x140af62f0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_aca54ab5 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8a561355(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_8a561355(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_aca54ab5

// @f4 0x140af6460  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_35531029 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESObject
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? aLocal : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;
    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);

    // An item stack is valid when the item has an object and stacks, and that stack passes the check.
    inline bool IsValidItemStack(const BGSInventoryItem& arItem, uint32_t auiStackIndex)
    {
        return arItem.pObject && arItem.spStackData.pObject && IsValidItem(arItem, arItem.GetStackAt(auiStackIndex));
    }
}


struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

struct InventoryStackGrouper
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    void* pUnusedCapture;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            const BGSInventoryItem* pItem = &rItem;
            if (InventoryUserUIUtils::IsValidItemStack(*pItem, rStackIndex))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140af6460 (a lambda of the same shape as the stack grouper at 0x140a98890)
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<InventoryStackGrouper>(
    const InventoryStackGrouper& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_35531029
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
