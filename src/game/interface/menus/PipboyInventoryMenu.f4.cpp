// Functions of game/interface/menus/PipboyInventoryMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include "shared/MemberValue.h"
#include "shared/PipboyPrimitiveValue.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTEventSink.h"
#include "shared/PipboyValue.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSInventoryItem.h"
#include "types/ExtraDataList.h"
#include "enums/MiscStatManager.h"

// @f4 0x140b8d5c0  game/interface/menus/PipboyInventoryMenu.cpp:264
namespace ns_PipboyInventoryMenu_UpdateData {
// PipboyInventoryMenu virtual slot 2: rebuilds the inventory Scaleform data from the Pipboy data
// store (item lists, sort mode, selection), each item as an object with its sub-entries.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot
{
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t  old;
};

struct Value;

struct BSFixedStringCS
{
    const char* pData;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const BSFixedStringCS& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.pData, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.pData, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const BSFixedStringCS& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

uint32_t ReadValue28(const ObjectWithValue28* object);

const char* BSFixedStringCS_QString(const BSFixedStringCS* text);

struct TextBase_BSFixedStringCS_dtor : BSFixedStringCS
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const BSFixedStringCS& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};

struct ObjectInterface
{
    void* vtable;
    void* movieRoot;             // 08
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* objInterface, void* data, const char* name, Value* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* objInterface, void* data, const Value* val);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(ObjectInterface* objInterface, void* data, uint32_t index, int32_t count);
bool Scaleform_GFx_Value_ObjectInterface_SetArraySize(ObjectInterface* objInterface, void* data, uint32_t size);
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
void Scaleform_RefCountImpl_AddRef(void* movie);
void Scaleform_GFx_Movie_Release(void* movie);

struct Value
{
    ObjectInterface* pObjectInterface;
    uint32_t         type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    Value(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool GetMember(const char* name, Value* val)
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
    bool ClearElements()
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, value.pData, 0, -1);
    }
    bool SetArraySize(uint32_t size)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetArraySize(pObjectInterface, value.pData, size);
    }
};

struct MoviePtr
{
    void* movie;

    MoviePtr(void* m) { if (m) Scaleform_RefCountImpl_AddRef(m); movie = m; }
    ~MoviePtr() { if (movie) Scaleform_GFx_Movie_Release(movie); }
};

struct PipboyObjectIterator
{
    PipboyObject** ptr;

    PipboyObjectIterator(PipboyObject** p) : ptr(p) {}
    bool operator!=(const PipboyObjectIterator& other) const { return ptr != other.ptr; }
    PipboyObjectIterator& operator++() { ++ptr; return *this; }
    PipboyObject* operator*() const { return *ptr; }
};

struct PipboyObjectList
{
    PipboyObject** data;
    uint32_t       capacity;
    uint32_t       pad0c;
    uint32_t       size;

    PipboyObjectIterator begin() { return PipboyObjectIterator(size == 0 ? 0 : data); }
    PipboyObjectIterator end() { return PipboyObjectIterator(size == 0 ? 0 : data + size); }
};

struct PipboyDataManager
{
    uint8_t          pad000[0x440];
    PipboyObject*    inventory;  // 440
    uint8_t          pad448[0x60];
    PipboyObjectList itemLists;  // 4a8
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

struct InventoryContext
{
    MoviePtr* movie;
    Value* lists;
    uint32_t* count;
    Value* root;
};

int PipboyInventoryMenu_lambda_c6399665_operator_call(InventoryContext* ctx, PipboyObject* list);

struct PipboyInventoryMenu
{
    void*     vtable;
    Value* menuObj;           // 08

    void UpdateData();
};

extern BSFixedStringCS PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformUnderwearKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformHolotapeKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformInvComponentKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformTextKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformCountKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformSortModeSC;
extern BSFixedStringCS PipboyInventoryData_UnderwearTypeKeySC;
extern BSFixedStringCS PipboyInventoryData_HolotapeKeySC;
extern BSFixedStringCS PipboyInventoryData_InventoryComponentsKeySC;
extern BSFixedStringCS PipboyInventoryData_TextKeySC;
extern BSFixedStringCS PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedStringCS PipboyInventoryData_ComponentFormIDKeySC;
extern BSFixedStringCS PipboyInventoryData_CountKeySC;
extern BSFixedStringCS PipboyInventoryData_ComponentOwnersKeySC;
extern BSFixedStringCS PipboyInventoryData_SortModeKeySC;

template <class T>
static inline void SetMemberFrom(Value* target, const BSFixedStringCS& name, PipboyObject* source, const BSFixedStringCS& key)
{
    target->SetMember(BSFixedStringCS_QString(&name), Value(FindMember<T>(source, key)->value));
}

void PipboyInventoryMenu::UpdateData()
{
    ContextSlot context(0x42);
    {
    Value inventoryRootObject;
    menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC), &inventoryRootObject);
    Value scaleformFavItemsArray;
    menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC), &scaleformFavItemsArray);
    MoviePtr spMovie(inventoryRootObject.pObjectInterface->movieRoot);
    inventoryRootObject.ClearElements();
    scaleformFavItemsArray.ClearElements();
    scaleformFavItemsArray.SetArraySize(12);
    uint32_t itemIndex = 0;
    {
        InventoryContext ctx = { &spMovie, &scaleformFavItemsArray, &itemIndex, &inventoryRootObject };
        PipboyObjectList& itemLists = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->itemLists;
        PipboyObjectIterator it = itemLists.begin();
        PipboyObjectIterator last = itemLists.end();
        for (; it != last; ++it) {
            if (PipboyInventoryMenu_lambda_c6399665_operator_call(&ctx, *it) != 1)
                break;
        }
    }
    PipboyObject* inventory = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->inventory;
    SetMemberFrom<uint32_t>(menuObj, PipboyInventoryMenu_ScaleformUnderwearKeySC, inventory, PipboyInventoryData_UnderwearTypeKeySC);
    SetMemberFrom<bool>(menuObj, PipboyInventoryMenu_ScaleformHolotapeKeySC, inventory, PipboyInventoryData_HolotapeKeySC);
    ObjectWithValue28* items = (ObjectWithValue28*)inventory->Find(PipboyInventoryData_InventoryComponentsKeySC);
    if (items) {
        Value scaleformComponentArray;
        menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformInvComponentKeySC), &scaleformComponentArray);
        scaleformComponentArray.ClearElements();
        for (uint32_t i = 0; i < ReadValue28(items); ++i) {
            PipboyObject* item = items->items[i];
            Value flashEntry;
            Scaleform_GFx_Movie_CreateObject(spMovie.movie, &flashEntry, 0, 0, 0);
            {
                TextCopy_BSFixedStringCS_ctor_2 name = FindMember<TextCopy_BSFixedStringCS_ctor_2>(item, PipboyInventoryData_TextKeySC)->value;
                flashEntry.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformTextKeySC), Value(TextRef_BSFixedStringCS_ctor_3(name).c_str()));
            }
            SetMemberFrom<bool>(&flashEntry, PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, item, PipboyInventoryData_TaggedForSearchKeySC);
            SetMemberFrom<uint32_t>(&flashEntry, PipboyInventoryMenu_ScaleformComponentFormIDKeySC, item, PipboyInventoryData_ComponentFormIDKeySC);
            SetMemberFrom<uint32_t>(&flashEntry, PipboyInventoryMenu_ScaleformCountKeySC, item, PipboyInventoryData_CountKeySC);
            Value ownersFlashArray;
            Value ownerFlashEntry;
            Scaleform_GFx_Movie_CreateArray(spMovie.movie, &ownersFlashArray);
            ObjectWithValue28* subs = (ObjectWithValue28*)item->Find(PipboyInventoryData_ComponentOwnersKeySC);
            for (uint32_t j = 0; j < ReadValue28(subs); ++j) {
                PipboyObject* subItem = subs->items[j];
                Scaleform_GFx_Movie_CreateObject(spMovie.movie, &ownerFlashEntry, 0, 0, 0);
                {
                    TextCopy_BSFixedStringCS_ctor_2 name = FindMember<TextCopy_BSFixedStringCS_ctor_2>(subItem, PipboyInventoryData_TextKeySC)->value;
                    ownerFlashEntry.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformTextKeySC), Value(TextRef_BSFixedStringCS_ctor_3(name).c_str()));
                }
                ownersFlashArray.PushBack(ownerFlashEntry);
            }
            flashEntry.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC), ownersFlashArray);
            scaleformComponentArray.PushBack(flashEntry);
        }
    }
    SetMemberFrom<int32_t>(menuObj, PipboyInventoryMenu_ScaleformSortModeSC, inventory, PipboyInventoryData_SortModeKeySC);
    }
    context.Restore();
}
}   // namespace ns_PipboyInventoryMenu_UpdateData

// @f4 0x140b8e200  game/interface/menus/PipboyInventoryMenu.cpp:130
namespace ns_PipboyInventoryMenu_UpdateSelectionData {
// src: PC_PDB_2019 0x140b8e200 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)



// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data) + size); }
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void*, const char*, const Value&, bool);
                bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
                void ObjectRelease(Value*, void*);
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
                VT_Number = 5,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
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
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class PipboyValue and PipboyPrimitiveValue<T>: the value node and its typed payload)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();

    T Value;
};

// src: PC_PDB_2019 0x1409fc280 (class PipboyObject and its member template GetPrimitiveMember<float>, the only member the code calls)
class PipboyObject
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arKey) const;
};

// src: PDB 1.10.155 (class PipboyInventoryData: the sorted item list and its inline lookup by index QItemDataEntryByIndex, which has no out-of-line copy in the game; the other members are gaps named by offset)
class PipboyInventoryData
{
public:
    const PipboyObject* QItemDataEntryByIndex(unsigned int auiIndex) const
    {
        unsigned int uiPosition = 0;
        for (BSTArrayConstIterator<PipboyObject*> it = SortedItems.begin(); it != SortedItems.end(); ++it)
        {
            if (uiPosition == auiIndex)
                return *it;
            ++uiPosition;
        }
        return 0;
    }

    unsigned char unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;
    unsigned char unknown168[0x30];
};

// src: PDB 1.10.155 (class PipboyDataManager: the inventory data group; the other members are gaps named by offset)
class PipboyDataManager
{
public:
    unsigned char unknown000[0x358];
    PipboyInventoryData InventoryData;
    unsigned char unknown4f0[0x858];
};

struct PipboyValueChangedEvent;


// src: PDB 1.10.155 (class PipboySubMenu: the menu's data and movie objects; its virtual functions are not written)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent>
{
public:
    Scaleform::GFx::Value& rDataObj;
    Scaleform::GFx::Value& rMenuObj;
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage);

private:
    void PopulateItemcard(const PipboyObject* apItem, Scaleform::GFx::Value& arItemInfoObj);
    void PopulatePaperdollInfo(const PipboyObject* apItem, Scaleform::GFx::Value& arPaperDollInfoObj);
};

// .data globals of the game with no name in the shared map.
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;   // the Pip-Boy data manager
extern unsigned int CurrFilterIndex;         // the index into the selection array below
extern int StoredSelections[];                // the remembered selection per index
extern BSFixedString PipboyInventoryData_HPGainKeySC;        // the key of the item's float value read here
extern BSFixedStringCS PipboyInventoryMenu_ScaleformHPGainKeySC;      // the name of the member set on the data object

// src: PC_PDB_2019 0x140b8e200
void PipboyInventoryMenu::UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage)
{
    const PipboyObject* pSelected = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->InventoryData.QItemDataEntryByIndex(aSelectedIndex);

    StoredSelections[CurrFilterIndex] = aSelectedIndex;

    PopulateItemcard(pSelected, arItemInfoObj);
    PopulatePaperdollInfo(pSelected, arPaperDollInfoObj);

    if (pSelected)
    {
        const PipboyPrimitiveValue<float>* pValue = pSelected->GetPrimitiveMember<float>(PipboyInventoryData_HPGainKeySC);
        if (pValue)
            rDataObj.SetMember(PipboyInventoryMenu_ScaleformHPGainKeySC.QString(), pValue->Value);
        else
            rDataObj.SetMember(PipboyInventoryMenu_ScaleformHPGainKeySC.QString(), 0.0);
    }

    arInventoryPage.Invoke("onListSelectionChangeCallback");
}
}   // namespace ns_PipboyInventoryMenu_UpdateSelectionData

// @f4 0x140b8e4b0  game/interface/menus/PipboyInventoryMenu.cpp:539
namespace ns_PipboyInventoryMenu_ExamineCurrentItem {

class PipboyObject;

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyArray : public PipboyValue {
    const PipboyValue* const* values;

public:
    const PipboyValue* operator[](unsigned index) const { return values[index]; }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const;
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    class const_iterator {
        const T* position;

    public:
        const_iterator() : position(nullptr) {}
        explicit const_iterator(const T* position) : position(position) {}
        bool operator!=(const const_iterator& rhs) const { return position != rhs.position; }
        const T& operator*() const { return *position; }
        void operator++() { ++position; }
    };

    const_iterator begin() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data));
    }
    const_iterator end() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data) + size);
    }
};

class PipboyInventoryData {
    unsigned char groupState[0x150];
    BSTArray<const PipboyObject*> items;

public:
    const PipboyObject* GetItemAt(int index) const
    {
        int current = 0;
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (current == index)
                return *it;
            ++current;
        }
        return nullptr;
    }
};

class PipboyDataManager {
    unsigned char dataGroups[0x358];

public:
    PipboyInventoryData inventoryData;
};

extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" unsigned CurrFilterIndex;
extern "C" const int StoredSelections[];
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {};
extern "C" PlayerCharacter* pPlayer_2;

namespace InventoryInterface {
class Handle {
    unsigned handle;

public:
    explicit Handle(const unsigned& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_uint(InventoryInterface::Handle* handle, const unsigned& id);
inline InventoryInterface::Handle::Handle(const unsigned& id)
{
    InventoryInterface_Handle_ctor_uint(this, id);
}

class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned& handle);
};

class ExamineMenu {
public:
    static void ShowInspectMenu(ObjectRefHandle owner, const InventoryInterface::Handle& handle, unsigned stackIndex,
        bool crafting, bool transfer, bool fromPipboy);
};

class PipboyInventoryMenu {
public:
    bool ExamineCurrentItem(int itemIndex);
};

// src: PC_PDB_2019 0x140b8e4b0
bool PipboyInventoryMenu::ExamineCurrentItem(int itemIndex)
{
    if (itemIndex == -1)
        itemIndex = StoredSelections[CurrFilterIndex];
    if (itemIndex >= 0) {
        const PipboyObject* item = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->inventoryData.GetItemAt(itemIndex);
        const unsigned handle = item->GetPrimitiveMember<unsigned>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        const unsigned stackIndex = static_cast<const PipboyPrimitiveValue<unsigned>*>((*stacks)[0])->value;
        if (BGSInventoryInterface::IsValidHandle(handle)) {
            InventoryInterface::Handle inventoryHandle(handle);
            ExamineMenu::ShowInspectMenu(pPlayer_2->GetHandle(), inventoryHandle, stackIndex, false, false, true);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_PipboyInventoryMenu_ExamineCurrentItem

// @f4 0x140b8e890  game/interface/menus/PipboyInventoryMenu.cpp:564
namespace ns_PipboyInventoryMenu_UpdatePageFilter {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform


// The name of the filter member.  src: reasoned
extern BSFixedStringCS PipboyInventoryMenu_ScaleformInvFilterNameSC;
// The inventory page shown.  src: reasoned
extern uint32_t CurrFilterIndex;
// The item filter of each inventory page.  src: reasoned
extern const int32_t TabFiltersC[];

// The Pipboy inventory page.  src: RTTI
class PipboyInventoryMenu {
public:
    // PipboyInventoryMenu::UpdatePageFilter  // src: modding community (Buffout 4 PDB)
    void UpdatePageFilter();

    uint8_t pad000[0x8];  // src: reasoned (the data object pointer is at +0x8)
    Scaleform::GFx::Value* dataObj;
};

// Gives the movie the item filter of the page shown.
void PipboyInventoryMenu::UpdatePageFilter()
{
    Scaleform::GFx::Value filter(TabFiltersC[CurrFilterIndex]);
    dataObj->SetMember(PipboyInventoryMenu_ScaleformInvFilterNameSC.QString(), filter);
}
}   // namespace ns_PipboyInventoryMenu_UpdatePageFilter

// @f4 0x140b8e9e0  game/interface/menus/PipboyInventoryMenu.cpp:570
namespace ns_PipboyInventoryMenu_UpdateStoredSelections {
// Refills the Pip-Boy inventory's stored-selection array with the saved index of every tab.

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420c74f0
                bool RemoveElements(void* data, uint32_t index, int32_t count);
                // src: PC_PDB_2019 0x1420ce690
                bool SetArraySize(void* data, uint32_t size);
                // src: PC_PDB_2019 0x1420cfb60
                bool SetElement(void* data, uint32_t index, const Value& value);
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kInt = 3,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            Value(int32_t number) : objectInterface(0), type(kInt) { value.int32 = number; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }
            bool RemoveElements(uint32_t index, int32_t count = -1)
            {
                return objectInterface->RemoveElements(value.data, index, count);
            }
            bool SetArraySize(uint32_t size) { return objectInterface->SetArraySize(value.data, size); }
            bool SetElement(uint32_t index, const Value& element)
            {
                return objectInterface->SetElement(value.data, index, element);
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                int32_t int32;
                uint32_t uint32;
                bool boolean;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}


// The name of the stored-selection array member.
extern BSFixedStringCS PipboyInventoryMenu_ScaleformInvSelectedItemSC;
// The saved list position of each inventory tab.
extern int32_t StoredSelections[7];

// src: PC_PDB_2019
class PipboyInventoryMenu {
public:
    void UpdateStoredSelections();

    uint64_t unk00;
    Scaleform::GFx::Value* dataObj;
};

// src: PC_PDB_2019 0x140b8e9e0
void PipboyInventoryMenu::UpdateStoredSelections()
{
    Scaleform::GFx::Value scaleformInvSelectionsArray;
    dataObj->GetMember(PipboyInventoryMenu_ScaleformInvSelectedItemSC.QString(), &scaleformInvSelectionsArray);
    scaleformInvSelectionsArray.RemoveElements(0);
    scaleformInvSelectionsArray.SetArraySize(7);
    for (uint32_t i = 0; i < 7; ++i) {
        scaleformInvSelectionsArray.SetElement(i, Scaleform::GFx::Value(StoredSelections[i]));
    }
}
}   // namespace ns_PipboyInventoryMenu_UpdateStoredSelections

// @f4 0x140b8eb40  game/interface/menus/PipboyInventoryMenu.cpp:513
namespace ns_PipboyInventoryMenu_ToggleNextValidSort {
// src: PC_PDB_2019 0x140b8eb40

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    unsigned int GetIndexFromObjectID(unsigned int auiID) const;
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" unsigned int StoredSelections[];   // StoredSelections
extern "C" unsigned int CurrFilterIndex;     // CurrFilterIndex
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;    // sort-field member name
extern "C" BSFixedStringCS PipboyInventoryMenu_ScaleformSortModeSC;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void SortItems(unsigned int auiFilter);
    void ToggleNextValidSort(Scaleform::GFx::Value aInvPage);
};

void PipboyInventoryMenu::ToggleNextValidSort(Scaleform::GFx::Value aInvPage)
{
    unsigned int uiSelection = StoredSelections[CurrFilterIndex];
    PipboyValue* pSelected = 0;
    unsigned int uiIndex = 0;
    const PipboyArrayElements<PipboyValue*>& kItems = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->InventoryItems;
    for (PipboyArrayElements<PipboyValue*>::iterator kIter = kItems.begin(); kIter != kItems.end(); ++uiIndex, ++kIter) {
        if (uiIndex == uiSelection) {
            pSelected = *kIter;
            break;
        }
    }
    unsigned int uiSelectedID;
    if (pSelected)
        uiSelectedID = pSelected->GetId();
    else
        uiSelectedID = 0xFFFFFFFF;

    SortItems(CurrFilterIndex);

    const PipboyObject* pInventory = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    {
        Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->Value);
        pMenuObj->SetMember(PipboyInventoryMenu_ScaleformSortModeSC.QString(), kSort);
    }

    unsigned int uiNewIndex = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->InventoryData.GetIndexFromObjectID(uiSelectedID);
    Scaleform::GFx::Value newSelectionVal(uiNewIndex != 0xFFFFFFFF ? static_cast<int>(uiNewIndex) : -1);
    aInvPage.Invoke("onSortComplete", &newSelectionVal, 1);
}
}   // namespace ns_PipboyInventoryMenu_ToggleNextValidSort

// @f4 0x140b8eda0  game/interface/menus/PipboyInventoryMenu.cpp:530
namespace ns_PipboyInventoryMenu_SetItemSortingForTab {
// src: PC_PDB_2019 0x140b8eda0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    enum SORT_ON_FIELD {};
    void SortItems(SORT_ON_FIELD aeField);
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern "C" PipboyInventoryData::SORT_ON_FIELD StoredSortMethods[];   // StoredSortMethods
extern "C" unsigned int CurrFilterIndex;     // CurrFilterIndex
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;    // sort-field member name
extern "C" BSFixedStringCS PipboyInventoryMenu_ScaleformSortModeSC;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void SetItemSortingForTab();
};

void PipboyInventoryMenu::SetItemSortingForTab()
{
    BSTSingletonSDMBase_pinstanceS_PipboyDataManager->InventoryData.SortItems(StoredSortMethods[CurrFilterIndex]);

    const PipboyObject* pInventory = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->Value);
    pMenuObj->SetMember(PipboyInventoryMenu_ScaleformSortModeSC.QString(), kSort);
}
}   // namespace ns_PipboyInventoryMenu_SetItemSortingForTab

// @f4 0x140b8f220  game/interface/menus/PipboyInventoryMenu.cpp:724
namespace ns_PipboyInventoryMenu_UseItem {
class TESFileArray;
class TESForm {
public:
    enum FormType : uint8_t { kBook = 0x1e, kNote = 0x32 };
    virtual ~TESForm();

    TESFileArray* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();

    private:
        bool suppressChangeMessages;
        bool suppressEquipMessages;
    };
};

namespace InventoryInterface {
class Handle {
public:
    explicit Handle(const unsigned int& id);
    ~Handle();

private:
    unsigned int id;
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_uint(InventoryInterface::Handle*, const unsigned int&);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { InventoryInterface_Handle_ctor_uint(this, id); }

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor*, const InventoryInterface::Handle&, unsigned int, const BGSEquipSlot*, bool, bool);
};
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned int&);
    TESBoundObject* GetObjectA(const unsigned int&) const;
};

namespace MiscStatManager {
void SendStatUpdateEvent(const BSFixedString& stat);
}

extern "C" bool MiscStatManager_SetStat(unsigned int category, const BSFixedString& stat, const char* label, int delta, bool track);
extern Actor* pPlayer_2;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern BGSListForm* FutureRetroHolotapes_DO_pForm;
extern const BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;

class PipboyInventoryMenu {
public:
    static void UseItem(unsigned int handleID, unsigned int stackIndex, bool& used, bool& openedBook);

private:
    static void PlayHolotape(TESBoundObject* object);
    static bool ReadItem(TESBoundObject* object, unsigned int handleID, unsigned int stackIndex, bool& openedBook);
};

// src: PC_PDB_2019 0x140b8f220
void PipboyInventoryMenu::UseItem(unsigned int handleID, unsigned int uistackID, bool& bsuccess, bool& bupdate) {
    if (!BGSInventoryInterface::IsValidHandle(handleID))
        return;

    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    {
        const InventoryInterface::Handle handle(handleID);
        bsuccess = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->ToggleEquipItem(pPlayer_2, handle, uistackID, nullptr, true, false);
    }
    if (bsuccess) {
        TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(handleID);
        if (object) {
            const TESForm::FormType formType = object->formType;
            if (formType == TESForm::kNote) {
                PlayHolotape(object);
                if (FutureRetroHolotapes_DO_pForm && FutureRetroHolotapes_DO_pForm->GetItemIndex(object) >= 0) {
                    MiscStatManager_SetStat(::MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strPlayedFutureRetroHolotape, TESTrackedEvents_strPlayedFutureRetroHolotape.QString(), 1, true);
                    MiscStatManager::SendStatUpdateEvent(TESTrackedEvents_strPlayedFutureRetroHolotape);
                }
            } else if (formType == TESForm::kBook) {
                bsuccess = ReadItem(object, handleID, uistackID, bupdate);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_UseItem

// @f4 0x140b90690  game/interface/menus/PipboyInventoryMenu.cpp:242
namespace ns_PipboyInventoryMenu_PopulatePaperdollInfo {

class ObjectInterface;

// A script value with a type tag; managed values hold a reference through the interface.
class Value {
public:
    Value(bool value) : objectInterface(nullptr), type(2) { data.boolValue = value; }
    ~Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolValue;
    } data;
};

class ObjectInterface {
public:
    void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* data, uint32_t index, int count);
    void Scaleform_GFx_Value_ObjectInterface_PushBack(void* data, const Value& value);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.pointer);
    }
}

struct Unknown_Entry {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

struct ObjectWithValue28 {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown_Entry** unk18;
    uint32_t unk20;
    uint32_t unk28;
};
unsigned int ReadValue28(const ObjectWithValue28* object);

struct Unknown_State {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

class Unknown_Owner;
class Unknown_Key;
class Unknown;
extern Unknown_Key PipboyInventoryData_PaperdollKeySC;
extern Unknown_Key PipboyInventoryData_IsPowerArmorItemKeySC;
extern Unknown* pPlayer_2;
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(Unknown_Owner* owner, Unknown_Key* key);
Unknown_State* PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu(Unknown_Owner* owner, Unknown_Key* key);
bool PowerArmor_QActorInPowerArmor(Unknown* object);

class PipboyInventoryMenu {
public:
    void PipboyInventoryMenu_PopulatePaperdollInfo(Unknown_Owner* owner, Value* list);
};

// Refills the list with one flag per entry of the owner's collection.
void PipboyInventoryMenu::PipboyInventoryMenu_PopulatePaperdollInfo(Unknown_Owner* pitemDataEntry, Value* arPaperDollInfoObj)
{
    arPaperDollInfoObj->objectInterface->Scaleform_GFx_Value_ObjectInterface_RemoveElements(arPaperDollInfoObj->data.pointer, 0, -1);
    if (pitemDataEntry) {
        ObjectWithValue28* entries = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(pitemDataEntry, &PipboyInventoryData_PaperdollKeySC);
        Unknown_State* state = PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu(pitemDataEntry, &PipboyInventoryData_IsPowerArmorItemKeySC);
        bool inverted = state->unk18;
        bool blocked = (!inverted && PowerArmor_QActorInPowerArmor(pPlayer_2)) || (inverted && !PowerArmor_QActorInPowerArmor(pPlayer_2));
        if (entries) {
            for (uint32_t i = 0; i < ReadValue28(entries); ++i) {
                Value value(entries->unk18[i]->unk18 && !blocked);
                arPaperDollInfoObj->objectInterface->Scaleform_GFx_Value_ObjectInterface_PushBack(arPaperDollInfoObj->data.pointer, value);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_PopulatePaperdollInfo

// @f4 0x140b90970  game/interface/menus/PipboyInventoryMenu.cpp:799
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PipboyInventoryMenu_ReadItem {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESObjectBOOK;


class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern const ExtraDataList* BGSInventoryItem_GetExtraDataAt(const BGSInventoryItem* self, unsigned int auiIndex);

template <class T, int N, class Pol>
class BSStringT {
public:
    char* pString;
    uint16_t usLen;
    uint16_t usMaxLen;
    BSStringT() : pString(0), usLen(0), usMaxLen(0) {}
    ~BSStringT() {
        char* pBuffer = pString;
        if (pBuffer)
            MemoryManager::Instance().Deallocate(pBuffer, false);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TESDescription {
public:
    unsigned __int64 descriptionData[2];
    void GetDescription(BSString& arOutString, const TESForm* apForm) const;
};

class Inventory3DManager {
public:
    float GetModelScale() const;
    NiMatrix3 GetModelRotation() const;
    NiPoint3 GetModelTranslate() const;
};

class PipboyManager {
public:
    unsigned __int64 managerData[8];
    Inventory3DManager Inventory3D;
};
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

class BookMenu {
public:
    static void OpenBookMenu(const BSString& astrBookText, const ExtraDataList* apExtraDataList, TESObjectREFR* apBookREFR,
                             TESObjectBOOK* apBookObject, NiPoint3 aLocation, const NiMatrix3& aRotation, float afScale,
                             bool abInWorld);
};

struct ObjectRefHandle {
    unsigned int id;
    ObjectRefHandle() {}
};

class TESBoundObject {
public:
    unsigned __int64 formData[0x1d];
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned int capacity : 31;
    unsigned int bLocal : 1;
    void* pHeap;
    unsigned __int64 localBuffer;
    BSTSmallArrayHeapAllocatorCore() { capacity = 0; bLocal = 1; }
    void Deallocate();
};

struct StackArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~StackArray() {
        if (bLocal || pHeap) {
            Deallocate();
            size = 0;
        }
    }
};

struct RemoveItemData {
    StackArray stackData;
    TESBoundObject* pItem;
    unsigned int uiCount;
    int eReason;
    __m128i vTarget;
    unsigned __int64 dropLoc;
    explicit RemoveItemData(TESBoundObject* apItem)
        : pItem(apItem), uiCount(1), eReason(0), vTarget(_mm_setzero_si128()), dropLoc(0) {}
};

class PlayerCharacter {
public:
    struct ScopedInventoryChangeMessageContext {
        bool bFlagA;
        bool bFlagB;
        ScopedInventoryChangeMessageContext(bool abA, bool abB);
        ~ScopedInventoryChangeMessageContext();
    };
};

class TESObjectREFR {
public:
    virtual void ObjectMethod0();
    virtual void ObjectMethod1();
    virtual void ObjectMethod2();
    virtual void ObjectMethod3();
    virtual void ObjectMethod4();
    virtual void ObjectMethod5();
    virtual void ObjectMethod6();
    virtual void ObjectMethod7();
    virtual void ObjectMethod8();
    virtual void ObjectMethod9();
    virtual void ObjectMethod10();
    virtual void ObjectMethod11();
    virtual void ObjectMethod12();
    virtual void ObjectMethod13();
    virtual void ObjectMethod14();
    virtual void ObjectMethod15();
    virtual void ObjectMethod16();
    virtual void ObjectMethod17();
    virtual void ObjectMethod18();
    virtual void ObjectMethod19();
    virtual void ObjectMethod20();
    virtual void ObjectMethod21();
    virtual void ObjectMethod22();
    virtual void ObjectMethod23();
    virtual void ObjectMethod24();
    virtual void ObjectMethod25();
    virtual void ObjectMethod26();
    virtual void ObjectMethod27();
    virtual void ObjectMethod28();
    virtual void ObjectMethod29();
    virtual void ObjectMethod30();
    virtual void ObjectMethod31();
    virtual void ObjectMethod32();
    virtual void ObjectMethod33();
    virtual void ObjectMethod34();
    virtual void ObjectMethod35();
    virtual void ObjectMethod36();
    virtual void ObjectMethod37();
    virtual void ObjectMethod38();
    virtual void ObjectMethod39();
    virtual void ObjectMethod40();
    virtual void ObjectMethod41();
    virtual void ObjectMethod42();
    virtual void ObjectMethod43();
    virtual void ObjectMethod44();
    virtual void ObjectMethod45();
    virtual void ObjectMethod46();
    virtual void ObjectMethod47();
    virtual void ObjectMethod48();
    virtual void ObjectMethod49();
    virtual void ObjectMethod50();
    virtual void ObjectMethod51();
    virtual void ObjectMethod52();
    virtual void ObjectMethod53();
    virtual void ObjectMethod54();
    virtual void ObjectMethod55();
    virtual void ObjectMethod56();
    virtual void ObjectMethod57();
    virtual void ObjectMethod58();
    virtual void ObjectMethod59();
    virtual void ObjectMethod60();
    virtual void ObjectMethod61();
    virtual void ObjectMethod62();
    virtual void ObjectMethod63();
    virtual void ObjectMethod64();
    virtual void ObjectMethod65();
    virtual void ObjectMethod66();
    virtual void ObjectMethod67();
    virtual void ObjectMethod68();
    virtual void ObjectMethod69();
    virtual void ObjectMethod70();
    virtual void ObjectMethod71();
    virtual void ObjectMethod72();
    virtual void ObjectMethod73();
    virtual void ObjectMethod74();
    virtual void ObjectMethod75();
    virtual void ObjectMethod76();
    virtual void ObjectMethod77();
    virtual void ObjectMethod78();
    virtual void ObjectMethod79();
    virtual void ObjectMethod80();
    virtual void ObjectMethod81();
    virtual void ObjectMethod82();
    virtual void ObjectMethod83();
    virtual void ObjectMethod84();
    virtual void ObjectMethod85();
    virtual void ObjectMethod86();
    virtual void ObjectMethod87();
    virtual void ObjectMethod88();
    virtual void ObjectMethod89();
    virtual void ObjectMethod90();
    virtual void ObjectMethod91();
    virtual void ObjectMethod92();
    virtual void ObjectMethod93();
    virtual void ObjectMethod94();
    virtual void ObjectMethod95();
    virtual void ObjectMethod96();
    virtual void ObjectMethod97();
    virtual void ObjectMethod98();
    virtual void ObjectMethod99();
    virtual void ObjectMethod100();
    virtual void ObjectMethod101();
    virtual void ObjectMethod102();
    virtual void ObjectMethod103();
    virtual void ObjectMethod104();
    virtual void ObjectMethod105();
    virtual void ObjectMethod106();
    virtual void ObjectMethod107();
    virtual void ObjectMethod108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);
};
extern TESObjectREFR* pPlayer_2;

class TESObjectBOOK : public TESBoundObject {
public:
    TESDescription description;
    unsigned __int64 bookData[0x0f];
    unsigned char ucFlags;
    bool Read(TESObjectREFR* apActionRef);
};

class PipboyInventoryMenu {
public:
    static bool ReadItem(TESBoundObject* apObj, unsigned int aHandleID, unsigned int auiStackID, bool& arItemWasConsumed);
};

// src: PC_PDB_2019 0x140b90970
bool PipboyInventoryMenu::ReadItem(TESBoundObject* apObj, unsigned int aHandleID, unsigned int auiStackID, bool& arItemWasConsumed)
{
    TESObjectBOOK* pBook = static_cast<TESObjectBOOK*>(apObj);
    if (!(pBook->ucFlags & 4)) {
        const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(aHandleID);
        const ExtraDataList* pExtra = pItem ? BGSInventoryItem_GetExtraDataAt(pItem, auiStackID) : 0;
        BSString booktext;
        pBook->description.GetDescription(booktext, 0);
        Inventory3DManager* pManager = &BSTSingletonSDMBase_pinstanceS_PipboyManager->Inventory3D;
        BookMenu::OpenBookMenu(booktext, pExtra, 0, pBook, pManager->GetModelTranslate(), pManager->GetModelRotation(),
                               pManager->GetModelScale(), false);
        arItemWasConsumed = false;
        return true;
    }
    if (pBook->Read(pPlayer_2)) {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
        RemoveItemData data(pBook);
        pPlayer_2->RemoveItem(data);
        arItemWasConsumed = true;
        return true;
    }
    return false;
}
}   // namespace ns_PipboyInventoryMenu_ReadItem
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140b92800  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_long_int {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(long v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_long_int

// @f4 0x140b92890  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_unsigned_int {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_unsigned_int

// @f4 0x140b92920  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_float_float {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_float_float

// @f4 0x140b929b0  game/interface/menus/PipboySubMenu.h:127
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_bool_bool {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_bool_bool

// @f4 0x140b92a40  game/interface/menus/PipboySubMenu.h:89
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_unsigned_long_unsigned_int {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_unsigned_long_unsigned_int

// @f4 0x140b92ad0  game/interface/menus/PipboySubMenu.h:89
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_float_float {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_float_float

// @f4 0x140b92b70  game/interface/menus/PipboySubMenu.h:89
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_bool_bool {
// src: modding community (Buffout 4 PDB)


// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_bool_bool
