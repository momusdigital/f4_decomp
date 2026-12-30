// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <vector>
#include <stddef.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdexcept>
#include "shared/CountedList.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/Point3.h"
#include "shared/SortedRange.h"
#include "NiObjectNET.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "SEX.h"
#include "shared/TESDataHandler.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"
#include "NiTransform.h"
#include "ENUM_FORM_ID.h"
#include "shared/Visitor.h"
#include "types/NiRTTI.h"
#include "types/BSFaceGenModel.h"
#include "types/BGSColorForm.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESRace.h"
#include "types/hclBSWorld.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSFaceGenModelExtraData.h"
#include "types/BGSHeadPart.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1406877b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenUtils_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenUtils_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenUtils_lambda_3917b636_operator_call

// @f4 0x140687800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenUtils_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_4b841932_operator_call

// @f4 0x140687850  shared/facegen/BSFaceGenUtils.cpp:3575
namespace ns_BSFaceGenUtils_FaceGenData_ctor {
struct FaceGenData
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x200];
	unsigned int u234;
};
void BSFaceGenUtils_FaceGenData_Reset(FaceGenData* apThis);

FaceGenData* BSFaceGenUtils_FaceGenData_ctor(FaceGenData* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u234 = 0;
	BSFaceGenUtils_FaceGenData_Reset(apThis);
	return apThis;
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_ctor

// @f4 0x140687890  shared/facegen/BSFaceGenUtils.cpp:3583
namespace ns_BSFaceGenUtils_FaceGenData_FindLayer {
// src: reasoned - scans 128 slots until the four key/page pairs agree.

struct Obj;

struct ID
{
    unsigned int m_lo;
    unsigned int m_hi;
    unsigned int m_value;
};

struct Obj
{
    char m_pad0[0x48];
    unsigned int m_count;
    char m_pad1[0x14];
    const unsigned int* m_table;
};

struct FaceGenData
{
    void* m_unknown;
    Obj* m_pages[4];
    int FindLayer(const ID* keys);
};

int FaceGenData::FindLayer(const ID* apLayer)
{
    for (unsigned int i = 0; i < 0x80; ++i)
    {
        bool ok = true;
        unsigned long long offset = (unsigned long long)i * 0xc;

        const unsigned int* k = &apLayer[0].m_value;
        Obj** page = m_pages;

        for (int j = 0; j < 4; ++j, k += 3, ++page)
        {
            Obj* obj = *page;

            if (!obj)
            {
                unsigned long long key = ((unsigned long long)k[-1] << 32) | k[-2];
                ok = ok & (key == 0) & (k[0] == 0);
            }
            else if (obj->m_count <= i)
            {
                ok = false;
            }
            else
            {
                const unsigned int* t = (const unsigned int*)((const char*)obj->m_table + offset);
                unsigned long long key = ((unsigned long long)k[-1] << 32) | k[-2];
                unsigned long long tkey = ((unsigned long long)t[1] << 32) | t[0];
                ok = ok & (tkey == key) & (t[2] == k[0]);
            }
        }

        if (ok)
            return (int)i;
    }

    return -1;
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_FindLayer

// @f4 0x140687a00  shared/facegen/BSFaceGenUtils.cpp:3661
namespace ns_BSFaceGenUtils_FaceGenData_Reset {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BSFaceGenUtils_FaceGenData_Reset(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self + 0x30) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x234) = 0;
    const uint64_t callResult411 = memset_2((self + 0x34), 0, 0x200);
    uint64_t loopValue1 = callResult411;
    uint64_t loopValue2 = (self + 8);
    uint64_t loopValue3 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x4));
    for (;;) {
        const uint64_t value531 = *reinterpret_cast<const uint64_t*>(loopValue2);
        if (!(value531 == 0)) {
            *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
            const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
            if (!(atomicValue641 != 0)) {
                const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value531);
                loopValue1 = value701;
                const uint64_t callResult731 = reinterpret_cast<NiRefObject*>(value531)->DeleteThis();
                loopValue1 = callResult731;
            }
        }
        loopValue2 = (loopValue2 + 8);
        loopValue3 = (loopValue3 - 1);
        if (!(loopValue3 != 0)) {
            break;
        }
    }
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_Reset

// @f4 0x140687a70  shared/facegen/BSFaceGenUtils.cpp:184
namespace ns_BSFaceGenUtils_GetFaceGenMorphText {
// A fixed string with an inline character pointer.  src: RTTI
class BSFixedString
{
public:
    const char* value;
    __declspec(nothrow) BSFixedString(const char* text);
};

struct NameEntry
{
    BSFixedString name; // +0x00
    uint64_t      unk08; // +0x08
};

extern NameEntry BSFaceGenMorphData_Morphs[0x36];
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern "C" void atexit_atonexit(void (*fn)());
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();

// Looks up the name record for an index, or the lazily created fallback record.
BSFixedString* BSFaceGenUtils_GetFaceGenMorphText(uint32_t auiWhich)
{
    if (auiWhich < 0x36)
        return &BSFaceGenMorphData_Morphs[auiWhich].name;

    const char* fallback = str_empty;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        ::new (&BSFixedString_QEmptyString_empty) BSFixedString(fallback);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    return &BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenMorphText

// @f4 0x140687ae0  shared/facegen/BSFaceGenUtils.cpp:167
namespace ns_BSFaceGenUtils_GetFaceGenMorphFromText {
// Interned string: the pool pointer is the identity of the text.  // src: PDB 1.10.155
struct BSFixedString
{
    const char* pData;
};

// One entry of the face morph name table: the interned name first, 16 bytes per entry.
// src: reasoned from the caller and the table stride
struct FaceGenMorphName
{
    const char* pData;
    const char* pName;
};

extern FaceGenMorphName BSFaceGenMorphData_Morphs[54];

void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void BSFixedString_dtor(BSFixedString* apString);

namespace BSFaceGenUtils
{
int GetFaceGenMorphFromText(const char* apText);
}

// Maps a face morph name to its morph index; -1 when the text is not a morph name.
// src: PDB 1.10.155 BSFaceGenUtils::GetFaceGenMorphFromText
int BSFaceGenUtils::GetFaceGenMorphFromText(const char* apText)
{
    uint32_t index = 0xFFFFFFFF;
    if (apText != nullptr)
    {
        BSFixedString compare;
        BSFixedString_ctor_char(&compare, apText);
        for (uint32_t i = 0; i < 54; ++i)
        {
            if (index != 0xFFFFFFFF)
                break;
            if (BSFaceGenMorphData_Morphs[i].pData == compare.pData)
                index = i;
        }
        BSFixedString_dtor(&compare);
    }
    return index;
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenMorphFromText

// @f4 0x140687c80  shared/facegen/BSFaceGenUtils.cpp:821
namespace ns_BSFaceGenUtils_LoadFaceGenMorphData {
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFaceGenDB_TRI_Demand(void* self, void* a, void* b);

struct BSFaceGenModelMeshData {
    uint8_t unk00[0x18];
};


struct Param {
    BSFixedString str;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
};

extern "C" void BSFaceGenUtils_LoadFaceGenMorphData(BSFaceGenModelMeshData* apMeshData, char* apTRIFilename, bool abHair)
{
    if (apTRIFilename == nullptr) {
        return;
    }
    if (*apTRIFilename != 0) {
        uint8_t* rax = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(apMeshData) + 0x10);
        uint16_t ebx = *reinterpret_cast<uint16_t*>(rax + 0x164);
        Param args;
        BSFixedString_ctor_char(&args.str, nullptr);
        args.unk08 = ebx;
        args.unk0c = abHair;
        args.unk0d = 0;
        args.unk0e = 0;
        BSFaceGenDB_TRI_Demand(apTRIFilename, reinterpret_cast<uint8_t*>(apMeshData) + 0x18, &args);
        BSFixedString_dtor(&args.str);
    }
}
}   // namespace ns_BSFaceGenUtils_LoadFaceGenMorphData

// @f4 0x140687d10  shared/facegen/BSFaceGenUtils.cpp:836
namespace ns_BSFaceGenUtils_GetFaceGenMorphData {
class BSTriShape;
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
};

extern unsigned char BSFaceGenModelExtraData_sTag[];
void* NiObjectNET_GetExtraData(void*, void*);
int BSFaceGenModel_GetMorph(void*, void*);

static __forceinline void Help_1(void* __restrict apArg1, Object*& value2)
{
    if (apArg1 != 0)
    {
        value2 = (Object*)NiObjectNET_GetExtraData(apArg1, BSFaceGenModelExtraData_sTag);
    }
    else
    {
        value2 = 0;
    }
}

static __forceinline bool Cond_1(Object* value2)
{
    return value2 != 0;
}

static inline void Help_2(Object2*& value4)
{
    if (value4 != 0)
    {
        unsigned long count0;
        count0 = _InterlockedDecrement((long*)&value4->m8);
        if (count0 == 0)
        {
            ((void (__fastcall *)(Object2*))(((void**)((&value4->m0)[0])))[1])(value4);
        }
    }
}

static __forceinline bool Cond_2(Object* value2)
{
    return ((value2) != 0);
}

static __forceinline void Help_3(Object2* value4)
{
    Help_2(value4);
}

void* BSFaceGenUtils_GetFaceGenMorphData(BSTriShape* apGeom)
{

    Object* value2;
    void* spmorph;


    Help_1(apGeom, value2);
    spmorph = 0;
    if (value2 != 0)
    {
        void* hoist0 = (&value2->m18)[0];
        if (hoist0 != 0)
        {
            BSFaceGenModel_GetMorph(hoist0, &spmorph);
        }
    }
    Object2* value4 = (Object2*)spmorph;
    Help_3(value4);
    return value4;
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenMorphData

// @f4 0x140687d80  shared/facegen/BSFaceGenUtils.cpp:853
namespace ns_BSFaceGenUtils_GetFaceGenMorphDataHead {
// addr: 0x140687d80
// src: reasoned; PC_PDB_2019 0x140687d80 (BSFaceGenUtils::GetFaceGenMorphDataHead, param apGeom)


struct NiObject {
    virtual ~NiObject();
    virtual void DeleteThis() throw();
    virtual const NiRTTI* GetRTTI() const throw();
    long m_uiRefCount;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            NiObject* ref = m_pObject;
            long n = _InterlockedDecrement(&ref->m_uiRefCount);
            if (n == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSFaceGenMorphData : NiObject {
};

struct BSFaceGenModelExtraData {
    char pad00[0x18];
    BSFaceGenModel* m_spModel;
};

BSFaceGenModelExtraData* NiObjectNET_GetExtraData(const NiObjectNET* apThis, const BSFixedString& kName) throw();
bool BSFaceGenModel_GetMorph(const BSFaceGenModel* apThis, NiPointer<BSFaceGenMorphData>& aspMorph) throw();

extern BSFixedString BSFaceGenModelExtraData_sTag;
extern NiRTTI BSFaceGenMorphDataHead_ms_RTTI;

BSFaceGenMorphData* BSFaceGenUtils_GetFaceGenMorphDataHead(NiObjectNET* apGeom) {
    BSFaceGenModelExtraData* pExtra = apGeom ? NiObjectNET_GetExtraData(apGeom, BSFaceGenModelExtraData_sTag) : 0;
    BSFaceGenMorphData* pMorph;
    {
        NiPointer<BSFaceGenMorphData> spMorph;
        spMorph.m_pObject = 0;
        if (pExtra && pExtra->m_spModel) {
            BSFaceGenModel_GetMorph(pExtra->m_spModel, spMorph);
        }
        pMorph = spMorph.m_pObject;
    }
    bool bIsHead;
    if (!pMorph) {
        bIsHead = false;
    } else {
        bIsHead = pMorph->GetRTTI() == &BSFaceGenMorphDataHead_ms_RTTI;
    }
    return bIsHead ? pMorph : 0;
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenMorphDataHead

// @f4 0x140687e10  shared/facegen/BSFaceGenUtils.cpp:863
namespace ns_BSFaceGenUtils_GetFaceGenMorphDataHair {
// addr: 0x140687e10
// src: reasoned; PC_PDB_2019 0x140687e10 (BSFaceGenUtils::GetFaceGenMorphDataHair, param apGeom)


struct NiObject {
    virtual ~NiObject();
    virtual void DeleteThis() throw();
    virtual const NiRTTI* GetRTTI() const throw();
    long m_uiRefCount;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            NiObject* ref = m_pObject;
            long n = _InterlockedDecrement(&ref->m_uiRefCount);
            if (n == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSFaceGenMorphData : NiObject {
};

struct BSFaceGenModelExtraData {
    char pad00[0x18];
    BSFaceGenModel* m_spModel;
};

BSFaceGenModelExtraData* NiObjectNET_GetExtraData(const NiObjectNET* apThis, const BSFixedString& kName) throw();
bool BSFaceGenModel_GetMorph(const BSFaceGenModel* apThis, NiPointer<BSFaceGenMorphData>& aspMorph) throw();

extern BSFixedString BSFaceGenModelExtraData_sTag;
extern NiRTTI BSFaceGenMorphDataHair_ms_RTTI;

BSFaceGenMorphData* BSFaceGenUtils_GetFaceGenMorphDataHair(NiObjectNET* apGeom) {
    BSFaceGenModelExtraData* pExtra = apGeom ? NiObjectNET_GetExtraData(apGeom, BSFaceGenModelExtraData_sTag) : 0;
    BSFaceGenMorphData* pMorph;
    {
        NiPointer<BSFaceGenMorphData> spMorph;
        spMorph.m_pObject = 0;
        if (pExtra && pExtra->m_spModel) {
            BSFaceGenModel_GetMorph(pExtra->m_spModel, spMorph);
        }
        pMorph = spMorph.m_pObject;
    }
    bool bIsHair;
    if (!pMorph) {
        bIsHair = false;
    } else {
        bIsHair = pMorph->GetRTTI() == &BSFaceGenMorphDataHair_ms_RTTI;
    }
    return bIsHair ? pMorph : 0;
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenMorphDataHair

// @f4 0x140687ea0  shared/facegen/BSFaceGenUtils.cpp:872
namespace ns_BSFaceGenUtils_GetFaceGenAnimationData {
struct NiRTTI {
    const char* name;
    const NiRTTI* base;

    bool IsKindOf(const NiRTTI& type) const
    {
        for (const NiRTTI* current = this; current; current = current->base) {
            if (current == &type)
                return true;
        }
        return false;
    }
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

private:
    uint32_t refCount;
};

class NiExtraData : public NiObject {};
class BSFaceGenAnimationData : public NiExtraData {};
extern "C" const NiRTTI BSFaceGenAnimationData_ms_RTTI; // BSFaceGenAnimationData RTTI.



template <class T> class NiPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

class NiExtraDataContainer {
public:
    unsigned int GetSize() const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(Lock);
        return ExtraA.size;
    }

    NiExtraData* GetAt(unsigned short index) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(Lock);
        return ExtraA[index].get();
    }

private:
    BSTArray<NiPointer<NiExtraData> > ExtraA;
    mutable BSReadWriteLock Lock;
};

class NiObjectNET : public NiObject {
public:
    unsigned short GetExtraDataSize() const { return pExtra ? static_cast<unsigned short>(pExtra->GetSize()) : 0; }
    NiExtraData* GetExtraDataAt(unsigned short index) const { return pExtra ? pExtra->GetAt(index) : 0; }

private:
    const void* m_kName;
    NiObject* m_spControllers;
    NiExtraDataContainer* pExtra;
};

class BSTriShape : public NiObjectNET {};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140687ea0
BSFaceGenAnimationData* GetFaceGenAnimationData(BSTriShape* apGeom)
{
    BSFaceGenAnimationData* result = 0;
    if (apGeom) {
        if (const unsigned short count = apGeom->GetExtraDataSize()) {
            for (unsigned short i = 0; !result && i < count; ++i) {
                NiExtraData* extra = apGeom->GetExtraDataAt(i);
                if (extra) {
                    const NiRTTI* rtti = extra->GetRTTI();
                    result = rtti->IsKindOf(BSFaceGenAnimationData_ms_RTTI) ? static_cast<BSFaceGenAnimationData*>(extra) : 0;
                }
            }
        }
    }
    return result;
}
}
}   // namespace ns_BSFaceGenUtils_GetFaceGenAnimationData

// @f4 0x140687fe0  shared/facegen/BSFaceGenUtils.cpp:234
namespace ns_BSFaceGenUtils_InitFaceGenCoord {
extern "C" void std_vector_float_std_allocator_float_resize(void* self, uint32_t value);

struct Cls {
    uint8_t unk00[0x18];
    uint32_t field18;
    uint32_t field1c;
    uint8_t unk20[0x18];
    uint32_t field38;
    uint32_t field3c;
    uint8_t unk40[0x18];
    uint32_t field58;
    uint32_t field5c;
};

extern "C" void BSFaceGenUtils_InitFaceGenCoord(Cls* arCoord)
{
    arCoord->field18 = 0x32;
    arCoord->field1c = 1;
    std_vector_float_std_allocator_float_resize(arCoord, 0x32);
    Cls* p2 = reinterpret_cast<Cls*>(&arCoord->unk20[0]);
    p2->field18 = 0x1e;
    p2->field1c = 1;
    std_vector_float_std_allocator_float_resize(p2, 0x1e);
    Cls* p3 = reinterpret_cast<Cls*>(&arCoord->unk40[0]);
    p3->field18 = 0x32;
    p3->field1c = 1;
    std_vector_float_std_allocator_float_resize(p3, 0x32);
}
}   // namespace ns_BSFaceGenUtils_InitFaceGenCoord

// @f4 0x140688050  shared/facegen/BSFaceGenUtils.cpp:243
namespace ns_BSFaceGenUtils_ResetFaceGenCoord {
extern "C" void std_vector_float_std_allocator_float_resize(void* self, uint32_t count);
extern "C" void* memset_2(void* dest, int value, size_t size);

struct Cls {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0x18];
    uint32_t unk38;
    uint32_t unk3c;
    void* unk40;
    uint8_t unk48[0x10];
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void BSFaceGenUtils_ResetFaceGenCoord(Cls* arCoord)
{
    arCoord->unk18 = 0x32;
    arCoord->unk1c = 1;
    std_vector_float_std_allocator_float_resize(arCoord, 0x32);
    Cls* p20 = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(arCoord) + 0x20);
    p20->unk18 = 0x1e;
    p20->unk1c = 1;
    std_vector_float_std_allocator_float_resize(p20, 0x1e);
    arCoord->unk58 = 0x32;
    arCoord->unk5c = 1;
    std_vector_float_std_allocator_float_resize(&arCoord->unk40, 0x32);
    uint32_t r8d = arCoord->unk1c * arCoord->unk18;
    memset_2(arCoord->unk00, 0, static_cast<size_t>(r8d) << 2);
    uint32_t r8d2 = arCoord->unk5c * arCoord->unk58;
    memset_2(arCoord->unk40, 0, static_cast<size_t>(r8d2) << 2);
}
}   // namespace ns_BSFaceGenUtils_ResetFaceGenCoord

// @f4 0x1406880f0  shared/facegen/BSFaceGenUtils.cpp:193
namespace ns_BSFaceGenUtils_CoordsEqual {
// src: PC_PDB_2019 0x1406880f0
template <class T> class FR2MatrixVTC
{
public:
    T* m_pData;
    char pad08[0x10];
    unsigned int m_uiRows; // +0x18
    unsigned int m_uiCols; // +0x1c
    bool operator==(const FR2MatrixVTC& other) const
    {
        if (other.m_uiRows != m_uiRows || other.m_uiCols != m_uiCols)
            return false;
        if (!m_uiRows || !m_uiCols)
            return true;
        return memcmp(m_pData, other.m_pData, (unsigned __int64)m_uiCols * m_uiRows * sizeof(T)) == 0;
    }
};

namespace BSFaceGenUtils
{
    bool CoordsEqual(const FR2MatrixVTC<float> (*a)[2][2], const FR2MatrixVTC<float> (*b)[2][2]);
}

bool BSFaceGenUtils::CoordsEqual(const FR2MatrixVTC<float> (*apCoord1)[2][2], const FR2MatrixVTC<float> (*apCoord2)[2][2])
{
    bool bEqual = true;
    if (apCoord1 != apCoord2)
    {
        for (int i = 0; bEqual && i < 2; i++)
        {
            for (int j = 0; bEqual && j < 2; j++)
                bEqual = (*apCoord1)[i][j] == (*apCoord2)[i][j];
        }
    }
    return bEqual;
}
}   // namespace ns_BSFaceGenUtils_CoordsEqual

// @f4 0x1406881b0  shared/facegen/BSFaceGenUtils.cpp:253
namespace ns_BSFaceGenUtils_CopyFaceGenCoord {
template <class T> class FR2MatrixVTC {
public:
    unsigned int Rows() const { return nrows; }
    unsigned int Columns() const { return ncols; }

    void SetSize(int rows, int columns)
    {
        nrows = rows;
        ncols = columns;
        data.resize(rows * columns);
    }

    FR2MatrixVTC& operator=(const FR2MatrixVTC& other)
    {
        if (this != &other) {
            const unsigned int rows = other.nrows;
            nrows = rows;
            const unsigned int columns = other.ncols;
            ncols = columns;
            unsigned int count = columns;
            count *= rows;
            data.resize(count);
            const unsigned int destinationColumns = ncols;
            memcpy(data.data(), other.data.data(), static_cast<size_t>(destinationColumns * nrows) * sizeof(T));
        }
        return *this;
    }

private:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x1406881b0
void CopyFaceGenCoord(const FR2MatrixVTC<float> (&arCopyFromCoord)[2][2], FR2MatrixVTC<float> (&arCopyToCoord)[2][2],
                      bool abGeometryOnly, bool abTextureOnly)
{
    for (int group = 0; group < 2; ++group) {
        for (int component = 0; component < 2; ++component) {
            const FR2MatrixVTC<float>& from = arCopyFromCoord[group][component];
            FR2MatrixVTC<float>& to = arCopyToCoord[group][component];
            if (from.Rows() && from.Columns()) {
                to.SetSize(static_cast<int>(from.Rows()), static_cast<int>(from.Columns()));
                if ((abGeometryOnly && group == 0) || (abTextureOnly && group == 1) || abGeometryOnly == abTextureOnly) {
                    to = from;
                }
            } else {
                to.SetSize(0, 0);
            }
        }
    }
}
}
}   // namespace ns_BSFaceGenUtils_CopyFaceGenCoord

// @f4 0x1406886e0  shared/facegen/BSFaceGenUtils.cpp:358
namespace ns_BSFaceGenUtils_OffsetFaceGenCoord {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char *);
}

struct FloatVector : std::_Container_base0 {
    float *begin, *end, *limit;
    void std_vector_float_std_allocator_float_resize(size_t count);
    void std_vector_float_std_allocator_float_Reallocate(size_t capacity);

    void clear() {
        _Orphan_all();
        end = begin;
    }
    size_t growthCapacity(size_t needed) const {
        size_t capacity = limit - begin;
        capacity = size_t(-1) / sizeof(float) - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < needed)
            capacity = needed;
        return capacity;
    }
    void grow(size_t count) {
        if (size_t(limit - end) < count) {
            size_t size = end - begin;
            if (size_t(-1) / sizeof(float) - size < count)
                std::_Xlength_error("vector<T> too long");
            std_vector_float_std_allocator_float_Reallocate(growthCapacity(size + count));
        }
    }
    bool contains(const float *element) const { return element < end && begin <= element; }
    void push_back(float &&value) {
        if (contains(&value)) {
            size_t index = &value - begin;
            if (end == limit)
                grow(1);
            new (end) float(begin[index]);
        } else {
            if (end == limit)
                grow(1);
            new (end) float(value);
        }
        ++end;
    }
};

struct FaceMatrix {
    FloatVector data;
    unsigned rows, cols;

    void resize(int r, int c) {
        rows = r;
        cols = c;
        data.std_vector_float_std_allocator_float_resize(r * c);
    }
    FaceMatrix &operator=(const FaceMatrix &source) {
        if (this != &source) {
            rows = source.rows;
            cols = source.cols;
            data.std_vector_float_std_allocator_float_resize(cols * rows);
            memcpy(data.begin, source.data.begin, sizeof(float) * (cols * rows));
        }
        return *this;
    }
};
struct FaceCoordinates {
    FaceMatrix matrices[2][2];
};

// src: REASONED from the adjacent facial matrix blend and the per-element subtraction.
void BSFaceGenUtils_OffsetFaceGenCoord(const FaceCoordinates &arCopyCoordOld, const FaceCoordinates &arCopyCoordNew,
                   FaceCoordinates &arCopyToCoord, bool abNoTextureOffset) {
    for (ptrdiff_t group = 0; group < 2; ++group) {
        for (ptrdiff_t part = 0; part < 2; ++part) {
            const FaceMatrix &a = arCopyCoordOld.matrices[group][part];
            FaceMatrix &out = arCopyToCoord.matrices[group][part];
            int rows = a.rows, cols = a.cols;
            if (!rows)
                cols = 0;
            else if (!cols)
                rows = 0;
            out.resize(rows, cols);
            if (!rows || !cols)
                continue;
            if (group == 1 && abNoTextureOffset) {
                arCopyToCoord.matrices[1][part] = arCopyCoordOld.matrices[1][part];
            } else {
                out.data.clear();
                for (unsigned i = 0; i < unsigned(rows * cols); ++i)
                    out.data.push_back(arCopyCoordNew.matrices[group][part].data.begin[i] - a.data.begin[i]);
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_OffsetFaceGenCoord

// @f4 0x140689110  shared/facegen/BSFaceGenUtils.cpp:515
namespace ns_BSFaceGenUtils_GetAsNearestDetailDDSFile {
// src: PC_PDB_2019 (enum name)
enum SEX
{
    SEX_NONE = -1,   // src: reasoned name
    SEX_MALE = 0,    // src: reasoned name
    SEX_FEMALE = 1,  // src: reasoned name
    SEX_TOTAL = 2    // src: reasoned name
};

namespace BSResource {
    // src: PC_PDB_2019 (class name)
    struct ID {
        uint32_t file;  // src: modding community
        uint32_t ext;   // src: modding community
        uint32_t dir;   // src: modding community
    };
}

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSTextureDB {
    // src: PC_PDB_2019 0x141c96fb0
    bool GetDBID(const char* path, BSResource::ID& id);
}

namespace BSFaceGenUtils {
    const char* GetAsNearestDetailDDSFile(char* buffer, SEX sex, uint32_t age, const char* path);
}

// Builds the path of the face detail texture for a sex and age, falling back to the nearest lower age (in steps of
// ten years) that has a texture. Returns the buffer, or null when no texture exists.
// src: PC_PDB_2019 0x140689110
const char* BSFaceGenUtils::GetAsNearestDetailDDSFile(char* apDest, SEX aeSex, uint32_t auiAge, const char* apModel)
{
    const char* result = 0;
    BSResource::ID scratchID = { 0, 0, 0 };
    char sexChar = 'M';
    if (apModel && auiAge <= 100 && aeSex < SEX_TOTAL && aeSex != SEX_NONE) {
        char porigFilename[260];
        strcpy_s(porigFilename, sizeof(porigFilename), apModel);
        char* extension = strrchr(porigFilename, '.');
        if (extension) {
            *extension = '\0';
            if (aeSex == SEX_FEMALE) {
                sexChar = 'F';
            }
            FormatTextBuffer(apDest, 260, "Textures\\%s%c%u.dds", porigFilename, sexChar, auiAge);
            if (BSTextureDB::GetDBID(apDest, scratchID)) {
                return apDest;
            }
            uint32_t nearestAge = auiAge / 10 * 10;
            do {
                FormatTextBuffer(apDest, 260, "Textures\\%s%c%u.dds", porigFilename, sexChar, nearestAge);
                if (BSTextureDB::GetDBID(apDest, scratchID)) {
                    result = apDest;
                }
                nearestAge -= 10;
            } while (!result && nearestAge);
        }
    }
    return result;
}
}   // namespace ns_BSFaceGenUtils_GetAsNearestDetailDDSFile

// @f4 0x140689380  shared/facegen/BSFaceGenUtils.cpp:601
namespace ns_BSFaceGenUtils_DuplicateFaceTintData {
namespace BGSCharacterTint {
struct Entry;
}

struct Entry {
    uint8_t data[1];
};

struct TintEntryArray {
    Entry** data;
    uint32_t capacity;
    uint8_t pad0c[4];
    uint32_t size;
    uint8_t pad14[4];
};

struct AllocatorFunctorVtable;
struct HeapAllocatorFunctorVtable;

extern AllocatorFunctorVtable BSTArrayBase_IAllocatorFunctor_vftable;
extern HeapAllocatorFunctorVtable BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

extern "C" Entry* BGSCharacterTint_Entry_Clone(Entry* entry);
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, void* functor, uint32_t capacity, int64_t elementSize);

struct BSFaceGenUtils {
    static void DuplicateFaceTintData(TintEntryArray const& arOriginal, TintEntryArray& arDuplicate);
};

// src: PC_PDB_2019 0x140689380
void BSFaceGenUtils::DuplicateFaceTintData(TintEntryArray const& arOriginal, TintEntryArray& arDuplicate)
{
    uint32_t index = 0;
    if (arOriginal.size <= index)
        return;

    void* baseFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
    void* heapFunctor = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    do
    {
        Entry* source = arOriginal.data[index];
        Entry* cloned = BGSCharacterTint_Entry_Clone(source);

        void* functor[2];
        functor[0] = heapFunctor;
        functor[1] = &arDuplicate;
        auto t1 = arDuplicate.capacity;
        uint32_t added = BSTArrayBase_AddUninitialized((BSTArrayBase*)((int8_t*)&arDuplicate + 0x10), functor, t1, 8);
        functor[0] = baseFunctor;

        if (0xFFFFFFFF != added)
        {
            uint32_t slotIndex;
            slotIndex = added;
            Entry** data;
            data = arDuplicate.data;
            Entry** slot = slotIndex + data;
            if (slot)
                *slot = cloned;
        }

        ++index;
    } while (index < (&arOriginal.size)[0]);
}
}   // namespace ns_BSFaceGenUtils_DuplicateFaceTintData

// @f4 0x140689440  shared/facegen/BSFaceGenUtils.cpp:614
namespace ns_BSFaceGenUtils_GenerateMipmapLevels {
namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140689440
void GenerateMipmapLevels(unsigned char *apucPixelBuffer, unsigned int auiDimensions,
                          unsigned int auiMipmapLevels) {
  unsigned char *destination = apucPixelBuffer + 4 * auiDimensions * auiDimensions;
  unsigned char *source = apucPixelBuffer;
  for (unsigned int level = 0; level < auiMipmapLevels; ++level) {
    unsigned char *levelSource = source;
    unsigned char *levelDestination = destination;
    const unsigned int previousWidth = auiDimensions;
    auiDimensions >>= 1;
    const unsigned int stride = previousWidth * 4;
    if (previousWidth == 1) {
      const unsigned char *pair = levelSource;
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[0] + pair[4]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[1] + pair[5]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[2] + pair[6]) / 2u);
      *levelDestination++ =
          static_cast<unsigned char>((levelSource[3] + pair[7]) / 2u);
      levelSource += 8;
    } else {
      for (unsigned int y = 0; y < auiDimensions; ++y) {
        for (unsigned int x = 0; x < auiDimensions; ++x) {
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[0] + levelSource[4] + levelSource[stride] +
               levelSource[stride + 4]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[1] + levelSource[5] + levelSource[stride + 1] +
               levelSource[stride + 5]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[2] + levelSource[6] + levelSource[stride + 2] +
               levelSource[stride + 6]) /
              4u);
          *levelDestination++ = static_cast<unsigned char>(
              (levelSource[3] + levelSource[7] + levelSource[stride + 3] +
               levelSource[stride + 7]) /
              4u);
          levelSource += 8;
        }
        levelSource += stride;
      }
    }
    source = levelSource;
    destination = levelDestination;
  }
}
}
}   // namespace ns_BSFaceGenUtils_GenerateMipmapLevels

// @f4 0x1406896f0  shared/facegen/BSFaceGenUtils.cpp:695
// Reasoned: BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor with a true flag passed by address.
struct BSFaceGenUtils_CopyBaseVertsToBackBuffer_Object
{
    void* BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor(const bool* flag);
    void* BSFaceGenUtils_CopyBaseVertsToBackBuffer();
};

void* BSFaceGenUtils_CopyBaseVertsToBackBuffer_Object::BSFaceGenUtils_CopyBaseVertsToBackBuffer()
{
    bool flag = true;
    return BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor(&flag);
}

// @f4 0x140689ba0  shared/facegen/BSFaceGenUtils.cpp:1947
// Returns the fixed value 0x1400; what the value means is not known yet.
int BSFaceGenUtils_QCustomizationBufferSize()
{
    return 0x1400;
}

// @f4 0x14068aa60  shared/facegen/BSFaceGenUtils.cpp:2448
namespace ns_BSFaceGenUtils_PollFaceCustomizationLoads {
template <class T> class NiPointer {
public:
    T* ptr;
};
class NiTexture;
namespace BSTextureArray {
class StaticTexture {
public:
    bool PollLoadSlices() const;
};
}
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct FileID { uint32_t file, ext; };
struct ID : FileID { uint32_t dir; };
struct EntryBase {
    ID id;
    volatile long control;
    enum State { kQueued = 0x10000000, kLoading = 0x20000000 };
    State GetState() const { return static_cast<State>(control & 0x70000000); }
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class E, class DB> class RHandleType {
public:
    E* entry;
    bool IsLoading() const
    {
        bool pending = false;
        if (entry) {
            const EntryBase::State state = entry->GetState();
            pending = state == EntryBase::kQueued || state == EntryBase::kLoading;
        }
        return pending;
    }
};
}
namespace BSFaceGenUtils {
typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> > TextureTraits;
typedef BSResource::Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;
class FaceGenData {
public:
    unsigned refCount;
    NiPointer<BSTextureArray::StaticTexture> textures[4];
    BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > texture;
};

// src: PC_PDB_2019 0x14068aa60
bool PollFaceCustomizationLoads(const FaceGenData& arFaceGenData)
{
    bool ready = !arFaceGenData.texture.IsLoading();
    for (unsigned i = 0; i < 4 && ready; ++i) {
        if (arFaceGenData.textures[i].ptr)
            ready &= arFaceGenData.textures[i].ptr->PollLoadSlices();
    }
    return ready;
}
}
}   // namespace ns_BSFaceGenUtils_PollFaceCustomizationLoads

// @f4 0x14068ad20  shared/facegen/BSFaceGenUtils.cpp:473
namespace ns_BSFaceGenUtils_GetAsNIFFile {
extern char str_empty;
extern char str_s_s_s;
extern char str_nif;

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

// Generic: copy a path, cut it at its last dot, and format the result with a fixed suffix into the caller's buffer.
char* BSFaceGenUtils_GetAsNIFFile(char* apDest, const char* apModel)
{
    char* result = 0;
    if (apModel != 0)
    {
        char scratch[0x104];
        strcpy_s(scratch, 0x104, apModel);
        char* dot = strrchr(scratch, '.');
        if (dot != 0)
        {
            *dot = 0;
            BSsprintf_char_uint64(apDest, 0x104, &str_s_s_s, scratch, &str_empty, &str_nif);
            result = apDest;
        }
    }
    return result;
}
}   // namespace ns_BSFaceGenUtils_GetAsNIFFile

// @f4 0x14068ae40  shared/facegen/BSFaceGenUtils.cpp:500
namespace ns_BSFaceGenUtils_GetAsDDSFile {
int FormatTextBuffer(char* apBuffer, unsigned long long auiSize, const char* apFormat, ...);
extern const char str_empty[];
struct BSFaceGenUtils { static const char* GetAsDDSFile(char* apDest, const char* apModel); };
// src: PC_PDB_2019 0x14068ae40
const char* BSFaceGenUtils::GetAsDDSFile(char* apDest, const char* apModel)
{
    const char* pResult = 0;
    if (apModel)
    {
        char acBuffer[0x104];
        strcpy_s(acBuffer, 0x104, apModel);
        char* pDot = strrchr(acBuffer, '.');
        if (pDot)
        {
            *pDot = 0;
            FormatTextBuffer(apDest, 0x104, "%s%s%s", acBuffer, str_empty, ".dds");
            pResult = apDest;
        }
    }
    return pResult;
}
}   // namespace ns_BSFaceGenUtils_GetAsDDSFile

// @f4 0x14068aed0  shared/facegen/BSFaceGenUtils.cpp:762
namespace ns_BSFaceGenUtils_VerifyFileOkay {
extern "C" {
extern char str_empty[];
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// A compact key derived from a model path: the file-name hash, the four-character
// extension tag and the directory hash, in that order.
struct ID {
    uint32_t fileNameHash;
    uint32_t extensionTag;
    uint32_t directoryHash;
};

extern "C" {
bool BSResource_ID_GenerateFromPath(ID* key, const char* path);
bool BSResource_IEntryDB_ExistsIn(void* registry, ID* key);
}

// Registers a model path with the archive service.  A path carrying an extension is
// rewritten to end in ".nif" before the key is built and looked up.
bool BSFaceGenUtils_VerifyFileOkay(const char* apModel, bool abVerifyMesh)
{
    if (apModel) {
        ID id = {0, 0, 0};
        const char* path = nullptr;
        if (abVerifyMesh) {
            char buffer[260];
            char ptestfilename[260];
            strcpy_s(buffer, sizeof(buffer), apModel);
            char* dot = strrchr(buffer, '.');
            if (dot) {
                *dot = '\0';
                FormatTextBuffer(ptestfilename, sizeof(ptestfilename), "%s%s%s", buffer, str_empty, ".nif");
                path = ptestfilename;
            }
            BSResource_ID_GenerateFromPath(&id, path);
            return BSResource_IEntryDB_ExistsIn(BSTSingletonSDMBase_pinstanceS_BSModelDB, &id);
        }
        bool registrationSkipped = true;
        return registrationSkipped;
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_VerifyFileOkay

// @f4 0x14068bbc0  shared/facegen/BSFaceGenUtils.cpp:1664
namespace ns_BSFaceGenUtils_PreparePreprocessedHeadPart {
class BGSHeadPart;
class BSFaceGenNiNode;
class TESNPC;
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool BSFaceGenUtils_PrepareHeadGeometry(void* self, void* a, void* b);


extern "C" bool BSFaceGenUtils_PreparePreprocessedHeadPart(void* apNPC, BSFaceGenNiNode* apFaceNode, void* apHeadPart)
{
    bool result = false;
    if (apHeadPart != nullptr) {
        if (BSFixedString_QLength(reinterpret_cast<uint8_t*>(apHeadPart) + 0x38)) {
            void** vtbl = *reinterpret_cast<void***>(apHeadPart);
            const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(apHeadPart);
            BSFixedString cname;
            BSFixedString_ctor_char(&cname, name);
            if (apFaceNode != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(apFaceNode);
                void* found = reinterpret_cast<void*(*)(void*, void*)>(vtbl2[0x2e])(apFaceNode, &cname);
                if (found != nullptr) {
                    BSFaceGenUtils_PrepareHeadGeometry(apNPC, found, apHeadPart);
                    result = true;
                }
            }
            BSFixedString_dtor(&cname);
            return result;
        }
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_PreparePreprocessedHeadPart

// @f4 0x14068c530  shared/facegen/BSFaceGenUtils.cpp:936
namespace ns_BSFaceGenUtils_UpdateBodyTintColorsOnScene {
class NiAVObject;
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(void* owner, void* value);

void BSFaceGenUtils_UpdateBodyTintColorsOnScene(NiAVObject* apScene, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(apScene, &saved);
}
}   // namespace ns_BSFaceGenUtils_UpdateBodyTintColorsOnScene

// @f4 0x14068c550  shared/facegen/BSFaceGenUtils.cpp:1054
namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesOnScene {
struct Localm18;

struct Localm18
{
	unsigned __int64 u0;
	unsigned char u8;
	unsigned char u9;
	char pad0a[0x6];
};

extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_Lock(void*);
void BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor(unsigned __int64, void*);
void BSGraphics_Renderer_Unlock(void*);

void BSFaceGenUtils_UpdateFaceCustomizationTexturesOnScene(unsigned __int64 apScene, unsigned __int64 apNPC, bool abForceNewTextures, bool abUpdateTextureFilenamesOnly)
{
	Localm18 processUpdateFaceCustomizationTextures;
	BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
	processUpdateFaceCustomizationTextures.u0 = apNPC;
	processUpdateFaceCustomizationTextures.u8 = (unsigned char)((unsigned char)abForceNewTextures);
	processUpdateFaceCustomizationTextures.u9 = (unsigned char)((unsigned char)abUpdateTextureFilenamesOnly);
	BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor(apScene, &processUpdateFaceCustomizationTextures);
	BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
}
}   // namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesOnScene

// @f4 0x14068c5d0  shared/facegen/BSFaceGenUtils.cpp:1088
namespace ns_BSFaceGenUtils_UpdateBodyTintOnActor {
class Actor;
struct Local8;

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	unsigned __int64 u0;
};

void BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(unsigned __int64, void*);

void BSFaceGenUtils_UpdateBodyTintOnActor(Actor* apThis, unsigned __int64 arTintColor)
{
	Local8 kLocal8;
	kLocal8.u0 = arTintColor;
	unsigned __int64 r0 = apThis->V140();
	BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(r0, &kLocal8);
}
}   // namespace ns_BSFaceGenUtils_UpdateBodyTintOnActor

// @f4 0x14068c600  shared/facegen/BSFaceGenUtils.cpp:1129
namespace ns_BSFaceGenUtils_UpdateHairColorOnActor {
class Actor;
struct Local8;

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	unsigned __int64 u0;
};

void BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor(unsigned __int64, void*);

void BSFaceGenUtils_UpdateHairColorOnActor(Actor* apThis, unsigned __int64 arTintColor)
{
	Local8 kLocal8;
	kLocal8.u0 = arTintColor;
	unsigned __int64 r0 = apThis->V140();
	BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor(r0, &kLocal8);
}
}   // namespace ns_BSFaceGenUtils_UpdateHairColorOnActor

// @f4 0x14068c630  shared/facegen/BSFaceGenUtils.cpp:1135
namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesOnActor {
typedef uint64_t (*Callback1R)(uint64_t);
extern void BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor(uint64_t, uint64_t);
extern uint64_t Actor_GetNPC(int64_t *);

struct FaceFunctor {
  uint64_t npc;
  bool flag1;
  bool flag2;
};

void BSFaceGenUtils_UpdateFaceCustomizationTexturesOnActor(int64_t *apActor)
{
  uint64_t value1;
  FaceFunctor processUpdateFaceCustomizationTextures;

  processUpdateFaceCustomizationTextures.npc = Actor_GetNPC(apActor);
  processUpdateFaceCustomizationTextures.flag1 = false;
  processUpdateFaceCustomizationTextures.flag2 = false;
  value1 = ((Callback1R)(*(uint64_t *)(*apActor + 0x460)))((uint64_t)(apActor));
  BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor((uint64_t)(value1), (uint64_t)(&processUpdateFaceCustomizationTextures));
  return;
}
}   // namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesOnActor

// @f4 0x14068c670  shared/facegen/BSFaceGenUtils.cpp:1194
namespace ns_BSFaceGenUtils_AddHeadPartOnActor {
struct BSFaceGenUtils;
struct NiNode;
struct Actor;
struct NiObject;

struct BSFaceGenUtils
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual NiNode* GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void* vf139(int);
    uint8_t pad8[0x438];
    int uiMoreFlags;
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiObject* GetObjectByName(void*);
};

struct Actor
{
    uint8_t pad0[0x170];
    unsigned char m170;
};

struct NiObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();
};

struct StackObj30
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern unsigned char BSFaceGenManager_bUseRaceMorph_uValue_str;
extern unsigned char BSFaceGenManager_bUseCustomizationMorphs_uValue_str;
void* TESNPC_AddHeadPart(void*, void*, unsigned char, int, unsigned char);
void* TESNPC_ApplyWeightFaceMorph_BSTriShape(void*, void*);
void* TESNPC_ApplyAllCustomizationMorphs(void*, void*, NiNode*);
void* BSFaceGenNiNode_FixSkinInstances(NiNode*, void*, void*, int);
void BSFaceGenUtils_PrepareHeadPart(NiNode*, void*, void*, uint8_t);
void* BSFaceGenUtils_PrepareHeadPartForShaders(NiNode*, void*, void*, int);
void* BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor(NiNode*, void*);
unsigned char TESNPC_IsHeadPartInArray(void*, void*);
void* Actor_GetNPC(BSFaceGenUtils*);
void* NiAVObject_Update(NiNode*, void*);

void BSFaceGenUtils_AddHeadPartOnActor(BSFaceGenUtils* apThis, Actor* apHeadPartToAdd)
{
    unsigned char tmp;
    StackObj30 UpdateData;
    if (apThis != 0)
    {
        void* result = apThis->vf139(0);
        NiNode* result2 = apThis->GetFaceNodeSkinned();
        void* result3 = Actor_GetNPC(apThis);
        BSFaceGenUtils* value16 = apThis;
        if (result3 != 0)
        {
            BSFaceGenUtils_PrepareHeadPart(result2, apHeadPartToAdd, result3, (uint8_t)(((unsigned int)apThis->uiMoreFlags >> 5) & 1));
            TESNPC_ApplyAllCustomizationMorphs(result3, apHeadPartToAdd, result2);
            NiObject* result6 = result2->GetObjectByName(&apHeadPartToAdd->m170);
            BSFaceGenUtils* value13 = apThis;
            if (result6 != 0)
            {
                void* result7 = result6->IsTriShape();
                if (result7 != 0)
                {
                    TESNPC_ApplyWeightFaceMorph_BSTriShape(result3, result7);
                    if (BSFaceGenManager_bUseRaceMorph_uValue_str != 0 || BSFaceGenManager_bUseCustomizationMorphs_uValue_str != 0)
                    {
                        tmp = 1;
                        BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor(result2, &tmp);
                    }
                    BSFaceGenUtils_PrepareHeadPartForShaders(result2, apHeadPartToAdd, result3, 0);
                    BSFaceGenNiNode_FixSkinInstances(result2, result, result7, 0);
                    UpdateData.m8 = 0;
                    UpdateData.m10 = 0;
                    UpdateData.m0 = 0.0f;
                    UpdateData.m18 = 0;
                    NiAVObject_Update(result2, &UpdateData);
                }
                value13 = (BSFaceGenUtils*)result7;
            }
            unsigned char result13 = TESNPC_IsHeadPartInArray(result3, apHeadPartToAdd);
            if (result13 == 0)
            {
                TESNPC_AddHeadPart(result3, apHeadPartToAdd, 1, 0, result13);
            }
            value16 = value13;
        }
    }
}
}   // namespace ns_BSFaceGenUtils_AddHeadPartOnActor

// @f4 0x14068c7e0  shared/facegen/BSFaceGenUtils.cpp:1247
namespace ns_BSFaceGenUtils_RemoveHeadPartOnActor {
extern "C" void* Actor_GetNPC(void* self);
extern "C" void BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(void* self, void* args);

struct Actor {
    void** vtable;
};

struct Args {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSFaceGenUtils_RemoveHeadPartOnActor(Actor* apActor, BGSHeadPart* apHeadPartToRemove)
{
    void* rdi = Actor_GetNPC(apActor);
    void** vtable2 = apActor->vtable;
    void* rax = reinterpret_cast<void*(*)(void*)>(vtable2[0x81])(apActor);
    if (rdi != nullptr && rax != nullptr) {
        Args processReplaceHeadPart;
        processReplaceHeadPart.unk00 = rdi;
        processReplaceHeadPart.unk08 = rax;
        processReplaceHeadPart.unk10 = apHeadPartToRemove;
        BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(rax, &processReplaceHeadPart);
    }
}
}   // namespace ns_BSFaceGenUtils_RemoveHeadPartOnActor

// @f4 0x14068c850  shared/facegen/BSFaceGenUtils.cpp:1262
namespace ns_BSFaceGenUtils_ReplaceHeadPartOnActor {
struct Actor;
struct Procedure;

struct ProcedureArray
{
    Procedure** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    Procedure** GetIterator(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }
};

struct Procedure
{
    ProcedureArray* GetChildren()
    {
        return reinterpret_cast<ProcedureArray*>(reinterpret_cast<uint8_t*>(this) + 0x78);
    }
};

struct Actor
{
    typedef void* (*GetProcedureStateMethod)(Actor*);
    const void* const* methods;

    void* GetProcedureState()
    {
        return reinterpret_cast<GetProcedureStateMethod>(methods[129])(this);
    }
};

void BSFaceGenUtils_RemoveHeadPartOnActor(Actor* actor, Procedure* procedure);
void BSTArray_ForEach_RemoveHeadPartOnActorFunctor(ProcedureArray* children, Actor* const* actor);
void BSFaceGenUtils_AddHeadPartOnActor(Actor* actor, Procedure* procedure);

void BSFaceGenUtils_ReplaceHeadPartOnActor(Actor* actor, Procedure* apOldHeadPart, Procedure* apNewHeadPart)
{
    if (actor->GetProcedureState())
    {
        if (apOldHeadPart)
        {
            BSFaceGenUtils_RemoveHeadPartOnActor(actor, apOldHeadPart);
            Actor* owner = actor;
            BSTArray_ForEach_RemoveHeadPartOnActorFunctor(apOldHeadPart->GetChildren(), &owner);
        }
        if (apNewHeadPart)
        {
            BSFaceGenUtils_AddHeadPartOnActor(actor, apNewHeadPart);
            ProcedureArray* children = apNewHeadPart->GetChildren();
            Procedure** child = children->GetIterator(0);
            Procedure** end = children->GetIterator(children->count);
            for (; child != end; ++child)
                BSFaceGenUtils_AddHeadPartOnActor(actor, *child);
        }
    }
}
}   // namespace ns_BSFaceGenUtils_ReplaceHeadPartOnActor

// @f4 0x14068c900  shared/facegen/BSFaceGenUtils.cpp:3238
namespace ns_BSFaceGenUtils_ApplyGeneticsToActor {
class Actor;
class TESRace;


class BGSHeadPart {
public:
    enum HeadPartType { kHair = 2 };
};

namespace detail {
    template <class Char, bool Localized>
    class BSFixedString {
    public:
        const Char* data;
    };
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

class NiColor {
public:
    NiColor(const NiColor& color) : r(color.r), g(color.g), b(color.b) {}

    unsigned int PackRGB() const {
        unsigned int color = static_cast<unsigned char>(b * 255.0f);
        color = (color << 8) | static_cast<unsigned char>(g * 255.0f);
        return (color << 8) | static_cast<unsigned char>(r * 255.0f);
    }

    float r;
    float g;
    float b;
};

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator*(float factor) const {
        return NiPoint3(x * factor, y * factor, z * factor);
    }
    friend NiPoint3 operator+(const NiPoint3& first, const NiPoint3& second) {
        return NiPoint3(first.x + second.x, first.y + second.y, first.z + second.z);
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;
extern float BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions_uValue_str;

namespace BGSCharacterMorph {
    struct Group;

    struct Transform {
        Transform() : translation(NiPoint3_ZERO), rotation(NiPoint3_ZERO), scale(NiPoint3_ZERO) {}

        NiPoint3 translation;
        NiPoint3 rotation;
        NiPoint3 scale;
    };

    class FacialBoneRegion {
    public:
        Transform transform;
        char regionData[4];
        detail::BSFixedString<char, true> name;
        char morphData[0x58];
        unsigned int id;
    };
}

namespace BGSCharacterTint {
    enum EntrySlot { kSkinTone = 12 };

    namespace Template {
        class Entry {
        public:
            char entryData[0x1c];
            unsigned short index;
        };

        class Groups {
        public:
            Entry* GetFirstEntryForSlot(EntrySlot slot) const;
        };
    }
}

namespace {
    template <class T>
    class FaceGenArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        bool empty() const { return size == 0; }
        T* begin() const {
            if (empty())
                return nullptr;
            return static_cast<T*>(data);
        }
        T* end() const {
            if (empty())
                return nullptr;
            return static_cast<T*>(data) + size;
        }
    };

    struct FaceGenRaceData {
        char appearanceData[0x38];
        FaceGenArray<BGSCharacterMorph::Group*>* morphGroups;
        FaceGenArray<BGSCharacterMorph::FacialBoneRegion*>* boneRegions;
    };
}

class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegionByIndex(SEX sex, unsigned int index) const;
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(SEX sex, const char* name) const;

    unsigned int GetFacialBoneRegionCount(SEX sex) const {
        const FaceGenRaceData* data = faceGenData[sex];
        return data && data->boneRegions ? data->boneRegions->size : 0;
    }

    template <class Visitor>
    void ForEachMorphGroup(SEX sex, const Visitor& visitor) const {
        const FaceGenRaceData* data = faceGenData[sex];
        if (data && data->morphGroups) {
            const auto* groups = data->morphGroups;
            auto begin = groups->begin();
            const auto end = groups->end();
            while (begin != end && visitor(*begin) == 1)
                ++begin;
        }
    }

    char raceData[0x698];
    FaceGenRaceData* faceGenData[2];
};

class TESNPC {
public:
    SEX GetSex();
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType type) const;
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType type);
    const BGSColorForm* GetHairColor() const;
    void SetHairColor(BGSColorForm* color);
    const BGSCharacterTint::Template::Groups* GetTintingTemplate() const;
    void SetTintingData(unsigned short index, float intensity, unsigned int color);
    void GetFacialBoneRegionTransform(unsigned int id, BGSCharacterMorph::Transform& transform) const;
    void SetFacialBoneRegionTransform(unsigned int id, const BGSCharacterMorph::Transform& transform);
    void ResetMorphSliderValues();

    char npcData[0x1b8];
    TESRace* race;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESRace* DefaultRace_pForm;

enum GeneticParent { kFirstParent = 1, kSecondParent };
enum FormType { kHeadPartForm = 15 };

struct FindInheritedHair {
    FindInheritedHair(TESNPC& actor, const BGSHeadPart* const& parentHair, BGSHeadPart*& inheritedHair)
        : actor(actor), parentHair(parentHair), inheritedHair(inheritedHair) {}
    FindInheritedHair(const FindInheritedHair& other)
        : actor(other.actor), parentHair(other.parentHair), inheritedHair(other.inheritedHair) {}

    TESNPC& actor;
    const BGSHeadPart* const& parentHair;
    BGSHeadPart*& inheritedHair;
};

struct ReplaceActorHair {
    TESNPC& actor;
};

// Capture order for the out-of-line morph visitor.
class lambda_174deb3653c65a5bca6baf64c542baf8 {
public:
    lambda_174deb3653c65a5bca6baf64c542baf8(const TESNPC& firstParent, TESNPC& actor, TESRace* const& race,
                                            const TESNPC& secondParent, const GeneticParent& preferredParent)
        : firstParent(firstParent), actor(actor), race(race), secondParent(secondParent), preferredParent(preferredParent) {}

    int operator()(BGSCharacterMorph::Group* group) const;

    const TESNPC& firstParent;
    TESNPC& actor;
    TESRace* const& race;
    const TESNPC& secondParent;
    const GeneticParent& preferredParent;
};

struct ApplyUnpairedMorphs {
    int operator()(BGSCharacterMorph::Group* group) const;

    TESRace* const& race;
    const TESNPC& firstParent;
    TESNPC& actor;
};

void TESDataHandler_ForEachFormOfType_lambda_aa13ca36(TESDataHandler* data, FormType type, FindInheritedHair match);
void BSFaceGenUtils_lambda_d30e6137_operator_call(const ReplaceActorHair& replace, BGSHeadPart* previousHair, BGSHeadPart* inheritedHair);
int BSFaceGenUtils_lambda_320eee73_operator_call(const ApplyUnpairedMorphs& visitor, BGSCharacterMorph::Group* group);

inline int ApplyUnpairedMorphs::operator()(BGSCharacterMorph::Group* group) const {
    return BSFaceGenUtils_lambda_320eee73_operator_call(*this, group);
}

namespace BSFaceGenUtils {
    NiColor GetBlendedSkinTone(const TESNPC& firstParent, const TESNPC& secondParent);

    // src: PC_PDB_2019 0x14068c900
    void ApplyGeneticsToActor(const TESNPC& firstParent, const TESNPC& secondParent, TESNPC& actor, TESNPC* apBaseNPC) {
        const SEX firstSex = const_cast<TESNPC&>(firstParent).GetSex();
        GeneticParent preferredParent = actor.GetSex() == firstSex ? kFirstParent : kSecondParent;
        {
            const ReplaceActorHair replaceHair = { actor };
            const TESNPC* hairSource = preferredParent == kFirstParent ? &firstParent : &secondParent;
            if (&firstParent == pPlayer_2->GetNPC()) {
                hairSource = &firstParent;
            } else if (&secondParent == pPlayer_2->GetNPC()) {
                hairSource = &secondParent;
            }

            const BGSHeadPart* const parentHair = hairSource->GetHeadPart(BGSHeadPart::kHair);
            if (parentHair) {
                BGSHeadPart* previousHair = actor.GetHeadPart(BGSHeadPart::kHair);
                BGSHeadPart* inheritedHair = nullptr;
                TESDataHandler_ForEachFormOfType_lambda_aa13ca36(BSTSingletonSDMBase_pinstanceS_TESDataHandler, kHeadPartForm, FindInheritedHair(actor, parentHair, inheritedHair));
                if (inheritedHair)
                    BSFaceGenUtils_lambda_d30e6137_operator_call(replaceHair, previousHair, inheritedHair);
            }
        }

        if (DefaultRace_pForm && actor.race != DefaultRace_pForm) {
            const BGSColorForm* hairColor = firstParent.GetHairColor();
            if (hairColor)
                actor.SetHairColor(const_cast<BGSColorForm*>(hairColor));
        }

        {
            const NiColor skinToneColor = GetBlendedSkinTone(firstParent, secondParent);
            const unsigned int skinColor = skinToneColor.PackRGB();
            if (actor.GetTintingTemplate()) {
                const auto skinTone = actor.GetTintingTemplate()->GetFirstEntryForSlot(BGSCharacterTint::kSkinTone);
                if (skinTone) {
                    actor.SetTintingData(skinTone->index, 1.0f, skinColor);
                    if (apBaseNPC)
                        apBaseNPC->SetTintingData(skinTone->index, 1.0f, skinColor);
                }
            }
        }

        if (firstParent.race == secondParent.race && firstParent.race == actor.race) {
            TESRace* const race = firstParent.race;

            const unsigned int regionCount = race->GetFacialBoneRegionCount(const_cast<TESNPC&>(firstParent).GetSex());
            for (unsigned int index = 0; index < regionCount; ++index) {
                const auto firstRegion = race->GetFacialBoneRegionByIndex(const_cast<TESNPC&>(firstParent).GetSex(), index);
                const char* name = GetTextAfterLocalizationId(firstRegion->name);
                const auto secondRegion = race->GetFacialBoneRegion(const_cast<TESNPC&>(secondParent).GetSex(), name);
                if (secondRegion) {
                    BGSCharacterMorph::Transform ktransform1;
                    firstParent.GetFacialBoneRegionTransform(firstRegion->id, ktransform1);
                    BGSCharacterMorph::Transform secondTransform;
                    secondParent.GetFacialBoneRegionTransform(secondRegion->id, secondTransform);
                    const float firstWeight = BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions_uValue_str;
                    const float secondWeight = 1.0f - firstWeight;
                    BGSCharacterMorph::Transform ktransformOut;
                    ktransformOut.translation = ktransform1.translation * firstWeight + secondTransform.translation * secondWeight;
                    ktransformOut.rotation = ktransform1.rotation * firstWeight + secondTransform.rotation * secondWeight;
                    ktransformOut.scale = ktransform1.scale * firstWeight + secondTransform.scale * secondWeight;
                    actor.SetFacialBoneRegionTransform(preferredParent == kFirstParent ? firstRegion->id : secondRegion->id, ktransformOut);
                }
            }

            actor.ResetMorphSliderValues();
            race->ForEachMorphGroup(const_cast<TESNPC&>(firstParent).GetSex(),
                                    lambda_174deb3653c65a5bca6baf64c542baf8(firstParent, actor, race, secondParent, preferredParent));
            if (preferredParent == kSecondParent) {
                const ApplyUnpairedMorphs applyUnpaired = { race, firstParent, actor };
                race->ForEachMorphGroup(const_cast<TESNPC&>(secondParent).GetSex(), applyUnpaired);
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_ApplyGeneticsToActor

// @f4 0x14068cec0  shared/facegen/BSFaceGenUtils.cpp:3466
namespace ns_BSFaceGenUtils_ApplyBlendedSkinTintToObject {
struct RenderState;
struct SceneNode;
struct Camera;
struct SceneTarget;

struct Point4
{
    float x;
    float y;
    float z;
    float w;

};

struct PositionVisitor
{
    const Point4* position;
};

extern RenderState* pPlayer_2;
extern SceneTarget* PlayerSpouseMale_pForm;
extern SceneTarget* PlayerSpouseFemale_pForm;

uint32_t Actor_GetSex(RenderState* state);
Camera* Actor_GetNPC(RenderState* state);
Point3* BSFaceGenUtils_GetBlendedSkinTone(Point3* result, Camera* camera, SceneTarget* target);
uint32_t BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(SceneNode* node, PositionVisitor& visitor);

void BSFaceGenUtils_ApplyBlendedSkinTintToObject(SceneNode* ap3D)
{
    SceneTarget* target = Actor_GetSex(pPlayer_2) == 0 ? PlayerSpouseFemale_pForm : PlayerSpouseMale_pForm;
    if (target)
    {
        Point3 projected;
        const Point3* point = BSFaceGenUtils_GetBlendedSkinTone(&projected, Actor_GetNPC(pPlayer_2), target);
        Point4 blendedColor;
        blendedColor.x = point->x;
        blendedColor.y = point->y;
        blendedColor.z = point->z;
        blendedColor.w = 1.0f;
        PositionVisitor visitor = {&blendedColor};
        BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(ap3D, visitor);
    }
}
}   // namespace ns_BSFaceGenUtils_ApplyBlendedSkinTintToObject

// @f4 0x14068dee0  shared/facegen/BSFaceGenUtils.cpp:2740
namespace ns_BSFaceGenUtils_RemoveHairHighlight_BSTriShape {
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char bted[];

void BSFaceGenUtils_RemoveHairHighlight_BSTriShape(uint64_t apHair)
{
    if (!(apHair == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(apHair + 0x138);
        if (!(value141 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value141 + 0x30);
            if (!((value261 & 2) <= 0)) {
                NiObjectNET_RemoveExtraData(apHair, reinterpret_cast<uintptr_t>(bted));
                *reinterpret_cast<uint32_t*>(value141 + 0x2c) = 0x7fffffff;
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_RemoveHairHighlight_BSTriShape

// @f4 0x14068df30  shared/facegen/BSFaceGenUtils.cpp:2755
namespace ns_BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR {
struct BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Data
{
    uint8_t  unk00[0x2c];
    int32_t  unk2C; // 0x2c
    uint32_t flags; // 0x30
};

struct BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node
{
    void NiObjectNET_RemoveExtraData(void* value);

    uint8_t             unk000[0x138];
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Data* data; // 0x138
};

extern uint8_t bted[];

// The four nodes a lookup fills in.
struct BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Nodes
{
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node** first;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node** second;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node** third;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node** fourth;
};

struct BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Graph
{
    void BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Nodes* nodes);
};

inline void BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Reset(BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node* node)
{
    if (node)
    {
        BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Data* data = node->data;
        if (data && (data->flags & 2u) > 0)
        {
            node->NiObjectNET_RemoveExtraData(bted);
            data->unk2C = 0x7fffffff;
        }
    }
}

// Reasoned: the owner's scene graph, reached through virtual 0x408.
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk032();
    virtual void Unk033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Graph* GetGraph(); // 0x408

    void BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR();
};

// Finds the four nodes and resets the timer of the first two when their data is flagged.
void TESObjectREFR::BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR()
{
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node* pface = NULL;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node* a = NULL;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node* phairline = NULL;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Node* peyes = NULL;
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Graph* graph = GetGraph();
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Nodes nodes = { &pface, &phairline, &a, &peyes };
    graph->BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(&nodes);
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Reset(a);
    BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR_Reset(phairline);
}
}   // namespace ns_BSFaceGenUtils_RemoveHairHighlight_TESObjectREFR

// @f4 0x14068e130  shared/facegen/BSFaceGenUtils.cpp:2724
extern "C" {
void BSFaceGenUtils_HighlightHair_BSTriShape(void* apTriShape);
void BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(void* apRoot, void* apVisitor);
}

struct DumpVtable
{
    char pad0[0x408];
    void* (__fastcall* GetFaceNodeSkinned)(void* thisPtr);
};

struct DumpRef
{
    DumpVtable* vtable;
};

struct FaceVisitor
{
    void** apFace;
    void** apHairline;
    void** apHair;
    void** apEyes;
};

void BSFaceGenUtils_HighlightHair_TESObjectREFR(void* apRefObject) // BSFaceGenUtils::HighlightHair  // src: PDB 1.10.155
{
    void* pFace = nullptr;
    void* pHair = nullptr;
    void* pHairline = nullptr;
    void* pEyes = nullptr;

    DumpRef* ref = (DumpRef*)apRefObject;
    void* faceNode = ref->vtable->GetFaceNodeSkinned(ref);

    FaceVisitor visitor;
    visitor.apFace = &pFace;
    visitor.apHairline = &pHairline;
    visitor.apHair = &pHair;
    visitor.apEyes = &pEyes;

    BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(faceNode, &visitor);
    BSFaceGenUtils_HighlightHair_BSTriShape(pHair);
    BSFaceGenUtils_HighlightHair_BSTriShape(pHairline);
}

// @f4 0x14068e1b0  shared/facegen/BSFaceGenUtils.cpp:2776
namespace ns_BSFaceGenUtils_FindFace {
// A visitor whose virtual function at vtable offset 0x408 returns the object
// that receives the collected arguments.
struct TESObjectREFR {
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk260();
    virtual void Unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void* GetTarget();
};

// The four values handed to the callee, in the order it expects them.
struct CallArgs {
    void* first;
    void* second;
    void* third;
    void* fourth;
};

void BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(void* target, CallArgs* args);

void BSFaceGenUtils_FindFace(TESObjectREFR* apRefObject, void* apFace, void* apHair, void* apHairline, void* apEyes)
{
    void* target = apRefObject->GetTarget();
    CallArgs args;
    args.first = apFace;
    args.second = apHairline;
    args.third = apHair;
    args.fourth = apEyes;
    BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(target, &args);
}
}   // namespace ns_BSFaceGenUtils_FindFace

// @f4 0x14068e4b0  game/ai/AIProcess.h:1380
namespace ns_BSFaceGenUtils_lambda_c30c0002_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenUtils_lambda_c30c0002_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_c30c0002_operator_call

// @f4 0x14068e4e0  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenUtils_lambda_053b8356_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x14068e500  shared/facegen/BSFaceGenUtils.cpp:89
namespace ns_FileShenanigans {
// Formats a file name from a path: the last extension is dropped, then the
// stem and two affixes are joined through the engine's text formatter.
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

bool FileShenanigans(char* apDest, const char* apOriginal, const char* apAdditional, const char* apExt, char** arpOut)
{
	char porigFilename[260];
	strcpy_s(porigFilename, 260, apOriginal);
	char* dot = strrchr(porigFilename, '.');
	if (!dot)
		return false;
	*dot = 0;
	FormatTextBuffer(apDest, 260, "%s%s%s", porigFilename, apAdditional, apExt);
	*arpOut = apDest;
	return true;
}
}   // namespace ns_FileShenanigans

// @f4 0x14068e5c0  shared/facegen/BSFaceGenUtils.cpp:128
namespace ns_BSFaceGenUtils_lambda_08d64a4b_operator_call {
extern "C" void BSFaceGenModelExtraData_SetBoneName(void* self, uint32_t count, void* ptr);

struct BSFaceGenUtils_lambda_08d64a4b_operator_call_Struct {
    void** unk00;
    uint32_t* unk08;
};

extern "C" int BSFaceGenUtils_lambda_08d64a4b_operator_call(BSFaceGenUtils_lambda_08d64a4b_operator_call_Struct* self, void** apBone)
{
    uint32_t* counter = self->unk08;
    void* ptr = *apBone;
    void* inner = *self->unk00;
    BSFaceGenModelExtraData_SetBoneName(inner, *counter, reinterpret_cast<uint8_t*>(ptr) + 0x10);
    ++*self->unk08;
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_08d64a4b_operator_call

// @f4 0x14068ebb0  shared/facegen/BSFaceGenUtils.cpp:1388
namespace ns_BSFaceGenUtils_lambda_2cbd58e2_operator_call {
// The demand lookup the lambda runs first.  src: traced callee
extern "C" void BSFaceGenUtils_lambda_8fbaf7f8_operator_call(void* p);

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
class NiRefObject {
public:
    virtual void v0();
    virtual void Release();      // slot 1
    volatile long m_uiRefCount;  // +0x08
};

// The intrusive pointer the lambda shares.  src: reasoned name
struct SmartPointer {
    NiRefObject* m_pObject;   // +0x00
};

// The closure.  src: PC_PDB_2019 0x14068ebb0 (lambda_2cbd58e2)
struct Lambda {
    uint8_t m_pad000[8];
    SmartPointer* m_pSp;    // +0x08 (captured by reference)
    uint8_t m_pad010[8];
    void* m_pField18;       // +0x18
};

// Runs the lookup and rebinds the destination smart pointer.
void BSFaceGenUtils_lambda_2cbd58e2_operator_call(Lambda* self, SmartPointer* arDest)
{
    BSFaceGenUtils_lambda_8fbaf7f8_operator_call(self->m_pField18);

    NiRefObject* pNew = self->m_pSp->m_pObject;
    NiRefObject* pOld = arDest->m_pObject;
    if (pOld != pNew)
    {
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        arDest->m_pObject = pNew;
        if (pOld)
        {
            long refs = _InterlockedDecrement(&pOld->m_uiRefCount);
            if (refs == 0)
                pOld->Release();
        }
    }
}
}   // namespace ns_BSFaceGenUtils_lambda_2cbd58e2_operator_call

// @f4 0x14068ec40  shared/facegen/BSFaceGenUtils.cpp:1362
namespace ns_BSFaceGenUtils_lambda_a03f22cc_operator_call {
struct First;
struct Second;
struct Item;
void BSFaceGenUtils_PreparePreprocessedHeadPart(First* first, Second* second, Item* item);

// A callback's captured pair.  src: reasoned name
struct Pair {
    First* first;
    Second* second;
};

// Hands each item to the captured pair; always continues.
int BSFaceGenUtils_lambda_a03f22cc_operator_call(const Pair* pair, Item* apHeadPart)
{
    BSFaceGenUtils_PreparePreprocessedHeadPart(pair->first, pair->second, apHeadPart);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_a03f22cc_operator_call

// @f4 0x14068eca0  shared/facegen/BSFaceGenUtils.cpp:1477
namespace ns_BSFaceGenUtils_lambda_b3677f8c_operator_call {
struct First;
struct Second;
struct Item;
void BSFaceGenUtils_PrepareHeadPart(First* first, Item* item, Second* second, bool flag);

// A callback's captured state.  src: reasoned name
struct Capture {
    First* first;
    Second* second;
    bool flag;
};

// Hands each item to the captured state; always continues.
int BSFaceGenUtils_lambda_b3677f8c_operator_call(const Capture* capture, Item* apHeadPart)
{
    BSFaceGenUtils_PrepareHeadPart(capture->first, apHeadPart, capture->second, capture->flag);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_b3677f8c_operator_call

// @f4 0x14068ece0  shared/facegen/BSFaceGenUtils.cpp:1488
namespace ns_BSFaceGenUtils_lambda_6ec21535_operator_call {
extern "C" void TESNPC_ScaleFaceBones_BSSkin(void* a, void* b);

struct Cls {
    void* unk00;
};

struct Cls_arg {
    void* vtable;
    uint8_t unk08[0x138];
    void* ptr140;
};

extern "C" int BSFaceGenUtils_lambda_6ec21535_operator_call(Cls* self, Cls_arg* apObject)
{
    if (apObject != nullptr) {
        void* vt = apObject->vtable;
        typedef void* (__fastcall *Fn_58)(Cls_arg*);
        void* r = reinterpret_cast<Fn_58>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vt) + 0x58))(apObject);
        if (r != nullptr) {
            void* p = apObject->ptr140;
            if (p != nullptr) {
                void* a = self->unk00;
                void* b = *reinterpret_cast<void**>(a);
                TESNPC_ScaleFaceBones_BSSkin(b, p);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_6ec21535_operator_call

// @f4 0x14068ed50  shared/facegen/BSFaceGenUtils.cpp:1764
namespace ns_BSFaceGenUtils_lambda_ac249182_operator_call {
struct Item;

void BSFaceGenUtils_PrepareHeadPartForShaders(void* owner, Item* item, void* first, void* second);

// Visitor that forwards each item to BSFaceGenUtils_PrepareHeadPartForShaders with its three captured values and keeps going.
struct ItemVisitor
{
    void* owner;
    void* first;
    void* second;

    int BSFaceGenUtils_lambda_ac249182_operator_call(Item* item);
};

int ItemVisitor::BSFaceGenUtils_lambda_ac249182_operator_call(Item* apHeadPart)
{
    BSFaceGenUtils_PrepareHeadPartForShaders(owner, apHeadPart, first, second);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_ac249182_operator_call

// @f4 0x14068ede0  shared/facegen/BSFaceGenUtils.cpp:2027
namespace ns_BSFaceGenUtils_lambda_e6112ed1_operator_call {
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Target {
    Object unk00;
    Object unk0c;
    Object unk18;
    Object unk24;
};

struct Context {
    Target* unk00;
    const Object* unk08;
};

static inline void CopyVector(Object& dst, const Object& src)
{
    dst.unk08 = src.unk08;
    uint64_t combined = ((uint64_t)src.unk04 << 32) | src.unk00;
    dst.unk00 = (uint32_t)combined;
    dst.unk04 = (uint32_t)(combined >> 32);
}

void BSFaceGenUtils_lambda_e6112ed1_operator_call(Context* context)
{
    CopyVector(context->unk00->unk00, *context->unk08);
    CopyVector(context->unk00->unk0c, *context->unk08);
    CopyVector(context->unk00->unk18, *context->unk08);
    CopyVector(context->unk00->unk24, *context->unk08);
}
}   // namespace ns_BSFaceGenUtils_lambda_e6112ed1_operator_call

// @f4 0x14068ee90  shared/facegen/BSFaceGenUtils.cpp:2077
namespace ns_BSFaceGenUtils_lambda_5f145208_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

Object* BSFaceGenUtils_lambda_5f145208_ctor(Object* apThis, unsigned __int64 _ArFaceGenData, unsigned __int64 _LayerTexIDA, unsigned __int64 _TexIDA, unsigned __int64 _UimapIndex, unsigned __int64 _LayerCount)
{
	apThis->u0 = _ArFaceGenData;
	apThis->u8 = _LayerTexIDA;
	apThis->u18 = _UimapIndex;
	apThis->u10 = _TexIDA;
	apThis->u20 = _LayerCount;
	return apThis;
}
}   // namespace ns_BSFaceGenUtils_lambda_5f145208_ctor

// @f4 0x14068eec0  shared/facegen/BSFaceGenUtils.cpp:2036
namespace ns_BSFaceGenUtils_lambda_5f145208_operator_call {
// src: PC_PDB_2019 0x14068eec0

// BSResource::FileID / BSResource::ID are not in include/ yet.
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;    // 0x0
        unsigned int uiExt;     // 0x4

        FileID() : uiFile(0), uiExt(0) {}
        // A file id is handled as one 64-bit value (ext above file); a copy goes through it and is split again.
        operator unsigned long long() const { return ((unsigned long long)uiExt << 32) | uiFile; }
        FileID& operator=(unsigned long long auiRaw)
        {
            uiFile = (unsigned int)auiRaw;
            uiExt = (unsigned int)(auiRaw >> 32);
            return *this;
        }
        FileID& operator=(const FileID& aRhs) { return *this = (unsigned long long)aRhs; }
        // Q14: the two halves are combined with &, not &&, so the comparison stays branchless inside loops.
        bool operator==(const FileID& aRhs) const { return (unsigned long long)*this == (unsigned long long)aRhs; }
    };

    struct ID : public FileID
    {
        unsigned int uiDir;     // 0x8

        ID() : FileID(), uiDir(0) {}
        // Q14: the directory is combined with & for the same branchless comparison.
        bool operator==(const ID& aRhs) const { return FileID::operator==(aRhs) & (uiDir == aRhs.uiDir); }
        // Q14: the directory is stored before the file id, as every copy of the engine's unit does.
        ID& operator=(const ID& aRhs)
        {
            uiDir = aRhs.uiDir;
            FileID::operator=(aRhs);
            return *this;
        }
    };
}

namespace BSFaceGenUtils
{
    // One layer of a face: its texture ids (a list of up to 0x80 entries, one per layer slot).
    class FaceGenLayer
    {
    public:
        unsigned char unk000[0x48];
        unsigned int unk048;               // +0x048  number of entries
        unsigned char unk04C[0x14];
        const BSResource::ID* unk060;      // +0x060  the entries
    };

    class FaceGenData
    {
    public:
        unsigned int unk000;               // +0x000  reference count
        unsigned int unk004;               // +0x004
        FaceGenLayer* unk008[4];           // +0x008  the four layers
        void* unk028;                      // +0x028
        unsigned int unk030;               // +0x030
        unsigned int unk034[128];          // +0x034  last use of every table slot
        unsigned int unk234;               // +0x234  use counter, bumped per generation

        unsigned int FindLayer(const BSResource::ID* apIDs) const;
    };

    // Defined in the same unit as its callers, as in the game's: the call is then known to only read memory.
    // src: PC_PDB_2019 0x140687890
    unsigned int FaceGenData::FindLayer(const BSResource::ID* apIDs) const
    {
        for (unsigned int i = 0; i < 0x80; i++) {
            bool bSame = true;
            for (unsigned int j = 0; j < 4; j++) {
                const BSResource::ID& rID = apIDs[j];
                const FaceGenLayer* pLayer = unk008[j];
                if (!pLayer)
                    bSame &= (rID == BSResource::ID());
                else if (pLayer->unk048 <= i)
                    bSame = false;
                else
                    bSame &= (pLayer->unk060[i] == rID);
            }
            if (bSame)
                return i;
        }
        return 0xFFFFFFFF;
    }
}

// The lambda of StartFaceCustomizationGenerationForNPC, written out as the closure the compiler generates:
// the face gen data, the four texture ids of the current tint layer, the 4 x 128 table of layer texture ids,
// and the customization buffer's per-entry layer indices and entry count.
struct lambda_5f145208cd0bec82bd14a76f920a1553 {
    BSFaceGenUtils::FaceGenData* pData;              // +0x00
    BSResource::ID (*pIDs)[4];                       // +0x08
    BSResource::ID (*pTable)[4][128];                // +0x10
    unsigned int** ppLayerIndices;                   // +0x18
    unsigned int* puiCount;                          // +0x20

    void operator()() const;
};

// src: PC_PDB_2019 0x14068eec0
void lambda_5f145208cd0bec82bd14a76f920a1553::operator()() const {
    // The layer the face gen data already holds, else a table slot with these very textures, else the least recently used slot.
    unsigned int uiIndex = pData->FindLayer(&(*pIDs)[0]);
    if (uiIndex == 0xFFFFFFFF) {
        bool bFound = false;
        for (uiIndex = 0; uiIndex < 128; uiIndex++) {
            bool bSame = true;
            for (unsigned int j = 0; j < 4; j++)
                bSame &= ((*pTable)[j][uiIndex] == (*pIDs)[j]);
            if (bSame) {
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            unsigned int uiMinStamp = pData->unk234;
            uiIndex = 0;
            for (unsigned int i = 0; i < 128; i++) {
                if (pData->unk034[i] < uiMinStamp) {
                    uiMinStamp = pData->unk034[i];
                    uiIndex = i;
                }
            }
        }
    }
    for (unsigned int j = 0; j < 4; j++) {
        (*pTable)[j][uiIndex] = (*pIDs)[j];
        (*ppLayerIndices)[*puiCount * 4 + j] = uiIndex;
    }
    pData->unk034[uiIndex] = pData->unk234;
}
}   // namespace ns_BSFaceGenUtils_lambda_5f145208_operator_call

// @f4 0x14068f050  shared/facegen/BSFaceGenUtils.cpp:2127
namespace ns_BSFaceGenUtils_lambda_1a2458ae_operator_call {
struct LocalID
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Result
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Object
{
    uint8_t unk00[0x108];
    const char* name;
};

void BSTextureDB_NameContext_ctor(Object* buffer, const void* source);
LocalID* BSResource_ID_ctor_char_BSResourceID(LocalID* id, const char* name);
void BSTextureDB_NameContext_dtor(Object* buffer);

void BSFaceGenUtils_lambda_1a2458ae_operator_call(void* unused, Result* arID, const uint8_t* apName)
{
    if (*apName == 0)
    {
        arID->unk08 = 0;
        arID->unk00 = 0;
        arID->unk04 = 0;
        return;
    }

    Object ctx;
    BSTextureDB_NameContext_ctor(&ctx, apName);

    LocalID id;
    LocalID* built = BSResource_ID_ctor_char_BSResourceID(&id, ctx.name);

    arID->unk08 = built->unk08;
    uint64_t combined = ((uint64_t)built->unk04 << 32) | built->unk00;
    arID->unk00 = (uint32_t)combined;
    arID->unk04 = (uint32_t)(combined >> 32);

    BSTextureDB_NameContext_dtor(&ctx);
}
}   // namespace ns_BSFaceGenUtils_lambda_1a2458ae_operator_call

// @f4 0x14068f0d0  shared/facegen/BSFaceGenUtils.cpp:2137
namespace ns_BSFaceGenUtils_lambda_1a2458ae_helper_func_cdecl {
struct ID
{
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
};

struct BSTextureDBNameContext
{
    uint8_t data[0x118];
};

extern "C" ID* BSResource_ID_ctor_char_BSResourceID(ID* result, const char* name);
extern "C" BSTextureDBNameContext* BSTextureDB_NameContext_ctor(BSTextureDBNameContext* context, const char* name);
extern "C" void BSTextureDB_NameContext_dtor(BSTextureDBNameContext* context);

// src: PC_PDB_2019 0x14068f0d0
void BSFaceGenUtils_lambda_1a2458ae_helper_func_cdecl(ID* arID, const char* apName)
{
    if (*apName == 0)
    {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arID) + 4) = 0;
        arID->field0 = 0;
        return;
    }

    BSTextureDBNameContext context;
    BSTextureDBNameContext* nameContext = reinterpret_cast<BSTextureDBNameContext*>(reinterpret_cast<uint8_t*>(&context) + 0x10);
    BSTextureDB_NameContext_ctor(nameContext, apName);
    ID* id = BSResource_ID_ctor_char_BSResourceID(reinterpret_cast<ID*>(reinterpret_cast<uint8_t*>(&context)), *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(&context) + 0x118));
    arID->field8 = id->field8;
    uint64_t value = static_cast<uint64_t>(id->field4) << 0x20;
    value |= static_cast<uint64_t>(id->field0);
    arID->field0 = static_cast<uint32_t>(value);
    arID->field4 = static_cast<uint32_t>(value >> 0x20);
    BSTextureDB_NameContext_dtor(nameContext);
}
}   // namespace ns_BSFaceGenUtils_lambda_1a2458ae_helper_func_cdecl

// @f4 0x14068f1b0  shared/facegen/BSFaceGenUtils.cpp:2141
namespace ns_BSFaceGenUtils_lambda_ba125011_operator_call {
int BGSCharacterTint_GetEntryType(int);
__int64 BGSTextureSet_GetAsShaderTextureSet(__int64);
__int64 TESNPC_GetMorphPreset(__int64, __int64, int);
float TESNPC_GetMorphSliderValue(__int64, int);
__int64 TESRace_GetTintingTemplateEntryByID(__int64, int, __int64);
void BSFaceGenUtils_lambda_e6112ed1_operator_call(__int64);
void BSFaceGenUtils_lambda_5f145208_operator_call(__int64);
__int64 BSFixedString_QString(__int64);
__int64 BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
void BSTextureDB_NameContext_ctor(__int64, __int64);
void BSTextureDB_NameContext_dtor(__int64);
unsigned char BSTextureDB_ExistsIn(__int64);
unsigned char BSTextureSet_GetTextureFileID(__int64, int, __int64);

int BSFaceGenUtils_lambda_ba125011_operator_call(__int64 self, __int64 apGroup)
{
    struct { __int64 q[38]; } id;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 morphPreset;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 tintingTemplateEntryByID;
    __int64 v1042;
    unsigned int v1043;
    unsigned int entryType;
    __int64 v1057;
    __int64 asShaderTextureSet;
    __int64 v1071;
    __int64 v1072;
    __int64 v1086;
    __int64 v1087;
    __int64 string;
    __int64 v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1117;
    __int64 bSResourceID;
    unsigned int v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1151;
    unsigned char existsIn;
    __int64 v1166;
    unsigned int v1167;
    __int64 v1168;
    __int64 v1169;
    __int64 v1170;
    __int64 v1171;
    __int64 v1172;
    __int64 v1173;
    __int64 v1174;
    __int64 v1175;
    __int64 v1176;
    unsigned int v1177;
    __int64 v1178;
    float morphSliderValue;
    __int64 v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1195;
    __int64 v1196;
    unsigned int v1197;
    __int64 v1198;
    unsigned char textureFileID;
    __int64 v1212;
    unsigned char existsIn2;
    __int64 v1226;
    __int64 v1227;
    __int64 v1228;
    __int64 v1229;
    __int64 v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    unsigned int v1234;
    __int64 v1235;
    __int64 v1236;
    __int64 v1237;
    __int64 v1238;
    __int64 v1239;
    __int64 v1240;
    __int64 v1241;
    unsigned int v1242;
    __int64 v1243;
    unsigned char textureFileID2;
    __int64 v1257;
    unsigned char existsIn3;
    __int64 v1271;
    __int64 v1272;
    __int64 v1273;
    __int64 v1274;
    unsigned int v1275;
    __int64 v1276;
    __int64 v1277;
    __int64 v1278;
    __int64 v1279;
    __int64 v1280;
    __int64 v1281;
    __int64 v1282;
    unsigned int v1283;
    __int64 v1284;
    unsigned char textureFileID3;
    __int64 v1298;
    unsigned char existsIn4;
    __int64 v1312;
    __int64 v1313;
    __int64 v1314;
    __int64 v1315;
    __int64 v1316;
    unsigned int v1317;
    __int64 v1318;
    __int64 v1319;
    __int64 v1320;
    __int64 v1321;
    __int64 v1322;
    __int64 v1323;
    __int64 v1337;
    unsigned int v1339;
    v1008 = (__int64)((__int64)(self));
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(apGroup));
    morphPreset = (__int64)TESNPC_GetMorphPreset((__int64)(v1009), (__int64)((__int64)(apGroup)), (int)((int)(v1010)));
    v1025 = (__int64)(morphPreset);
    if (morphPreset == (__int64)0) goto LCopy;
    v1026 = (__int64)(*(__int64*)((char*)(v1008)));
    v1027 = (unsigned int)(*(unsigned short*)((char*)(v1011) + 56));
    v1028 = (__int64)(*(__int64*)((char*)(v1026) + 440));
    tintingTemplateEntryByID = (__int64)TESRace_GetTintingTemplateEntryByID((__int64)(v1028), (int)((int)(v1027)), (__int64)(v1026));
    v1042 = (__int64)(tintingTemplateEntryByID);
    if (tintingTemplateEntryByID == (__int64)0) goto LCopy;
    v1043 = (unsigned int)(*(int*)((char*)(tintingTemplateEntryByID) + 24));
    entryType = (int)BGSCharacterTint_GetEntryType((int)((int)(v1043)));
    if (entryType != (unsigned int)0) goto LCopy;
    v1057 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    if (v1057 == (__int64)0) goto LCopy;
    asShaderTextureSet = (__int64)BGSTextureSet_GetAsShaderTextureSet((__int64)(v1057));
    v1071 = (__int64)(asShaderTextureSet);
    if (asShaderTextureSet != (__int64)0) {
        v1072 = (__int64)(*(__int64*)((char*)(v1008) + 8));
        BSFaceGenUtils_lambda_e6112ed1_operator_call((__int64)(v1072));
        v1086 = (unsigned int)((unsigned int)0);
        v1087 = (__int64)(v1042 + (__int64)32);
        *(__int64*)((char*)((__int64)&id)) = (__int64)(v1086);
        *(int*)((char*)((__int64)&id) + 8) = (int)((unsigned int)(v1086));
        string = (__int64)BSFixedString_QString((__int64)(v1087));
        if ((unsigned char)*(unsigned char*)((char*)(string)) == (unsigned char)(v1086)) {
            *(__int64*)((char*)((__int64)&id) + 4) = (__int64)(v1086);
            *(int*)((char*)((__int64)&id)) = (int)((unsigned int)(v1086));
        } else {
            v1101 = (__int64)((__int64)&id + (__int64)32);
            v1102 = (__int64)(string);
            BSTextureDB_NameContext_ctor((__int64)(v1101), (__int64)(v1102));
            v1116 = (__int64)(*(__int64*)((char*)((__int64)&id) + 296));
            v1117 = (__int64)((__int64)&id + (__int64)16);
            bSResourceID = (__int64)BSResource_ID_ctor_char_BSResourceID((__int64)(v1117), (__int64)(v1116));
            v1131 = (unsigned int)(*(int*)((char*)(bSResourceID) + 8));
            *(int*)((char*)((__int64)&id) + 8) = (int)(v1131);
            v1132 = (unsigned int)(*(int*)((char*)(bSResourceID) + 4));
            v1133 = (unsigned int)(*(int*)((char*)(bSResourceID)));
            v1134 = (__int64)(v1132 << (unsigned char)32);
            v1135 = (__int64)(v1134 | v1133);
            *(int*)((char*)((__int64)&id)) = (int)((unsigned int)(v1135));
            v1136 = (__int64)((unsigned __int64)(v1135) >> (unsigned char)32);
            *(int*)((char*)((__int64)&id) + 4) = (int)((unsigned int)(v1136));
            v1137 = (__int64)((__int64)&id + (__int64)32);
            BSTextureDB_NameContext_dtor((__int64)(v1137));
        }
        v1151 = (__int64)((__int64)&id);
        existsIn = (unsigned char)BSTextureDB_ExistsIn((__int64)(v1151));
        if (existsIn != (unsigned char)0) {
            v1166 = (__int64)(*(__int64*)((char*)(v1008) + 24));
            v1167 = (unsigned int)(*(int*)((char*)((__int64)&id) + 8));
            *(int*)((char*)(v1166) + 8) = (int)(v1167);
            v1168 = (unsigned int)(*(int*)((char*)((__int64)&id)));
            v1169 = (unsigned int)(*(int*)((char*)((__int64)&id) + 4));
            v1170 = (__int64)(v1169 << (unsigned char)32);
            v1171 = (__int64)(v1170 | v1168);
            *(int*)((char*)(v1166)) = (int)((unsigned int)(v1171));
            v1172 = (__int64)((unsigned __int64)(v1171) >> (unsigned char)32);
            *(int*)((char*)(v1166) + 4) = (int)((unsigned int)(v1172));
            v1173 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            v1174 = (unsigned int)(*(int*)((char*)(v1173)));
            v1175 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1176 = (__int64)(*(__int64*)((char*)(v1175)));
            *(int*)((char*)(v1176) + (v1174)*4) |= (int)1;
            v1177 = (unsigned int)(*(int*)((char*)(v1025) + 28));
            v1178 = (__int64)(*(__int64*)((char*)(v1008)));
            morphSliderValue = (float)TESNPC_GetMorphSliderValue((__int64)(v1178), (int)((int)(v1177)));
            v1192 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            v1193 = (__int64)((__int64)&id);
            v1194 = (unsigned int)(*(int*)((char*)(v1192)));
            v1195 = (__int64)(*(__int64*)((char*)(v1008) + 48));
            v1196 = (__int64)(*(__int64*)((char*)(v1195)));
            *(float*)((char*)(v1196) + (v1194)*4) = (float)(morphSliderValue);
            v1197 = (unsigned int)((unsigned int)0);
            v1198 = (__int64)(v1071);
            textureFileID = (unsigned char)BSTextureSet_GetTextureFileID((__int64)(v1198), (int)((int)(v1197)), (__int64)(v1193));
            if (textureFileID != (unsigned char)0) {
                v1212 = (__int64)((__int64)&id);
                existsIn2 = (unsigned char)BSTextureDB_ExistsIn((__int64)(v1212));
                if (existsIn2 != (unsigned char)0) {
                    v1226 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1227 = (unsigned int)(*(int*)((char*)(v1226)));
                    v1228 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1229 = (__int64)(*(__int64*)((char*)(v1228)));
                    *(int*)((char*)(v1229) + (v1227)*4) |= (int)2;
                    v1230 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1231 = (unsigned int)(*(int*)((char*)(v1230)));
                    v1232 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1233 = (__int64)(*(__int64*)((char*)(v1232)));
                    *(int*)((char*)(v1233) + (v1231)*4) |= (int)128;
                    v1234 = (unsigned int)(*(int*)((char*)((__int64)&id) + 8));
                    v1235 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    *(int*)((char*)(v1235) + 20) = (int)(v1234);
                    v1236 = (unsigned int)(*(int*)((char*)((__int64)&id) + 4));
                    v1237 = (unsigned int)(*(int*)((char*)((__int64)&id)));
                    v1238 = (__int64)(v1236 << (unsigned char)32);
                    v1239 = (__int64)(v1238 | v1237);
                    *(int*)((char*)(v1235) + 12) = (int)((unsigned int)(v1239));
                    v1240 = (__int64)((unsigned __int64)(v1239) >> (unsigned char)32);
                    *(int*)((char*)(v1235) + 16) = (int)((unsigned int)(v1240));
                }
            }
            v1241 = (__int64)((__int64)&id);
            v1242 = (unsigned int)((int)1);
            v1243 = (__int64)(v1071);
            textureFileID2 = (unsigned char)BSTextureSet_GetTextureFileID((__int64)(v1243), (int)((int)(v1242)), (__int64)(v1241));
            if (textureFileID2 != (unsigned char)0) {
                v1257 = (__int64)((__int64)&id);
                existsIn3 = (unsigned char)BSTextureDB_ExistsIn((__int64)(v1257));
                if (existsIn3 != (unsigned char)0) {
                    v1271 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1272 = (unsigned int)(*(int*)((char*)(v1271)));
                    v1273 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1274 = (__int64)(*(__int64*)((char*)(v1273)));
                    *(int*)((char*)(v1274) + (v1272)*4) |= (int)4;
                    v1275 = (unsigned int)(*(int*)((char*)((__int64)&id) + 8));
                    v1276 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    *(int*)((char*)(v1276) + 32) = (int)(v1275);
                    v1277 = (unsigned int)(*(int*)((char*)((__int64)&id) + 4));
                    v1278 = (unsigned int)(*(int*)((char*)((__int64)&id)));
                    v1279 = (__int64)(v1277 << (unsigned char)32);
                    v1280 = (__int64)(v1279 | v1278);
                    *(int*)((char*)(v1276) + 24) = (int)((unsigned int)(v1280));
                    v1281 = (__int64)((unsigned __int64)(v1280) >> (unsigned char)32);
                    *(int*)((char*)(v1276) + 28) = (int)((unsigned int)(v1281));
                }
            }
            v1282 = (__int64)((__int64)&id);
            v1283 = (unsigned int)((int)7);
            v1284 = (__int64)(v1071);
            textureFileID3 = (unsigned char)BSTextureSet_GetTextureFileID((__int64)(v1284), (int)((int)(v1283)), (__int64)(v1282));
            if (textureFileID3 != (unsigned char)0) {
                v1298 = (__int64)((__int64)&id);
                existsIn4 = (unsigned char)BSTextureDB_ExistsIn((__int64)(v1298));
                if (existsIn4 != (unsigned char)0) {
                    v1312 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1313 = (unsigned int)(*(int*)((char*)(v1312)));
                    v1314 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1315 = (__int64)(*(__int64*)((char*)(v1314)));
                    *(int*)((char*)(v1315) + (v1313)*4) |= (int)8;
                    v1316 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    v1317 = (unsigned int)(*(int*)((char*)((__int64)&id) + 8));
                    *(int*)((char*)(v1316) + 44) = (int)(v1317);
                    v1318 = (unsigned int)(*(int*)((char*)((__int64)&id) + 4));
                    v1319 = (unsigned int)(*(int*)((char*)((__int64)&id)));
                    v1320 = (__int64)(v1318 << (unsigned char)32);
                    v1321 = (__int64)(v1320 | v1319);
                    *(int*)((char*)(v1316) + 36) = (int)((unsigned int)(v1321));
                    v1322 = (__int64)((unsigned __int64)(v1321) >> (unsigned char)32);
                    *(int*)((char*)(v1316) + 40) = (int)((unsigned int)(v1322));
                }
            }
            v1323 = (__int64)(*(__int64*)((char*)(v1008) + 56));
            BSFaceGenUtils_lambda_5f145208_operator_call((__int64)(v1323));
            v1337 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            *(int*)((char*)(v1337)) += (int)1;
        }
    }
    v1339 = (unsigned int)((int)1);
    LocalL:;
    return (int)((int)(v1339));
    LCopy:;
    v1339 = (unsigned int)((int)1);
    goto LocalL;
}
}   // namespace ns_BSFaceGenUtils_lambda_ba125011_operator_call

// @f4 0x14068f480  shared/facegen/BSFaceGenUtils.cpp:2551
namespace ns_BSFaceGenUtils_DoBoneNamesMatch {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" int (*imp_stricmp)(const char* a, const char* b);
extern "C" char str_skin_s[];

extern "C" bool BSFaceGenUtils_DoBoneNamesMatch(void** arName1, void** arName2)
{
    bool result = (*arName1 == *arName2);
    if (!result) {
        const char* name = static_cast<const char*>(BSFixedString_QString(arName2));
        char pfixedname[0x100];
        BSsprintf_char_uint64(pfixedname, 0x100, str_skin_s, name);
        const char* selfName = static_cast<const char*>(BSFixedString_QString(arName1));
        result = (imp_stricmp(selfName, pfixedname) == 0);
    }
    return result;
}
}   // namespace ns_BSFaceGenUtils_DoBoneNamesMatch

// @f4 0x14068f4f0  shared/facegen/BSFaceGenUtils.cpp:2564
namespace ns_BSFaceGenUtils_AddChildBoneNames {
struct Object;
struct Arg;
struct Third;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    Object* object;
    Arg** arg;
    Third* third;
};

void BSVisit_TraverseScenegraphNodes_lambda_801245ce(Target* target, Pack* pack);

// Runs the worker on the target with the captured values.
void BSFaceGenUtils_AddChildBoneNames(Object* arBoneName, Arg* apNameList, Third* auiNameListIndex, Target* apRoot)
{
    Pack pack = { arBoneName, &apNameList, auiNameListIndex };
    BSVisit_TraverseScenegraphNodes_lambda_801245ce(apRoot, &pack);
}
}   // namespace ns_BSFaceGenUtils_AddChildBoneNames

// @f4 0x14068f550  shared/facegen/BSFaceGenUtils.cpp:2566
namespace ns_BSFaceGenUtils_lambda_801245ce_operator_call {
int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

class BSFixedString  // src: RTTI
{
public:
	const char* BSFixedString_QString() const;  // c_str

	bool operator==(const BSFixedString& a_rhs) const { return data == a_rhs.data ? true : false; }

	const char* data;  // 00
};

struct ApplyParams
{
	void* first;   // 00
	void* second;  // 08
};

class SceneObject
{
public:
	void BSVisit_TraverseScenegraphNodes_lambda_0b47755c(const ApplyParams& a_params);

	uint8_t       unk00[0x10];
	BSFixedString name;  // 10
};

inline bool NamesEqual(const char* a_lhs, const char* a_rhs)
{
	return _stricmp(a_lhs, a_rhs) == 0 ? true : false;
}

struct SkinNameVisitor
{
	uint32_t BSFaceGenUtils_lambda_801245ce_operator_call(SceneObject* a_object);

	const BSFixedString* name;    // 00
	void*                first;   // 08
	void*                second;  // 10
};

uint32_t SkinNameVisitor::BSFaceGenUtils_lambda_801245ce_operator_call(SceneObject* apNode)
{
	bool matched = apNode->name == *name;
	if (!matched) {
		char buffer[0x100];
		FormatTextBuffer(buffer, sizeof(buffer), "skin_%s", name->BSFixedString_QString());
		matched = NamesEqual(apNode->name.BSFixedString_QString(), buffer);
	}
	if (!matched)
		return BSVisit::Continue;
	ApplyParams params;
	params.first = first;
	params.second = second;
	apNode->BSVisit_TraverseScenegraphNodes_lambda_0b47755c(params);
	return BSVisit::Stop;
}
}   // namespace ns_BSFaceGenUtils_lambda_801245ce_operator_call

// @f4 0x14068f620  shared/facegen/BSFaceGenUtils.cpp:2570
namespace ns_BSFaceGenUtils_lambda_0b47755c_operator_call {
uint64_t BSFixedString_operator_assign(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t BSFaceGenUtils_lambda_0b47755c_operator_call(uint64_t self, uint64_t apN)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    *reinterpret_cast<uint32_t*>(value1) = static_cast<uint32_t>(static_cast<uint64_t>(value3) + 0x1);
    BSFixedString_operator_assign(value4 + (static_cast<uint64_t>(value3) * 8), (apN + 16), value3, value1);
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_0b47755c_operator_call

// @f4 0x14068f660  shared/facegen/BSFaceGenUtils.cpp:2586
namespace ns_BSFaceGenUtils_lambda_3c0bff4e_operator_call {
extern "C" void* bted;
extern "C" void NiObjectNET_RemoveExtraData(void* self, void* arg);

struct Target {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    uint8_t unk30;
};

struct Owner {
    uint8_t unk00[0x138];
    Target* unk138;
};

extern "C" int32_t BSFaceGenUtils_lambda_3c0bff4e_operator_call(void* arg, Owner* apGeometry)
{
    Target* target = apGeometry->unk138;
    if (target != nullptr && (target->unk30 & 2) > 0) {
        NiObjectNET_RemoveExtraData(apGeometry, &bted);
        target->unk2c = 0x7FFFFFFF;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_3c0bff4e_operator_call

// @f4 0x14068f6a0  shared/facegen/BSFaceGenUtils.cpp:2594
namespace ns_BSFaceGenUtils_lambda_3c0bff4e_helper_func_cdecl {
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char bted[];

uint32_t BSFaceGenUtils_lambda_3c0bff4e_helper_func_cdecl(uint64_t apGeometry)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apGeometry + 0x138);
    if (value1 == 0) {
        return BSVisit::Continue;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x30);
    if ((value2 & 2) <= 0) {
        return BSVisit::Continue;
    }
    NiObjectNET_RemoveExtraData(apGeometry, reinterpret_cast<uintptr_t>(bted));
    *reinterpret_cast<uint32_t*>(value1 + 0x2c) = 0x7fffffff;
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_3c0bff4e_helper_func_cdecl

// @f4 0x14068f710  shared/facegen/BSFaceGenUtils.cpp:2606
namespace ns_BSFaceGenUtils_lambda_1ff4ca40_operator_call {
struct Captures
{
    void* first;
    void* second;
    void** root;
};

struct Visitor
{
    Visitor(const void* a_name, void** a_first, void* a_second) :
        name(a_name), first(a_first), second(a_second)
    {}

    const void* name;
    void** first;
    void* second;
};

void BSVisit_TraverseScenegraphNodes_lambda_801245ce(void* a_root, const Visitor& a_visitor);

int BSFaceGenUtils_lambda_1ff4ca40_operator_call(const Captures* a_captures, const void* arName, void*)
{
    void* root = *a_captures->root;
    void* first = a_captures->first;
    BSVisit_TraverseScenegraphNodes_lambda_801245ce(root, Visitor(arName, &first, a_captures->second));
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_1ff4ca40_operator_call

// @f4 0x14068f780  shared/facegen/BSFaceGenUtils.cpp:2612
namespace ns_BSFaceGenUtils_lambda_85f794f5_operator_call {
extern BSFixedString bted;

class NiIntegersExtraData : public NiExtraData {
public:
    NiIntegersExtraData(uint32_t count, const int32_t* values);
};

class NiObjectNET {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString m_kName;

    bool AddExtraData(const BSFixedString& name, NiExtraData* extra);
    bool RemoveExtraData(const BSFixedString& name);
};

class BSShaderMaterial {
public:
    virtual uint32_t unk00() = 0;
    virtual uint32_t Create() = 0;
    virtual uint32_t CopyMembers() = 0;
    virtual uint32_t ComputeCRC32() = 0;
    virtual uint32_t GetDefault() = 0;
    virtual uint32_t GetFeature() = 0;
    virtual uint32_t GetType() = 0;
};

class BSShaderProperty {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint32_t fAlpha;
    int32_t iFadeNode;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* pMaterial;

    bool HasFlag(uint64_t flag) const { return (ulFlags & flag) > 0; }
};

class NiSkinInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    NiObjectNET** ppkBones;
    uint64_t m_spSkinPartition_m_pObject;
    uint32_t uiBoneCount;
};

class BSGeometry : public NiObjectNET {
public:
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    BSShaderProperty* pShaderProperty;
    NiSkinInstance* pSkinInstance;
};

const char* BSFixedString_QString(const BSFixedString* name);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void* operator_new(size_t size);
void* NiIntegersExtraData_ctor_uint(void* memory, uint32_t count, const int32_t* values);

static inline bool MatchBoneName(const BSFixedString& skinName, const BSFixedString& boneName)
{
    bool same = (boneName.pData == skinName.pData);
    if (!same) {
        char buffer[0x100];
        BSsprintf(buffer, 0x100, "skin_%s", BSFixedString_QString(&skinName));
        same = _stricmp(BSFixedString_QString(&boneName), buffer) == 0;
    }
    return same;
}

enum BSVisitControl {
    BSVisitControl_Continue = 0
};

struct BSFaceGenUtilsBoneIndexFunctor {
    uint32_t* pBoneNameCount;
    BSFixedString* pBoneNames;

    BSVisitControl operator()(BSGeometry* apGeometry) const;
};

// src: PC_PDB_2019 0x14068f780
BSVisitControl BSFaceGenUtilsBoneIndexFunctor::operator()(BSGeometry* apGeometry) const
{
    BSShaderMaterial* pRawMaterial = apGeometry->pShaderProperty ? apGeometry->pShaderProperty->pMaterial : 0;
    BSShaderProperty* pShaderProperty = apGeometry->pShaderProperty;
    BSShaderMaterial* pMaterial = (pRawMaterial && pRawMaterial->GetType() == 2) ? pRawMaterial : 0;

    if (pShaderProperty && pShaderProperty->HasFlag(2) && !pShaderProperty->HasFlag(0x40000) && pMaterial && pMaterial->GetFeature() != 6) {
        apGeometry->RemoveExtraData(bted);

        NiSkinInstance* pSkin = apGeometry->pSkinInstance;
        uint32_t uiBoneCount = pSkin->uiBoneCount;
        uint32_t uiMatched = 0;
        int32_t pindices[128];

        for (uint32_t i = 0; i < uiBoneCount; ++i) {
            for (uint32_t j = 0; j < *this->pBoneNameCount; ++j) {
                NiObjectNET* pBone = pSkin->ppkBones[i];
                if (!pBone)
                    continue;

                if (MatchBoneName(this->pBoneNames[j], pBone->m_kName))
                    pindices[uiMatched++] = (int32_t)i;
            }
        }

        if (uiMatched) {
            void* pMem = operator_new(0x28);
            NiIntegersExtraData* pExtraData = 0;
            if (pMem)
                pExtraData = (NiIntegersExtraData*)NiIntegersExtraData_ctor_uint(pMem, uiMatched, pindices);
            if (pExtraData)
                pExtraData->IncRefCount();

            apGeometry->AddExtraData(bted, pExtraData);
            pShaderProperty->iFadeNode = 0x7fffffff;

            if (pExtraData)
                pExtraData->DecRefCount();
        }
    }

    return BSVisitControl_Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_85f794f5_operator_call

// @f4 0x14068f9c0  shared/facegen/BSFaceGenUtils.cpp:2787
namespace ns_BSFaceGenUtils_lambda_8689f2c3_operator_call {
class BSLightingShaderMaterialBase {
public:
  virtual ~BSLightingShaderMaterialBase();
  virtual void Copy();
  virtual void Receive();
  virtual void Compare();
  virtual void Update();
  virtual unsigned Feature() const;
  virtual unsigned Type() const;
};
struct FaceShader {
  char propertyState[0x30];
  unsigned __int64 flags;
  char materialState[0x20];
  BSLightingShaderMaterialBase *material;
};
struct FaceGeometry;
struct GeometryMethods {
  void (*objectMethods[10])();
  FaceGeometry *(*asTriShape)(FaceGeometry *);
};
struct AlphaProperty {
  char renderState[0x28];
  unsigned short flags;
};
struct GeometryName {
  const char *entry;
};
struct FaceGeometry {
  GeometryMethods *methods;
  void *refState;
  GeometryName name;
  char sceneState[0x118];
  AlphaProperty *alpha;
  FaceShader *shader;
};
extern const char *BSFixedString_QString(const GeometryName *);
extern unsigned __int64 BSGeometry_GetVertexDesc(FaceGeometry *);
extern const char *BSstristr_BGSModelMaterialSwap(const char *, const char *);
extern const char str_empty_15[], str_eye[];
class lambda_8689f2c3bb318757c6a23e05d3fdd2e8 {
public:
  FaceGeometry *&face, *&hairline, *&hair, *&eyes;
  unsigned operator()(FaceGeometry *apGeometry) const;
};
// src: PC_PDB_2019 0x14068f9c0
unsigned lambda_8689f2c3bb318757c6a23e05d3fdd2e8::operator()(
    FaceGeometry *apGeometry) const {
  FaceShader *shader = apGeometry->shader;
  BSLightingShaderMaterialBase *material = shader->material;
  BSLightingShaderMaterialBase *lighting = material->Type() == 2 ? material : 0;
  AlphaProperty *alpha = apGeometry->alpha;
  if (!face && (shader->flags & 2) > 0 && lighting &&
      lighting->Feature() == 4) {
    face = apGeometry->methods->asTriShape(apGeometry);
  } else if ((shader->flags & 2) > 0 && lighting && (shader->flags & 16) > 0) {
    char name[260] = "\0";
    strcpy_s(name, sizeof(name), BSFixedString_QString(&apGeometry->name));
    char *pch;
    strtok_s(name, str_empty_15, &pch);
    if (!hairline && !_strnicmp(pch, "Hairline", 8))
      hairline = apGeometry->methods->asTriShape(apGeometry);
    if (_strnicmp(BSFixedString_QString(&apGeometry->name), "beard", 5) &&
        _strnicmp(BSFixedString_QString(&apGeometry->name), "bigbeard", 8) &&
        (!hair || (hair->alpha && !(hair->alpha->flags & 1) &&
                   (!alpha || !(alpha->flags & 1)))))
      hair = apGeometry->methods->asTriShape(apGeometry);
  } else if (!alpha && lighting && (shader->flags & 1) > 0 &&
             (BSGeometry_GetVertexDesc(apGeometry) & 0x4010000000000000ULL) &&
             lighting->Feature() != 4 &&
             BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&apGeometry->name), str_eye)) {
    eyes = apGeometry->methods->asTriShape(apGeometry);
  }
  return 0;
}
}   // namespace ns_BSFaceGenUtils_lambda_8689f2c3_operator_call

// @f4 0x14068fc10  shared/facegen/BSFaceGenUtils.cpp:3081
namespace ns_BSFaceGenUtils_lambda_d80d1d38_operator_call {
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Ctx {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
};

struct Table;

struct StackCtx {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    Table** tablePtr;

    StackCtx(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, Table** t)
        : f0(a0), f1(a1), f2(a2), f3(a3), tablePtr(t) {}
};

extern "C" uint32_t __fastcall BSFaceGenUtils_lambda_47265ef1_operator_call(const StackCtx* ctx, Entry* entry, uint64_t val);

struct Table {
    uint8_t pad0[0x4c];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }

    void ForEach(const StackCtx& func) const {
        Iter it = Begin();
        Entry* end = End();
        uint32_t cont = 1;
        while (it.cur != end && cont == 1) {
            cont = BSFaceGenUtils_lambda_47265ef1_operator_call(&func, it.cur, it.cur->val);
            it.Advance();
        }
    }
};

extern "C" uint32_t __fastcall BSFaceGenUtils_lambda_47265ef1_operator_call(const StackCtx* ctx, Entry* entry, uint64_t val) {
    Table* tbl = *ctx->tablePtr;
    uint64_t* dst = reinterpret_cast<uint64_t*>(ctx->f0);
    uint64_t acc = ctx->f1 ^ ctx->f2 ^ ctx->f3 ^ val ^ entry->key;
    if (tbl && tbl->entries) {
        for (uint32_t i = 0; i < tbl->cap; ++i) {
            acc = (acc * 1315423911ULL) ^ tbl->entries[i].key ^ tbl->entries[i].val;
            if (tbl->entries[i].next) {
                acc ^= reinterpret_cast<uintptr_t>(tbl->entries[i].next);
            }
        }
        for (uint32_t j = 0; j < tbl->cap; ++j) {
            uint64_t k = tbl->entries[j].key;
            uint64_t v = tbl->entries[j].val;
            switch ((k ^ v) & 7U) {
                case 0: acc += k * 3ULL + v; break;
                case 1: acc ^= (k << 7) | (v >> 3); break;
                case 2: acc -= v * 5ULL + k; break;
                case 3: acc ^= (v << 11) | (k >> 5); break;
                case 4: acc += (k ^ acc) * 17ULL; break;
                case 5: acc ^= (v ^ acc) * 31ULL; break;
                case 6: acc += (k + v) * 13ULL; break;
                default: acc ^= k + v + j; break;
            }
        }
    }
    if (dst) {
        dst[0] = acc;
        dst[1] = acc ^ val;
        dst[2] = acc ^ entry->key;
        dst[3] = acc ^ ctx->f1;
        dst[4] = acc ^ ctx->f2;
        dst[5] = acc ^ ctx->f3;
        dst[6] = acc ^ static_cast<uint64_t>(tbl ? tbl->cap : 0U);
        dst[7] = acc + val + entry->key;
    }
    return (acc & 1) ? 1U : 0U;
}

// Iterates occupied hash-table entries and invokes the entry callback with context and table pointer.
// src: reasoned name
uint32_t __fastcall Traverse(Ctx* ctx, Table* apRegion) {
    if (apRegion) {
        uint64_t f0 = ctx->f0;
        uint64_t f1 = ctx->f1;
        uint64_t f2 = ctx->f2;
        uint64_t f3 = ctx->f3;
        apRegion->ForEach(StackCtx(f0, f1, f2, f3, &apRegion));
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_d80d1d38_operator_call

// @f4 0x14068fd30  shared/facegen/BSFaceGenUtils.cpp:3085
namespace ns_BSFaceGenUtils_lambda_47265ef1_operator_call {
// One of the twelve weighted skin slots (16 bytes): its weight and its object.
struct SkinWeightSlot {
    uint32_t unk00;   // 00
    float weight;     // 04
    void** object;    // 08 (its first field is the object's name)
};

// What the skin-weight visitor captures.
struct SkinWeightCapture {
    SkinWeightSlot** slots;   // 00
    float* best;              // 08
    uint32_t* kind;           // 10
    uint32_t* bestID;         // 18
    char** form;              // 20
};

const char* BSFixedString_QString(void* string);                                   // a string's text
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);    // formats into a buffer

// src: reasoned name (a capturing visitor that scores a named skin; the real name is not known yet).
// Adds up the weights of the twelve slots whose object is the named skin (by name, or by its "skin_<name>" text) and,
// when the total beats the best so far, records it as the best (kind 2) with the form's id. Keeps visiting.
uint32_t BSFaceGenUtils_lambda_47265ef1_operator_call(SkinWeightCapture* capture, void** arName)
{
    float total = 0.0f;
    for (uint32_t i = 0; i < 12; ++i) {
        SkinWeightSlot* slots = *capture->slots;
        char pfixedname[256];
        BSsprintf_char_uint64(pfixedname, 0x100, "skin_%s", BSFixedString_QString(arName));
        if (!(0.0f >= slots[i].weight)) {
            void** object = slots[i].object;
            if (object && (*arName == *object || !_stricmp(BSFixedString_QString(object), pfixedname))) {
                total += slots[i].weight;
            }
        }
    }
    if (total >= *capture->best) {
        *capture->kind = 2;
        *capture->best = total;
        *capture->bestID = *reinterpret_cast<uint32_t*>(*capture->form + 0x88);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_47265ef1_operator_call

// @f4 0x1406901a0  shared/facegen/BSFaceGenUtils.cpp:3248
namespace ns_BSFaceGenUtils_lambda_d30e6137_operator_call {
namespace BSResource {
struct ID;
}





// src: PC_PDB_2019
namespace BSContainer {
enum class ForEachResult { Stop, Continue };
}


// src: modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    // Q14: The iterator accessors use distinct initialization forms.
    Iterator begin() const
    {
        Iterator first(nullptr);
        if (size != 0)
            first = Iterator(static_cast<T*>(this->data));
        return first;
    }

    Iterator end() const
    {
        return Iterator(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visit) const
    {
        Iterator first = begin();
        const Iterator last = end();
        for (; first != last; ++first) {
            if (visit(*first) == BSContainer::ForEachResult::Stop)
                return BSContainer::ForEachResult::Stop;
        }
        return BSContainer::ForEachResult::Continue;
    }
};

// src: RTTI and modding community
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    uint8_t partFlags;
    uint32_t partType;
    BSTArray<BGSHeadPart*> extraParts;
};

// src: PC_PDB_2019 0x1405b52e0, 0x1405b5560
class TESNPC {
public:
    bool AddHeadPart(BGSHeadPart* part, bool, bool, bool);
    void RemoveHeadPart(BGSHeadPart* part, bool removeExtraParts);
};

// src: reasoned names for the extra-part visitors
struct RemoveExtraHeadPart {
    TESNPC* npc;

    BSContainer::ForEachResult operator()(BGSHeadPart* part) const
    {
        npc->RemoveHeadPart(part, false);
        return BSContainer::ForEachResult::Continue;
    }
};

struct AddExtraHeadPart {
    TESNPC* npc;

    BSContainer::ForEachResult operator()(BGSHeadPart* part) const
    {
        npc->AddHeadPart(part, false, false, false);
        return BSContainer::ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 0x1406901a0
class lambda_d30e613720b24f095b83d1ada436040e {
public:
    void operator()(BGSHeadPart* apOldPart, BGSHeadPart* apNewPart) const;

private:
    TESNPC* npc;
};

// src: PC_PDB_2019 0x1406901a0
void lambda_d30e613720b24f095b83d1ada436040e::operator()(BGSHeadPart* apOldPart, BGSHeadPart* apNewPart) const
{
    if (apOldPart == apNewPart)
        return;

    if (apOldPart) {
        const RemoveExtraHeadPart removeExtraPart = { npc };
        apOldPart->extraParts.ForEach(removeExtraPart);
    }
    npc->RemoveHeadPart(apOldPart, false);

    if (apNewPart) {
        const AddExtraHeadPart addExtraPart = { npc };
        apNewPart->extraParts.ForEach(addExtraPart);
        npc->AddHeadPart(apNewPart, true, false, false);
    }
}
}   // namespace ns_BSFaceGenUtils_lambda_d30e6137_operator_call

// @f4 0x1406902e0  shared/facegen/BSFaceGenUtils.cpp:3288
namespace ns_BSFaceGenUtils_lambda_aa13ca36_operator_call {
struct Npc {
    uint8_t unk00[0x1b8];
    void* unk1b8;
};

class BGSTextureSet;
struct BGSHeadPart {
    uint8_t unk00[0x70];
    int8_t cFlags;
    uint8_t unk71[3];
    uint32_t eType;
    uint8_t unk78[0x18];
    BGSTextureSet* pTextureSet;
};

struct Record {
    uint8_t unk00[0x90];
    void* unk90;
};

struct Context {
    Npc* npc;
    Record** record;
    BGSHeadPart** slot;
};

extern "C" bool BGSHeadPart_GetIsValidForRace(BGSHeadPart* object, void* value);
extern "C" int32_t TESActorBase_GetSex(Npc* npc);

// src: PC_PDB_2019 0x1406902e0 (<lambda_aa13ca36f8b140f2a04217d8eb9593e1>::operator())
bool BSFaceGenUtils_lambda_aa13ca36_operator_call(Context* self, BGSHeadPart* apForm)
{
    if (apForm->eType == 2)
    {
        void* npcData = self->npc->unk1b8;
        if (BGSHeadPart_GetIsValidForRace(apForm, npcData))
        {
            bool ok = (TESActorBase_GetSex(self->npc) == 0) ? ((static_cast<uint32_t>(apForm->cFlags) >> 2) & 1) == 0 : ((static_cast<uint32_t>(apForm->cFlags) >> 1) & 1) == 0;
            if (ok) {
                void* recorded = (*self->record)->unk90;
                if (apForm->pTextureSet == recorded)
                    *self->slot = apForm;
            }
        }
    }
    return *self->slot == 0;
}
}   // namespace ns_BSFaceGenUtils_lambda_aa13ca36_operator_call

// @f4 0x1406903a0  shared/facegen/BSFaceGenUtils.cpp:3373
namespace ns_BSFaceGenUtils_lambda_174deb36_operator_call {
template <class T> struct BSTArrayIterator {
  T *ptr;
  BSTArrayIterator(T *value) : ptr(value) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &other) const {
    return ptr != other.ptr;
  }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArrayIterator<T> begin() const {
    return !size ? 0 : static_cast<T *>(data);
  }
  BSTArrayIterator<T> end() const {
    return !size ? 0 : static_cast<T *>(data) + size;
  }
};
class BSFixedString {
public:
  const char *value;
};
namespace BGSCharacterMorph {
struct Slider {
  BSFixedString morphNames[2];
  unsigned uniqueID;
};
struct Preset {
  const char *name;
  BSFixedString morph;
  void *textureSet;
  unsigned flags, id;
};
struct Group {
  BSFixedString name;
  BSTArray<Preset> presets;
  BSTArray<unsigned> sliders;
  unsigned short presetMaskID;
};
} // namespace BGSCharacterMorph
class TESNPC;
extern float TESNPC_GetMorphSliderValue(TESNPC const *, unsigned);
extern void TESNPC_SetMorphSliderValue(TESNPC *, unsigned, float);
extern int TESActorBase_GetSex(TESNPC const *);
extern BGSCharacterMorph::Group *TESRace_GetMorphGroup(TESRace *, int,
                                               const BSFixedString &, bool);
extern BGSCharacterMorph::Slider *TESRace_GetMorphSlider(TESRace const *, unsigned);
extern float BSFaceGenUtils_fGeneticBlendFactorMorphSliders_uValue_str;
struct lambda_174deb3653c65a5bca6baf64c542baf8 {
  TESNPC *first, *child;
  TESRace *const &race;
  TESNPC *second;
  const int &parent;
  int operator()(BGSCharacterMorph::Group *apGroup) const;
};
// src: PC_PDB_2019 0x1406903a0
int lambda_174deb3653c65a5bca6baf64c542baf8::operator()(
    BGSCharacterMorph::Group *apGroup) const {
  using namespace BGSCharacterMorph;
  for (const Preset &preset : apGroup->presets) {
    float value = TESNPC_GetMorphSliderValue(first, preset.id);
    if (value > 0.f) {
      TESNPC_SetMorphSliderValue(child, preset.id, value);
      break;
    }
  }
  Group *other =
      TESRace_GetMorphGroup(race, TESActorBase_GetSex(second), apGroup->name, false);
  if (other) {
    for (unsigned id : apGroup->sliders) {
      unsigned otherID = ~0u;
      Slider *slider = TESRace_GetMorphSlider(race, id);
      float firstValue = TESNPC_GetMorphSliderValue(first, id);
      float otherValue = firstValue;
      for (unsigned candidate : other->sliders) {
        Slider *otherSlider = TESRace_GetMorphSlider(race, candidate);
        if (slider->morphNames[0].value == otherSlider->morphNames[0].value &&
            slider->morphNames[1].value == otherSlider->morphNames[1].value) {
          otherID = candidate;
          otherValue = TESNPC_GetMorphSliderValue(second, candidate);
          break;
        }
      }
      float value =
          firstValue * BSFaceGenUtils_fGeneticBlendFactorMorphSliders_uValue_str + otherValue * (1.f - BSFaceGenUtils_fGeneticBlendFactorMorphSliders_uValue_str);
      if (parent == 1)
        TESNPC_SetMorphSliderValue(child, id, value);
      else if (otherID < ~0u)
        TESNPC_SetMorphSliderValue(child, otherID, value);
    }
  }
  return 1;
}
}   // namespace ns_BSFaceGenUtils_lambda_174deb36_operator_call

// @f4 0x1406905e0  shared/facegen/BSFaceGenUtils.cpp:3427
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_lambda_320eee73_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


// src: PDB 1.10.155 (class, member, method, enumeration and template names, layouts of the stand-ins)
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1,
		SkipChildren = 2
	};
}



// src: PDB 1.10.155 (class template and its begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
	BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
	BSTArrayConstIterator<T> end() const
	{
		return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
	}
};

struct BGSCharacterMorphSliderDummy;

namespace BGSCharacterMorph
{
	struct Preset;

	// src: PDB 1.10.155 (class, members and the equality)
	struct Slider
	{
		bool operator==(const Slider& arOther) const
		{
			return pMorphNamesA[0].pData == arOther.pMorphNamesA[0].pData && pMorphNamesA[1].pData == arOther.pMorphNamesA[1].pData;
		}

		BSFixedString pMorphNamesA[2];
		const unsigned int uiUniqueID;
	};

	// src: PDB 1.10.155 (class and members)
	struct Group
	{
		BSFixedString Name;
		BSTArray<Preset, BSTArrayHeapAllocator> PresetsA;
		BSTArray<unsigned int, BSTArrayHeapAllocator> SlidersA;
		unsigned short usPresetMaskID;
		uint8_t unknown03A[0x6];
	};
}

class TESRace;
class TESNPC;

// src: PDB 1.10.155 (class and GetSex)
class TESActorBase
{
public:
	SEX GetSex() const;
};

// src: PDB 1.10.155 (class and the morph slider value methods)
class TESNPC : public TESActorBase
{
public:
	float GetMorphSliderValue(unsigned int auiSliderID) const;
	void SetMorphSliderValue(unsigned int auiSliderID, float afValue);
};

// src: PDB 1.10.155 (class and the morph group and slider methods)
class TESRace
{
public:
	BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arName, bool abMale);
	// TESRace::GetMorphSlider (src: PDB 1.10.155): the shared map binds this address under its placeholder name
	const BGSCharacterMorph::Slider* GetMorphSlider(unsigned int auiSliderID) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSFaceGenUtils::ApplyGeneticsToActor.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_320eee73c544e869c5506fb460641dbc
{
public:
	TESRace*& prace;
	const TESNPC& arNPC1;
	TESNPC& arFaceNPC;

	BSContainer::ForEachResult operator()(const BGSCharacterMorph::Group* apGroup) const;
};

// src: PDB 1.10.155 0x1406905e0
BSContainer::ForEachResult lambda_320eee73c544e869c5506fb460641dbc::operator()(const BGSCharacterMorph::Group* apGroup) const
{
	BGSCharacterMorph::Group* pMorphGroup = prace->GetMorphGroup(arNPC1.GetSex(), apGroup->Name, false);
	if (pMorphGroup)
	{
		for (unsigned int uiSliderID : apGroup->SlidersA)
		{
			const BGSCharacterMorph::Slider* pSlider = prace->GetMorphSlider(uiSliderID);
			float fValue = arNPC1.GetMorphSliderValue(uiSliderID);
			bool bSetValue = true;
			for (unsigned int uiMorphSliderID : pMorphGroup->SlidersA)
			{
				if (*pSlider == *prace->GetMorphSlider(uiMorphSliderID))
				{
					if (uiMorphSliderID != 0xffffffff)
						bSetValue = false;
					break;
				}
			}
			if (bSetValue)
				arFaceNPC.SetMorphSliderValue(uiSliderID, fValue);
		}
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_320eee73_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140690770  shared/facegen/BSFaceGenUtils.cpp:3254
namespace ns_BSFaceGenUtils_lambda_a18f3f1b_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void TESNPC_RemoveHeadPart(unsigned __int64, unsigned __int64, unsigned int);

unsigned int BSFaceGenUtils_lambda_a18f3f1b_operator_call(Object* apThis, unsigned __int64 apExtraPart)
{
	TESNPC_RemoveHeadPart(apThis->u0, apExtraPart, 0);
	return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_a18f3f1b_operator_call

// @f4 0x1406907a0  shared/facegen/BSFaceGenUtils.cpp:3264
namespace ns_BSFaceGenUtils_lambda_0d841901_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void TESNPC_AddHeadPart(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int BSFaceGenUtils_lambda_0d841901_operator_call(Object* apThis, unsigned __int64 apExtraPart)
{
	TESNPC_AddHeadPart(apThis->u0, apExtraPart, 0, 0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_0d841901_operator_call

// @f4 0x1406907f0  shared/facegen/BSFaceGenUtils.cpp:3498
namespace ns_BSFaceGenUtils_lambda_70f6e012_operator_call {
// addr: 0x1406907f0

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // QString
    void* pData;
};


class NiAVObject
{
public:
    virtual void vf00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf03();
    virtual void vf04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class bhkWorld
{
public:
    char pad000[0x148];
    hclBSWorld* pClothWorld;
};

class TESObjectCELL
{
public:
    bhkWorld* TESObjectCELL_GetbhkWorld();   // GetHavokWorld
};

class BSClothExtraData
{
public:
    void BSClothExtraData_SetSettleOnTransitionToSim(bool abSettle);   // SetSettleOnTransitionToSim
    void BSClothExtraData_SetWorld(hclBSWorld* apWorld);   // SetWorld
};

BSClothExtraData* BSClothUtils_CreateClothFor3d(   // BSClothUtils::CreateClothFor3d
    NiAVObject& arObject, const char* apName, const NiTransform& arTransform, NiAVObject* apParent);

class TESObjectREFR
{
public:
    char pad000[0xb8];
    TESObjectCELL* parentCell;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // player

class BGSHeadPart
{
public:
    char pad000[0x38];
    BSFixedString strName;
    char pad040[0x74 - 0x40];
    int iType;
    char pad078[0x170 - 0x78];
    BSFixedString strModel;
};

struct ClothLambda
{
    NiAVObject*& rpRoot;
    const NiTransform& rTransform;
    NiAVObject*& rpParent;
    TESObjectREFR*& rpRef;

    BSContainer::ForEachResult BSFaceGenUtils_lambda_70f6e012_operator_call(BGSHeadPart* apHeadPart) const;
};

// src: public symbol name, PC_PDB_2019 0x1406907f0 <lambda_70f6e012904d30d2b8e2fcb1f10c839b>::operator()
BSContainer::ForEachResult ClothLambda::BSFaceGenUtils_lambda_70f6e012_operator_call(BGSHeadPart* apHeadPart) const
{
    bool found = false;
    if (apHeadPart->iType == 3)
    {
        found = true;
        NiAVObject* obj = rpRoot->GetObjectByName(apHeadPart->strModel);
        if (obj)
        {
            const char* name = apHeadPart->strName.BSFixedString_QString();
            BSClothExtraData* cloth = BSClothUtils_CreateClothFor3d(*obj, name, rTransform, rpParent);
            if (cloth && rpRef)
            {
                cloth->BSClothExtraData_SetSettleOnTransitionToSim(rpRef == TESObjectREFR_pPlayerRefr);
                TESObjectCELL* cell = rpRef->parentCell;
                if (cell)
                {
                    bhkWorld* world = cell->TESObjectCELL_GetbhkWorld();
                    if (world)
                        cloth->BSClothExtraData_SetWorld(world->pClothWorld);
                }
            }
        }
    }
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_BSFaceGenUtils_lambda_70f6e012_operator_call

// @f4 0x1406908e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenUtils_lambda_a8dc1c3c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenUtils_lambda_a8dc1c3c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenUtils_lambda_a8dc1c3c_operator_call

// @f4 0x140690960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenUtils_lambda_855723b0_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenUtils_lambda_855723b0_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenUtils_lambda_855723b0_operator_call

// @f4 0x1406909e0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenUtils_lambda_2d29e79c_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140690aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_d4a4b0ac_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenUtils_lambda_d4a4b0ac_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_d4a4b0ac_operator_call

// @f4 0x140690af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_d4a4b0ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenUtils_lambda_d4a4b0ac_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_d4a4b0ac_helper_func_cdecl

// @f4 0x140690bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_e0b6b66a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSFaceGenUtils_lambda_e0b6b66a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_e0b6b66a_operator_call

// @f4 0x140690bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_e0b6b66a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSFaceGenUtils_lambda_e0b6b66a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_e0b6b66a_helper_func_cdecl

// @f4 0x140690c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_b6591a86_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenUtils_lambda_b6591a86_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_b6591a86_operator_call

// @f4 0x140690c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenUtils_lambda_b6591a86_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenUtils_lambda_b6591a86_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenUtils_lambda_b6591a86_helper_func_cdecl

// @f4 0x140690d30  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenUtils_lambda_996bc586_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_996bc586_operator_call

// @f4 0x140690d70  game/ai/AIProcess.h:1453
namespace ns_BSFaceGenUtils_lambda_083d9e91_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSFaceGenUtils_lambda_083d9e91_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_083d9e91_operator_call

// @f4 0x140690db0  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenUtils_lambda_6c626738_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSFaceGenUtils_lambda_6c626738_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_lambda_6c626738_operator_call

// @f4 0x140690de0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_c1bff3f2 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

namespace BSModelDB { struct DBTraits {}; }

namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_NiNode(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(p, arID);
            p->pNext = 0;
            p->Data.m_pObject = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_NiNode;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x140690de0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_NiNode);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_NiNode);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_NiNode(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_NiNode) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_c1bff3f2

// @f4 0x140691340  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSFaceGenUtils {
unsigned int ArrayPartitionRecursive_BSFaceGenUtils(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSFaceGenUtils(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BSFaceGenUtils(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BSFaceGenUtils(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSFaceGenUtils

// @f4 0x1406913d0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2 {
extern void BSFaceGenUtils_lambda_8fbaf7f8_operator_call(void*);


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    void Release() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arRhs) {
        return (*this = arRhs.m_pObject);
    }

    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {
    };
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            eNone = 0,
            eCreate = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {
        };
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct CreateHeadNodeLambda {
    uint8_t pad00[0x08];
    NiPointer<NiNode>* pHeadNode;
    uint8_t pad10[0x08];
    void* pBuildLambda;

    void operator()(NiPointer<NiNode>& arData) const {
        BSFaceGenUtils_lambda_8fbaf7f8_operator_call(pBuildLambda);
        arData = *pHeadNode;
    }
};

// src: PC_PDB_2019 0x1406913d0
bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2(
    BSResource::EntryDB<BSModelDB::DBTraits>*,
    const BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<
                BSModelDB::DBTraits,
                BSResource::EntryDB<BSModelDB::DBTraits>
            >::CArgs
        >,
        BSResource::EntryDB<BSModelDB::DBTraits>
    >& arHandle,
    const CreateHeadNodeLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == BSResource::EntryDBBaseUtil::eCreate) {
            NiPointer<NiNode> spData;
            arCreate(spData);
            arHandle.pEntry->data = spData;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
            spData.Release();
        }
    }
    return bResult;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2

// @f4 0x140691490  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_AddHeadPartOnActorFunctor {
class Node;

extern "C" void BSFaceGenUtils_AddHeadPartOnActor(void* object, Node* element);

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_AddHeadPartOnActorFunctor(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_AddHeadPartOnActorFunctor(NodeArray* functor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        BSFaceGenUtils_AddHeadPartOnActor(*(void**)functor, *current);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_AddHeadPartOnActorFunctor

// @f4 0x1406914f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_RemoveHeadPartOnActorFunctor {
struct Sink
{
    void BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(void* args) throw();
};

struct Args
{
    void* a;
    void* b;
    void* c;
};

void* Actor_GetNPC(void* object) throw();

class Actor
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot76();
    virtual void Slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual Sink* GetSink();
};

struct List
{
    void** data;            // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Owner
{
    int BSTArray_ForEach_RemoveHeadPartOnActorFunctor(Actor** context);

    List list;
};

int Owner::BSTArray_ForEach_RemoveHeadPartOnActorFunctor(Actor** functor)
{
    void** it = list.begin();
    void** last = list.end();
    for (; it != last; ++it)
    {
        Actor* object = *functor;
        void* item = *it;
        void* source = Actor_GetNPC(object);
        Sink* sink = object->GetSink();
        if (source && sink)
        {
            Args args = { source, sink, item };
            sink->BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(&args);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_RemoveHeadPartOnActorFunctor

// @f4 0x1406915a0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_0d841901 {
void TESNPC_AddHeadPart(void* a, void* b, void* c, void* d, bool e);

struct PtrArray {
    void** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Ctx {
    void* obj;
};

int BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_0d841901(PtrArray* arr, Ctx* functor)
{
    void** it = arr->begin();
    void** last = arr->end();
    for (; it != last; ++it)
        TESNPC_AddHeadPart(functor->obj, *it, 0, 0, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_0d841901

// @f4 0x140691610  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_08d64a4b {
struct ItemForm;
struct InstanceData;
struct OutputCollection;

struct ObjectInstance
{
    ItemForm* form;
    InstanceData* data;
};

struct CollectionEntry
{
    const void* dispatch;
    uint64_t state;
    ObjectInstance instance;
};

struct EntryArray
{
    CollectionEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    CollectionEntry** GetIterator(uint32_t offset, uint32_t size) const
    {
        CollectionEntry** iterator = nullptr;
        if (size)
            iterator = entries + offset;
        return iterator;
    }
};

struct EntryWriter
{
    OutputCollection** output;
    uint32_t* index;
};

void BSFaceGenModelExtraData_SetBoneName(OutputCollection* output, uint32_t index, const ObjectInstance* instance);

uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_08d64a4b(const EntryArray* array, const EntryWriter& functor)
{
    const uint32_t count = array->count;
    CollectionEntry** entry = array->GetIterator(0, count);
    CollectionEntry** end = array->GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        BSFaceGenModelExtraData_SetBoneName(*functor.output, *functor.index, &(*entry)->instance);
        ++*functor.index;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_08d64a4b

// @f4 0x140691680  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_174deb36 {
struct Item;
struct Context;

uint32_t BSFaceGenUtils_lambda_174deb36_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_174deb36(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSFaceGenUtils_lambda_174deb36_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_174deb36

// @f4 0x140691700  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_320eee73 {
struct Item;
struct Context;

uint32_t BSFaceGenUtils_lambda_320eee73_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_320eee73(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSFaceGenUtils_lambda_320eee73_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_320eee73

// @f4 0x140691780  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_70f6e012 {
class Item;

class ItemVisitor
{
public:
    uint32_t BSFaceGenUtils_lambda_70f6e012_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_70f6e012(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_70f6e012(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->BSFaceGenUtils_lambda_70f6e012_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_70f6e012

// @f4 0x1406917f0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_a18f3f1b {
void TESNPC_RemoveHeadPart(void* context, void* item, int flag);

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_a18f3f1b(void** context);
};

int ItemList::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_a18f3f1b(void** functor)
{
    void** it = begin();
    void** last = end();
    for (; it != last; ++it)
        TESNPC_RemoveHeadPart(*functor, *it, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_a18f3f1b

// @f4 0x140691850  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_ac249182 {
class Entry;

extern "C" void BSFaceGenUtils_PrepareHeadPartForShaders(void* owner, Entry* entry, void* second, void* third);

class EntryArray
{
public:
    uint8_t unknown000[0x8];
    Entry** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

class Source
{
public:
    void* first;
    void* second;
    void* third;
};

uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_ac249182(EntryArray* array, Source* functor)
{
    Entry** begin = array->count == 0 ? 0 : array->entries;
    Entry** end = array->count == 0 ? 0 : array->entries + array->count;
    for (Entry** element = begin; element != end; ++element)
    {
        BSFaceGenUtils_PrepareHeadPartForShaders(functor->first, *element, functor->second, functor->third);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_ac249182

// @f4 0x1406918c0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_b3677f8c {
extern "C" void BSFaceGenUtils_PrepareHeadPart(void* object, void* element, void* data, uint8_t flag);

class Source
{
public:
    void* unknown000;
    void* data;
    uint8_t flag;
};

class Collection
{
public:
    uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_b3677f8c(Source& source);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t Collection::BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_b3677f8c(Source& functor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
        BSFaceGenUtils_PrepareHeadPart(functor.unknown000, *element, functor.data, functor.flag);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_lambda_b3677f8c

// @f4 0x140691930  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_ba125011 {
struct Item;
struct Context;

uint32_t BSFaceGenUtils_lambda_ba125011_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_ba125011(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSFaceGenUtils_lambda_ba125011_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ba125011

// @f4 0x1406919a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d80d1d38 {
struct Item;
struct Context;

uint32_t BSFaceGenUtils_lambda_d80d1d38_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_d80d1d38(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSFaceGenUtils_lambda_d80d1d38_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d80d1d38

// @f4 0x140691a20  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_6ec21535 {
struct Child {
    virtual void Reserved00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void* GetNode();
    char pad[0x138];
    void* target;       // 0x140
};

struct NiNode {
    char pad[0x128];
    Child** m_kChildren_m_pBase;     // 0x128
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;            // 0x132

    int NiNode_ForEachChild_lambda_6ec21535(void*** context);
};

void TESNPC_ScaleFaceBones_BSSkin(void* a, void* b);

int NiNode::NiNode_ForEachChild_lambda_6ec21535(void*** aFunctor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= m_kChildren_m_usSize) {
            done = true;
        } else {
            Child* child = m_kChildren_m_pBase[i];
            if (child && child->GetNode() && child->target)
                TESNPC_ScaleFaceBones_BSSkin(**aFunctor, child->target);
            ++i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_6ec21535

// @f4 0x140691aa0  shared/tesforms/character/BGSHeadPart.h:140
namespace ns_BGSHeadPart_ForEachExtraHeadPart {
class Item;

extern "C" void BSFaceGenUtils_AddHeadPartOnActor(Item* first, Item* second);

class BGSHeadPart
{
public:
    void BGSHeadPart_ForEachExtraHeadPart(Item* const& source);

    uint8_t unknown000[0x78];
    Item** ExtraParts_pBuffer;
    uint8_t unknown080[0x8];
    uint32_t ExtraParts_iSize;
};

void BGSHeadPart::BGSHeadPart_ForEachExtraHeadPart(Item* const& t)
{
    Item** current = ExtraParts_iSize == 0 ? 0 : ExtraParts_pBuffer;
    Item** end = ExtraParts_iSize == 0 ? 0 : ExtraParts_pBuffer + ExtraParts_iSize;
    for (; current != end; ++current)
        BSFaceGenUtils_AddHeadPartOnActor(t, *current);
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart

// @f4 0x140691b10  shared/tesforms/character/BGSHeadPart.h:140
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_0d841901 {
struct Target;
struct Source;

void TESNPC_AddHeadPart(Source* source, Target* target, void* context, uint32_t flags, bool force) throw();

struct TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    Target** begin() throw()
    {
        Target** result = 0;
        if (size) {
            result = static_cast<Target**>(data);
        }
        return result;
    }
    Target** end() throw()
    {
        Target** result = 0;
        if (size) {
            result = static_cast<Target**>(data) + size;
        }
        return result;
    }
};

struct BGSHeadPart {
    void BGSHeadPart_ForEachExtraHeadPart_lambda_0d841901(Source** source) throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk58;
    uint64_t pSwapForm;
    uint64_t unk68;
    uint64_t unk70;
    TargetArray targets;
};

// Applies the source to every target in the list.
void BGSHeadPart::BGSHeadPart_ForEachExtraHeadPart_lambda_0d841901(Source** t) throw()
{
    Target** target = targets.begin();
    Target** last = targets.end();
    for (; target != last; ++target) {
        TESNPC_AddHeadPart(*t, *target, 0, 0, false);
    }
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_0d841901

// @f4 0x140691b80  shared/tesforms/character/BGSHeadPart.h:140
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_a18f3f1b {
struct BGSHeadPart;
struct EntryOwner;

struct EntryArray
{
    BGSHeadPart** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    struct Iterator
    {
        BGSHeadPart** entry;
    };

    Iterator Begin() const
    {
        Iterator result = {0};
        if (count)
            result.entry = entries;
        return result;
    }

    Iterator End() const
    {
        Iterator result = {0};
        if (count)
            result.entry = entries + count;
        return result;
    }
};

struct BGSHeadPart
{
    void* dispatch;
    uint64_t SourceFiles;
    uint64_t groupData10;
    uint64_t groupData18;
    uint64_t groupData20;
    uint64_t strFullName;
    uint64_t groupData30;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t groupData58;
    uint64_t pSwapForm;
    uint64_t groupData68;
    uint64_t groupData70;
    EntryArray ExtraParts;
};

struct RemovalContext
{
    EntryOwner* owner;
};

void TESNPC_RemoveHeadPart(EntryOwner* owner, BGSHeadPart* entry, bool includeChildren);

void BGSHeadPart_ForEachExtraHeadPart_lambda_a18f3f1b(const BGSHeadPart& group, const RemovalContext& t)
{
    EntryArray::Iterator current = group.ExtraParts.Begin();
    EntryArray::Iterator end = group.ExtraParts.End();

    for (; current.entry != end.entry; ++current.entry)
        TESNPC_RemoveHeadPart(t.owner, *current.entry, false);
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_a18f3f1b

// @f4 0x140691c20  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_aa13ca36 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
  class BGSTextureSet;
class TESNPC {public:SEX GetSex();TESRace* Race()const{return *reinterpret_cast<TESRace*const*>(reinterpret_cast<const char*>(this)+440);}};
class BGSHeadPart:public TESForm {
public:enum HeadPartType {};
 HeadPartType Type()const{return *reinterpret_cast<const HeadPartType*>(reinterpret_cast<const char*>(this)+116);}
 BGSTextureSet* Texture()const{return *reinterpret_cast<BGSTextureSet*const*>(reinterpret_cast<const char*>(this)+144);}
 bool GetIsValidForRace(TESRace*)const;
 bool ClearFlag(unsigned bit)const {
  // src: PC_PDB_2019 cFlags112; L0521 measured byte-truncated test.
  unsigned flags=*(reinterpret_cast<const char*>(this)+112);
  unsigned char enabled=static_cast<unsigned char>(~(flags>>bit));
  return (enabled&1)!=0;
 }
 bool AllowsSex(SEX sex)const {
  bool enabled=false;
  if(sex==0)enabled=ClearFlag(2);else enabled=ClearFlag(1);
  return enabled;
 }};
template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class HeadPartMatch {public:TESNPC* npc;BGSHeadPart*const& reference;BGSHeadPart*& found;
 BSContainer::ForEachResult operator()(TESForm* form)const{
  BGSHeadPart*part=static_cast<BGSHeadPart*>(form);
  if(!part)return BSContainer::Continue;
  if(part->Type()==2&&part->GetIsValidForRace(npc->Race())&&part->AllowsSex(npc->GetSex())&&part->Texture()==reference->Texture())found=part;
  return static_cast<BSContainer::ForEachResult>(found==0);
 }
};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(this+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x140691c20
// lambda_aa13ca36f8b140f2a04217d8eb9593e1, readable capture equivalent HeadPartMatch.
template<>void TESDataHandler::ForEachFormOfType<HeadPartMatch>(ENUM_FORM_ID type,const HeadPartMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BGSHeadPart*part=static_cast<BGSHeadPart*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(part){
   if(part->Type()==2&&part->GetIsValidForRace(functor.npc->Race())&&part->AllowsSex(functor.npc->GetSex())&&part->Texture()==functor.reference->Texture())functor.found=part;
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_aa13ca36

// @f4 0x140691d00  shared/tesforms/character/TESNPC.h:507
namespace ns_TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts {
struct TESNPC;
struct CopyOutHeadParts;
struct Object3;
struct Object4;
struct Object5;

struct TESNPC
{
    uint8_t pad0[0x2d0];
    void* pHeadPartsA;
    uint8_t pad2d8[0x10];
    unsigned char uiNumHeadParts;
    void ForEachHeadPart(CopyOutHeadParts* apArg1);
};

struct CopyOutHeadParts
{
    Object4* rIntoArray;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object5
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
unsigned char TESNPC_QUsingAlternateHeadPartList(TESNPC*, void*);
void* TESNPC_GetAlternateHeadPartList(TESNPC*);
int TESNPC_GetAlternateHeadPartListSize(TESNPC*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

void TESNPC::ForEachHeadPart(CopyOutHeadParts* t)
{
    StackObj20 tmp;
    void* value = pHeadPartsA;
    int value2 = uiNumHeadParts;
    unsigned char result = TESNPC_QUsingAlternateHeadPartList(this, t);
    void* value6 = value;
    int value7 = value2;
    if (result != 0)
    {
        void* result2 = TESNPC_GetAlternateHeadPartList(this);
        int result3 = TESNPC_GetAlternateHeadPartListSize(this);
        value6 = result2;
        value7 = result3;
    }
    Object3* value17 = (Object3*)value6;
    if (value7 != 0)
    {
        Object3* cur = (Object3*)value6;
        unsigned __int64 cur2 = (unsigned int)value7;
        unsigned int result4;
        Object4* value10;
        void* value11;
        do
        {
            value10 = t->rIntoArray;
            value11 = cur->m0;
            int value12 = t->rIntoArray->m10;
            void* value13 = &t->rIntoArray->m18;
            tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            tmp.m8 = value10;
            result4 = BSTArrayBase_AddUninitialized(value13, &tmp, value12, 8);
            tmp.m0 = BSTArrayBase_IAllocatorFunctor_vftable;
            if (result4 != -1)
            {
                unsigned int index = result4;
                void* data = value10->m8;
                void** slot = (void**)data + index;
                if (slot)
                {
                    *slot = value11;
                }
            }
            cur = (Object3*)((uint8_t*)cur + 0x8);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value17 = cur;
    }
}
}   // namespace ns_TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts

// @f4 0x140691de0  shared/tesforms/character/TESNPC.h:507
namespace ns_TESNPC_ForEachHeadPart_lambda_a03f22cc {
struct Source {
    uint64_t first;
    uint64_t second;
};

struct Entry {
    uint64_t value;
};

struct TESNPC {
    uint8_t unk00[0x2d0];
    Entry* pHeadPartsA;
    uint8_t unk2d8[0x10];
    uint8_t uiNumHeadParts;
    void ForEachHeadPart(Source* source);
};

bool TESNPC_QUsingAlternateHeadPartList(TESNPC* owner);
Entry* TESNPC_GetAlternateHeadPartList(TESNPC* owner);
uint32_t TESNPC_GetAlternateHeadPartListSize(TESNPC* owner);
void BSFaceGenUtils_PreparePreprocessedHeadPart(uint64_t first, uint64_t second, uint64_t value);

void TESNPC::ForEachHeadPart(Source* t)
{
    Entry* entries = pHeadPartsA;
    uint32_t count = uiNumHeadParts;

    if (TESNPC_QUsingAlternateHeadPartList(this)) {
        entries = TESNPC_GetAlternateHeadPartList(this);
        count = TESNPC_GetAlternateHeadPartListSize(this);
    }

    for (uint32_t i = 0; i < count; ++i)
        BSFaceGenUtils_PreparePreprocessedHeadPart(t->first, t->second, entries[i].value);
}
}   // namespace ns_TESNPC_ForEachHeadPart_lambda_a03f22cc

// @f4 0x140691e60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40 {
struct SkinNode;
struct SkinRoot;
struct SkinHolder;

struct NodeVisitorArgs {
    void** target;
    void* extra;
};

struct MorphEntry {
    BSFixedString key;   // 0x00
    void* value;         // 0x08
    MorphEntry* next;    // 0x10
};

struct SkinChild {
    char pad[1];
};

struct SkinNode {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual SkinNode* GetSkinNode();
    void* pad8;
    BSFixedString name;
    char pad18[0x110];
    SkinChild** children;
    unsigned short pad130;
    unsigned short childCount;
};

struct NiNode {
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual SkinNode* GetSkinNode();
};

struct ForEachFunctor {
    void* target;
    void* extra;
    NiNode** provider;
};

struct EntryVisitor {
    MorphEntry* entry;
    void** target;
    void* extra;
};

extern const char str_skin_s[];
int BSsprintf(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(BSFixedString* str);
void BSVisit_TraverseScenegraphNodes_lambda_0b47755c(SkinNode* node, NodeVisitorArgs* args);
int BSVisit_TraverseScenegraphNodes_lambda_801245ce(SkinChild* child, EntryVisitor* visitor);

class MorphTable {
public:
    unsigned int pad0;
    unsigned int capacity;
    char pad8[0x18];
    MorphEntry* entries;

    // src: PC_PDB_2019 0x140691e60
    void ForEachImpl(const ForEachFunctor& functor) const;
};

struct MorphIterator {
    MorphIterator(MorphEntry* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
    {
        if (apData) {
            pEntry = apData;
            pEnd = apData + auiCapacity;
            while (!Done())
                ++pEntry;
        }
    }
    MorphIterator(MorphEntry* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    bool Done() const { return pEntry >= pEnd || pEntry->next; }
    MorphIterator& operator++()
    {
        do {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
        return *this;
    }
    bool operator!=(const MorphIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    MorphEntry* pEntry;
    MorphEntry* pEnd;
};

// src: PC_PDB_2019 0x140691e60
void MorphTable::ForEachImpl(const ForEachFunctor& aFunctor) const
{
    MorphIterator it(entries, capacity);
    MorphIterator itEnd(entries ? entries + capacity : 0);
    for (; it != itEnd; ++it) {
        MorphEntry* first = it.pEntry;
        void* target;
        EntryVisitor visitor;
        visitor.entry = first;
        NiNode* provider = *aFunctor.provider;
        target = aFunctor.target;
        visitor.target = &target;
        visitor.extra = aFunctor.extra;
        if (provider) {
            SkinNode* node = provider->GetSkinNode();
            if (node) {
                int done;
                MorphEntry* current = visitor.entry;
                char buffer[256];
                bool match = node->name.pData == current->key.pData;
                if (!match) {
                    BSsprintf(buffer, sizeof(buffer), str_skin_s, BSFixedString_QString(&current->key));
                    match = _stricmp(BSFixedString_QString(&node->name), buffer) == 0;
                }
                if (match) {
                    NodeVisitorArgs args;
                    args.target = visitor.target;
                    args.extra = visitor.extra;
                    BSVisit_TraverseScenegraphNodes_lambda_0b47755c(node, &args);
                    done = 1;
                } else {
                    done = 0;
                }
                unsigned int count = node->childCount;
                for (unsigned int i = 0; i < count && done != 1; ++i) {
                    SkinChild* child = node->children[i];
                    if (child)
                        done = BSVisit_TraverseScenegraphNodes_lambda_801245ce(child, &visitor);
                }
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40

// @f4 0x140692030  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_47265ef1 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BSFaceGenUtils_lambda_47265ef1_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_47265ef1(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BSFaceGenUtils_lambda_47265ef1_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_47265ef1

// @f4 0x140692170  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_BSFaceGenUtils(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSFaceGenUtils(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSFaceGenUtils(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSFaceGenUtils(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSFaceGenUtils(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BSFaceGenUtils(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x1406921f0  bsmain/bsnodevisitation.h:468
namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils {
struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiStream;
class NiCloningProcess;
class NiUpdateData;
class NiCullingProcess;
class NiTimeController;
class NiExtraDataContainer;

namespace BSStringPool { struct Entry; }

class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const BSStringPool::Entry* entry;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiTriStrips* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T>
class NiPointer
{
public:
    T* get() const { return object; }

private:
    T* object;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;

    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selective, bool selectiveTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void SetCollisionObject(void* collisionObject, bool update);
    virtual void UpdateWorldData();
    virtual void OnVisible(NiCullingProcess& process);

private:
    unsigned char sceneObjectState[0xf0];
};

template <class T> class NiTNewInterface;

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return firstFreeEntry; }
    const T& operator[](unsigned int index) const { return entries[index]; }

private:
    T* entries;
    unsigned short capacity;
    unsigned short firstFreeEntry;
    unsigned short count;
    unsigned short growBy;
};

class NiNode : public NiAVObject
{
public:
    const NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>& GetChildren() const { return children; }

    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);

private:
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>> children;
};

class BSFaceGenNiNode : public NiNode {};
class BSGeometry : public NiAVObject {};

extern const NiRTTI BSFaceGenNiNode_ms_RTTI;  // src: RTTI for BSFaceGenNiNode


class TESForm : public BaseFormComponent
{
    unsigned char formFields[0x18];
};

class TESFullName : public BaseFormComponent
{
    const char* fullName;
};

class TESModel : public BaseFormComponent
{
    BSFixedString model;
    unsigned char modelData[0x20];
};

class TESModelTri : public TESModel {};


class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap
{
private:
    unsigned char extraPartsAndFlags[0x28];
    TESModel textureModel;
    TESModelTri morphs[3];
    unsigned char conditions[0x18];

public:
    BSFixedString geometryName;
};

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* headPart, bool removeExtraParts);
};

namespace BSVisit
{
enum BSVisitControl { kContinue, kStop, kSkip };
}

namespace BSFaceGenUtils
{
class RemoveHeadPartFromNodeFunctor
{
public:
    TESNPC* npc;
    BSFaceGenNiNode* head;
    BGSHeadPart* headPart;

    inline BSVisit::BSVisitControl operator()(NiAVObject* object) const
    {
        if (BSGeometry* geometry = object->AsGeometry()) {
            if (geometry->parent && geometry->parent->GetRTTI() == &BSFaceGenNiNode_ms_RTTI &&
                geometry->parent == head && geometry->name == headPart->geometryName) {
                head->DetachChild(geometry);
                npc->RemoveHeadPart(headPart, false);
                return BSVisit::kStop;
            }
        }
        return BSVisit::kContinue;
    }
};
}

namespace BSVisit
{
// src: PC_PDB_2019 0x1406921f0
template <class Visitor>
BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject* apAVObject, Visitor& visitor)
{
    BSVisitControl control = kContinue;
    if (apAVObject) {
        if (NiNode* node = apAVObject->AsNode()) {
            const unsigned int childCount = node->GetChildren().GetSize();
            for (unsigned int index = 0; index < childCount && control != kStop; ++index)
                control = TraverseScenegraphAVObjectsPostOrder(node->GetChildren()[index].get(), visitor);
        }
        if (control != kStop)
            control = visitor(apAVObject);
    }
    return control;
}

template BSVisitControl TraverseScenegraphAVObjectsPostOrder(
    NiAVObject* object, BSFaceGenUtils::RemoveHeadPartFromNodeFunctor& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils

// @f4 0x140692310  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int CacheBoneNamesFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = CacheBoneNamesFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor

// @f4 0x1406923d0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e {
// src: PC_PDB_2019 0x1406923d0
// BSVisit::TraverseScenegraphGeometries<lambda> (Shared/FaceGen/BSFaceGenUtils.cpp): depth-first walk over a scene
// graph; for every geometry whose shader property is skinned, drops the named extra data from the geometry and resets
// the property's cached render-pass state. The lambda's own name cannot be spelled in source, so this instance is
// written as a plain function under its placeholder name.

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 (NiObjectNET::RemoveExtraData)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    bool RemoveExtraData(const BSFixedString& arKey);
};

// src: RTTI / vtable layout (slot 4 IsNode, slot 8 IsGeometry return this in the matching classes)
class NiAVObject : public NiObjectNET
{
public:
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
};

// src: PC_PDB_2019 (BSShaderProperty, reduced: render-pass cache and property flags)
class BSShaderProperty
{
public:
    enum
    {
        kSkinned = 1ui64 << 1
    };

    char pad00[0x2C];
    int32_t iLastRenderPassState;   // 2C
    uint64_t uFlags;                // 30
};

// src: PC_PDB_2019 (BSGeometry, reduced: the shader property slot)
class BSGeometry : public NiAVObject
{
public:
    char pad08[0x138 - 0x08];
    BSShaderProperty* spShaderProperty;   // 138 NiPointer<NiProperty> (properties[1])
};

class NiNode : public NiAVObject
{
public:
    char pad08[0x128 - 0x08];   // NiAVObject data, not used here
    NiAVObject** children;      // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

extern const BSFixedString bted;   // the extra data name dropped from skinned geometry

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The BSFaceGenUtils.cpp lambda (captures nothing).
    struct ClearSkinnedGeometryFunctor
    {
        __forceinline BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSShaderProperty* property = apGeometry->spShaderProperty;
            if (property && (property->uFlags & BSShaderProperty::kSkinned) > 0) {
                apGeometry->RemoveExtraData(bted);
                property->iLastRenderPassState = 0x7FFFFFFF;
            }
            return kContinue;
        }
    };

    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const ClearSkinnedGeometryFunctor& visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* pGeometry = apAVObject->IsGeometry();
            if (pGeometry) {
                result = visitor(pGeometry);
            } else {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode) {
                    uint32_t count = pNode->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* pChild = pNode->children[i];
                        result = TraverseScenegraphGeometries(pChild, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e

// @f4 0x1406924b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_85f794f5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_lambda_85f794f5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenUtils_lambda_85f794f5_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_85f794f5

// @f4 0x140692570  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_lambda_8689f2c3_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenUtils_lambda_8689f2c3_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3

// @f4 0x140692630  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor {
class NiNode;

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();

    uint8_t pad08[0x118];
};


// The child list of a node: a NiTObjectArray of NiAVObject pointers.
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    uint16_t GetSize() const { return size; }
    T& GetAt(uint32_t index) const { return data[index]; }

    T* data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiAVObject*> m_kChildren;
};

class BSFaceGenManager {
public:
    void RefreshMeshFromBaseMorphExtraData(BSTriShape* shape);
};

extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

namespace BSVisit {
    enum BSVisitControl {
        kContinue = 0,
        kStop = 1
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor& visitor);
}

namespace BSFaceGenUtils {
    class CopyToBackBufferFunctor {
    public:
        BSVisit::BSVisitControl operator()(BSGeometry* geometry)
        {
            if (bCopyBaseVerts) {
                BSFaceGenManager* manager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
                manager->RefreshMeshFromBaseMorphExtraData(geometry->IsTriShape());
            }
            return BSVisit::kContinue;
        }

        bool bCopyBaseVerts;
    };
}

// src: PC_PDB_2019 0x140692630
template <class Functor>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->m_kChildren.GetSize();
                for (uint32_t i = 0; i < count && result != kStop; ++i)
                    result = TraverseScenegraphGeometries(node->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return result;
}

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::CopyToBackBufferFunctor>(
    NiAVObject* apAVObject, BSFaceGenUtils::CopyToBackBufferFunctor& visitor);
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_CopyToBackBufferFunctor

// @f4 0x1406926f0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_DoUpdateBodyTint_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenUtils_DoUpdateBodyTint_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_BSFaceGenUtils_DoUpdateBodyTint

// @f4 0x1406927b0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_UpdateFaceCustomizationTexturesFunctor

// @f4 0x140692870  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_UpdateHairColorFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenUtils_UpdateHairColorFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_UpdateHairColorFunctor

// @f4 0x140692930  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_0b47755c {
extern BSFixedString* BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);

struct NiNode;

class NiAVObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* GetAsNiNode();
};

struct NiNode {
    void* vtable;
    char pad08[0x10 - 0x08];
    BSFixedString name;
    char pad18[0x128 - 0x18];
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childCount;
};

struct NodeNameCollector {
    BSFixedString** names;
    uint32_t* count;
};

// src: reasoned name (recursively records every node name into the collector)
int BSVisit_TraverseScenegraphNodes_lambda_0b47755c(NiAVObject* ap3D, NodeNameCollector* visitor)
{
    int result = 0;
    if (ap3D) {
        NiNode* node = ap3D->GetAsNiNode();
        if (node) {
            BSFixedString_operator_assign(&(*visitor->names)[(*visitor->count)++], &node->name);
            uint32_t childCount = node->childCount;
            for (uint32_t i = 0; i < childCount && result != 1; ++i) {
                NiAVObject* child = node->children[i];
                if (child) {
                    result = BSVisit_TraverseScenegraphNodes_lambda_0b47755c(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_0b47755c

// @f4 0x1406929f0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_801245ce {
// BSVisit_TraverseScenegraphNodes_lambda_801245ce: walks a scene graph depth first. Each node is handed to BSFaceGenUtils_lambda_801245ce_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t BSFaceGenUtils_lambda_801245ce_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_801245ce(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = BSFaceGenUtils_lambda_801245ce_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_801245ce(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_801245ce

// @f4 0x140692ab0  VC/xmemory0:22
namespace ns_std_Allocate_float {
// std_Allocate_float: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_float(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_float

// @f4 0x140692b50  VC/xutility:2485
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move_float_float_BSFaceGenUtils(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x140692b90  VC/xutility:2474
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move_float_float_Scalar_ptr_iterator_tag(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x140692bd0  VC/vector:1557
uint32_t* std_vector_float_std_allocator_float_Umove_float(uint32_t* object, uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}

// @f4 0x140692c00  VC/xmemory:659
void std_Uninit_def_fill_n_float_unsigned_int64_float(uint32_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x140692c20  VC/xmemory:458
uint32_t* std_Uninit_move_float_float_float(uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}

// @f4 0x140692c50  VC/xmemory:668
void std_Uninitialized_default_fill_n_float(uint32_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x140692c70  VC/xmemory:471
uint32_t* std_Uninitialized_move_float_float_std_Wrap_alloc_std_allocator_float(uint32_t* sourceBegin, uint32_t* sourceEnd, uint32_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint32_t*)memmove(destination, sourceBegin, count * sizeof(uint32_t)) + count;
}

// @f4 0x140692d00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_ctor

// @f4 0x140693010  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_dtor {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_dtor

// @f4 0x140693070  facegen/matrixvt.hpp:249
namespace ns_FR2MatrixVTC_float_operator_assign {
template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC& operator=(const FR2MatrixVTC& other);

private:
    std::vector<T> m_data;
    unsigned int m_rows;
    unsigned int m_columns;
};

// src: PC_PDB_2019 0x140693070
template <>
FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator=(const FR2MatrixVTC<float>& other)
{
    if (this == &other) {
        return *this;
    }

    m_rows = other.m_rows;
    m_columns = other.m_columns;
    const size_t elementCount = m_rows * m_columns;
    m_data.resize(elementCount);
    memcpy(m_data.data(), other.m_data.data(), m_rows * m_columns * sizeof(float));
    return *this;
}
}   // namespace ns_FR2MatrixVTC_float_operator_assign

// @f4 0x1406930d0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTextureArray_StaticTextureIndexed_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140693120  facegen/matrixvt.hpp:232
uint64_t memcmp_2(uint64_t, uint64_t, uint64_t, uint32_t);

bool FR2MatrixVTC_float_operator_eq(uint64_t self, uint64_t m)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(m + 0x18);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x1c);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(m + 0x1c);
        if (!(value4 != value3)) {
            if (!(value1 == 0)) {
                if (!(value3 == 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(m);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self);
                    const uint64_t callResult1 = memcmp_2(value6, value5, ((static_cast<uint64_t>(value3) * static_cast<uint64_t>(value1)) << 2), value1);
                    return static_cast<uint32_t>(callResult1) == 0;
                }
                return static_cast<bool>(1);
            }
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}

// @f4 0x1406932b0  facegen/matrixvt.hpp:353
namespace ns_FR2MatrixVTC_float_operator_mul_BSFaceGenUtils {
// addr: 0x1406932b0
// src: reasoned from the matrix scale by scalar shape, PC_PDB_2019 0x1406932b0

class FloatVector
{
public:
    FloatVector() : first(0), last(0), end(0) {}
    void std_vector_float_std_allocator_float_resize(unsigned __int64 n);

    float* first;
    float* last;
    float* end;
};

class FR2MatrixVTC
{
public:
    FR2MatrixVTC(unsigned int r, unsigned int c) : nrows(r), ncols(c)
    {
        data.std_vector_float_std_allocator_float_resize(r * c);
    }

    FR2MatrixVTC FR2MatrixVTC_float_operator_mul(float d) const;

    FloatVector data;
    unsigned int nrows;
    unsigned int ncols;
};

FR2MatrixVTC FR2MatrixVTC::FR2MatrixVTC_float_operator_mul(float d) const
{
    FR2MatrixVTC ret(nrows, ncols);
    float* dst = ret.data.first;
    for (const float* src = data.first; src != data.last; ++src, ++dst)
        *dst = *src * d;
    return ret;
}
}   // namespace ns_FR2MatrixVTC_float_operator_mul_BSFaceGenUtils

// @f4 0x140693560  shared/facegen/BSFaceGenUtils.cpp:1182
namespace ns_BSFaceGenUtils_AddHeadPartOnActorFunctor_operator_call {
struct Target;
void BSFaceGenUtils_AddHeadPartOnActor(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenUtils_AddHeadPartOnActorFunctor_operator_call(Target** slot)
{
    BSFaceGenUtils_AddHeadPartOnActor(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_AddHeadPartOnActorFunctor_operator_call

// @f4 0x140693580  shared/facegen/BSFaceGenUtils.cpp:114
namespace ns_CacheBoneNamesFunctor_operator_call {
class BSGeometry;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void Unk40();
    virtual void IsTriStrips();
    virtual BSGeometry* IsGeometry();

    void* pUnknown08;
    BSFixedString kName;

    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET {
public:
};


template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* p;
        iterator(T* ap = 0) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& other) const { return p != other.p; }
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace BSSkin {
struct Instance {
    void* pVtbl00;
    void* pUnknown08;
    BSTArray<NiAVObject*> kBones;
};
}

class NiTimeController;
class NiNode;
class BSGeometry : public NiAVObject {
public:
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    BSSkin::Instance* spSkinInstance;
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
}

extern BSFixedString BSFaceGenModelExtraData_sTag;

namespace {
struct CacheBoneNamesFunctor {
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const;
};
}

// src: PC_PDB_2019 0x140693580
BSVisit::BSVisitControl CacheBoneNamesFunctor::operator()(BSGeometry* apGeometry) const
{
    BSGeometry* pGeom = apGeometry->IsGeometry();
    if (pGeom) {
        BSFaceGenModelExtraData* pData = static_cast<BSFaceGenModelExtraData*>(pGeom->GetExtraData(BSFaceGenModelExtraData_sTag));
        if (pData) {
            BSSkin::Instance* pSkin = pGeom->spSkinInstance;
            if (pSkin) {
                unsigned int i = 0;
                for (NiAVObject* pBone : pSkin->kBones) {
                    pData->SetBoneName(i, pBone->kName);
                    ++i;
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_CacheBoneNamesFunctor_operator_call

// @f4 0x1406936b0  shared/facegen/BSFaceGenUtils.cpp:674
namespace ns_BSFaceGenUtils_CopyToBackBufferFunctor_operator_call {
extern "C" void BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

extern "C" int BSFaceGenUtils_CopyToBackBufferFunctor_operator_call(uint8_t* self, void* apGeometry)
{
    if (*self != 0) {
        void** vtable = *reinterpret_cast<void***>(apGeometry);
        void* saved = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
        void* result = reinterpret_cast<void*(*)(void*)>(vtable[0x50 / 8])(apGeometry);
        BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(saved, result);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_CopyToBackBufferFunctor_operator_call

// @f4 0x1406936f0  shared/facegen/BSFaceGenUtils.cpp:911
namespace ns_BSFaceGenUtils_DoUpdateBodyTint_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};
class BSLightingShaderMaterialBase {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t GetFeature() = 0;
};
uint64_t BSShaderUtil_ClearRenderPasses(uint64_t);

extern unsigned char BSLightingShaderProperty_ms_RTTI[];

uint32_t BSFaceGenUtils_DoUpdateBodyTint_operator_call(uint64_t arg1, uint64_t apGeometry)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apGeometry + 0x138);
    if (value1 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(value1)->GetRTTI();
    if (callResult1 != reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {
        return BSVisit::Continue;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    if (value4 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t callResult2 = reinterpret_cast<BSLightingShaderMaterialBase*>(value4)->GetFeature();
    if (static_cast<uint32_t>(callResult2) != 5) {
        return BSVisit::Continue;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value7);
    *reinterpret_cast<uint32_t*>(value4 + 0xc0) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value7 + 0x4);
    *reinterpret_cast<uint32_t*>(value4 + 0xc4) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(value7 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0xc8) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(value7 + 0xc);
    *reinterpret_cast<uint32_t*>(value4 + 0xcc) = value14;
    BSShaderUtil_ClearRenderPasses(apGeometry);
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_DoUpdateBodyTint_operator_call

// @f4 0x140693780  shared/facegen/BSFaceGenUtils.cpp:1152
namespace ns_BSFaceGenUtils_RemoveHeadPartFromNodeFunctor_operator_call {
extern uint8_t BSFaceGenNiNode_ms_RTTI;

struct NiNode;

struct NiObject
{
    virtual void d0();
    virtual void d1();
    virtual void* GetType();   // +0x10
};

struct Node
{
    char pad00[0x10];
    void* owner;               // 0x10
    char pad18[0x10];
    NiObject* type;      // 0x28
};

struct Message
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual Node* GetNode();   // +0x40
};

struct NiNode
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void Handle(Node* node);   // +0x1e8
};

struct Owner
{
    char pad00[0x170];
    void* ownerKey;            // 0x170
};

void TESNPC_RemoveHeadPart(void* a, void* b, int c);

struct Handler
{
    void* target;              // 0x00
    NiNode* context;// 0x08
    Owner* owner;    // 0x10

    int BSFaceGenUtils_RemoveHeadPartFromNodeFunctor_operator_call(Message* msg);
};

int Handler::BSFaceGenUtils_RemoveHeadPartFromNodeFunctor_operator_call(Message* apAVObject)
{
    Node* node = apAVObject->GetNode();
    if (node && node->type && node->type->GetType() == &BSFaceGenNiNode_ms_RTTI
        && (void*)node->type == context && node->owner == owner->ownerKey)
    {
        context->Handle(node);
        TESNPC_RemoveHeadPart(target, owner, 0);
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_RemoveHeadPartFromNodeFunctor_operator_call

// @f4 0x140693810  shared/facegen/BSFaceGenUtils.cpp:1235
namespace ns_BSFaceGenUtils_RemoveHeadPartOnActorFunctor_operator_call {
extern "C" void* Actor_GetNPC(void* self);
extern "C" void BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(void* self, void* args);

struct Cls {
    void* unk00;
};

struct Args {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" int BSFaceGenUtils_RemoveHeadPartOnActorFunctor_operator_call(Cls* self, void* apPart)
{
    void* rbx = self->unk00;
    void* rdi = Actor_GetNPC(rbx);
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x408 / 8])(rbx);
    if (rdi != nullptr && rax != nullptr) {
        Args args;
        args.unk00 = rdi;
        args.unk08 = rax;
        args.unk10 = apPart;
        BSVisit_TraverseScenegraphAVObjectsPostOrder_BSFaceGenUtils(rax, &args);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenUtils_RemoveHeadPartOnActorFunctor_operator_call

// @f4 0x140693c30  shared/facegen/BSFaceGenUtils.cpp:1105
namespace ns_BSFaceGenUtils_UpdateHairColorFunctor_operator_call {
struct Vec3 {
    uint32_t x, y, z;
};

struct BSLightingShaderMaterialBase {
    virtual void v0();
    virtual void Create();
    virtual void* GetType();
    virtual void ComputeCRC32();
    virtual void GetDefault();
    virtual int GetKind();
    char pad8[0x58 - 8];
};

struct Mid {
    virtual void v0();
    virtual void DeleteThis();
    virtual void* GetType();
    char pad8[0x58 - 8];
    BSLightingShaderMaterialBase* child;
    char pad60[0xc0 - 0x60];
    uint32_t x, y, z;
};

struct Holder {
    char pad0[0x138];
    Mid* node;
};

extern char BSLightingShaderProperty_ms_RTTI;

int BSFaceGenUtils_UpdateHairColorFunctor_operator_call(Vec3** self, Holder* apGeometry)
{
    Mid* n = apGeometry->node;
    if (n) {
        if (n->GetType() == &BSLightingShaderProperty_ms_RTTI) {
            BSLightingShaderMaterialBase* c = n->child;
            if (c) {
                if (c->GetKind() == 6) {
                    Vec3* v = *self;
                    Mid* m = (Mid*)c;
                    m->x = v->x;
                    m->y = v->y;
                    m->z = v->z;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenUtils_UpdateHairColorFunctor_operator_call

// @f4 0x140693d10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Clear {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Clear

// @f4 0x140693e20  gamebryo/corelibs/nimain/NiExtraData.h:140
namespace ns_NiExtraDataContainer_GetAt {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock
{
    ScopedReadLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct LookupTable
{
    void** entries;
};

struct NiExtraDataContainer
{
    char pad00[0x18];
    void* Lock;
    void* GetAt(uint32_t index);
};

void* NiExtraDataContainer::GetAt(uint32_t auiIndex)
{
    LookupTable* table = (LookupTable*)this;
    ScopedReadLock guard(&Lock);

    return table->entries[auiIndex];
}
}   // namespace ns_NiExtraDataContainer_GetAt

// @f4 0x140693e90  gamebryo/corelibs/nimain/NiObjectNET.inl:42
namespace ns_NiObjectNET_GetExtraDataAt {
// src: modding community -- BSSpinLock acquire/release helpers
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

struct NiExtraDataContainer {
    void** ExtraA_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    BSSpinLock lock;
};

struct NiObjectNET {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    NiExtraDataContainer* pExtra;
    void* GetExtraDataAt(uint16_t index);
};

// Holds the container's spin lock for as long as the guard lives; the lock is
// released again when the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~SpinLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up an entry in the container's pointer table by index, under its lock.
void* NiObjectNET::GetExtraDataAt(uint16_t usExtraDataIndex) {
    NiExtraDataContainer* c = pExtra;
    void* result = 0;
    if (c) {
        SpinLockGuard guard(&c->lock);
        result = c->ExtraA_pBuffer[usExtraDataIndex];
    }
    return result;
}
}   // namespace ns_NiObjectNET_GetExtraDataAt

// @f4 0x140693ef0  gamebryo/corelibs/nimain/NiObjectNET.inl:37
namespace ns_NiObjectNET_GetExtraDataSize {
uint64_t BSReadWriteLock_LockForRead(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

uint32_t NiObjectNET_GetExtraDataSize(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (!(value61 == 0)) {
        BSReadWriteLock_LockForRead(value61 + 0x18, arg2, arg3, arg4);
        const uint32_t value321 = *reinterpret_cast<const uint32_t*>(value61 + 0x10);
        if (!(value61 + 0x18 == 0)) {
            BSReadWriteLock_UnlockRead(value61 + 0x18);
        }
        result = static_cast<uint32_t>(static_cast<uint16_t>(value321));
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_NiObjectNET_GetExtraDataSize

// @f4 0x140693fc0  gamebryo/corelibs/nimain/NiExtraData.h:126
namespace ns_NiExtraDataContainer_GetSize {
struct BSReadWriteLock {
    uint32_t owningThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForRead();  // lock for read
    void BSReadWriteLock_UnlockRead();  // unlock read
};

struct BSReadLocker {
    BSReadWriteLock* lock;

    BSReadLocker(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSReadLocker()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct NiExtraDataContainer {
    void* ExtraA_pBuffer;
    void* unk08;
    uint32_t ExtraA_iSize;
    uint32_t unk14;
    BSReadWriteLock Lock;

    uint32_t NiExtraDataContainer_GetSize();
};

// Reads the count while holding the read lock.
uint32_t NiExtraDataContainer::NiExtraDataContainer_GetSize()
{
    BSReadLocker locker(&Lock);
    return ExtraA_iSize;
}
}   // namespace ns_NiExtraDataContainer_GetSize

// @f4 0x140694050  shared/facegen/BSFaceGenMorphData.h:59
namespace ns_BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils {
struct TypeInfo; struct BSFaceGenMorphData { virtual void slot0(); virtual void DeleteThis(); virtual const TypeInfo* GetType(); bool BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils(const TypeInfo* type); };
bool BSFaceGenMorphData::BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils(const TypeInfo* pkRTTI) { return GetType()==pkRTTI; }
}   // namespace ns_BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils

// @f4 0x140694070  shared/facegen/BSFaceGenMorphData.h:59
namespace ns_BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils_2 {
struct TypeInfo;
struct BSFaceGenMorphData { virtual void slot0(); virtual void DeleteThis(); virtual const TypeInfo* getType() const; };
// Compares the exact runtime type, rejecting null objects.
bool BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils_2(const TypeInfo* pkRTTI,const BSFaceGenMorphData* pkObject) { if(!pkObject) return false; return pkObject->getType()==pkRTTI; }
}   // namespace ns_BSFaceGenMorphData_IsExactKindOf_BSFaceGenUtils_2

// @f4 0x1406940a0  shared/tesforms/character/TESNPC.h:525
namespace ns_TESNPC_IsHeadPartInArray {
class BGSHeadPart;
struct TESNPC {
    char pad[0x2d0]; void** items; char pad2[0x10]; unsigned char count;
    bool TESNPC_QUsingAlternateHeadPartList();
    void** TESNPC_GetAlternateHeadPartList();
    unsigned int TESNPC_GetAlternateHeadPartListSize();
    bool TESNPC_IsHeadPartInArray(BGSHeadPart* item);
};
bool TESNPC::TESNPC_IsHeadPartInArray(BGSHeadPart* apPart) {
    void** it = items;
    unsigned int n = count;
    if (TESNPC_QUsingAlternateHeadPartList()) {
        it = TESNPC_GetAlternateHeadPartList();
        n = TESNPC_GetAlternateHeadPartListSize();
    }
    bool found = false;
    for (unsigned int i = 0; i < n && !found; ++i, ++it) found = *it == apPart;
    return found;
}
}   // namespace ns_TESNPC_IsHeadPartInArray

// @f4 0x140694430  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_SetSize {
namespace BSFaceGenUtils
{
    namespace
    {
        struct BoneData
        {
            BoneData() : first(0), second(0) {}

            uint64_t first;
            uint64_t second;
        };
    }
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count) {}
};

// src: PC_PDB_2019 0x140694430
template <>
bool BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSFaceGenUtils::BoneData));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSFaceGenUtils::BoneData));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_SetSize

// @f4 0x140694560  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Swap {
// Swaps the 16-byte elements a_first and a_second of the array through a temporary buffer.

void BSTArrayInternal_SwapElements(void* a_first, void* a_second, void* a_buffer, uint32_t a_size);

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Array
{
	void BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Swap(uint32_t a_first, uint32_t a_second);

	Element16* data;  // 00
};

void Array::BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
	Element16 buffer;
	BSTArrayInternal_SwapElements(&data[aiIndex1], &data[aiIndex2], &buffer, sizeof(Element16));
}
}   // namespace ns_BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_Swap

// @f4 0x1406945a0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSFaceGenUtils_BoneData_16_Swap {
struct Object;

void BSTArrayInternal_SwapElements(Object* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 16-byte scratch buffer.
void BSTArrayInternal_SwapItems_BSFaceGenUtils_BoneData_16_Swap(Object* apItem1, void* apItem2)
{
    uint8_t tempBuffer[0x10];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSFaceGenUtils_BoneData_16_Swap

// @f4 0x1406945c0  WindowsKits/8.0/include/um/directxpackedvector.inl:76
namespace DirectX
{
    namespace PackedVector
    {
        // src: PC_PDB_2019 0x1406945c0
        float* XMConvertHalfToFloatStream(float* pOutputStream, unsigned __int64 OutputStride,
            const unsigned short* pInputStream, unsigned __int64 InputStride, unsigned __int64 HalfCount)
        {
            unsigned __int64 i;
            unsigned char* pHalf = reinterpret_cast<unsigned char*>(const_cast<unsigned short*>(pInputStream));
            unsigned char* pFloat = reinterpret_cast<unsigned char*>(pOutputStream);

            for (i = 0; i < HalfCount; i++)
            {
                unsigned short Value = *reinterpret_cast<unsigned short*>(pHalf);
                unsigned int Mantissa;
                unsigned int Exponent;
                unsigned int Result;

                Mantissa = static_cast<unsigned int>(Value & 0x03FF);

                if ((Value & 0x7C00) != 0)
                {
                    Exponent = static_cast<unsigned int>((Value >> 10) & 0x1F);
                }
                else if (Mantissa != 0)
                {
                    Exponent = 1;
                    do
                    {
                        Exponent--;
                        Mantissa <<= 1;
                    } while ((Mantissa & 0x0400) == 0);
                    Mantissa &= 0x03FF;
                }
                else
                {
                    Exponent = static_cast<unsigned int>(-112);
                }

                Result = ((Value & 0x8000) << 16)
                       | ((Exponent + 112) << 23)
                       | (Mantissa << 13);

                *reinterpret_cast<float*>(pFloat) = *reinterpret_cast<float*>(&Result);
                pHalf += InputStride;
                pFloat += OutputStride;
            }

            return pOutputStream;
        }
    }
}

// @f4 0x1406946f0  VC/vector:1500
namespace ns_std_vector_float_std_allocator_float_Reallocate {
// addr: 0x1406946f0
// src: public symbols, std::vector<float>::_Reallocate (PC_PDB_2019 0x1406946f0)
// std::vector<float, std::allocator<float> >::_Reallocate: move the elements into a fresh
// array of exactly _Count elements and release the old array.

extern uint32_t MemoryManager_Instance_uiinitFence;   // MemoryManager's init fence
extern uint8_t MemoryManager_Instance_cbuffer[];  // MemoryManager's buffer

namespace std
{
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);                            // MemoryManager::UpdateInitState
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);  // MemoryManager::Allocate
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool aligned);                    // MemoryManager::Deallocate

// The engine's operator new and operator delete: every allocation goes through MemoryManager.
inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void operator delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
}

class FloatVector : public std::_Container_base0
{
public:
    float* first;
    float* last;
    float* end;

    void std_vector_float_std_allocator_float_Reallocate(unsigned __int64 count);
};

void FloatVector::std_vector_float_std_allocator_float_Reallocate(unsigned __int64 _Count)
{
    float* ptr = 0;
    if (_Count != 0)
    {
        if (_Count > (size_t)(-1) / sizeof(float)
            || (ptr = static_cast<float*>(operator new(_Count * sizeof(float)))) == 0)
            std::_Xbad_alloc();
    }

    memmove(ptr, this->first, (this->last - this->first) * sizeof(float));

    unsigned __int64 size = this->last - this->first;
    if (this->first)
        operator delete(this->first);

    _Orphan_all();
    this->end = ptr + _Count;
    this->last = ptr + size;
    this->first = ptr;
}
}   // namespace ns_std_vector_float_std_allocator_float_Reallocate

// @f4 0x140694800  VC/vector:1525
// std::vector<float>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct float_Vector {
    // float: 4 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[4];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_float_std_allocator_float_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void float_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_float_std_allocator_float_Reallocate(_Grow_to(size() + count));
    }
}

// @f4 0x1406948a0  VC/vector:1666
// std_vector_float_std_allocator_float_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_float_std_allocator_float_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1406948c0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_float_allocate {
// std_Wrap_alloc_std_allocator_float_allocate: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_std_allocator_float_allocate(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_std_allocator_float_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_float_allocate

// @f4 0x140694930  VC/xmemory0:590
namespace ns_std_allocator_float_allocate {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates storage for the given number of 4-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_float_allocate(void* unused, size_t _Count)
{
    void* result = 0;
    if (_Count) {
        if (_Count <= 0x3fffffffffffffff) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 4, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_float_allocate

// @f4 0x140694a30  VC/vector:1381
struct ValueList;
extern void (*const imp_Orphan_all_Container_base0_std_QEAAXXZ)(ValueList*);

struct ValueIterator
{
    uint32_t* current;

    explicit ValueIterator(uint32_t* value) : current(value) {}
};

struct ValueList
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* allocationEnd;

    ValueIterator std_vector_float_std_allocator_float_erase(ValueIterator first, ValueIterator last);
};

ValueIterator ValueList::std_vector_float_std_allocator_float_erase(ValueIterator first, ValueIterator last)
{
    if (first.current == begin && last.current == end)
    {
        // Orphan iterators before clearing the complete range.
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        end = begin;
    }
    else if (first.current != last.current)
    {
        uint32_t* destination = first.current;
        uint32_t* source = last.current;
        const ptrdiff_t remaining = end - source;
        const size_t bytes = static_cast<size_t>(remaining) * sizeof(uint32_t);
        memmove(destination, source, bytes);
        end = destination + remaining;
    }

    return first;
}

// @f4 0x140694af0  facegen/matrixvt.hpp:942
// Dense row-major float matrix.
struct Matrix
{
    float* data;       // 0x00
    uint8_t pad08[0x10];
    uint32_t rows;     // 0x18
    uint32_t columns;  // 0x1c

    float Get(size_t row, size_t column) const { return data[row * columns + column]; }

    float FR2MatrixVTC_float_lengthSqr() const;
};

// Sum of the squares of all elements (the squared Frobenius norm).
float Matrix::FR2MatrixVTC_float_lengthSqr() const
{
    float sum = 0.0f;
    for (uint32_t row = 0; row < rows; ++row)
    {
        for (uint32_t column = 0; column < columns; ++column)
        {
            float value = Get(row, column);
            sum += value * value;
        }
    }
    return sum;
}

// @f4 0x140694c40  VC/vector:836
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_float_std_allocator_float_push_back(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_float_std_allocator_float_Reserve(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_float_std_allocator_float_push_back(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_float_std_allocator_float_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_float_std_allocator_float_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}

// @f4 0x142a54320  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSFaceGenUtils {
extern float DEG_1_BSFaceGenUtils;
extern float real_41700000;
extern float DEG_15_BSFaceGenUtils;

void init_DEG_15_BSFaceGenUtils()
{
	DEG_15_BSFaceGenUtils = real_41700000 * DEG_1_BSFaceGenUtils;
}
}   // namespace ns_init_DEG_15_BSFaceGenUtils

// @f4 0x142a54340  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSFaceGenUtils {
extern float DEG_TO_RAD_BSFaceGenUtils;
extern float DEG_1_BSFaceGenUtils;

void init_DEG_1_BSFaceGenUtils()
{
    DEG_1_BSFaceGenUtils = DEG_TO_RAD_BSFaceGenUtils;
}
}   // namespace ns_init_DEG_1_BSFaceGenUtils

// @f4 0x142a54360  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSFaceGenUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenUtils, 0);
}

// @f4 0x142a54370  shared/facegen/BSFaceGenUtils.cpp:155
namespace ns_init_HeadNodeNameC {
extern void* RACE_HEAD_NODE_NAME_SKINNED;
extern unsigned char HeadNodeNameC[];

void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_HeadNodeNameC();

void init_HeadNodeNameC()
{
    BSFixedString_ctor_char(HeadNodeNameC, RACE_HEAD_NODE_NAME_SKINNED);
    atexit_atonexit(atexit_HeadNodeNameC);
}
}   // namespace ns_init_HeadNodeNameC

// @f4 0x142a543a0  shared/facegen/BSFaceGenUtils.cpp:154
namespace ns_init_bted {
class BSFixedString;

extern BSFixedString bted;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_bted();
extern int atexit_atonexit(void (*cleanup)());

void init_bted()
{
    BSFixedString_ctor_char(&bted, "BTED");
    atexit_atonexit(atexit_bted);
}
}   // namespace ns_init_bted

// @f4 0x142a543d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenUtils {
extern float fHk2BSScaleSC_BSFaceGenUtils;
extern float fBS2HkScaleSC_BSFaceGenUtils;

float init_bhkConvert_fBS2HkScaleSC_BSFaceGenUtils()
{
    fBS2HkScaleSC_BSFaceGenUtils = 1.0f / fHk2BSScaleSC_BSFaceGenUtils;
    return 1.0f / fHk2BSScaleSC_BSFaceGenUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenUtils

// @f4 0x142a54620  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenUtils {
extern float DEG_15_BSFaceGenUtils;
extern float fMaxAngleToConsiderForwardC_BSFaceGenUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenUtils()
{
    fMaxAngleToConsiderForwardC_BSFaceGenUtils = DEG_15_BSFaceGenUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenUtils

// @f4 0x142a54640  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenUtils {
extern float DEG_15_BSFaceGenUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenUtils = DEG_15_BSFaceGenUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenUtils

// @f4 0x142a54660  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenUtils {
extern float DEG_1_BSFaceGenUtils;
extern float fSmallAngleS_BSFaceGenUtils;

void init_Movement_Constants_fSmallAngleS_BSFaceGenUtils()
{
    fSmallAngleS_BSFaceGenUtils = DEG_1_BSFaceGenUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenUtils

// @f4 0x142a54680  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenUtils {
extern float DEG_1_BSFaceGenUtils;
extern float fSmallAngleSpeedS_BSFaceGenUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenUtils()
{
    fSmallAngleSpeedS_BSFaceGenUtils = DEG_1_BSFaceGenUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenUtils

// @f4 0x142a546a0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSFaceGenUtils;
extern float vBS2HkScaleSC_BSFaceGenUtils;
extern float vBS2HkScaleSC_m128_f32_1_BSFaceGenUtils;
extern float vBS2HkScaleSC_m128_f32_2_BSFaceGenUtils;

void init_bhkConvert_vBS2HkScaleSC_BSFaceGenUtils()
{
	vBS2HkScaleSC_BSFaceGenUtils = fBS2HkScaleSC_BSFaceGenUtils;
	vBS2HkScaleSC_m128_f32_1_BSFaceGenUtils = fBS2HkScaleSC_BSFaceGenUtils;
	vBS2HkScaleSC_m128_f32_2_BSFaceGenUtils = fBS2HkScaleSC_BSFaceGenUtils;
}

// @f4 0x142a546d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenUtils {
extern float fHk2BSScaleSC_BSFaceGenUtils;
extern float vHk2BSScaleSC_BSFaceGenUtils;
extern float vHk2BSScaleSC_m128_f32_1_BSFaceGenUtils;
extern float vHk2BSScaleSC_m128_f32_2_BSFaceGenUtils;

void init_bhkConvert_vHk2BSScaleSC_BSFaceGenUtils()
{
	vHk2BSScaleSC_BSFaceGenUtils = fHk2BSScaleSC_BSFaceGenUtils;
	vHk2BSScaleSC_m128_f32_1_BSFaceGenUtils = fHk2BSScaleSC_BSFaceGenUtils;
	vHk2BSScaleSC_m128_f32_2_BSFaceGenUtils = fHk2BSScaleSC_BSFaceGenUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenUtils

// @f4 0x142bb7560
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenUtils()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bb7640
namespace ns_atexit_HeadNodeNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HeadNodeNameC;
void BSFixedString_dtor(void *object);

void atexit_HeadNodeNameC() { BSFixedString_dtor(&HeadNodeNameC); }
}   // namespace ns_atexit_HeadNodeNameC

// @f4 0x142bb7650
namespace ns_atexit_bted {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bted;
void BSFixedString_dtor(void *object);

void atexit_bted() { BSFixedString_dtor(&bted); }
}   // namespace ns_atexit_bted

// @f4 0x142bb7660
namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fGeneticBlendFactorBodyMorphRegions:Facegen".
extern SettingT<INISettingCollection> BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions;

// Exit-time destructor of the INI setting "fGeneticBlendFactorBodyMorphRegions:Facegen".  src: STRING "fGeneticBlendFactorBodyMorphRegions:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorBodyMorphRegions_Facegen()
{
    BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions

// @f4 0x142bb76a0
namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fGeneticBlendFactorFacialBoneRegions:Facegen".
extern SettingT<INISettingCollection> BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions;

// Exit-time destructor of the INI setting "fGeneticBlendFactorFacialBoneRegions:Facegen".  src: STRING "fGeneticBlendFactorFacialBoneRegions:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen()
{
    BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions

// @f4 0x142bb76e0
namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorMorphSliders {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fGeneticBlendFactorMorphSliders:Facegen".
extern SettingT<INISettingCollection> BSFaceGenUtils_fGeneticBlendFactorMorphSliders;

// Exit-time destructor of the INI setting "fGeneticBlendFactorMorphSliders:Facegen".  src: STRING "fGeneticBlendFactorMorphSliders:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorMorphSliders_Facegen()
{
    BSFaceGenUtils_fGeneticBlendFactorMorphSliders.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorMorphSliders

// @f4 0x142bb7720
namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorSkinTone {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fGeneticBlendFactorSkinTone:Facegen".
extern SettingT<INISettingCollection> BSFaceGenUtils_fGeneticBlendFactorSkinTone;

// Exit-time destructor of the INI setting "fGeneticBlendFactorSkinTone:Facegen".  src: STRING "fGeneticBlendFactorSkinTone:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen()
{
    BSFaceGenUtils_fGeneticBlendFactorSkinTone.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorSkinTone

// @f4 0x142bb7760
namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorWeight {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fGeneticBlendFactorWeight:Facegen".
extern SettingT<INISettingCollection> BSFaceGenUtils_fGeneticBlendFactorWeight;

// Exit-time destructor of the INI setting "fGeneticBlendFactorWeight:Facegen".  src: STRING "fGeneticBlendFactorWeight:Facegen" (the setting's key)
void DestroyINISetting_fGeneticBlendFactorWeight_Facegen()
{
    BSFaceGenUtils_fGeneticBlendFactorWeight.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenUtils_fGeneticBlendFactorWeight

// @f4 0x142bb77a0
namespace ns_atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char facegenName;
void BSFixedString_dtor(void *object);

void atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName() { BSFixedString_dtor(&facegenName); }
}   // namespace ns_atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName
