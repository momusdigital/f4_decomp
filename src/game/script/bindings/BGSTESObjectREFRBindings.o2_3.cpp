// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1414449c0  bsscript/bsscripttypetraitsarray.inl:23
void BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo(void* apThis)
{
	BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo(apThis);
	return apThis;
}

// @f4 0x1414449e0  bsscript/bsscripttypetraitsarray.inl:23
void BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(void* apThis)
{
	BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(apThis);
	return apThis;
}

// @f4 0x141444a00  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_float_QVariable {
void BSScript_Variable_Assign(void* a, void* b);

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
};

Entry* BSScript_ArrayWrapper_float_QVariable(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    BSScript_Variable_Assign(entry, self);
    return entry;
}
}   // namespace ns_BSScript_ArrayWrapper_float_QVariable

// @f4 0x141444a30  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_QVariable {
// src: modding community (BSScript::Variable: a 64-bit type word, then the value)
struct LocalVariable {
    union {
        unsigned long long type;
        unsigned int typeLow;
    };
    void* value;  // 08
};

void BSScript_Variable_Assign(void* target, const void* source);

// src: reasoned; builds an empty variable in *result, assigns the source into it and returns result. Name unknown.
LocalVariable* BSScript_ArrayWrapper_BGSLocationRefType_QVariable(const void* source, LocalVariable* result)
{
    result->type = 0;
    result->typeLow = 0;
    result->value = 0;
    BSScript_Variable_Assign(result, source);
    return result;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_QVariable

// @f4 0x141444a60  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_TESObjectREFR_QVariable {
// src: modding community (BSScript::Variable: a 64-bit type word, then the value)
struct LocalVariable {
    union {
        unsigned long long type;
        unsigned int typeLow;
    };
    void* value;  // 08
};

void BSScript_Variable_Assign(void* target, const void* source);

// src: reasoned; builds an empty variable in *result, assigns the source into it and returns result (a second copy). Name unknown.
LocalVariable* BSScript_ArrayWrapper_TESObjectREFR_QVariable(const void* source, LocalVariable* result)
{
    result->type = 0;
    result->typeLow = 0;
    result->value = 0;
    BSScript_Variable_Assign(result, source);
    return result;
}
}   // namespace ns_BSScript_ArrayWrapper_TESObjectREFR_QVariable

// @f4 0x141444ad0  bscore/BSTArray.inl:1040
void BSTArray_TESForm_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}

// @f4 0x141444b40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Remove {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, void* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

void BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Remove(ArrayStorage* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(&array->size, array->entries, aiIndex, aiIndex + aiHowMany,
                      array->size - aiIndex - aiHowMany, sizeof(void*));
        array->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Remove

// @f4 0x141444ba0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_RemoveAt {

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141444ba0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<TESForm*> BSTArray<TESForm*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<TESForm*>);
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_RemoveAt

// @f4 0x141444c40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveAt

// @f4 0x141444ce0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x141444d70  bscore/BSTArray.inl:1146
void BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141444dd0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1965
void GameScript_MoveToBaseFunctor_SaveBaseData();

void GameScript_MoveToNearestNavmeshLocFunctor_SaveImpl(void)
{
    GameScript_MoveToBaseFunctor_SaveBaseData();
    return;
}

// @f4 0x141444de0  shared/tesforms/world/TESObjectREFR.h:430
void* TESForm_SetInGameFormFlags(void* object, unsigned int kind, bool flag);

// src: reasoned; forwards to TESForm_SetInGameFormFlags with kind 0x10. Name unknown.
void* TESObjectREFR_SetNoFavorAllowed(void* object, bool flag)
{
    return TESForm_SetInGameFormFlags(object, 0x10, flag);
}

// @f4 0x141444df0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2400
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1CMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[28] |= 0x4;
    } else {
        fields[28] &= ~0x4;
    }
}

// @f4 0x141444e00  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSImpactDataSet_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x68, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSImpactDataSet_TypeMatches

// @f4 0x141444e60  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSSoundOutput_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x87, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundOutput_TypeMatches

// @f4 0x141444ec0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x90, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_TypeMatches

// @f4 0x141444f20  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESTopic_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x4e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESTopic_TypeMatches

// @f4 0x141444f80  bsscript/bsscripttypetraitsobject.inl:383
namespace ns_BSScript_TypeTraits_ActorValueInfo_TypeMatches_BGSTESObjectREFRBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x62, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_TypeMatches_BGSTESObjectREFRBindings

// @f4 0x141444fe0  bsscript/bsscripttypetraitsobject.inl:383
namespace ns_BSScript_TypeTraits_BGSKeyword_TypeMatches_BGSTESObjectREFRBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x4, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_TypeMatches_BGSTESObjectREFRBindings

// @f4 0x141445040  bsscript/bsscripttypetraitsobject.inl:383
namespace ns_BSScript_TypeTraits_TESForm_TypeMatches_BGSTESObjectREFRBindings {
struct ScriptObject;

struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual bool Call(int unk, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

int BSScript_TypeInfo_GetRawType();
ScriptObject** BSScript_Variable_AsObjectReference(void* a1);
uint64_t BSScript_Object_GetHandle(ScriptObject* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool BSScript_TypeTraits_TESForm_TypeMatches_BGSTESObjectREFRBindings(void* akVar)
{
    bool result = (BSScript_TypeInfo_GetRawType() == 1);
    if (result)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(akVar);
        result = object && BSScript_Object_pHandlePolicy->Call(0, BSScript_Object_GetHandle(object));
    }
    if (!result)
        return false;
    return true;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_TypeMatches_BGSTESObjectREFRBindings

// @f4 0x1414450a0  game/script/BGSGameScriptInventoryObj.h:136
namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_TypeMatches {
struct ScriptObject;

struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual bool Call(int unk, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

int BSScript_TypeInfo_GetRawType();
ScriptObject** BSScript_Variable_AsObjectReference(void* a1);
uint64_t BSScript_Object_GetHandle(ScriptObject* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool BSScript_TypeTraits_GameScript_FormOrInventoryObj_TypeMatches(void* aVar)
{
    bool result = (BSScript_TypeInfo_GetRawType() == 1);
    if (result)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(aVar);
        result = object && BSScript_Object_pHandlePolicy->Call(0, BSScript_Object_GetHandle(object));
    }
    if (!result)
        return false;
    return true;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_TypeMatches

// @f4 0x141445100  game/script/BGSGameScriptInventoryObj.h:204
namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* aVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(aVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(aVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x40, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_TypeMatches

// @f4 0x141445180  game/script/bindings/BGSTESObjectREFRBindings.cpp:2367
// src: RTTI (GameScript anonymous-namespace DisableFunctor); fields from this function
struct DisableFunctorView {
    void* vtable;            // 00
    void* unk08;             // 08
    void* unk10;             // 10
    unsigned int unk18;      // 18
    unsigned char flags;     // 1c
};

// src: RTTI (slot 3 of GameScript's anonymous-namespace DisableFunctor vtable); name unknown. True when bit 0 or bit 2 is set.
bool GameScript_DisableFunctor_WantsRequeue(DisableFunctorView* functor)
{
    return (functor->flags & 1) != 0 || (functor->flags & 4) != 0;
}

// @f4 0x1414451a0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2192
// src: RTTI (GameScript anonymous-namespace EnableFunctor); fields from this function
struct EnableFunctorView {
    void* vtable;            // 00
    void* unk08;             // 08
    void* unk10;             // 10
    void* unk18;             // 18
    unsigned int unk20;      // 20
    unsigned char flags;     // 24
};

// src: RTTI (slot 3 of GameScript's anonymous-namespace EnableFunctor vtable); name unknown. True when bit 0 or bit 2 is set.
bool GameScript_EnableFunctor_WantsRequeue(EnableFunctorView* functor)
{
    return (functor->flags & 1) != 0 || (functor->flags & 4) != 0;
}

// @f4 0x1414451c0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1556
namespace ns_GameScript_MoveToBaseFunctor_WantsRequeue {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned int field18;
    unsigned short field1c;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record* record)
{
    return record->value == 0;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_WantsRequeue

// @f4 0x1414451d0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3327
namespace ns_GameScript_WaitFor3DFunctor_WantsRequeue {
struct Record
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record* record)
{
    return record->value == 0;
}
}   // namespace ns_GameScript_WaitFor3DFunctor_WantsRequeue

// @f4 0x1414451e0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3436
namespace ns_GameScript_WaitForResourceRecalcFunctor_WantsRequeue {
struct Record
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record* record)
{
    return record->value == 0;
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_WantsRequeue

// @f4 0x1414451f0  game/script/bindings/BGSTESObjectREFRBindings.cpp:296
namespace ns_GameScript_WriteStackWrapper_WriteDataImpl {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

class Callable {
public:
    virtual void _Copy();
    virtual void _Move();
    virtual void* _Do_call(void* argument);
};

struct WriteStackWrapper {
    char unk00[0x28];
    Callable* ScrapFunctor_Functor__Impl;  // 28
};

struct Stack {
    char unk00[0x18];
    void* spExtra;  // 18
};

// src: reasoned (std::function call operator): calls the held callable with the +0x18 value, or throws bad_function_call. Name unknown.
void* GameScript_WriteStackWrapper_WriteDataImpl(const WriteStackWrapper* function, void* unused, const Stack* arStack)
{
    Callable* impl = function->ScrapFunctor_Functor__Impl;
    void* value = arStack->spExtra;
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->_Do_call(value);
}
}   // namespace ns_GameScript_WriteStackWrapper_WriteDataImpl

// @f4 0x141445220  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_08aeb2b6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_08aeb2b6;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_08aeb2b67f0f6c76e11e7ebc816b65a5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_08aeb2b6_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_08aeb2b6;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_08aeb2b6

// @f4 0x141445320  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_454aa4e7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_454aa4e7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_454aa4e702ce0b6f8956d050711fed66>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_454aa4e7_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_454aa4e7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_454aa4e7

// @f4 0x1414453a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_95c29fd7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_95c29fd7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_95c29fd7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_95c29fd7

// @f4 0x141445420  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ad0c2d3e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ad0c2d3e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ad0c2d3e;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ad0c2d3e

// @f4 0x1414454a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c385c76f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_c385c76f;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_c385c76f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c385c76f

// @f4 0x141445520  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_cb557151 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_cb557151;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_cb557151;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_cb557151

// @f4 0x141445640  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_08aeb2b6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_08aeb2b6...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda08aeb2b6FuncImpl
{
    virtual Lambda08aeb2b6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda08aeb2b6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda08aeb2b6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda08aeb2b6FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_08aeb2b6

// @f4 0x1414456a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2836ae45 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2836ae45...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2836ae45FuncImpl
{
    virtual Lambda2836ae45FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2836ae45FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2836ae45FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2836ae45FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2836ae45

// @f4 0x141445700  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_454aa4e7 {
struct Callable;
struct CallableDispatch {
    void* callableMethods[5];
    void (*destroy)(Callable*, bool);
};

struct Callable {
    const CallableDispatch* dispatch;
};

struct MemoryManager;
struct ScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager*);
void ScrapHeap_Deallocate(ScrapHeap*, void*);

void std_Func_impl_Delete_this_ExtraDataList(Callable* callable, bool _Deallocate)
{
    callable->dispatch->destroy(callable, false);
    if (_Deallocate) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), callable);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_454aa4e7

// @f4 0x141445760  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_95c29fd7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c29fd7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c29fd7FuncImpl
{
    virtual Lambda95c29fd7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c29fd7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c29fd7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c29fd7FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_95c29fd7

// @f4 0x1414457c0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ad0c2d3e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad0c2d3e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaad0c2d3eFuncImpl
{
    virtual Lambdaad0c2d3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad0c2d3eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad0c2d3eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaad0c2d3eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ad0c2d3e

// @f4 0x141445820  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c385c76f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c385c76f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac385c76fFuncImpl
{
    virtual Lambdac385c76fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac385c76fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac385c76fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac385c76fFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c385c76f

// @f4 0x141445880  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_cb557151 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cb557151...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdacb557151FuncImpl
{
    virtual Lambdacb557151FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacb557151FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacb557151FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdacb557151FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_cb557151

// @f4 0x1414458e0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_d82ec403 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d82ec403...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad82ec403FuncImpl
{
    virtual Lambdad82ec403FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad82ec403FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad82ec403FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad82ec403FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d82ec403

// @f4 0x141445940  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_08aeb2b6 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void ExtraDataList_SetOwnership(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void std_Func_impl_Do_call_lambda_08aeb2b6(LambdaImpl* impl, ExtraDataList* _V0)
{
    ExtraDataList_SetOwnership(_V0, impl->capture0, impl->capture1);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_08aeb2b6

// @f4 0x141445960  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_2836ae45 {
void ExtraDataList_RemoveKeywordOverride(void* target, void* value);
void TESObjectREFR_PostKeywordsModified(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument, then TESObjectREFR_PostKeywordsModified on the held object when set. Name unknown.
void std_Func_impl_Do_call_lambda_2836ae45(const Lambda* lambda, void* _V0)
{
    ExtraDataList_RemoveKeywordOverride(_V0, lambda->value);
    void* held = *lambda->held;
    if (held) {
        TESObjectREFR_PostKeywordsModified(held);
    }
}
}   // namespace ns_std_Func_impl_Do_call_lambda_2836ae45

// @f4 0x1414459a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_454aa4e7 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void ExtraDataList_SetOwnership(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a second std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void std_Func_impl_Do_call_lambda_454aa4e7(LambdaImpl* impl, ExtraDataList* _V0)
{
    ExtraDataList_SetOwnership(_V0, impl->capture0, impl->capture1);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_454aa4e7

// @f4 0x1414459c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_95c29fd7 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void ExtraDataList_SetOwnership(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a third std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void std_Func_impl_Do_call_lambda_95c29fd7(LambdaImpl* impl, ExtraDataList* _V0)
{
    ExtraDataList_SetOwnership(_V0, impl->capture0, impl->capture1);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_95c29fd7

// @f4 0x1414459e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ad0c2d3e {
struct ExtraDataList;
struct ObjectReference;

struct ExtraDataCopy
{
    const void* dispatch;
    const ExtraDataList* source;
    ObjectReference** owner;

    void std_Func_impl_Do_call_lambda_ad0c2d3e(ExtraDataList& destination);
};

void ExtraDataList_AddKeywordOverride(ExtraDataList* destination, const ExtraDataList* source, bool copyAll);
void TESObjectREFR_PostKeywordsModified(ObjectReference* owner);

void ExtraDataCopy::std_Func_impl_Do_call_lambda_ad0c2d3e(ExtraDataList& _V0)
{
    ExtraDataList_AddKeywordOverride(&_V0, source, true);
    ObjectReference* reference = *owner;
    if (reference)
        return TESObjectREFR_PostKeywordsModified(reference);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ad0c2d3e

// @f4 0x141445a20  VC/functional:239
void *ExtraDataList_SetExtraFlag(void *dest, uint32_t size, uint8_t mode);

struct WriterTarget
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t flags);
};

struct NativeWriter
{
    uint64_t unk00;
    uint8_t mode;
    uint8_t unk09[7];
    WriterTarget **target;
};

void std_Func_impl_Do_call_lambda_c385c76f(NativeWriter *writer, void *buffer)
{
    ExtraDataList_SetExtraFlag(buffer, 0x20, writer->mode);
    WriterTarget *target = *writer->target;
    if (target)
        target->unk68(0x80000000);
}

// @f4 0x141445a70  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_cb557151 {
void ExtraDataList_AddKeywordOverride(void* target, void* value, bool flag);
void TESObjectREFR_PostKeywordsModified(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument (flag false), then TESObjectREFR_PostKeywordsModified on the held object when set. Name unknown.
void std_Func_impl_Do_call_lambda_cb557151(const Lambda* lambda, void* _V0)
{
    ExtraDataList_AddKeywordOverride(_V0, lambda->value, false);
    void* held = *lambda->held;
    if (held) {
        TESObjectREFR_PostKeywordsModified(held);
    }
}
}   // namespace ns_std_Func_impl_Do_call_lambda_cb557151

// @f4 0x141445ab0  VC/functional:239
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTESObjectREFRBindings_lambda_d82ec403_operator_call(void*);

void std_Func_impl_Do_call_lambda_d82ec403(Object* apArg1)
{
    BGSTESObjectREFRBindings_lambda_d82ec403_operator_call(&apArg1->m8);
}

// @f4 0x141445ac0  VC/xrefwrap:326
void* std_Callable_base_lambda_2836ae45_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445ad0  VC/xrefwrap:321
void* std_Callable_base_lambda_2836ae45_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445ae0  VC/xrefwrap:326
void* std_Callable_base_lambda_ad0c2d3e_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445af0  VC/xrefwrap:321
void* std_Callable_base_lambda_ad0c2d3e_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445b00  VC/xrefwrap:326
void* std_Callable_base_lambda_454aa4e7_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445b10  VC/xrefwrap:321
void* std_Callable_base_lambda_454aa4e7_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445b20  VC/xrefwrap:326
void* std_Callable_base_lambda_d82ec403_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445b30  VC/xrefwrap:321
void* std_Callable_base_lambda_d82ec403_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445b40  VC/xrefwrap:326
void* std_Callable_base_lambda_cb557151_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445b50  VC/xrefwrap:321
void* std_Callable_base_lambda_cb557151_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445b60  VC/xrefwrap:326
void* std_Callable_base_lambda_08aeb2b6_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445b70  VC/xrefwrap:321
void* std_Callable_base_lambda_08aeb2b6_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445b80  VC/xrefwrap:326
void* std_Callable_base_lambda_c385c76f_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445b90  VC/xrefwrap:321
void* std_Callable_base_lambda_c385c76f_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445ba0  VC/xrefwrap:326
void* std_Callable_base_lambda_95c29fd7_0_Get_BGSTESObjectREFRBindings(void* value)
{
    return value;
}

// @f4 0x141445bb0  VC/xrefwrap:321
void* std_Callable_base_lambda_95c29fd7_0_Get_BGSTESObjectREFRBindings_2(void* value)
{
    return value;
}

// @f4 0x141445bc0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_08aeb2b6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_08aeb2b6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_08aeb2b6

// @f4 0x141445bd0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2836ae45 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2836ae45(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2836ae45

// @f4 0x141445be0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_454aa4e7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_454aa4e7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_454aa4e7

// @f4 0x141445bf0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_95c29fd7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_95c29fd7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_95c29fd7

// @f4 0x141445c00  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ad0c2d3e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ad0c2d3e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ad0c2d3e

// @f4 0x141445c10  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c385c76f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c385c76f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c385c76f

// @f4 0x141445c20  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_cb557151 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_cb557151(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_cb557151

// @f4 0x141445c30  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_d82ec403 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d82ec403(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d82ec403

// @f4 0x141445c40  VC/functional:515
class NiPointer {
public:
    bool std_Func_class_Local_ExtraDataList();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_ExtraDataList()
{
    return pointer == this;
}

// @f4 0x141445c50  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_08aeb2b6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_08aeb2b6;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_08aeb2b67f0f6c76e11e7ebc816b65a5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_08aeb2b6_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_08aeb2b6;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_08aeb2b6

// @f4 0x141445cd0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2836ae45 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2836ae45;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2836ae453004c671939bf2a4b23d7d4b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2836ae45_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2836ae45;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_2836ae45

// @f4 0x141445d50  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_454aa4e7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_454aa4e7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_454aa4e702ce0b6f8956d050711fed66>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_454aa4e7_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_454aa4e7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_454aa4e7

// @f4 0x141445dd0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_95c29fd7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_95c29fd7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_95c29fd7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_95c29fd7

// @f4 0x141445e50  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ad0c2d3e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ad0c2d3e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ad0c2d3e;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ad0c2d3e

// @f4 0x141445ed0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c385c76f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_c385c76f;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_c385c76f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_c385c76f

// @f4 0x141445f50  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_cb557151 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_cb557151;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_cb557151;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_cb557151

// @f4 0x141446070  VC/functional:515
namespace ns_std_Func_class_Resetm_ExtraDataList {
struct Callable
{
    virtual Callable* Copy(void* storage) const = 0;
    virtual Callable* Move(void* storage) = 0;
    virtual void _Do_call() = 0;
    virtual const void* TargetType() const = 0;
    virtual void Destroy(bool deallocate) = 0;
};

struct MovableFunction
{
    uintptr_t inlineStorage[3];
    Callable* callable;

    bool IsLocal() const
    {
        return callable == static_cast<const void*>(inlineStorage);
    }

    void Clear()
    {
        if (callable)
        {
            callable->Destroy(!IsLocal());
            callable = 0;
        }
    }

    void std_Func_class_Resetm_ExtraDataList(MovableFunction&& source);
};

void MovableFunction::std_Func_class_Resetm_ExtraDataList(MovableFunction&& _Right)
{
    if (!_Right.callable)
    {
        callable = 0;
    }
    else if (_Right.IsLocal())
    {
        callable = _Right.callable->Move(inlineStorage);
        _Right.Clear();
    }
    else
    {
        callable = _Right.callable;
        _Right.callable = 0;
    }
}
}   // namespace ns_std_Func_class_Resetm_ExtraDataList

// @f4 0x141446100  VC/functional:239
// src: reasoned name

extern unsigned char lambda_08aeb2b6_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_08aeb2b6()
{
    return lambda_08aeb2b6_RTTI_Type_Descriptor;
}

// @f4 0x141446110  VC/functional:239
// src: reasoned name

extern unsigned char lambda_2836ae45_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_2836ae45()
{
    return lambda_2836ae45_RTTI_Type_Descriptor;
}

// @f4 0x141446120  VC/functional:239
// src: reasoned name

extern unsigned char lambda_454aa4e7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_454aa4e7()
{
    return lambda_454aa4e7_RTTI_Type_Descriptor;
}

// @f4 0x141446130  VC/functional:239
// src: reasoned name

extern unsigned char lambda_95c29fd7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_95c29fd7()
{
    return lambda_95c29fd7_RTTI_Type_Descriptor;
}

// @f4 0x141446140  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ad0c2d3e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ad0c2d3e()
{
    return lambda_ad0c2d3e_RTTI_Type_Descriptor;
}

// @f4 0x141446150  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c385c76f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c385c76f()
{
    return lambda_c385c76f_RTTI_Type_Descriptor;
}

// @f4 0x141446160  VC/functional:239
// src: reasoned name

extern unsigned char lambda_cb557151_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_cb557151()
{
    return lambda_cb557151_RTTI_Type_Descriptor;
}

// @f4 0x141446170  VC/functional:239
// src: reasoned name

extern unsigned char lambda_d82ec403_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_d82ec403()
{
    return lambda_d82ec403_RTTI_Type_Descriptor;
}

// @f4 0x141446180  VC/functional:515
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_ExtraDataList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}

// @f4 0x1414461b0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_2836ae45(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x141446200  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ad0c2d3e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ad0c2d3e(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ad0c2d3e

// @f4 0x141446250  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_454aa4e7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_454aa4e7(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_454aa4e7

// @f4 0x1414462a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_d82ec403 {
struct MemoryManager;
struct ScratchHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScratchHeap* heap, size_t bytes, size_t alignment);

struct ScriptScratchAllocator
{
    void* BSTThreadScrapSTLAllocator_allocate_lambda_d82ec403(size_t count);
};

void* ScriptScratchAllocator::BSTThreadScrapSTLAllocator_allocate_lambda_d82ec403(size_t aiCount)
{
    const size_t entrySize = 32;
    const size_t bytes = aiCount * entrySize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_d82ec403

// @f4 0x1414462f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_cb557151 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_cb557151(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_cb557151

// @f4 0x141446340  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_08aeb2b6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_08aeb2b6(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_08aeb2b6

// @f4 0x141446390  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c385c76f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_c385c76f(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c385c76f

// @f4 0x1414463e0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_95c29fd7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_95c29fd7(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_95c29fd7

// @f4 0x141446470  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2836ae45 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_2836ae45(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2836ae45

// @f4 0x1414464c0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ad0c2d3e(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x141446510  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_454aa4e7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_454aa4e7(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_454aa4e7

// @f4 0x141446560  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d82ec403 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_d82ec403(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d82ec403

// @f4 0x1414465b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_cb557151 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_cb557151(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_cb557151

// @f4 0x141446600  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_08aeb2b6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_08aeb2b6(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_08aeb2b6

// @f4 0x141446650  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c385c76f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_c385c76f(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c385c76f

// @f4 0x1414466a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_95c29fd7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_95c29fd7(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_95c29fd7

// @f4 0x142adbcd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESObjectREFRBindings {
extern float DEG_1_BGSTESObjectREFRBindings;
extern float DEG_15_BGSTESObjectREFRBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTESObjectREFRBindings()
{
    DEG_15_BGSTESObjectREFRBindings = DEG_1_BGSTESObjectREFRBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESObjectREFRBindings

// @f4 0x142adbcf0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSTESObjectREFRBindings;
extern float DEG_1_BGSTESObjectREFRBindings;

void init_DEG_1_BGSTESObjectREFRBindings()
{
    DEG_1_BGSTESObjectREFRBindings = DEG_TO_RAD_BGSTESObjectREFRBindings;
}

// @f4 0x142adbd10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESObjectREFRBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESObjectREFRBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESObjectREFRBindings, 0);
}

// @f4 0x142adbd20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESObjectREFRBindings {
extern float fHk2BSScaleSC_BGSTESObjectREFRBindings;
extern float fBS2HkScaleSC_BGSTESObjectREFRBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTESObjectREFRBindings()
{
    fBS2HkScaleSC_BGSTESObjectREFRBindings = 1.0f / fHk2BSScaleSC_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESObjectREFRBindings

// @f4 0x142adbd40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectREFRBindings {
extern float DEG_15_BGSTESObjectREFRBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESObjectREFRBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectREFRBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESObjectREFRBindings = DEG_15_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESObjectREFRBindings

// @f4 0x142adbd60  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESObjectREFRBindings {
extern float DEG_15_BGSTESObjectREFRBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESObjectREFRBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESObjectREFRBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESObjectREFRBindings = DEG_15_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTESObjectREFRBindings

// @f4 0x142adbdf0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESObjectREFRBindings {
extern float DEG_1_BGSTESObjectREFRBindings;
extern float fSmallAngleS_BGSTESObjectREFRBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESObjectREFRBindings()
{
    fSmallAngleS_BGSTESObjectREFRBindings = DEG_1_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESObjectREFRBindings

// @f4 0x142adbe10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectREFRBindings {
extern float DEG_1_BGSTESObjectREFRBindings;
extern float fSmallAngleSpeedS_BGSTESObjectREFRBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectREFRBindings()
{
    fSmallAngleSpeedS_BGSTESObjectREFRBindings = DEG_1_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESObjectREFRBindings

// @f4 0x142adbe30  game/script/bindings/BGSTESObjectREFRBindings.cpp:2104

extern uint32_t kFadeStatusLock_uiLockCount;

void init_GameScript_kFadeStatusLock()
{
    kFadeStatusLock_uiLockCount = 0;
}

// @f4 0x142adbe40  game/script/bindings/BGSTESObjectREFRBindings.cpp:2105
extern unsigned char kItemsFading[];
extern unsigned char kItemsFading_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_kItemsFading();

void init_GameScript_kItemsFading()
{
    BSTArrayHeapAllocator_ctor(kItemsFading);
    BSTArrayBase_ctor(kItemsFading_iSize);
    atexit_atonexit(atexit_GameScript_kItemsFading);
}

// @f4 0x142adbe70  game/script/bindings/BGSTESObjectREFRBindings.cpp:592
namespace ns_init_GameScript_sAddItemFunctorFactory {
extern unsigned char sAddItemFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sAddItemFunctorFactory();

void init_GameScript_sAddItemFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x13, sAddItemFunctorFactory);
    atexit_atonexit(atexit_GameScript_sAddItemFunctorFactory);
}
}   // namespace ns_init_GameScript_sAddItemFunctorFactory

// @f4 0x142adbea0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3078
namespace ns_init_GameScript_sApplyHavokImpulseFunctorFactory {
extern unsigned char sApplyHavokImpulseFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sApplyHavokImpulseFunctorFactory();

void init_GameScript_sApplyHavokImpulseFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x10, sApplyHavokImpulseFunctorFactory);
    atexit_atonexit(atexit_GameScript_sApplyHavokImpulseFunctorFactory);
}
}   // namespace ns_init_GameScript_sApplyHavokImpulseFunctorFactory

// @f4 0x142adbed0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectREFRBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectREFRBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings

// @f4 0x142adbf00  game/script/bindings/BGSTESObjectREFRBindings.cpp:3585
namespace ns_init_GameScript_sClearDestructionFunctorFactory {
extern unsigned char sClearDestructionFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sClearDestructionFunctorFactory();

void init_GameScript_sClearDestructionFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x1b, sClearDestructionFunctorFactory);
    atexit_atonexit(atexit_GameScript_sClearDestructionFunctorFactory);
}
}   // namespace ns_init_GameScript_sClearDestructionFunctorFactory

// @f4 0x142adbf30  game/script/bindings/BGSTESObjectREFRBindings.cpp:2043
namespace ns_init_GameScript_sDamageObjectFunctorFactory {
extern unsigned char sDamageObjectFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sDamageObjectFunctorFactory();

void init_GameScript_sDamageObjectFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(2, sDamageObjectFunctorFactory);
    atexit_atonexit(atexit_GameScript_sDamageObjectFunctorFactory);
}
}   // namespace ns_init_GameScript_sDamageObjectFunctorFactory

// @f4 0x142adbf60  game/script/bindings/BGSTESObjectREFRBindings.cpp:2555
namespace ns_init_GameScript_sDeleteFunctorFactory {
extern unsigned char sDeleteFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sDeleteFunctorFactory();

void init_GameScript_sDeleteFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(5, sDeleteFunctorFactory);
    atexit_atonexit(atexit_GameScript_sDeleteFunctorFactory);
}
}   // namespace ns_init_GameScript_sDeleteFunctorFactory

// @f4 0x142adbf90  game/script/bindings/BGSTESObjectREFRBindings.cpp:2423
namespace ns_init_GameScript_sDisableFunctorFactory {
extern unsigned char sDisableFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sDisableFunctorFactory();

void init_GameScript_sDisableFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(4, sDisableFunctorFactory);
    atexit_atonexit(atexit_GameScript_sDisableFunctorFactory);
}
}   // namespace ns_init_GameScript_sDisableFunctorFactory

// @f4 0x142adbfc0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2857
extern unsigned char sDropObjectFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sDropObjectFunctorFactory();

void init_GameScript_sDropObjectFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0xc, sDropObjectFunctorFactory);
    atexit_atonexit(atexit_GameScript_sDropObjectFunctorFactory);
}

// @f4 0x142adbff0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1360
namespace ns_init_GameScript_sDropRefFunctorFactory {
extern unsigned char sDropRefFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sDropRefFunctorFactory();

void init_GameScript_sDropRefFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x1e, sDropRefFunctorFactory);
    atexit_atonexit(atexit_GameScript_sDropRefFunctorFactory);
}
}   // namespace ns_init_GameScript_sDropRefFunctorFactory

// @f4 0x142adc020  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectREFRBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectREFRBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings

// @f4 0x142adc050  game/script/bindings/BGSTESObjectREFRBindings.cpp:2236
namespace ns_init_GameScript_sEnableFunctorFactory {
extern unsigned char sEnableFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sEnableFunctorFactory();

void init_GameScript_sEnableFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(3, sEnableFunctorFactory);
    atexit_atonexit(atexit_GameScript_sEnableFunctorFactory);
}
}   // namespace ns_init_GameScript_sEnableFunctorFactory

// @f4 0x142adc080  game/script/bindings/BGSTESObjectREFRBindings.cpp:2974
namespace ns_init_GameScript_sForceAddRemoveRagdollFunctorFactory {
extern unsigned char sForceAddRemoveRagdollFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sForceAddRemoveRagdollFunctorFactory();

void init_GameScript_sForceAddRemoveRagdollFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0xf, sForceAddRemoveRagdollFunctorFactory);
    atexit_atonexit(atexit_GameScript_sForceAddRemoveRagdollFunctorFactory);
}
}   // namespace ns_init_GameScript_sForceAddRemoveRagdollFunctorFactory

// @f4 0x142adc0b0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1734
namespace ns_init_GameScript_sMoveToFunctorFactory {
extern unsigned char sMoveToFunctorFactory[];

void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sMoveToFunctorFactory();

void init_GameScript_sMoveToFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0, sMoveToFunctorFactory);
    atexit_atonexit(atexit_GameScript_sMoveToFunctorFactory);
}
}   // namespace ns_init_GameScript_sMoveToFunctorFactory

// @f4 0x142adc0e0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1982
namespace ns_init_GameScript_sMoveToNearestNavmeshLocFunctorFactory {
extern unsigned char sMoveToNearestNavmeshLocFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sMoveToNearestNavmeshLocFunctorFactory();

void init_GameScript_sMoveToNearestNavmeshLocFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x1a, sMoveToNearestNavmeshLocFunctorFactory);
    atexit_atonexit(atexit_GameScript_sMoveToNearestNavmeshLocFunctorFactory);
}
}   // namespace ns_init_GameScript_sMoveToNearestNavmeshLocFunctorFactory

// @f4 0x142adc110  game/script/bindings/BGSTESObjectREFRBindings.cpp:1885
namespace ns_init_GameScript_sMoveToOwnEditorLocFunctorFactory {
extern unsigned char sMoveToOwnEditorLocFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sMoveToOwnEditorLocFunctorFactory();

void init_GameScript_sMoveToOwnEditorLocFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(1, sMoveToOwnEditorLocFunctorFactory);
    atexit_atonexit(atexit_GameScript_sMoveToOwnEditorLocFunctorFactory);
}
}   // namespace ns_init_GameScript_sMoveToOwnEditorLocFunctorFactory

// @f4 0x142adc140  game/script/bindings/BGSTESObjectREFRBindings.cpp:2621
extern unsigned char sNonLatentDeleteFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sNonLatentDeleteFunctorFactory();

void init_GameScript_sNonLatentDeleteFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(9, sNonLatentDeleteFunctorFactory);
    atexit_atonexit(atexit_GameScript_sNonLatentDeleteFunctorFactory);
}

// @f4 0x142adc170  game/script/bindings/BGSTESObjectREFRBindings.cpp:1138
namespace ns_init_GameScript_sRemoveComponentFunctorFactory {
extern unsigned char sRemoveComponentFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sRemoveComponentFunctorFactory();

void init_GameScript_sRemoveComponentFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x1d, sRemoveComponentFunctorFactory);
    atexit_atonexit(atexit_GameScript_sRemoveComponentFunctorFactory);
}
}   // namespace ns_init_GameScript_sRemoveComponentFunctorFactory

// @f4 0x142adc1a0  game/script/bindings/BGSTESObjectREFRBindings.cpp:996
namespace ns_init_GameScript_sRemoveItemFunctorFactory {
extern unsigned char sRemoveItemFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sRemoveItemFunctorFactory();

void init_GameScript_sRemoveItemFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x17, sRemoveItemFunctorFactory);
    atexit_atonexit(atexit_GameScript_sRemoveItemFunctorFactory);
}
}   // namespace ns_init_GameScript_sRemoveItemFunctorFactory

// @f4 0x142adc1d0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3195
namespace ns_init_GameScript_sResetFunctorFactory {
extern unsigned char sResetFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sResetFunctorFactory();

void init_GameScript_sResetFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x11, sResetFunctorFactory);
    atexit_atonexit(atexit_GameScript_sResetFunctorFactory);
}
}   // namespace ns_init_GameScript_sResetFunctorFactory

// @f4 0x142adc200  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectREFRBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectREFRBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings

// @f4 0x142adc230  game/script/bindings/BGSTESObjectREFRBindings.cpp:2762
namespace ns_init_GameScript_sSetAngleFunctorFactory {
extern unsigned char sSetAngleFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sSetAngleFunctorFactory();

void init_GameScript_sSetAngleFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(7, sSetAngleFunctorFactory);
    atexit_atonexit(atexit_GameScript_sSetAngleFunctorFactory);
}
}   // namespace ns_init_GameScript_sSetAngleFunctorFactory

// @f4 0x142adc260  game/script/bindings/BGSTESObjectREFRBindings.cpp:8631
namespace ns_init_GameScript_sSetMotionTypeFunctorFactory {
extern unsigned char sSetMotionTypeFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sSetMotionTypeFunctorFactory();

void init_GameScript_sSetMotionTypeFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(8, sSetMotionTypeFunctorFactory);
    atexit_atonexit(atexit_GameScript_sSetMotionTypeFunctorFactory);
}
}   // namespace ns_init_GameScript_sSetMotionTypeFunctorFactory

// @f4 0x142adc290  game/script/bindings/BGSTESObjectREFRBindings.cpp:2666
namespace ns_init_GameScript_sSetPositionFunctorFactory {
extern unsigned char sSetPositionFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sSetPositionFunctorFactory();

void init_GameScript_sSetPositionFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(6, sSetPositionFunctorFactory);
    atexit_atonexit(atexit_GameScript_sSetPositionFunctorFactory);
}
}   // namespace ns_init_GameScript_sSetPositionFunctorFactory

// @f4 0x142adc2c0  game/script/bindings/BGSTESObjectREFRBindings.cpp:8426
extern unsigned char sSetScaleFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sSetScaleFunctorFactory();

void init_GameScript_sSetScaleFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0xb, sSetScaleFunctorFactory);
    atexit_atonexit(atexit_GameScript_sSetScaleFunctorFactory);
}

// @f4 0x142adc2f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectREFRBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectREFRBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings

// @f4 0x142adc320  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings

// @f4 0x142adc350  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESObjectREFRBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESObjectREFRBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings

// @f4 0x142adc380  game/script/bindings/BGSTESObjectREFRBindings.cpp:3349
namespace ns_init_GameScript_sWaitFor3DFunctorFactory {
extern unsigned char sWaitFor3DFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sWaitFor3DFunctorFactory();

void init_GameScript_sWaitFor3DFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x18, sWaitFor3DFunctorFactory);
    atexit_atonexit(atexit_GameScript_sWaitFor3DFunctorFactory);
}
}   // namespace ns_init_GameScript_sWaitFor3DFunctorFactory

// @f4 0x142adc3b0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3458
namespace ns_init_GameScript_sWaitForResourceRecalcFunctorFactory {
extern unsigned char sWaitForResourceRecalcFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sWaitForResourceRecalcFunctorFactory();

void init_GameScript_sWaitForResourceRecalcFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x1c, sWaitForResourceRecalcFunctorFactory);
    atexit_atonexit(atexit_GameScript_sWaitForResourceRecalcFunctorFactory);
}
}   // namespace ns_init_GameScript_sWaitForResourceRecalcFunctorFactory

// @f4 0x142adc3e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESObjectREFRBindings {
extern float fBS2HkScaleSC_BGSTESObjectREFRBindings;
extern float vBS2HkScaleSC_BGSTESObjectREFRBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSTESObjectREFRBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSTESObjectREFRBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSTESObjectREFRBindings()
{
	vBS2HkScaleSC_BGSTESObjectREFRBindings = fBS2HkScaleSC_BGSTESObjectREFRBindings;
	vBS2HkScaleSC_m128_f32_1_BGSTESObjectREFRBindings = fBS2HkScaleSC_BGSTESObjectREFRBindings;
	vBS2HkScaleSC_m128_f32_2_BGSTESObjectREFRBindings = fBS2HkScaleSC_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESObjectREFRBindings

// @f4 0x142adc410  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESObjectREFRBindings {
extern float fHk2BSScaleSC_BGSTESObjectREFRBindings;
extern float vHk2BSScaleSC_BGSTESObjectREFRBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSTESObjectREFRBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSTESObjectREFRBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSTESObjectREFRBindings()
{
	vHk2BSScaleSC_BGSTESObjectREFRBindings = fHk2BSScaleSC_BGSTESObjectREFRBindings;
	vHk2BSScaleSC_m128_f32_1_BGSTESObjectREFRBindings = fHk2BSScaleSC_BGSTESObjectREFRBindings;
	vHk2BSScaleSC_m128_f32_2_BGSTESObjectREFRBindings = fHk2BSScaleSC_BGSTESObjectREFRBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESObjectREFRBindings

// @f4 0x142bfa6f0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bfa7b0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMinPlayerMoveToDistForLoadScreen;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMinPlayerMoveToDistForLoadScreen:General" (the key of the setting at fMinPlayerMoveToDistForLoadScreen)
void DestroyINISetting_fMinPlayerMoveToDistForLoadScreen_General()
{
	fMinPlayerMoveToDistForLoadScreen = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMinPlayerMoveToDistForLoadScreen));
	Setting_dtor(&fMinPlayerMoveToDistForLoadScreen);
}

// @f4 0x142bfa7f0
namespace ns_atexit_GameScript_kItemsFading {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray kItemsFading;
void BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_GameScript_kItemsFading()
{
    if (kItemsFading.heap.data) {
        BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_DestructItems(&kItemsFading, 0, kItemsFading.base.size);
        kItemsFading.heap.Deallocate();
        kItemsFading.base.size = 0;
    }
    BSTArrayBase_dtor(&kItemsFading.base);
    BSTArrayHeapAllocator_dtor(&kItemsFading.heap);
}
}   // namespace ns_atexit_GameScript_kItemsFading

// @f4 0x142bfa850
namespace ns_atexit_GameScript_sAddItemFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable
extern AddItemFunctorFactory sAddItemFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(AddItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19> (exit-time destructor of the global factory instance)
void AddItemFunctorFactory_DestroyGlobal()
{
    sAddItemFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x13);
    GameScript_DelayFunctorFactory_dtor(&sAddItemFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sAddItemFunctorFactory

// @f4 0x142bfa880
namespace ns_atexit_GameScript_sApplyHavokImpulseFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable
extern ApplyHavokImpulseFunctorFactory sApplyHavokImpulseFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16> (exit-time destructor of the global factory instance)
void ApplyHavokImpulseFunctorFactory_DestroyGlobal()
{
    sApplyHavokImpulseFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x10);
    GameScript_DelayFunctorFactory_dtor(&sApplyHavokImpulseFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sApplyHavokImpulseFunctorFactory

// @f4 0x142bfa8b0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectREFRBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectREFRBindings

// @f4 0x142bfa8c0
namespace ns_atexit_GameScript_sClearDestructionFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable
extern ClearDestructionFunctorFactory sClearDestructionFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27> (exit-time destructor of the global factory instance)
void ClearDestructionFunctorFactory_DestroyGlobal()
{
    sClearDestructionFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1b);
    GameScript_DelayFunctorFactory_dtor(&sClearDestructionFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sClearDestructionFunctorFactory

// @f4 0x142bfa8f0
namespace ns_atexit_GameScript_sDamageObjectFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable
extern DamageObjectFunctorFactory sDamageObjectFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DamageObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2> (exit-time destructor of the global factory instance)
void DamageObjectFunctorFactory_DestroyGlobal()
{
    sDamageObjectFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x2);
    GameScript_DelayFunctorFactory_dtor(&sDamageObjectFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sDamageObjectFunctorFactory

// @f4 0x142bfa920
namespace ns_atexit_GameScript_sDeleteFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable
extern DeleteFunctorFactory sDeleteFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5> (exit-time destructor of the global factory instance)
void DeleteFunctorFactory_DestroyGlobal()
{
    sDeleteFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x5);
    GameScript_DelayFunctorFactory_dtor(&sDeleteFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sDeleteFunctorFactory

// @f4 0x142bfa950
namespace ns_atexit_GameScript_sDisableFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable
extern DisableFunctorFactory sDisableFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DisableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4> (exit-time destructor of the global factory instance)
void DisableFunctorFactory_DestroyGlobal()
{
    sDisableFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x4);
    GameScript_DelayFunctorFactory_dtor(&sDisableFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sDisableFunctorFactory

// @f4 0x142bfa980
namespace ns_atexit_GameScript_sDropObjectFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12>
struct DropObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor[];  // ConcreteDelayFunctorFactory<DropObjectFunctor, 12> vftable
extern DropObjectFunctorFactory sDropObjectFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropObjectFunctor,12> (exit-time destructor of the global factory instance)
void DropObjectFunctorFactory_DestroyGlobal()
{
    sDropObjectFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xc);
    GameScript_DelayFunctorFactory_dtor(&sDropObjectFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sDropObjectFunctorFactory

// @f4 0x142bfa9b0
namespace ns_atexit_GameScript_sDropRefFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable
extern DropRefFunctorFactory sDropRefFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropRefFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30> (exit-time destructor of the global factory instance)
void DropRefFunctorFactory_DestroyGlobal()
{
    sDropRefFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1e);
    GameScript_DelayFunctorFactory_dtor(&sDropRefFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sDropRefFunctorFactory

// @f4 0x142bfa9e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectREFRBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectREFRBindings

// @f4 0x142bfa9f0
namespace ns_atexit_GameScript_sEnableFunctorFactory {
extern void** sEnableFunctorFactory;
extern void* GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor[];
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t count);
void GameScript_DelayFunctorFactory_dtor(void* factory);

// Sets up the enable-functor factory object and registers it.
void atexit_GameScript_sEnableFunctorFactory() {
    sEnableFunctorFactory = GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(3);
    GameScript_DelayFunctorFactory_dtor(&sEnableFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sEnableFunctorFactory

// @f4 0x142bfaa20
namespace ns_atexit_GameScript_sForceAddRemoveRagdollFunctorFactory {
// Dynamic atexit destructor for sForceAddRemoveRagdollFunctorFactory // src: PDB 1.10.155

extern const unsigned char GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor[];
extern unsigned __int64 sForceAddRemoveRagdollFunctorFactory;

extern void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorID);
extern void GameScript_DelayFunctorFactory_dtor(void* thisPtr);

void atexit_GameScript_sForceAddRemoveRagdollFunctorFactory()
{
    sForceAddRemoveRagdollFunctorFactory = (unsigned __int64)&GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xf);
    GameScript_DelayFunctorFactory_dtor(&sForceAddRemoveRagdollFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sForceAddRemoveRagdollFunctorFactory

// @f4 0x142bfaa50
namespace ns_atexit_GameScript_sMoveToFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable
extern MoveToFunctorFactory sMoveToFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0> (exit-time destructor of the global factory instance)
void MoveToFunctorFactory_DestroyGlobal()
{
    sMoveToFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x0);
    GameScript_DelayFunctorFactory_dtor(&sMoveToFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sMoveToFunctorFactory

// @f4 0x142bfaa80
namespace ns_atexit_GameScript_sMoveToNearestNavmeshLocFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable
extern MoveToNearestNavmeshLocFunctorFactory sMoveToNearestNavmeshLocFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26> (exit-time destructor of the global factory instance)
void MoveToNearestNavmeshLocFunctorFactory_DestroyGlobal()
{
    sMoveToNearestNavmeshLocFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1a);
    GameScript_DelayFunctorFactory_dtor(&sMoveToNearestNavmeshLocFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sMoveToNearestNavmeshLocFunctorFactory

// @f4 0x142bfaab0
namespace ns_atexit_GameScript_sMoveToOwnEditorLocFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable
extern MoveToOwnEditorLocFunctorFactory sMoveToOwnEditorLocFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1> (exit-time destructor of the global factory instance)
void MoveToOwnEditorLocFunctorFactory_DestroyGlobal()
{
    sMoveToOwnEditorLocFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1);
    GameScript_DelayFunctorFactory_dtor(&sMoveToOwnEditorLocFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sMoveToOwnEditorLocFunctorFactory

// @f4 0x142bfaae0
namespace ns_atexit_GameScript_sNonLatentDeleteFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable
extern NonLatentDeleteFunctorFactory sNonLatentDeleteFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9> (exit-time destructor of the global factory instance)
void NonLatentDeleteFunctorFactory_DestroyGlobal()
{
    sNonLatentDeleteFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x9);
    GameScript_DelayFunctorFactory_dtor(&sNonLatentDeleteFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sNonLatentDeleteFunctorFactory

// @f4 0x142bfab10
namespace ns_atexit_GameScript_sRemoveComponentFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable
extern RemoveComponentFunctorFactory sRemoveComponentFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29> (exit-time destructor of the global factory instance)
void RemoveComponentFunctorFactory_DestroyGlobal()
{
    sRemoveComponentFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1d);
    GameScript_DelayFunctorFactory_dtor(&sRemoveComponentFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sRemoveComponentFunctorFactory

// @f4 0x142bfab40
namespace ns_atexit_GameScript_sRemoveItemFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable
extern RemoveItemFunctorFactory sRemoveItemFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23> (exit-time destructor of the global factory instance)
void RemoveItemFunctorFactory_DestroyGlobal()
{
    sRemoveItemFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x17);
    GameScript_DelayFunctorFactory_dtor(&sRemoveItemFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sRemoveItemFunctorFactory

// @f4 0x142bfab70
namespace ns_atexit_GameScript_sResetFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17>
struct ResetFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor[];  // ConcreteDelayFunctorFactory<ResetFunctor, 17> vftable
extern ResetFunctorFactory sResetFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResetFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResetFunctor,17> (exit-time destructor of the global factory instance)
void ResetFunctorFactory_DestroyGlobal()
{
    sResetFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x11);
    GameScript_DelayFunctorFactory_dtor(&sResetFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sResetFunctorFactory

// @f4 0x142bfaba0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectREFRBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectREFRBindings

// @f4 0x142bfabb0
namespace ns_atexit_GameScript_sSetAngleFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable
extern SetAngleFunctorFactory sSetAngleFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetAngleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7> (exit-time destructor of the global factory instance)
void SetAngleFunctorFactory_DestroyGlobal()
{
    sSetAngleFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x7);
    GameScript_DelayFunctorFactory_dtor(&sSetAngleFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sSetAngleFunctorFactory

// @f4 0x142bfabe0
namespace ns_atexit_GameScript_sSetMotionTypeFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable
extern SetMotionTypeFunctorFactory sSetMotionTypeFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8> (exit-time destructor of the global factory instance)
void SetMotionTypeFunctorFactory_DestroyGlobal()
{
    sSetMotionTypeFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x8);
    GameScript_DelayFunctorFactory_dtor(&sSetMotionTypeFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sSetMotionTypeFunctorFactory

// @f4 0x142bfac10
namespace ns_atexit_GameScript_sSetPositionFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable
extern SetPositionFunctorFactory sSetPositionFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetPositionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6> (exit-time destructor of the global factory instance)
void SetPositionFunctorFactory_DestroyGlobal()
{
    sSetPositionFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x6);
    GameScript_DelayFunctorFactory_dtor(&sSetPositionFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sSetPositionFunctorFactory

// @f4 0x142bfac40
namespace ns_atexit_GameScript_sSetScaleFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11>
struct SetScaleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor[];  // ConcreteDelayFunctorFactory<SetScaleFunctor, 11> vftable
extern SetScaleFunctorFactory sSetScaleFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetScaleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetScaleFunctor,11> (exit-time destructor of the global factory instance)
void SetScaleFunctorFactory_DestroyGlobal()
{
    sSetScaleFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xb);
    GameScript_DelayFunctorFactory_dtor(&sSetScaleFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sSetScaleFunctorFactory

// @f4 0x142bfac70
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectREFRBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectREFRBindings

// @f4 0x142bfac80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectREFRBindings); }

// @f4 0x142bfac90
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESObjectREFRBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESObjectREFRBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESObjectREFRBindings

// @f4 0x142bfaca0
namespace ns_atexit_GameScript_sWaitFor3DFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable
extern WaitFor3DFunctorFactory sWaitFor3DFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24> (exit-time destructor of the global factory instance)
void WaitFor3DFunctorFactory_DestroyGlobal()
{
    sWaitFor3DFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x18);
    GameScript_DelayFunctorFactory_dtor(&sWaitFor3DFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sWaitFor3DFunctorFactory

// @f4 0x142bfacd0
namespace ns_atexit_GameScript_sWaitForResourceRecalcFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable
extern WaitForResourceRecalcFunctorFactory sWaitForResourceRecalcFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28> (exit-time destructor of the global factory instance)
void WaitForResourceRecalcFunctorFactory_DestroyGlobal()
{
    sWaitForResourceRecalcFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1c);
    GameScript_DelayFunctorFactory_dtor(&sWaitForResourceRecalcFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sWaitForResourceRecalcFunctorFactory
