// src/f4staging/f4blk_141b90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>

// @f4 0x141b970b0
namespace f4m_141b970b0 {
extern "C" void* DAT_142e144e8;
extern "C" void* DAT_142c4cc38;
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" volatile long DAT_145c08e70;

struct NiExtraData_141b970b0 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" NiExtraData_141b970b0* FUN_141b970b0(NiExtraData_141b970b0* self, uint32_t flags)
{
    self->vtable = &DAT_142e144e8;
    FUN_141b41e60(&self->vtable10);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b970b0

// @f4 0x141b97130
namespace f4m_141b97130 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiExtraData : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiExtraDataNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiExtraData>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiExtraDataNiPtrArray::Add(const NiPointer<NiExtraData>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiExtraData>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiExtraData>*>(data)[index]) NiPointer<NiExtraData>(item);
    }
    return index;
}
}   // namespace f4m_141b97130

// @f4 0x141b971a0
namespace f4m_141b971a0 {
struct NiPointerNiExtraData;  // NiPointer<NiExtraData>

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiPointerNiExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNiExtraDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<NiExtraData>) */);
}
}   // namespace f4m_141b971a0

// @f4 0x141b971e0
namespace f4m_141b971e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_141b971e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_141b971e0(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_141b971e0::FUN_141b971e0(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_141b971e0

// @f4 0x141b97280
namespace f4m_141b97280 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b97280(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141b97280(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141b97280

// @f4 0x141b974b0
namespace f4m_141b974b0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void FUN_141b94a40();
void FUN_141bb9a50(unsigned __int64, void*);
void FUN_141bba070(unsigned __int64);
void FUN_141bb9fe0(unsigned __int64);

void FUN_141b974b0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b94a40();
	FUN_141bb9a50(auiArg1, &apThis->k10);
	FUN_141bba070(auiArg1);
	FUN_141bb9fe0(auiArg1);
}
}   // namespace f4m_141b974b0

// @f4 0x141b97500
namespace f4m_141b97500 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct NiRefObject_141b97500
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
};

struct ExtraData_141b97500 { char pad[0x20]; };

struct Stream_141b97500;
struct Object_141b97500
{
    char pad00[0x18];
    NiRefObject_141b97500* held;    // 0x18
    ExtraData_141b97500* extra;     // 0x20
};

void FUN_141b94a50(Object_141b97500* self, Stream_141b97500* stream) throw();
uint32_t FUN_141bba200(Stream_141b97500* stream) throw();
ExtraData_141b97500* FUN_1401cdab0(void* memory, uint32_t count) throw();
void FUN_141b96c80(ExtraData_141b97500* extra, Stream_141b97500* stream, uint32_t count) throw();
NiRefObject_141b97500* FUN_141bba1a0(Stream_141b97500* stream) throw();

void FUN_141b97500(Object_141b97500* self, Stream_141b97500* stream)
{
    FUN_141b94a50(self, stream);
    uint32_t count = FUN_141bba200(stream);
    if (count)
    {
        if (!self->extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            self->extra = memory ? FUN_1401cdab0(memory, count) : 0;
        }
        FUN_141b96c80(self->extra, stream, count);
    }
    NiRefObject_141b97500* newObj = FUN_141bba1a0(stream);
    NiRefObject_141b97500* old = self->held;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->held = newObj;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
}
}   // namespace f4m_141b97500

// @f4 0x141b975d0
namespace f4m_141b975d0 {
class NiObjectNETStream;

// src: Gamebryo (NiObject: RegisterStreamables is vtable slot 29)
class NiObjectNETExtra {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool v29(NiObjectNETStream& stream);
};

// src: Gamebryo (NiStream: slot 7 registers a fixed string)
class NiObjectNETStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06();
    virtual bool v07(const void* name);
};

// src: RTTI (.?AVNiObjectNET@@); the fields this function registers
struct NiObjectNETStreamView {
    uint8_t unk00[0x10];
    uint8_t name[8];               // 10 (a BSFixedString)
    NiObjectNETExtra* controller;  // 18
    void* extraData;               // 20
};

bool FUN_141b94a60(NiObjectNETStreamView* object, NiObjectNETStream& stream);   // NiObject::RegisterStreamables
void FUN_141b96bd0(void* extraData, NiObjectNETStream& stream);                 // registers the extra data

// src: RTTI (slot 29 of NiObjectNET's vtable) and Gamebryo (NiObjectNET::RegisterStreamables): the base object, the
// name, the extra data and the controller.
bool RegisterStreamables(NiObjectNETStreamView* object, NiObjectNETStream& stream)
{
    if (!FUN_141b94a60(object, stream)) {
        return false;
    }
    if (!stream.v07(object->name)) {
        return false;
    }
    if (object->extraData) {
        FUN_141b96bd0(object->extraData, stream);
    }
    if (object->controller) {
        object->controller->v29(stream);
    }
    return true;
}
}   // namespace f4m_141b975d0

// @f4 0x141b97640
namespace f4m_141b97640 {
struct NiStream;
struct NiObjectNET;
struct NiExtraDataList;
struct NiTimeController;

void FUN_141b94a80(NiObjectNET* object, NiStream* stream);
void FUN_141bb9af0(NiStream* stream, void* name);
void FUN_141b96d70(NiExtraDataList* list, NiStream* stream);

// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Animation controller attached to an object; controllers form a chain.
struct NiTimeController
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual bool IsStreamable();  // slot 48

    uint8_t pad08[0x40 - 0x08];
    NiTimeController* next;  // 0x40
};

// Stream that objects save themselves into.
struct NiStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiTimeController* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryWriter* writer;  // 0x3a0
};

// Base of named scene objects.
struct NiObjectNET
{
    virtual void Slot0();

    void FUN_141b97640(NiStream* stream);

    uint8_t pad08[0x10 - 0x08];
    uint8_t name[0x08];               // 0x10
    NiTimeController* controllers;    // 0x18
    NiExtraDataList* extraData;       // 0x20
};

// Saves the base object, the name and the extra data (or an empty count),
// then links the first controller that is streamable.
void NiObjectNET::FUN_141b97640(NiStream* stream)
{
    FUN_141b94a80(this, stream);
    FUN_141bb9af0(stream, name);
    if (extraData)
    {
        FUN_141b96d70(extraData, stream);
    }
    else
    {
        NiBinaryWriter* writer = stream->writer;
        uint32_t count = 0;
        writer->position += writer->Write(&count, 4);
    }
    NiTimeController* controller = controllers;
    while (controller && !controller->IsStreamable())
        controller = controller->next;
    stream->SaveLinkID(controller);
}
}   // namespace f4m_141b97640

// @f4 0x141b976f0
namespace f4m_141b976f0 {
extern "C" bool FUN_141b94a90(void* self, void* other);
extern "C" int FUN_141ba6d10(void* self);

struct Cls_141b976f0 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
};

extern "C" bool FUN_141b976f0(Cls_141b976f0* self, Cls_141b976f0* other)
{
    if (!FUN_141b94a90(self, other)) {
        return false;
    }
    if (self->unk10 != other->unk10) {
        return false;
    }
    void* rbx = self->unk18;
    void* rdi = other->unk18;
    int ebp;
    if (rbx != nullptr) {
        ebp = FUN_141ba6d10(rbx);
    } else {
        ebp = 0;
    }
    int esi;
    if (rdi != nullptr) {
        esi = FUN_141ba6d10(rdi);
    } else {
        esi = 0;
    }
    if (ebp != esi) {
        return false;
    }
    while (rbx != nullptr && rdi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[0x1f])(rbx, rdi);
        if (!r) {
            return false;
        }
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x40);
        rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x40);
    }
    return true;
}
}   // namespace f4m_141b976f0

// @f4 0x141b977b0
namespace f4m_141b977b0 {
extern "C" void FUN_141b97ae0(void* self);
extern "C" void FUN_141b41e60(void* string);

extern "C" uint8_t DAT_142e14668[];
extern "C" uint8_t DAT_142c4cc38[];
extern "C" volatile long DAT_145c08e70;

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();

    volatile long m_uRefCount;  // 0x08
};

// The net object being destroyed.  src: reasoned name
struct NiObjectNET
{
    void* m_pVtable;        // 0x00
    uint64_t m_uField08;    // 0x08
    uint8_t m_auString10[8]; // 0x10
    RefObject* m_pField18;  // 0x18
};

// src: reasoned name — destroys the net object.
void FUN_141b977b0(NiObjectNET* self)
{
    self->m_pVtable = DAT_142e14668;
    FUN_141b97ae0(self);

    RefObject* object = self->m_pField18;
    if (object)
    {
        if (_InterlockedDecrement(&object->m_uRefCount) == 0)
            object->m_vfunc08();
    }

    FUN_141b41e60(self->m_auString10);

    self->m_pVtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141b977b0

// @f4 0x141b97810
namespace f4m_141b97810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b41ed0(void*);

void FUN_141b97810(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m10);
}
}   // namespace f4m_141b97810

// @f4 0x141b97820
namespace f4m_141b97820 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b41fc0(void*);

void FUN_141b97820(Object* apArg1)
{
    FUN_141b41fc0(&apArg1->m10);
}
}   // namespace f4m_141b97820

// @f4 0x141b97830
namespace f4m_141b97830 {
struct NamedEntry;

extern int FUN_141b42170(const char* const* name);
extern const char** FUN_141b966b0(NamedEntry* entry);
extern void FUN_141b966c0(NamedEntry* entry, const char* const* name);
extern bool FUN_141b97d50(void* registry, NamedEntry* entry);

// src: reasoned name (names an unnamed entry, or checks its name agrees, before adding it)
bool AddNamedEntry(void* registry, const char* const* name, NamedEntry* entry)
{
    if (!FUN_141b42170(name))
        return false;
    if (!entry)
        return false;
    if (!FUN_141b42170(FUN_141b966b0(entry)))
        FUN_141b966c0(entry, name);
    else if (*name != *FUN_141b966b0(entry))
        return false;
    return FUN_141b97d50(registry, entry);
}
}   // namespace f4m_141b97830

// @f4 0x141b978c0
namespace f4m_141b978c0 {
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142e147b4[];  // "ED%03u"
extern const char DAT_142e147c0[];  // "ExtraData"

// src: PDB 1.10.155
const struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: F4SE
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PDB 1.10.155
class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
};

// src: PDB 1.10.155
template <unsigned int SIZE>
class BSStaticStringT
{
public:
    BSStaticStringT()
        : pString(nullptr)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    char m_acBuffer[SIZE];
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
class NiObjectNET : public NiObject
{
public:
    bool AddExtraData(NiExtraData* pkExtra);

    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

void FUN_1400431d0(char* pcBuffer, size_t uiSize, const char* pcFormat, ...);  // BSsprintf
bool FUN_14042e700(void* pString, const char* pcText, size_t uiLength);       // BSStringT<char,256,FixedLengthMemoryManagementPol>::Set
unsigned short FUN_140693ef0(const NiObjectNET* pObject);                     // NiObjectNET::GetExtraDataSize
void* FUN_141b41d40(void* pString, const char* pcText);                       // BSFixedString::BSFixedString
void FUN_141b41e60(void* pString);                                            // BSFixedString::~BSFixedString
unsigned int FUN_141b42170(const void* pString);                              // BSFixedString::QLength
const BSFixedString* FUN_141b966b0(NiExtraData* pkExtra);                     // NiExtraData::GetName
void FUN_141b966c0(NiExtraData* pkExtra, const void* pkName);                 // NiExtraData::SetName
bool FUN_141b97d50(NiObjectNET* pObject, NiExtraData* pkExtra);               // NiObjectNET::InsertExtraData
void* FUN_141b98000(void* pString, const char* pcText);                       // BSStringT<char,256,FixedLengthMemoryManagementPol>::operator+=

bool NiObjectNET::AddExtraData(NiExtraData* pkExtra)
{
    if (pkExtra == nullptr)
        return false;

    if (FUN_141b42170(FUN_141b966b0(pkExtra)) == 0)
    {
        const char* pcName = pkExtra->GetRTTI()->m_pcName;
        if (pcName != nullptr && strlen(pcName) != 0)
        {
            unsigned __int16 usExtraDataSize = FUN_140693ef0(this);
            BSStaticStringT<256> tstring;
            char pcSuffix[6];
            FUN_1400431d0(pcSuffix, sizeof(pcSuffix), DAT_142e147b4, usExtraDataSize);

            const char* pcFound = strstr(pcName, DAT_142e147c0);
            unsigned int uiLength = (pcFound > pcName) ? (unsigned int)(pcFound - pcName) : 0;
            FUN_14042e700(&tstring, pcName, uiLength);
            FUN_141b98000(&tstring, pcSuffix);

            const char* pcText = (tstring.pString != nullptr) ? tstring.pString : (const char*)DAT_142c4bb83;
            BSFixedString kName;
            void* pkName = FUN_141b41d40(&kName, pcText);
            FUN_141b966c0(pkExtra, pkName);
            FUN_141b41e60(&kName);
        }
    }

    return FUN_141b97d50(this, pkExtra);
}
}   // namespace f4m_141b978c0

// @f4 0x141b97a10
namespace f4m_141b97a10 {
int FUN_141b42170(const char* s);
int FUN_141b982b0(void* target, const char* s);

struct Owner_FUN_141b97a10
{
    char pad0[0x20];
    void* target;   // 0x20

    int FUN_141b97a10(const char* name);
};

int Owner_FUN_141b97a10::FUN_141b97a10(const char* name)
{
    if (FUN_141b42170(name) && target)
        return FUN_141b982b0(target, name);
    return 0;
}
}   // namespace f4m_141b97a10

// @f4 0x141b97a60
namespace f4m_141b97a60 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;

    bool RemoveExtraData(const BSFixedString& key);
};

class NiExtraDataContainer {
    friend class NiObjectNET;
protected:
    bool RemoveExtra(const BSFixedString& key);
};

// src: PC_PDB_2019 0x141b97a60
bool NiObjectNET::RemoveExtraData(const BSFixedString& key)
{
    if (!key.QLength())
        return false;
    return extraData ? extraData->RemoveExtra(key) : false;
}
}   // namespace f4m_141b97a60

// @f4 0x141b97ae0
namespace f4m_141b97ae0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub_141b97ae0 {
    uint8_t unk00[0x18];
    BSReadWriteLock lock18;
};

struct Obj_141b97ae0 {
    uint8_t unk00[0x20];
    Sub_141b97ae0* ptr20;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1401cdb60(Sub_141b97ae0* s);
void FUN_141b0f450(MemoryManager* mm, uint32_t* p);
}

void FUN_141b97ae0(Obj_141b97ae0* self) {
    Sub_141b97ae0* s = self->ptr20;
    if (s) {
        {
            AutoWriteLock guard(&s->lock18);
        }
        FUN_1401cdb60(s);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(s, false);
        self->ptr20 = 0;
    }
}
}   // namespace f4m_141b97ae0

// @f4 0x141b97b70
namespace f4m_141b97b70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_141b97b70
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;
};

struct RefPtr_141b97b70
{
    RefPtr_141b97b70& operator=(RefObject_141b97b70* other)
    {
        RefObject_141b97b70* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefObject_141b97b70* object;
};

struct Child_141b97b70 : public RefObject_141b97b70
{
    char pad0C[0x40 - 0x10];
    RefPtr_141b97b70 owner;         // 0x40
};

struct Parent_141b97b70
{
    char pad00[0x18];
    RefPtr_141b97b70 child;         // 0x18
    void FUN_141b97b70(Child_141b97b70* newChild, void* unused);
};

void Parent_141b97b70::FUN_141b97b70(Child_141b97b70* newChild, void* unused)
{
    if (newChild)
    {
        newChild->owner = child.object;
        child = newChild;
    }
}
}   // namespace f4m_141b97b70

// @f4 0x141b97bf0
namespace f4m_141b97bf0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_141b97bf0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141b97bf0(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141b97bf0

// @f4 0x141b97d20
namespace f4m_141b97d20 {
class DispatchInterface141b97d20_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141b97d20(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141b97d20_1d*>(value1)->Invoke();
    return;
}
}   // namespace f4m_141b97d20

// @f4 0x141b97d50
namespace f4m_141b97d50 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1401cdab0(unsigned __int64, unsigned int);
void FUN_141b98220(unsigned __int64, unsigned __int64);

unsigned char FUN_141b97d50(Object* apThis, unsigned __int64 auiArg1)
{
	if (!auiArg1)
	{
	return 0;
	}
	if (!apThis->u20)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_1401cdab0(r1, 1);
	v0 = r2;
	}
	apThis->u20 = v0;
	}
	FUN_141b98220(apThis->u20, auiArg1);
	return 1;
}
}   // namespace f4m_141b97d50

// @f4 0x141b97e00
namespace f4m_141b97e00 {
// Walks the chain of objects starting at +0x18 (linked through +0x40) and returns the first one whose RTTI chain
// contains a_type, or null.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

class NiObject141b97e00
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();  // 10

	uint64_t unk08;       // 08
	uint64_t unk10;       // 10
	uint64_t unk18;       // 18
	uint64_t unk20;       // 20
	uint64_t unk28;       // 28
	uint64_t unk30;       // 30
	uint64_t unk38;       // 38
	NiObject141b97e00* next;  // 40
};

struct Chain141b97e00
{
	NiObject141b97e00* FUN_141b97e00(const NiRTTI* a_type);

	uint64_t unk00;       // 00
	uint64_t unk08;       // 08
	uint64_t unk10;       // 10
	NiObject141b97e00* first;  // 18
};

NiObject141b97e00* Chain141b97e00::FUN_141b97e00(const NiRTTI* a_type)
{
	for (NiObject141b97e00* object = first; object; object = object->next) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == a_type)
				return object;
		}
	}
	return 0;
}
}   // namespace f4m_141b97e00

// @f4 0x141b97e60
namespace f4m_141b97e60 {
void FUN_141b94e70();

void FUN_141b97e60(void)
{
    FUN_141b94e70();
    return;
}
}   // namespace f4m_141b97e60

// @f4 0x141b97e70
namespace f4m_141b97e70 {
class Cloning_141b97e70;

class Child_141b97e70
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Clone(Cloning_141b97e70* cloning);   // 0x100
};

class Cloning_141b97e70;
struct Other_141b97e70;

// src: RTTI (NiProperty, virtual slot 32: ProcessClone)
class NiProperty
{
public:
    char pad00[0x18];
    Child_141b97e70* child;       // 0x18
    Other_141b97e70* other;       // 0x20

    void FUN_141b97e70(Cloning_141b97e70* cloning);
};

void FUN_141b94ce0(NiProperty* self, Cloning_141b97e70* cloning);
void FUN_141b96910(Other_141b97e70* other, Cloning_141b97e70* cloning);

void NiProperty::FUN_141b97e70(Cloning_141b97e70* cloning)
{
    FUN_141b94ce0(this, cloning);
    if (other)
        FUN_141b96910(other, cloning);
    if (child)
        child->Clone(cloning);
}
}   // namespace f4m_141b97e70

// @f4 0x141b97ec0
namespace f4m_141b97ec0 {
extern "C" void FUN_141b96b10(void* dst, void* src);
extern "C" void FUN_141b97ae0(void* self);

struct Node_141b97ec0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_141b97ec0(Node_141b97ec0* self, Node_141b97ec0* other)
{
    void* otherPtr = other->unk20;
    if (otherPtr != nullptr) {
        void* selfPtr = self->unk20;
        if (selfPtr != nullptr) {
            FUN_141b96b10(selfPtr, otherPtr);
            FUN_141b97ae0(other);
            return;
        }
        other->unk20 = nullptr;
        self->unk20 = otherPtr;
    }
}
}   // namespace f4m_141b97ec0

// @f4 0x141b97f10
namespace f4m_141b97f10 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
void FUN_141b94ee0(Object* apThis);
extern void* DAT_142e14668[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141b97f10(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e14668;
	FUN_141b41ca0(&apThis->k10);
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141b97f10

// @f4 0x141b97fe0
namespace f4m_141b97fe0 {
void FUN_141b98000(void* apThis);

void* FUN_141b97fe0(void* apThis)
{
	FUN_141b98000(apThis);
	return apThis;
}
}   // namespace f4m_141b97fe0
