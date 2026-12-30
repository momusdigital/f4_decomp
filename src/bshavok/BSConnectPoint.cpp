// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <cstdint>
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include <windows.h>
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/Member10_Object.h"
#include "shared/Member8_Object.h"
#include "shared/PointerEntry.h"
#include "shared/RefObj.h"
#include "shared/HashTable.h"
#include "shared/NiBinaryStream.h"
#include "shared/BSStreamHeader.h"
#include "shared/FixedString.h"
#include "NiExtraData.h"
#include "NiAVObject.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "shared/BSTAtomicValue.h"
#include "shared/NiTObjectArray.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/ScrapHeap.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiSearchPath.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/NiRTTI.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiTimeController.h"
#include "shared/NiTNewInterface.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x141d66700  bshavok/BSConnectPoint.cpp:215
void* BSConnectPoint_Children_CreateClone(void* value)
{
    return value;
}

// @f4 0x141d66710  bshavok/BSConnectPoint.cpp:224
// Does nothing (an empty override or callback).
void BSConnectPoint_Children_CopyMembers()
{
}

// @f4 0x141d66720  bshavok/BSConnectPoint.cpp:236
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSConnectPoint_Children_LoadBinary {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4>
struct NiObjectGroupSmallArray
{
    uint32_t uiCapacity;
    NiObjectGroup* pLocal[4];
    uint32_t uiSize;
};

// src: PC_PDB_2019 NiTLargeArray
template <class T> struct NiTLargeArray
{
    virtual ~NiTLargeArray();
    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

// src: PC_PDB_2019 NiStream
class NiStream
{
  public:
    virtual ~NiStream();

    void LoadCStringAsFixedString(BSFixedString& arString);
    void ReadLinkID();

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiObject*> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiObject*> m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// reads one value of a plain type from the stream
template <class T> inline void NiStreamLoadBinary(NiStream& arStream, T& arValue)
{
    arStream.m_pkIstr->Read(&arValue, sizeof(T));
}

// src: PC_PDB_2019 NiQuaternion
class NiQuaternion
{
  public:
    void LoadBinary(NiStream& arStream);

    float w;
    float x;
    float y;
    float z;
};

void NiPoint3_LoadBinary(NiPoint3* apPoint, NiStream* apStream);

// src: PC_PDB_2019 NiPoint3::LoadBinary
inline void LoadPoint(NiPoint3& arPoint, NiStream& arStream)
{
    NiPoint3_LoadBinary(&arPoint, &arStream);
}

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    bool SetSize(unsigned int auiSize);

    class iterator
    {
      public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

      private:
        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + this->size); }
};


// src: PC_PDB_2019 NiExtraData
class NiExtraData : public NiRefObject
{
  public:
    void LoadBinary(NiStream& arStream);

    BSFixedString m_kName;
};

namespace BSConnectPoint
{
// src: PC_PDB_2019 BSConnectPoint::Children
class Children : public NiExtraData
{
  public:
    void LoadBinary(NiStream& arStream);

    BSTArray<BSFixedString, BSTArrayHeapAllocator> ChildA;
    bool bSkinned;
};
}

// src: PC_PDB_2019 BSConnectPoint::Children::LoadBinary
void BSConnectPoint::Children::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);

    if (arStream.m_BSStreamHeader.uiVersion >= 0x68)
    {
        bool bskinned;
        NiStreamLoadBinary(arStream, bskinned);
        bSkinned = bskinned;
    }

    unsigned int uipoints = 0;
    NiStreamLoadBinary(arStream, uipoints);
    ChildA.SetSize(uipoints);

    for (BSFixedString& name : ChildA)
    {
        if (arStream.m_BSStreamHeader.uiVersion < 0x73)
        {
            if (arStream.m_BSStreamHeader.uiVersion > 0x69)
                arStream.ReadLinkID();
            arStream.LoadCStringAsFixedString(name);
            NiQuaternion rot;
            rot.LoadBinary(arStream);
            NiPoint3 pos;
            LoadPoint(pos, arStream);
            // older files store a scale after the position; it is read over the unused position
            NiStreamLoadBinary(arStream, pos.x);
        }
        else
        {
            arStream.LoadCStringAsFixedString(name);
        }
    }
}
}   // namespace ns_BSConnectPoint_Children_LoadBinary
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141d66840  bshavok/BSConnectPoint.cpp:281
namespace ns_BSConnectPoint_Children_LinkObject {
extern "C" void NiExtraData_LinkObject(void* self, void* arg);
extern "C" void NiStream_GetObjectFromLinkID(void* self);

struct Children {
    uint8_t unk00[0x28];
    uint32_t count;
};

struct NiStream {
    uint8_t unk00[8];
    uint32_t m_BSStreamHeader_uiVersion;
};

extern "C" void BSConnectPoint_Children_LinkObject(Children* self, NiStream& arStream)
{
    NiExtraData_LinkObject(self, &arStream);
    uint32_t v = arStream.m_BSStreamHeader_uiVersion - 0x6a;
    if (v <= 8) {
        for (uint32_t i = 0; i < self->count; ++i) {
            NiStream_GetObjectFromLinkID(&arStream);
        }
    }
}
}   // namespace ns_BSConnectPoint_Children_LinkObject

// @f4 0x141d668a0  bshavok/BSConnectPoint.cpp:302
namespace ns_BSConnectPoint_Children_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSConnectPoint_Children_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSConnectPoint_Children_RegisterStreamables

// @f4 0x141d668b0  bshavok/BSConnectPoint.cpp:311
namespace ns_BSConnectPoint_Children_SaveBinary {
// Saves a BSConnectPoint::Children extra-data block: the base data, a flag, the child count and each child name.


// A byte stream the NIF writer saves into.  src: RTTI (class key)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    // Writes raw bytes and returns how many were written.  src: reasoned name
    virtual size_t DoWrite(const void* buffer, size_t bytes);

    size_t absoluteCurrentPos;  // 08
};

// The NIF reader/writer.  src: RTTI (class key)
class NiStream {
public:
    virtual ~NiStream();

    // src: PC_PDB_2019 0x141bb99c0
    void SaveCString(const char* string);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t m_pkSearchPath;
    uint64_t unk318;
    uint64_t m_kObjects_m_pBase;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t m_kObjectSizes_m_pBase;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t m_kTopObjects_m_pBase;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t m_kFixedStrings_m_pBase;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t m_pkIstr;

    NiBinaryStream* ostr;  // 3A0
};

// src: PC_PDB_2019 0x141ba80a0 (one instance of this template)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.absoluteCurrentPos += stream.DoWrite(values, count * sizeof(T));
}

// src: PC_PDB_2019 0x141bbcaa0 (one instance of this template)
template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.ostr, &value, 1);
}

// The engine's dynamic array.  src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

class NiExtraData {
public:
    virtual ~NiExtraData();
    // src: PC_PDB_2019 0x141b964a0
    virtual void SaveBinary(NiStream& stream);

    uint32_t refCount;   // 08
    BSFixedString name;  // 10
};

namespace BSConnectPoint {

// The names of the connect points a model's children attach to.  src: RTTI
class Children : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& stream);

    BSTArray<BSFixedString, BSTArrayHeapAllocator> childNames;  // 18
    bool skinned;                 // 30
};

// src: PC_PDB_2019 0x141d668b0
void Children::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);

    bool isSkinned = skinned;
    NiStreamSaveBinary(stream, isSkinned);
    uint32_t count = childNames.size;
    NiStreamSaveBinary(stream, count);

    for (BSFixedString* it = childNames.begin(), *last = childNames.end(); it != last; ++it) {
        stream.SaveCString(it->QString());
    }
}

}  // namespace BSConnectPoint
}   // namespace ns_BSConnectPoint_Children_SaveBinary

// @f4 0x141d66960  bshavok/BSConnectPoint.cpp:333
void NiExtraData_IsEqual();

void BSConnectPoint_Children_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141d66970  bshavok/BSConnectPoint.cpp:342
namespace ns_BSConnectPoint_Children_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

class NiObject {
public:
    const void* const* vtable;
    uint64_t unk08;
};

class NiExtraData : public NiObject {
public:
    uint64_t m_kName_pData;
};

struct ChildArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSFixedString BSConnectPoint_Children_TagS;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const void* const BSConnectPoint_Children_vftable[];
extern void atexit_BSFixedString_QEmptyString_empty();

void NiExtraData_ctor_BSFixedString(void* object, const BSFixedString* name);
void BSFixedString_ctor_char(BSFixedString* self, const char* text);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
void NiExtraData_SetName(NiObject* object, const BSFixedString* name);

class BSConnectPoint {
public:
    class Children : public NiExtraData {
    public:
        static NiObject* CreateObject();

        ChildArray ChildA;
        bool bSkinned;
    };
};

// src: PC_PDB_2019 0x141d66970
NiObject* BSConnectPoint::Children::CreateObject()
{
    Children* node = (Children*)MemoryManager::GetInstance()->Allocate(sizeof(Children), 0, false);
    if (node) {
        NiExtraData_ctor_BSFixedString(node, &BSConnectPoint_Children_TagS);
        node->vtable = BSConnectPoint_Children_vftable;
        ChildArray* children = &node->ChildA;
        BSTArrayHeapAllocator_ctor(&children->allocator);
        BSTArrayBase_ctor(&children->base);
        node->bSkinned = false;
    } else {
        node = 0;
    }
    unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1)) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(node, &BSFixedString_QEmptyString_empty);
    return node;
}
}   // namespace ns_BSConnectPoint_Children_CreateObject

// @f4 0x141d66a40  bshavok/BSConnectPoint.cpp:199
namespace ns_BSConnectPoint_Children_ctor_uint {

extern "C" {
extern char BSConnectPoint_Children_TagS;                 // src: data reference at +0x18
extern char BSConnectPoint_Children_vftable[];               // vftable of BSConnectPoint::Children (src: RTTI)
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];               // vftable of the heap allocator functor (src: RTTI)
extern char BSTArrayBase_IAllocatorFunctor_vftable[];               // base vftable of BSTArrayBase::IAllocatorFunctor (src: RTTI)

void NiExtraData_ctor_BSFixedString(void* self, void* name, void* arg);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSFixedString_ctor_2(NiRefObject** dest, NiRefObject** source);
}

// Polymorphic allocator functor: the vftable is reinstalled for each use and
// reset to the base vftable once the array has grown.
struct FunctorStorage {
    void* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The heap block and the element count of one child array.
struct ChildArray {
    BSTArrayHeapAllocator allocator;       // +0x00
    BSTArrayBase children;                 // +0x10
    uint32_t pad;                          // +0x14
};

struct Children {
    void* vftable;                          // +0x00
    unsigned char basePad[0x10];            // +0x08
    ChildArray array;                       // +0x18
    uint8_t initialized;                    // +0x30
};

extern "C" Children* BSConnectPoint_Children_ctor_uint(Children* self, uint32_t auiPoints, NiRefObject** apArray)
{
    NiRefObject** src = apArray;
    NiExtraData_ctor_BSFixedString(self, &BSConnectPoint_Children_TagS, src);
    self->vftable = &BSConnectPoint_Children_vftable;
    ChildArray* arr = &self->array;
    BSTArrayHeapAllocator_ctor(&arr->allocator);
    BSTArrayBase_ctor(&arr->children);

    FunctorStorage functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &arr->allocator;
    BSTArrayBase_InitialReserve(&arr->children, reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), auiPoints, sizeof(void*));
    self->initialized = 0;

    for (uint32_t i = 0; i < auiPoints; ++i) {
        functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arr->allocator;
        uint32_t index = arr->children.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            arr->allocator.capacity, sizeof(void*));
        functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (index == 0xFFFFFFFFu) continue;
        NiRefObject** slot = &((NiRefObject**)arr->allocator.data)[index];
        if (slot == nullptr) continue;
        BSFixedString_ctor_2(slot, &src[i]);
    }
    return self;
}
}   // namespace ns_BSConnectPoint_Children_ctor_uint

// @f4 0x141d66bd0  bshavok/BSConnectPoint.cpp:692
namespace ns_BSConnectPoint_Parent_ctor_2 {
struct Parent;
struct Arg1;

struct Parent
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

struct BSFixedString
{
	char data[0x8];
};


struct Arg1
{
	char pad00[0x8];
	BSFixedString k8;
	BSFixedString k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

void BSFixedString_ctor(void*);
void BSFixedString_operator_assign(void*, void*);

Parent* BSConnectPoint_Parent_ctor(Parent* apThis, Arg1* arSource)
{
	apThis->u0 = 0;
	BSFixedString_ctor(&apThis->k8);
	BSFixedString_ctor(&apThis->k10);
	BSFixedString_operator_assign(&apThis->k8, &arSource->k8);
	BSFixedString_operator_assign(&apThis->k10, &arSource->k10);
	apThis->u18 = arSource->u18;
	apThis->u1c = arSource->u1c;
	apThis->u20 = arSource->u20;
	apThis->u24 = arSource->u24;
	apThis->u28 = arSource->u28;
	apThis->u2c = arSource->u2c;
	apThis->u30 = arSource->u30;
	apThis->u34 = arSource->u34;
	return apThis;
}
}   // namespace ns_BSConnectPoint_Parent_ctor_2

// @f4 0x141d66c80  bshavok/BSConnectPoint.cpp:704
namespace ns_BSConnectPoint_Parent_SaveBinary {
uint64_t BSFixedString_QString(uint64_t);
uint64_t NiStream_SaveCString(uint64_t, uint64_t);
uint64_t NiQuaternion_SaveBinary(uint64_t, uint64_t);
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSConnectPoint_Parent_SaveBinary(uint64_t self, uint64_t arStream)
{
    const uint64_t callResult1 = BSFixedString_QString((self + 8));
    NiStream_SaveCString(arStream, callResult1);
    const uint64_t callResult3 = BSFixedString_QString(self + 0x10);
    NiStream_SaveCString(arStream, callResult3);
    NiQuaternion_SaveBinary(self + 0x18, arStream);
    NiPoint3_SaveBinary(self + 0x28, arStream);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<NiBinaryStream*>(value7)->Invoke(self + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace ns_BSConnectPoint_Parent_SaveBinary

// @f4 0x141d66d00  bshavok/BSConnectPoint.cpp:716
namespace ns_BSConnectPoint_Parent_LoadBinary {
struct NiBinaryStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual __int64 Read(void* dst, unsigned __int64 size);
    __int64 m_uiAbsoluteCurrentPos;
};
struct NiStream {
    char pad[8]; unsigned int version; char pad2[0x398 - 0xc]; NiBinaryStream* input;
    void ReadLinkID();
    void LoadCStringAsFixedString(void*);
};
struct Part1 { void NiQuaternion_LoadBinary(NiStream*); };
struct Part2 { void NiPoint3_LoadBinary(NiStream*); };
struct Parent {
    char pad[8]; void* link1; void* link2; Part1 a; char pad2[0xf]; Part2 b; char pad3[0xb]; unsigned int value;
    void BSConnectPoint_Parent_LoadBinary(NiStream& s);
};
void Parent::BSConnectPoint_Parent_LoadBinary(NiStream& arStream) {
    if (arStream.version < 0x73) {
        if (arStream.version >= 0x6a) arStream.ReadLinkID();
        arStream.LoadCStringAsFixedString(&link2);
        a.NiQuaternion_LoadBinary(&arStream);
        b.NiPoint3_LoadBinary(&arStream);
        NiBinaryStream* in = arStream.input;
        in->m_uiAbsoluteCurrentPos += in->Read(&value, 4);
        arStream.LoadCStringAsFixedString(&link1);
    } else {
        arStream.LoadCStringAsFixedString(&link1);
        arStream.LoadCStringAsFixedString(&link2);
        a.NiQuaternion_LoadBinary(&arStream);
        b.NiPoint3_LoadBinary(&arStream);
        NiBinaryStream* in = arStream.input;
        in->m_uiAbsoluteCurrentPos += in->Read(&value, 4);
    }
}
}   // namespace ns_BSConnectPoint_Parent_LoadBinary

// @f4 0x141d670b0  bshavok/BSConnectPoint.cpp:759
namespace ns_BSConnectPoint_Parent_FindParent {

struct NiNode
{
    const void* const* dispatch;

    NiNode* AsNode()
    {
        typedef NiNode* (*GetNode)(NiNode*);
        return reinterpret_cast<GetNode>(dispatch[4])(this);
    }
};

struct Parent
{
    FixedString prefix;
    FixedString target;

    NiNode* BSConnectPoint_Parent_FindParent(NiNode* root, const char* suffix, NiNode* alternateRoot);
};

uint32_t BSFixedString_QLength(const FixedString* string);
void BSFixedString_ctor(FixedString* string);
void BSFixedString_dtor(FixedString* string);
void BSConnectPoint_GetNewName(const FixedString* target, const char* suffix, FixedString* combined);
NiNode* BSUtilities_GetObjectByName(NiNode* root, const FixedString& name, bool allowFallback, bool searchRoot);

NiNode* Parent::BSConnectPoint_Parent_FindParent(NiNode* apRoot, const char* apSuffix,
                                           NiNode* apAltSearchRoot)
{
    if (BSFixedString_QLength(&target))
    {
        FixedString newName;
        BSFixedString_ctor(&newName);
        BSConnectPoint_GetNewName(&target, apSuffix, &newName);

        NiNode* found = BSUtilities_GetObjectByName(apRoot, newName, true, true);
        if (!found && apAltSearchRoot)
            found = BSUtilities_GetObjectByName(apAltSearchRoot, newName, true, true);

        NiNode* result = found ? found->AsNode() : apRoot;
        if (!result)
            result = apRoot;
        BSFixedString_dtor(&newName);
        return result;
    }
    return apRoot;
}
}   // namespace ns_BSConnectPoint_Parent_FindParent

// @f4 0x141d67180  bshavok/BSConnectPoint.cpp:892
namespace ns_BSConnectPoint_Parent_ConnectChild {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

extern const NiTransform NiTransform_IDENTITY;

struct NiAVObject;
struct NiNode;
struct NodeMethods {
  void *baseMethods[4];
  NiNode *(*asNode)(NiAVObject *);
  void *otherQuery;
  NiNode *(*asRoot)(NiAVObject *);
  void *objectMethods[51];
  void (*attach)(NiNode *, NiAVObject *, bool);
};
struct NiAVObject {
  NodeMethods *methods;
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
};
struct NiNode : NiAVObject {};
struct ConnectData {
  NiAVObject *parent, *object;
  void *key;
};
struct Parent {
  void *table;
  void *state;
  void *Name;
  float rotation[4];
  NiPoint3 translation;
  float scale;
    void ConnectChild(ConnectData &record, bool bake);
};
extern NiNode *BSConnectPoint_Parent_FindParent(Parent *, NiAVObject *, void *, NiNode *);
extern void NiQuaternion_ToRotation(const float *, NiMatrix3 *);
extern void NiObjectNET_SetName(NiAVObject *, void **);
extern void NiNode_ForEachChild_lambda_c623097b(NiAVObject *, NiTransform *const &);
void Parent::ConnectChild(ConnectData &arData, bool abSkinned) {
  NiNode *root = 0;
  NiAVObject *cursor = arData.parent;
  while (!root && cursor) {
    root = cursor->methods->asRoot(cursor);
    if (root)
      break;
    if (!cursor->parent) {
      root = cursor->methods->asNode(cursor);
    } else
      cursor = cursor->parent;
  }
  NiNode *destination = BSConnectPoint_Parent_FindParent(this, arData.parent, arData.key, root);
  if (!destination)
    return;
  NiTransform trn;
  trn.scale = 1.0f;
  NiQuaternion_ToRotation(rotation, &trn.rotate);
  trn.translate = translation;
  trn.scale = scale;
  NiObjectNET_SetName(arData.object, &Name);
  destination->methods->attach(destination, arData.object, true);
  if (abSkinned) {
    if (arData.object) {
      NiNode_ForEachChild_lambda_c623097b(arData.object, &trn);
      arData.object->local = NiTransform_IDENTITY;
    }
  } else
    arData.object->local = trn;
}
}   // namespace ns_BSConnectPoint_Parent_ConnectChild

// @f4 0x141d67420  bshavok/BSConnectPoint.cpp:972
void* BSConnectPoint_Parents_CreateClone(void* value)
{
    return value;
}

// @f4 0x141d67430  bshavok/BSConnectPoint.cpp:981
// Does nothing (an empty override or callback).
void BSConnectPoint_Parents_CopyMembers()
{
}

// @f4 0x141d67610  bshavok/BSConnectPoint.cpp:1016
namespace ns_BSConnectPoint_Parents_LinkObject {
struct Parents;
struct NiStream;
struct Parent;

class ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Parent** begin() const { return empty() ? 0 : static_cast<Parent**>(data); }
    Parent** end() const { return empty() ? 0 : static_cast<Parent**>(data) + size; }
};

struct Parents
{
    uint8_t pad0[0x18];
    ParentArray pParentA;
    void BSConnectPoint_Parents_LinkObject(NiStream& apArg2);
};

struct NiStream
{
    uint8_t pad0[0x8];
    unsigned int m_BSStreamHeader_uiVersion;
};

void NiExtraData_LinkObject(void*, void*);
void NiStream_GetObjectFromLinkID(void*);

void Parents::BSConnectPoint_Parents_LinkObject(NiStream& arStream)
{
    NiExtraData_LinkObject(this, &arStream);
    Parent** current = pParentA.begin();
    Parent** end = pParentA.end();
    while (current != end)
    {
        if ((unsigned int)(arStream.m_BSStreamHeader_uiVersion - 0x6a) <= 8)
        {
            NiStream_GetObjectFromLinkID(&arStream);
        }
        ++current;
    }
}
}   // namespace ns_BSConnectPoint_Parents_LinkObject

// @f4 0x141d67690  bshavok/BSConnectPoint.cpp:1034
namespace ns_BSConnectPoint_Parents_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSConnectPoint_Parents_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSConnectPoint_Parents_RegisterStreamables

// @f4 0x141d676a0  bshavok/BSConnectPoint.cpp:1043
namespace ns_BSConnectPoint_Parents_SaveBinary {

class NiStream {
public:
    uint8_t unk00[0x3a0];
    NiBinaryStream* output;
};

class NiExtraData {
public:
    void SaveBinary(NiStream& stream);
};

struct NamedString;
struct NamedEntry {
    uint64_t unk00;
    uint8_t name[8];
    uint8_t label[8];
    uint8_t value[0x10];
    uint8_t range[0xc];
    uint32_t flags;
};

const void* BSFixedString_QString(const void* string);
void NiStream_SaveCString(NiStream* stream, const void* string);
void NiQuaternion_SaveBinary(void* value, NiStream* stream);
void NiPoint3_SaveBinary(void* range, NiStream* stream);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

class Parents : public NiExtraData {
public:
    void BSConnectPoint_Parents_SaveBinary(NiStream& stream);

    ArrayIterator<NamedEntry*> begin() { return ArrayIterator<NamedEntry*>(!count ? 0 : entries); }
    ArrayIterator<NamedEntry*> end() { return ArrayIterator<NamedEntry*>(!count ? 0 : entries + count); }

    uint8_t unk00[0x18];
    NamedEntry** entries;
    uint64_t unk20;
    uint32_t count;
};

// Saves the entry count, then each entry's two names, value, range and flags.
void Parents::BSConnectPoint_Parents_SaveBinary(NiStream& arStream) {
    NiExtraData::SaveBinary(arStream);
    uint32_t uiparents = count;
    arStream.output->Write(&uiparents, sizeof(uiparents));
    for (ArrayIterator<NamedEntry*> it = begin(), last = end(); it != last; ++it) {
        NamedEntry* entry = *it;
        NiStream_SaveCString(&arStream, BSFixedString_QString(entry->name));
        NiStream_SaveCString(&arStream, BSFixedString_QString(entry->label));
        NiQuaternion_SaveBinary(entry->value, &arStream);
        NiPoint3_SaveBinary(entry->range, &arStream);
        arStream.output->Write(&entry->flags, sizeof(entry->flags));
    }
}
}   // namespace ns_BSConnectPoint_Parents_SaveBinary

// @f4 0x141d67790  bshavok/BSConnectPoint.cpp:1063
void NiExtraData_IsEqual();

void BSConnectPoint_Parents_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141d67870  bshavok/BSConnectPoint.cpp:945
namespace ns_BSConnectPoint_Parents_ctor {
namespace BSStringPool { struct Entry; }

class NiExtraData : public NiObject {
public:
    explicit NiExtraData(const BSFixedString& name);
    ~NiExtraData() override;

private:
    BSFixedString name;
};

extern "C" const BSFixedString BSConnectPoint_Parents_TagS; // CPA
extern "C" BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* storage);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&storage);
    }

    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase storage;
};

namespace BSConnectPoint {
class Parent;

class Parents : public NiExtraData {
public:
    Parents();
    ~Parents() override;

private:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> parents;
};
}

static_assert(sizeof(NiExtraData) == 0x18, "Named extra data layout");
static_assert(sizeof(BSConnectPoint::Parents) == 0x30, "Connect point parents layout");

// src: PC_PDB_2019 0x141d67870
BSConnectPoint::Parents::Parents() : NiExtraData(BSConnectPoint_Parents_TagS)
{
}
}   // namespace ns_BSConnectPoint_Parents_ctor

// @f4 0x141d67d10  bshavok/BSConnectPoint.cpp:1155
void* BSConnectPoint_ChildOrigin_CreateClone(void* value)
{
    return value;
}

// @f4 0x141d67d20  bshavok/BSConnectPoint.cpp:1163
// Does nothing (an empty override or callback).
void BSConnectPoint_ChildOrigin_CopyMembers()
{
}

// @f4 0x141d67d30  bshavok/BSConnectPoint.cpp:1172
namespace ns_BSConnectPoint_ChildOrigin_ClearAllOriginData {
typedef uint64_t code_t(...);

extern int64_t BSConnectPoint_ChildOrigin_TagS;
void NiObjectNET_RemoveExtraData(void*, void*);

struct NiNode {
    uint64_t vtbl; // +0x0
    uint8_t pad0[0x128 - 0x8];
    NiNode** m_kChildren_m_pBase; // +0x128
    uint8_t pad1[0x132 - 0x130];
    uint16_t m_kChildren_m_usSize; // +0x132
};

static inline bool HasMore(const NiNode* node, uint32_t index) {
    return index < node->m_kChildren_m_usSize && index <= node->m_kChildren_m_usSize;
}

void BSConnectPoint_ChildOrigin_ClearAllOriginData(NiNode* __restrict arNode)
{
    if ((**(code_t **)(arNode->vtbl + 0x40))()) {
        NiObjectNET_RemoveExtraData(arNode, &BSConnectPoint_ChildOrigin_TagS);
    }
    uint32_t index = 0;
    while (HasMore(arNode, index)) {
        NiNode* child = arNode->m_kChildren_m_pBase[index];
        if (child) {
            if ((**(code_t **)(child->vtbl + 0x40))(child)) {
                NiObjectNET_RemoveExtraData(child, &BSConnectPoint_ChildOrigin_TagS);
            }
        }
        ++index;
    }
}
}   // namespace ns_BSConnectPoint_ChildOrigin_ClearAllOriginData

// @f4 0x141d67dc0  bshavok/BSConnectPoint.cpp:1358
namespace ns_BSConnectPoint_Connect {



extern "C" BSFixedString BSConnectPoint_Children_TagS;

namespace BSConnectPoint
{
    struct ConnectData
    {
        NiNode* pParent;
        NiNode* pChild;
        const char* pSuffix;
        unsigned int uiSourceFormID;
        bool bRec;
    };

    class Children
    {
    public:
        char unk00;
    };

    bool Connect(const ConnectData& arData);
    bool ConnectToParent(const ConnectData& arData, const Children& arChildren);
}

// src: PC_PDB_2019 0x141d67dc0
bool BSConnectPoint::Connect(const ConnectData& arData)
{
    bool bResult = false;
    if (arData.pParent && arData.pChild)
    {
        NiExtraData* pExtra = arData.pChild->GetExtraData(BSConnectPoint_Children_TagS);
        if (pExtra)
            bResult = ConnectToParent(arData, *(const Children*)pExtra);
        else
            arData.pParent->AttachChild(arData.pChild, true);
    }
    return bResult;
}
}   // namespace ns_BSConnectPoint_Connect

// @f4 0x141d68130  bshavok/BSConnectPoint.cpp:425
namespace ns_BSConnectPoint_ChangeSuffix {
// Takes a name unless it is null, empty or "0": hands the name and an empty BSFixedString to BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e, which
// fills and applies it. Real name unknown.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();   // BSFixedString()

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString();

    const char* data;
};

struct NameRequest
{
    const char** name;
    BSFixedString* string;
};

struct NiNode;
void BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e(NiNode* object, const NameRequest& request) throw();

struct NiNode
{
    void BSConnectPoint_ChangeSuffix(const char* name);
};

void NiNode::BSConnectPoint_ChangeSuffix(const char* apSuffix)
{
    if (apSuffix && apSuffix[0] && !(apSuffix[0] == '0' && apSuffix[1] == 0)) {
        BSFixedString newName;
        NameRequest request = { &apSuffix, &newName };
        BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e(this, request);
    }
}
}   // namespace ns_BSConnectPoint_ChangeSuffix

// @f4 0x141d681c0  bshavok/BSConnectPoint.cpp:433
namespace ns_BSConnectPoint_lambda_aef4d95e_operator_call {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

unsigned char BSConnectPoint_GetNewName(void*, unsigned __int64, unsigned __int64);
void NiObjectNET_SetName(Arg1*, unsigned __int64);

unsigned int BSConnectPoint_lambda_aef4d95e_operator_call(Object* apThis, Arg1* apObject)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned char newName = BSConnectPoint_GetNewName(&apObject->k10, apThis->p0->u0, v0);
	if ((unsigned char)newName)
	{
	unsigned __int64 v1 = newName;
	NiObjectNET_SetName(apObject, apThis->u8);
	}
	return BSVisit::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_aef4d95e_operator_call

// @f4 0x141d68230  bshavok/BSConnectPoint.cpp:467
namespace ns_BSConnectPoint_lambda_d0ce573f_operator_call {
extern "C" void NiNode_ForEachChild_lambda_c6a322de(void* a, void* b);

struct Cls {
    uint8_t unk00[0x28];
    void* unk28;
};

struct Sub {
    uint8_t unk00[8];
    void* unk08;
};

struct Inner {
    void* unk00;
    int unk08;
};

struct Ctx {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" int BSConnectPoint_lambda_d0ce573f_operator_call(Cls* self, void* obj, Inner* arBone)
{
    if (obj != nullptr) {
        void* rbp = reinterpret_cast<NiNode*>(obj)->IsNode();
        if (rbp != nullptr && arBone->unk08 < 0) {
            void* p = arBone->unk00;
            void* r = reinterpret_cast<NiNode*>(p)->IsNode();
            if (r != nullptr) {
                Ctx ctx;
                ctx.unk00 = self;
                ctx.unk08 = &r;
                ctx.unk10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
                NiNode_ForEachChild_lambda_c6a322de(rbp, &ctx);
            }
        }
        void* p28 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x28);
        if (p28 != nullptr) {
            void** vtbl3 = *reinterpret_cast<void***>(p28);
            reinterpret_cast<void(*)(void*, void*)>(vtbl3[0x3d])(p28, obj);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_d0ce573f_operator_call

// @f4 0x141d68300  bshavok/BSConnectPoint.cpp:571
namespace ns_BSConnectPoint_lambda_8e277268_operator_call {
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;

struct SubA {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t fc;
    void* f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;

    SubA() : f4(0), f8(0), fc(0), f10(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), f20(0) {}
};

struct SubB {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t fc;
    void* f10;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint8_t f2c;
    uint8_t pad2d[0x3];
    float f30;
    float f34;
    float f38;

    SubB()
        : f4(0)
        , f8(0)
        , fc(0)
        , f10(&BSTScatterTableKernel_deadbeef_NiObject_bool_256)
        , f20(0)
        , f28(NiObjectNET_ms_eCopyType)
        , f2c(NiObjectNET_ms_cAppendCharacter)
        , f30(NiPoint3_UNIT_ALL)
        , f34(NiPoint3_UNIT_ALL_y)
        , f38(NiPoint3_UNIT_ALL_z)
    {}
};

struct OuterParam {
    uint64_t f0;
    SubA a;
    SubB b;
};

struct ResultObj {
    uint8_t pad0[0x10];
    void** items;
    uint8_t pad18[0x8];
    uint32_t count;
    uint8_t pad24[0x24];
    void* f48;

    bool empty() const { return count == 0; }
    void** begin() const { return empty() ? 0 : items; }
    void** end() const { return empty() ? 0 : items + count; }
};

struct Visitor {
    void* f0;
    ResultObj** f8;
    uint32_t* f10;
    void* f18;
};

struct NiNode {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, bool);
};

struct TargetHolder {
    NiNode* target;
};

class BSScrapArrayAllocator {
public:
    uint64_t pScrapHeap;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

struct SelfObj {
    TargetHolder* holder;
    uint64_t f8;
    ScrapPointerArray* arr;
};

struct InnerArg {
    uint8_t pad0[0x140];
    ResultObj* f140;
};

struct NiObject {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual InnerArg* vf10();
};

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(SubA*);
void BSTScatterTableBase_dtor_NiObject_bool_256(SubB*);
ResultObj* BSSkin_Instance_MakeClone(void*, OuterParam*);
void BSGeometry_SetSkinInstance(InnerArg*, ResultObj*);
int BSConnectPoint_lambda_41e9f0a5_operator_call(Visitor*, void*);

int BSConnectPoint_lambda_8e277268_operator_call(SelfObj* self, NiObject* apObject)
{
    if (apObject) {
        InnerArg* inner = apObject->vf10();
        if (inner) {
            ResultObj* pskin = inner->f140;
            if (pskin) {
                OuterParam cp;
                pskin = BSSkin_Instance_MakeClone(pskin, &cp);
                BSGeometry_SetSkinInstance(inner, pskin);
                uint32_t m = 0;
                {
                    Visitor visitor;
                    visitor.f0 = self->holder;
                    visitor.f8 = &pskin;
                    visitor.f10 = &m;
                    visitor.f18 = &self->f8;
                    void** it = pskin->begin();
                    void** end = pskin->end();
                    while (it != end) {
                        if (BSConnectPoint_lambda_41e9f0a5_operator_call(&visitor, *it) != 1)
                            break;
                        ++it;
                    }
                }
                {
                    ScrapPointerArray* arr = self->arr;
                    uint32_t idx = arr->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(arr), arr->capacity, 8);
                    if (idx != (uint32_t)-1) {
                        void** slot = arr->data + idx;
                        if (slot)
                            *slot = inner;
                    }
                }
                pskin->f48 = self->holder->target;
                self->holder->target->vf58(inner, true);
                BSTScatterTableBase_dtor_NiObject_bool_256(&cp.b);
                BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&cp.a);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_8e277268_operator_call

// @f4 0x141d68530  bshavok/BSConnectPoint.cpp:481
namespace ns_BSConnectPoint_lambda_c6a322de_operator_call {
// src: PC_PDB_2019 0x141b10830
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed) throw();
}


// src: modding community, intrusive smart pointer used for the bone map keys
template <class T>
class NiPointer {
public:
    NiPointer(T* object) : pointer(object)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }

    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSFlattenedBoneTree;


// src: PC_PDB_2019 0x141d6bb60
struct BoneMapEntry {
    NiPointer<NiAVObject> key;
    BSFlattenedBoneRef value;
    const BoneMapEntry* next;
};

// src: PC_PDB_2019 0x141d6bbb0, static scatter table used by SkinAttach
struct BoneMapTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const BoneMapEntry* end;
    BoneMapEntry inlineEntries[256];
    const BoneMapEntry* entries;

    bool QContainsKey(const NiPointer<NiAVObject>& key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.get()), 0);
        if (entries) {
            const BoneMapEntry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.get() == key.get()) {
                        return true;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return false;
    }
};

// src: PC_PDB_2019 0x141d6bb50 and 0x141d6acd0
struct BoneMap {
    void* allocatorContext;
    BoneMapTable table;
};


// src: modding community, array of children retained for processing
class AttachedChildren : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(NiAVObject* const& child)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(child));
        if (index != UINT32_MAX) {
            new (static_cast<NiAVObject**>(data) + index) NiAVObject*(child);
        }
    }
};

// src: modding community, visitor control result
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// src: reasoned name, captures used when moving children to the replacement node
struct AttachNewChild {
    BoneMap* const& oldBones;
    NiNode* const& target;
    AttachedChildren& attachedChildren;

    BSContainer::ForEachResult BSConnectPoint_lambda_c6a322de_operator_call(NiAVObject* apChild) const;
};

// src: PC_PDB_2019 0x141d68530
BSContainer::ForEachResult AttachNewChild::BSConnectPoint_lambda_c6a322de_operator_call(NiAVObject* apChild) const
{
    if (apChild && !oldBones->table.QContainsKey(apChild)) {
        target->AttachChild(apChild, true);
        attachedChildren.Add(apChild);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSConnectPoint_lambda_c6a322de_operator_call

// @f4 0x141d68690  bshavok/BSConnectPoint.cpp:586
namespace ns_BSConnectPoint_lambda_41e9f0a5_operator_call {
extern "C" unsigned char NiTransform_IDENTITY[];

class NiNode;
class NiTimeController;
class NiCollisionObject;
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;


// src: PDB 1.10.155
class NiTimeController : public NiObject
{
};

// src: PDB 1.10.155
class NiCollisionObject : public NiObject
{
};


// src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool) throw();

    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155
struct BSFlattenedBoneRef
{
    NiAVObject* spBaseObj;
    int iBone;
};

extern "C" bool BSFlattenedBoneTree_GetBoneByName(NiAVObject*, const BSFixedString*, BSFlattenedBoneRef*) throw(); // Q14: engine lookup has no unwind state.
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int) throw(); // Q14: engine hash helper has no unwind state.

// src: PDB 1.10.155
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
};

// src: PDB 1.10.155
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSSkin
{
    // src: PDB 1.10.155
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    };
}


// src: PDB 1.10.155
struct BSTScatterTableEntry
{
    NiPointer<NiAVObject> Key;
    BSFlattenedBoneRef Value;
    BSTScatterTableEntry* pNext;
};

extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(void*, void*, unsigned int, const void*,
                                BSFlattenedBoneRef*, NoOpPreviousValueFunctor*) throw(); // Q14: scatter insertion has no unwind state.
extern "C" void BSTScatterTableBase_Rehash_BSFlattenedBoneRef(void*) throw(); // Q14: rehash has no unwind state.

// src: PDB 1.10.155
struct BSTScatterTableKernel
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    char Buffer[8192];
    BSTScatterTableEntry* pTable;
};

// src: PDB 1.10.155
struct BSTStaticHashMap
{
    unsigned __int64 gap0;
    BSTScatterTableKernel table;
};

namespace BSConnectPoint
{
    // src: PDB 1.10.155
    class ChildOrigin : public NiObject
    {
    };

    // src: PDB 1.10.155
    struct SkinAttach
    {
        BSTStaticHashMap KillMap;
        NiPointer<ChildOrigin> spOriginData;
    };
}

// src: PDB 1.10.155
struct lambda_41e9f0a51d718a593bea3a839c7dfa1d
{
    NiNode** apParent;
    BSSkin::Instance** pskin;
    unsigned int* m;
    BSConnectPoint::SkinAttach* const* __this;

    BSContainer::ForEachResult operator()(const NiAVObject* apBone) const;
};

// src: PC_PDB_2019 0x141d68690
BSContainer::ForEachResult lambda_41e9f0a51d718a593bea3a839c7dfa1d::operator()(
    const NiAVObject* apBone) const
{
    BSFlattenedBoneRef foundBone;
    foundBone.iBone = -1;
    NiAVObject* sporiginalBone = const_cast<NiAVObject*>(apBone);
    foundBone.spBaseObj = nullptr;
    if (apBone)
        const_cast<NiAVObject*>(apBone)->IncRefCount();
    NiTransform* pWorld = nullptr;
    NiNode** pParent = this->apParent;

    if (BSFlattenedBoneTree_GetBoneByName(*pParent, &apBone->m_kName, &foundBone)) {
        if (foundBone.iBone < 0) {
            NiAVObject* pFound = foundBone.spBaseObj;
            if (pFound != apBone) {
                unsigned int uiIndex = *this->m;
                BSSkin::Instance* pSkin = *this->pskin;

                static_cast<const NiAVObject**>(pSkin->BoneA.data)[uiIndex] = pFound;
                if (pFound)
                    pWorld = &pFound->m_kWorld;
                static_cast<const NiTransform**>(pSkin->BoneTransA.data)[uiIndex] = pWorld;

                BSTScatterTableKernel* pKernel = &(*this->__this)->KillMap.table;
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_uint64(&aiCRC, reinterpret_cast<unsigned __int64>(apBone), 0);
                unsigned int uiHashValue = aiCRC;
                NoOpPreviousValueFunctor previousValue;
                while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(pKernel, pKernel->pTable, uiHashValue, &sporiginalBone, &foundBone,
                                      &previousValue))
                    BSTScatterTableBase_Rehash_BSFlattenedBoneRef(pKernel);
            } else {
                const_cast<NiAVObject*>(apBone)->SetAppCulled(false);
            }
        } else {
            unsigned int* pIndex = this->m;
            NiTransform* p_m_kWorld = reinterpret_cast<NiTransform*>(NiTransform_IDENTITY);
            unsigned int uiIndex = *pIndex;
            BSSkin::Instance* pSkin = *this->pskin;

            static_cast<const NiAVObject**>(pSkin->BoneA.data)[uiIndex] = nullptr;
            static_cast<const NiTransform**>(pSkin->BoneTransA.data)[uiIndex] = nullptr;
            NiAVObject* pBase = foundBone.spBaseObj;
            if (pBase) {
                if (foundBone.iBone >= 0) {
                    BSFlattenedBoneTree::FlattenedBone* pBone =
                        &static_cast<BSFlattenedBoneTree*>(pBase)->pBoneA[foundBone.iBone];
                    NiNode* pBoneNode = pBone->spGBNode;
                    if (pBoneNode)
                        p_m_kWorld = &pBoneNode->m_kWorld;
                    else
                        p_m_kWorld = &pBone->World;
                } else {
                    p_m_kWorld = &pBase->m_kWorld;
                }
            }
            static_cast<const NiTransform**>((*this->pskin)->BoneTransA.data)[*this->m] = p_m_kWorld;

            BSTScatterTableKernel* pKernel = &(*this->__this)->KillMap.table;
            unsigned int auiHashValue;
            BSCRC32_GenerateCRC_uint64(&auiHashValue, reinterpret_cast<unsigned __int64>(apBone), 0);
            unsigned int uiHashValue = auiHashValue;
            NoOpPreviousValueFunctor nextValue;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(pKernel, pKernel->pTable, uiHashValue, &sporiginalBone, &foundBone,
                                  &nextValue))
                BSTScatterTableBase_Rehash_BSFlattenedBoneRef(pKernel);
        }
    } else {
        (*this->apParent)->AttachChild(const_cast<NiAVObject*>(apBone), true);
    }

    ++*this->m;

    if (apBone)
        const_cast<NiAVObject*>(apBone)->DecRefCount();

    NiAVObject* pFoundBone = foundBone.spBaseObj;
    if (pFoundBone)
        pFoundBone->DecRefCount();

    return BSContainer::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_41e9f0a5_operator_call

// @f4 0x141d68940  bshavok/BSConnectPoint.cpp:866
namespace ns_BSConnectPoint_FindRoot {
class NiObject
{
public:
    virtual void* unknown000() = 0;
    virtual void* unknown008() = 0;
    virtual void* unknown010() = 0;
    virtual void* unknown018() = 0;
    virtual void* unknown020() = 0;
    virtual void* unknown028() = 0;
    virtual void* unknown030() = 0;
};

class Node : public NiObject
{
public:
    uint8_t unknown008[0x20];
    Node* next;
};

void* BSConnectPoint_FindRoot(Node* apObject)
{
    void* result = 0;
    while (apObject != 0)
    {
        result = apObject->unknown030();
        if (result != 0)
            break;
        Node* next = apObject->next;
        if (next != 0)
        {
            apObject = next;
            continue;
        }
        result = apObject->unknown020();
        if (result == 0)
            continue;
        break;
    }
    return result;
}
}   // namespace ns_BSConnectPoint_FindRoot

// @f4 0x141d68a50  bshavok/BSConnectPoint.cpp:1177
namespace ns_BSConnectPoint_lambda_9c565d60_operator_call {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char BSConnectPoint_ChildOrigin_TagS[];

uint32_t BSConnectPoint_lambda_9c565d60_operator_call(uint64_t self, uint64_t pobj)
{
    if (pobj == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(pobj)->Invoke();
    if (callResult1 == 0) {
        return BSContainer::Continue;
    }
    NiObjectNET_RemoveExtraData(pobj, reinterpret_cast<uintptr_t>(BSConnectPoint_ChildOrigin_TagS));
    return BSContainer::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_9c565d60_operator_call

// @f4 0x141d68a90  bshavok/BSConnectPoint.cpp:1182
namespace ns_BSConnectPoint_lambda_9c565d60_helper_func_cdecl {
extern "C" void* BSConnectPoint_ChildOrigin_TagS;
extern "C" void NiObjectNET_RemoveExtraData(void* self, void* arg);

struct Vtbl {
    uint8_t unk00[0x40];
    void* (__fastcall* fn40)(void* self);
};

struct NiAVObject {
    Vtbl* vtable;
};

extern "C" int BSConnectPoint_lambda_9c565d60_helper_func_cdecl(NiAVObject* pobj)
{
    if (pobj != nullptr) {
        void* r = pobj->vtable->fn40(pobj);
        if (r != nullptr) {
            NiObjectNET_RemoveExtraData(pobj, &BSConnectPoint_ChildOrigin_TagS);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_9c565d60_helper_func_cdecl

// @f4 0x141d69050  bshavok/BSConnectPoint.cpp:1232
namespace ns_BSConnectPoint_lambda_45517b40_operator_call {
// 0x141d69050

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
    const char* QString() const;
};

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    static char MemoryManager_Instance_cbuffer[];
    static unsigned int MemoryManager_Instance_uiinitFence;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->~T();
            MemoryManager::GetSingleton()->Deallocate(p, false);
        }
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& rhs) {
        if (ptr != rhs.ptr) {
            T* tmp = ptr;
            ptr = rhs.ptr;
            rhs.ptr = tmp;
        }
        return *this;
    }
};

namespace BSConnectPoint {
class ConnectPointName {
public:
    char parent[128];
    char name[128];
};

class Parent {
public:
    volatile long refCount;
    BSFixedString parent;
    BSFixedString name;
    ~Parent() {}
};

class Parents {
public:
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const ConnectPointName& name) const;
};
}

struct NameSource {
    char pad00[0x10];
    const char* overrideName;
};

struct Visitor {
    NameSource* src;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>* outParent;
    BSConnectPoint::Parents** parents;
};

extern "C" uint32_t BSConnectPoint_lambda_45517b40_operator_call(Visitor* self, const BSFixedString* arChildCandidate) {
    const char* overrideName = self->src->overrideName;
    const char* s = arChildCandidate->QString() + 2;

    BSConnectPoint::ConnectPointName childName;
    char* p1 = childName.parent;
    char* p2 = childName.name;
    uint32_t state = 0;
    for (;;) {
        char c = *s++;
        switch (state) {
        case 0:
            if (c == ',' || c == '|') { state = 1; continue; }
            *p1++ = c;
            if (!c || p1 >= childName.parent + 127) goto done;
            continue;
        case 1:
            *p2++ = c;
            if (!c || p2 >= childName.name + 127) goto done;
            continue;
        default:
            goto done;
        }
    }
done:
    *p2 = '\0';
    *p1 = '\0';

    if (overrideName) {
        char* dst = childName.name;
        const char* src = overrideName;
        while (*src && dst < childName.name + 128) {
            *dst++ = *src++;
        }
        *dst = '\0';
    }

    *self->outParent = (*self->parents)->FindMatch(childName);
    return self->outParent->ptr == nullptr;
}
}   // namespace ns_BSConnectPoint_lambda_45517b40_operator_call

// @f4 0x141d691e0  bshavok/BSConnectPoint.cpp:1330
namespace ns_BSConnectPoint_ConnectToParent {
class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};


class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};


class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

namespace BSConnectPoint {
class Children;
struct ConnectData {
    NiNode* pParent;
    NiNode* pChild;
    const char* pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

bool DoAttach(const ConnectData& arData, const Children& arChildren);

namespace {
enum ChildVisitResult { kDone, kVisitNext };

template <class Visitor> void VisitChildren(NiNode* parent, const Visitor& visit)
{
    ChildVisitResult result = kVisitNext;
    for (unsigned int index = 0; result == kVisitNext && index < parent->GetArrayCount(); ++index) {
        if (NiAVObject* child = parent->GetAt(index))
            result = visit(child);
    }
}
}

// src: PC_PDB_2019 0x141d691e0
bool ConnectToParent(const ConnectData& arData, const Children& arChildren)
{
    bool attached = DoAttach(arData, arChildren);
    if (!attached && arData.bRec) {
        ConnectData newData = arData;
        VisitChildren(arData.pParent, [&](NiAVObject* child) -> ChildVisitResult {
            newData.pParent = child->IsNode();
            if (newData.pParent)
                attached = ConnectToParent(newData, arChildren);
            return attached ? kDone : kVisitNext;
        });
    }
    return attached;
}
}
}   // namespace ns_BSConnectPoint_ConnectToParent

// @f4 0x141d692e0  bshavok/BSConnectPoint.cpp:1344
namespace ns_BSConnectPoint_lambda_a7b8fb39_operator_call {
struct Object;
class NiObject;
struct Type2_0;
struct Type3_8;

struct Object
{
	Type2_0* p0;
	Type3_8* p8;
	unsigned __int64 u10;
};

class NiObject
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

struct Type2_0
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned char u0;
};

unsigned char BSConnectPoint_ConnectToParent(Type2_0*, unsigned __int64);

unsigned int BSConnectPoint_lambda_a7b8fb39_operator_call(Object* apThis, NiObject* apObject)
{
	unsigned __int64 v0;
	if (apObject)
	{
	unsigned __int64 r0 = apObject->V4();
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	apThis->p0->u0 = v0;
	Type2_0* v1 = apThis->p0;
	if (apThis->p0->u0)
	{
	unsigned char u102 = BSConnectPoint_ConnectToParent(v1, apThis->u10);
	apThis->p8->u0 = (unsigned char)u102;
	}
	return !apThis->p8->u0;
}
}   // namespace ns_BSConnectPoint_lambda_a7b8fb39_operator_call

// @f4 0x141d69340  bshavok/BSConnectPoint.cpp:1403
void NiStream_RegisterLoader(const char*, void (*)());
void BSConnectPoint_Children_CreateObject();
void BSConnectPoint_Parents_CreateObject();

void BSConnectPoint_RegisterLoaders()
{
    NiStream_RegisterLoader("BSConnectPoint::Children", BSConnectPoint_Children_CreateObject);
    NiStream_RegisterLoader("BSConnectPoint::Parents", BSConnectPoint_Parents_CreateObject);
    NiStream_RegisterLoader("BSConnectPoints", BSConnectPoint_Children_CreateObject);
    NiStream_RegisterLoader("BSConnectParents", BSConnectPoint_Parents_CreateObject);
}

// @f4 0x141d693a0  bshavok/BSConnectPoint.cpp:1414
void NiStream_UnregisterLoader(const char*);

void BSConnectPoint_UnregisterLoaders()
{
    NiStream_UnregisterLoader("BSConnectPoint::Children");
    NiStream_UnregisterLoader("BSConnectPoint::Parents");
    NiStream_UnregisterLoader("BSConnectPoints");
    NiStream_UnregisterLoader("BSConnectParents");
}

// @f4 0x141d693f0  bshavok/bhkUtilFunctions.h:241
namespace ns_BSConnectPoint_lambda_439febf3_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void BSScrapArrayAllocator_Deallocate() throw();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray.
template <class T>
class Unknown_Array {
public:
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.data); }

    Unknown_Iterator<T> begin() const
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end() const
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<T>(last);
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    void Push(const T& item)
    {
        T value = item;
        uint32_t index = AddUninitialized();
        new (&Data()[index]) T(value);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

typedef Unknown_Array<uint32_t> Unknown_ValueArray;

void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(Unknown_ValueArray* array, const Unknown_ValueArray* other) throw();

// A key and the values gathered for it.
struct Unknown_Entry {
    Unknown_Entry(const Unknown_Entry& other) : key(other.key)
    {
        BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(&values, &other.values);
    }

    void* key;
    Unknown_ValueArray values;
};

class Unknown_EntryArray;

void BSTArray_ConstructDefaultItems_bhkUtilFunctions(Unknown_EntryArray* array, uint32_t index, uint32_t count);

// The entries, one per key.
class Unknown_EntryArray : public Unknown_Array<Unknown_Entry> {
};

// The event: a key and a value.
struct Unknown_Event {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* key;
    uint32_t value;
};

// Gathers the values of the events by key.
class Unknown {
public:
    uint32_t BSConnectPoint_lambda_439febf3_operator_call(const Unknown_Event* event);

    Unknown_EntryArray* entries;
};

// Adds the event's value to the values of its key, adding an entry for a new key.
uint32_t Unknown::BSConnectPoint_lambda_439febf3_operator_call(const Unknown_Event* apColObj)
{
    void* key = apColObj->key;
    if (key) {
        uint32_t index = 0xffffffff;
        uint32_t i = 0;
        for (Unknown_Entry data : *entries) {
            if (data.key == key) {
                index = i;
                break;
            }
            ++i;
        }
        if (index == 0xffffffff) {
            Unknown_EntryArray* array = entries;
            index = array->AddUninitialized();
            if (index != 0xffffffff) {
                BSTArray_ConstructDefaultItems_bhkUtilFunctions(array, index, 1);
            }
            entries->Data()[index].key = key;
        }
        Unknown_Entry& data = entries->Data()[index];
        data.values.Push(apColObj->value);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_439febf3_operator_call

// @f4 0x141d695e0  bshavok/bhkUtilFunctions.h:277
namespace ns_BSConnectPoint_lambda_67436ce3_operator_call {
class bhkNPPhysicsSystem;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* begin() const { return !size ? nullptr : static_cast<T*>(data); }
    __forceinline T* end() const { return !size ? nullptr : static_cast<T*>(data) + size; }
};

struct ObjectArrayHolder {
    void* vtable;
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> objects;
};

struct bhkPhysicsSystem {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void vfC0();
    virtual void vfC8();
    virtual void vfD0();
    virtual void vfD8();
    virtual void vfE0();
    virtual void vfE8();
    virtual void vfF0();
    virtual void vfF8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual bhkNPPhysicsSystem* CreateSystem(void* apParam);
};

struct ConnectPointData {
    bhkPhysicsSystem* pCreator;
    uint8_t param[8];
};

struct InnerVisitor {
    ConnectPointData* pData;
    uint32_t* pCurrentBodyIdx;
    bhkNPPhysicsSystem** ppNewSystem;
};

extern "C" int BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(NiAVObject* apObject, const InnerVisitor* apVisitor);

struct ConnectPointPhysicsVisitor {
    bool* pbUpdated;
    ObjectArrayHolder* pHolder;

    // src: PC_PDB_2019 0x141d695e0
    int operator()(ConnectPointData& arData) const;
};

int ConnectPointPhysicsVisitor::operator()(ConnectPointData& arData) const
{
    bhkNPPhysicsSystem* pnewSystem = arData.pCreator->CreateSystem(&arData.param);
    if (pnewSystem) {
        *pbUpdated = true;
        uint32_t uicurrentBodyIdx = 0;
        for (NiAVObject* pObj : pHolder->objects) {
            InnerVisitor visitor;
            visitor.pData = &arData;
            visitor.pCurrentBodyIdx = &uicurrentBodyIdx;
            visitor.ppNewSystem = &pnewSystem;
            BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(pObj, &visitor);
        }
    }
    return 1;
}
}   // namespace ns_BSConnectPoint_lambda_67436ce3_operator_call

// @f4 0x141d696c0  bshavok/bhkUtilFunctions.h:289
namespace ns_BSConnectPoint_lambda_778fbeb9_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct NiCollisionObject;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x100];
    NiCollisionObject* m100;
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiCollisionObject
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(void*);
    int m_uiRefCount;
    uint8_t padc[0x4];
    void* m_pkSceneObject;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* bhkNPCollisionObject_ctor(void*, int, void*);

int BSConnectPoint_lambda_778fbeb9_operator_call(Object* apArg1, Object3* apColObj)
{
    if (apColObj->m20 == apArg1->m0->m0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
        if (result2 != 0)
        {
            result2 = bhkNPCollisionObject_ctor(result2, apArg1->m8->m0, apArg1->m10->m0);
        }
        Object6* value10 = apColObj->m10;
        if (apColObj->m10->m100 != result2)
        {
            Object6* value7 = apColObj->m10;
            NiCollisionObject* value8 = apColObj->m10->m100;
            if (result2 != 0)
            {
                void* value5 = apColObj->m10;
                void* value6 = apColObj->m10->m100;
                _InterlockedIncrement((long*)((uint8_t*)result2 + 8));
                value7 = (Object6*)value5;
                value8 = (NiCollisionObject*)value6;
            }
            value7->m100 = (NiCollisionObject*)result2;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)((uint8_t*)value8 + 8));
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
            value10 = value7;
        }
        if (value10->m100 != 0 && value10->m100->m_pkSceneObject != value10)
        {
            value10->m100->vf40(value10);
        }
        ++apArg1->m8->m0;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSConnectPoint_lambda_778fbeb9_operator_call

// @f4 0x141d69790  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_Add_BSTriShape {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_BSGeometry_BSScrapArrayAllocator_Add_BSTriShape(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_Add_BSTriShape

// @f4 0x141d697f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSConnectPoint {
// A reference-counted object the array keeps pointers to.
struct Parent {
    long uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct LocalObjectPointer {
    Parent* object;

    explicit LocalObjectPointer(Parent* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->uiRefCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_BSConnectPoint(ObjectPointerArray* array, Parent* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(LocalObjectPointer));
    if (index != uint32_t(-1))
        new (static_cast<LocalObjectPointer*>(array->data) + index) LocalObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSConnectPoint

// @f4 0x141d698c0  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_41e9f0a5 {
struct Item;
struct Context;

uint32_t BSConnectPoint_lambda_41e9f0a5_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_41e9f0a5(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSConnectPoint_lambda_41e9f0a5_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_41e9f0a5

// @f4 0x141d69930  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_45517b40 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSConnectPoint_lambda_45517b40_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_45517b40(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSConnectPoint_lambda_45517b40_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_45517b40

// @f4 0x141d699b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_67436ce3 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

struct CallbackResult;
struct LeafItem;
struct NiObject;
struct LeafData;
struct bhkPhysicsSystem;
struct InnerItem;

struct SystemIndexData {
    bhkPhysicsSystem* pNode;
    uint8_t unk08[0x20];
};

template <class T>
struct BSScrapArray {
    void* pAllocator;
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad14;
    BSTArrayBase base;

    struct iterator {
        T* p;
        iterator(T* ptr) : p(ptr) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : pData);
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : pData + base.size);
    }
};

struct bhkPhysicsSystem {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0; virtual void vf19() = 0; virtual void vf1a() = 0; virtual void vf1b() = 0;
    virtual void vf1c() = 0; virtual void vf1d() = 0; virtual void vf1e() = 0; virtual void vf1f() = 0;
    virtual void vf20() = 0; virtual void vf21() = 0; virtual void vf22() = 0; virtual void vf23() = 0;
    virtual void vf24() = 0; virtual void vf25() = 0; virtual void vf26() = 0; virtual void vf27() = 0;
    virtual CallbackResult* GetResult(void* arg) = 0;
};

struct NiObject {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void* Probe() = 0;
};

struct LeafData {
    uint8_t unk00[0x128];
    LeafItem** ppItems;
    uint16_t unk130;
    uint16_t usCount;
};

struct InnerItem {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual LeafData* GetLeaf() = 0;
    uint8_t unk08[0xF8];
    NiObject* pNode;
};

struct TraverseContext {
    SystemIndexData* pElement;
    int32_t* pSharedState;
    CallbackResult** ppFound;
};

struct OuterFunctor {
    uint8_t* pFoundFlag;
    BSScrapArray<InnerItem*>* pItems;
};

int32_t BSConnectPoint_lambda_778fbeb9_operator_call(TraverseContext* context, NiObject* node);
int32_t BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(LeafItem* item, TraverseContext* context);

inline void TraverseItem(InnerItem* pItem, TraverseContext& rCtx)
{
    int32_t result = 0;
    if (!pItem)
        return;

    NiObject* pNode = pItem->pNode;
    if (pNode && pNode->Probe())
    {
        result = BSConnectPoint_lambda_778fbeb9_operator_call(&rCtx, pNode);
        if (result == 2)
            return;
    }

    LeafData* pLeaf = pItem->GetLeaf();
    if (!pLeaf)
        return;

    uint32_t count = pLeaf->usCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (result == 1)
            break;
        LeafItem* pChild = *(pLeaf->ppItems + i);
        result = BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(pChild, &rCtx);
    }
}

BSContainer::ForEachResult BSTArray_ForEach_lambda_67436ce3(BSScrapArray<SystemIndexData>* apArray, const OuterFunctor& functor)
{
    for (SystemIndexData& element : *apArray)
    {
        CallbackResult* pFound = element.pNode->GetResult(element.unk08);
        if (pFound)
        {
            *functor.pFoundFlag = 1;
            int32_t sharedState = 0;
            for (InnerItem* pItem : *functor.pItems)
            {
                TraverseContext ctx;
                ctx.pElement = &element;
                ctx.pSharedState = &sharedState;
                ctx.ppFound = &pFound;
                TraverseItem(pItem, ctx);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_67436ce3

// @f4 0x141d69de0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_9c565d60 {
// src: PC_PDB_2019 0x141d69de0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

extern "C" BSFixedString const BSConnectPoint_ChildOrigin_TagS;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    bool RemoveExtraData(BSFixedString const& aString);
};

class NiNode;

class NiAVObject : public NiObjectNET {
public:
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void vfn_28();
    virtual void vfn_30();
    virtual void vfn_38();
    virtual NiNode* GetAsNiNode();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
    uint16_t _pad16;
};

class NiNode : public NiAVObject {
public:
    char _pad[288 - sizeof(NiAVObject)];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;

    BSContainer::ForEachResult ForEachChild(void const*) const;
};

BSContainer::ForEachResult NiNode::ForEachChild(void const*) const
{
    BSContainer::ForEachResult res = BSContainer::CONTINUE;
    for (unsigned int i = 0; res == BSContainer::CONTINUE && i < m_kChildren.m_usESize; ++i) {
        NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
        if (child) {
            if (child->GetAsNiNode()) {
                child->RemoveExtraData(BSConnectPoint_ChildOrigin_TagS);
            }
        }
    }
    return res;
}
}   // namespace ns_NiNode_ForEachChild_lambda_9c565d60

// @f4 0x141d69e50  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_a7b8fb39 {
// src: reasoned name unknown; kept as the placeholder.
// Asks each child for its object and tests it until one passes; returns 1 while none has.

class NiObject
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void* GetObject();
};

bool BSConnectPoint_ConnectToParent(void** object, void* argument);

struct Search
{
    void** found;
    bool* passed;
    void* argument;
};

struct NiNode
{
    uint8_t unk000[0x128];
    NiObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;

    uint32_t NiNode_ForEachChild_lambda_a7b8fb39(Search* search);
};

uint32_t NiNode::NiNode_ForEachChild_lambda_a7b8fb39(Search* aFunctor)
{
    uint32_t keepGoing = 1;
    uint32_t i = 0;
    do
    {
        if (i >= m_kChildren_m_usSize)
            break;
        NiObject* child = m_kChildren_m_pBase[i];
        if (child)
        {
            *aFunctor->found = child->GetObject();
            if (*aFunctor->found)
                *aFunctor->passed = BSConnectPoint_ConnectToParent(aFunctor->found, aFunctor->argument);
            keepGoing = *aFunctor->passed == 0;
        }
        ++i;
    } while (keepGoing == 1);
    return keepGoing;
}
}   // namespace ns_NiNode_ForEachChild_lambda_a7b8fb39

// @f4 0x141d69ee0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_c623097b {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (NiMatrix3: rows padded to 16 bytes)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& p)
    {
        float fX = p.x;
        float fW = p.w;
        float fZ = p.z;
        float fY = p.y;
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
        return *this;
    }

    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PC_PDB_2019 (NiAVObject, reduced to the local transform)
class NiAVObject
{
public:
    void* __vftable;            // 00
    char m_pad08[0x30 - 0x08];
    NiTransform m_kLocal;       // 30
};


template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    char m_pad70[0x120 - 0x70];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x141d69ee0
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}

// The lambda (BSConnectPoint.cpp): gives every child the captured local transform.
struct SetChildLocalTransformFunctor
{
    const NiTransform& kTransform;

    BSContainer::ForEachResult operator()(NiAVObject* pChild) const
    {
        pChild->m_kLocal = kTransform;
        return BSContainer::FER_CONTINUE;
    }
};

template BSContainer::ForEachResult NiNode::ForEachChild<SetChildLocalTransformFunctor>(const SetChildLocalTransformFunctor&) const;
}   // namespace ns_NiNode_ForEachChild_lambda_c623097b

// @f4 0x141d6a130  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSFlattenedBoneRef {
extern "C" uint32_t BSConnectPoint_lambda_d0ce573f_operator_call(void* visitor, uint64_t key, void* val);
struct Entry {
    uint64_t key;
    uint64_t val[2];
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

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x2010];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d6a130
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSConnectPoint_lambda_d0ce573f_operator_call(aFunctor, it.cur->key, &it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSFlattenedBoneRef

// @f4 0x141d6a220  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFlattenedBoneRef {
// src: PC_PDB_2019 0x141d6a220
class NiAVObject {
public:
    virtual void vfn0();
    virtual void decRef();
    volatile long m_uiRefCount;
};
struct BSFlattenedBoneRef { NiAVObject* m_pObject; };
struct Entry {
    NiAVObject*       key;
    BSFlattenedBoneRef value;
    unsigned char     pad10[8];
    Entry*            next;
};
struct Table {
    unsigned char pad0[4]; unsigned int uiSize,uiFree,uiLastFree;
    unsigned char pad10[0x2008]; Entry* pTable;
};
void BSTScatterTableBase_KillTable_BSFlattenedBoneRef(Table* self, void (&aFunctor)(NiAVObject* const&, BSFlattenedBoneRef const&), bool abFreeMemory)
{

    Entry* p = self->pTable;
    if (p)
    {
        unsigned int n = self->uiSize;
        if (n)
        {
            do
            {
                --n;
                if (p->next)
                {
                    aFunctor(p->key, p->value);
                    NiAVObject* v = p->value.m_pObject;
                    p->next = 0;
                    if (v) { long r = _InterlockedDecrement(&v->m_uiRefCount); if (!r) v->decRef(); }
                    NiAVObject* k = p->key;
                    if (k) { long r = _InterlockedDecrement(&k->m_uiRefCount); if (!r) k->decRef(); }
                }
                ++p;
            } while (n);
        }
        if (abFreeMemory) { self->uiSize = 0; self->pTable = 0; }
    }
    else { self->uiSize = 0; }
    unsigned int c = self->uiSize;
    self->uiFree = c;
    self->uiLastFree = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFlattenedBoneRef

// @f4 0x141d6a2e0  bshavok/bhkUtilFunctions.h:232
namespace ns_bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject {
struct ScrapArrayView {
    void* pad0; // +0x0
    void* data; // +0x8
    unsigned int capacity; // +0x10
    unsigned int pad1; // +0x14
    unsigned int size; // +0x18

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" void BSTArrayBase_ctor(__int64);
extern "C" void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
extern "C" void BSTArrayBase_dtor(__int64);
extern "C" void BSScrapArrayAllocator_Deallocate(__int64) throw();
extern "C" void BSTArray_ForEach_lambda_67436ce3(__int64, __int64);
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_439febf3(__int64, __int64);

static inline void Help_1(__int64& v1097, __int64& v1081)
{
    v1097 = (__int64)(v1081);
    BSTArrayBase_dtor((__int64)(v1097));
    v1081 = (__int64)(v1081 + (__int64)0x28);
}

bool bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject(__int64 arArray)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    bool bsuccess;
    __int64 v1023;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v_lh1;
    int v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    bool v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1097;
    __int64 v1111;
    __int64 v1125;
    __int64 v1139;
    bool v1140;
    __int64 v1141;
    __int64 v1142;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(arArray));
    v1009 = (__int64)((__int64)&lframe + (__int64)40);
    bsuccess = false;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1007);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1007);
    *(int*)((signed char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1007));
    BSTArrayBase_ctor((__int64)(v1009));
    v1023 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1024 = (__int64)((__int64)&lframe + (__int64)16);
    v1025 = (unsigned int)((unsigned int)(v1007) + (unsigned int)40);
    v1026 = (unsigned int)((unsigned int)(v1007) + (unsigned int)8);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
    BSTArrayBase_InitialReserve((__int64)(v1028), (__int64)(v1027), (int)((int)(v1026)), (int)((int)(v1025)));
    ScrapArrayView* view = (ScrapArrayView*)(v1008);
    v1042 = (unsigned int)(view->size);
    v1043 = (unsigned int)((unsigned int)(v1007));
    v1043 = (__int64)(view->begin());
    v1044 = (unsigned int)(v1042);
    v1045 = (__int64)(view->end());
    v1042 = (__int64)(v1043);
    while (v1043 != v1045)
    {
            v1046 = (__int64)(*(__int64*)((char*)(v1043)));
            v1047 = (__int64)((__int64)&lframe + (__int64)16);
            v1048 = (__int64)((__int64)&v_lh1);
            v_lh1 = (__int64)(v1047);
            BSVisit_TraverseScenegraphNPCollision_lambda_439febf3((__int64)(v1046), (__int64)(v1048));
            v1043 = (__int64)(v1043 + (__int64)8);
        }
    v1062 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    if (v1062 != (unsigned int)0) {
        v1063 = (__int64)((__int64)&bsuccess);
        v1064 = (__int64)((__int64)&lframe);
        v1065 = (__int64)((__int64)&lframe + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1008);
        BSTArray_ForEach_lambda_67436ce3((__int64)(v1065), (__int64)(v1064));
        v1062 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
    }
    v1079 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    v1080 = bsuccess;
    if (v1079 != (__int64)0) {
        if (v1062 != (unsigned int)0) {
            v1081 = (__int64)(v1079 + (__int64)32);
            v1082 = (unsigned int)(v1062);
            do {
                if ((__int64)*(__int64*)((char*)(v1081) - 16) != v1007) {
                    v1083 = (__int64)(v1081 + (__int64)(-24));
                    BSScrapArrayAllocator_Deallocate((__int64)(v1083));
                    *(int*)((char*)(v1081)) = (int)((unsigned int)(v1007));
                }
                Help_1(v1097, v1081);
                v1082 = (__int64)(v1082 - (__int64)1);
            } while (v1082 != (__int64)0);
        }
        v1111 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1111));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1007));
    }
    v1125 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1125));
    v1139 = (__int64)((__int64)&v_l24);
    v1140 = v1080;
    v1141 = (__int64)(*(__int64*)((char*)(v1139) + 48));
    v1142 = (__int64)(*(__int64*)((char*)(v1139) + 56));
    v_w_rsp = (__int64)(v1139);
    return v1140;
}
}   // namespace ns_bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject

// @f4 0x141d6a420  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint {
struct NiAVObject {
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiAVObject* ptr;

    __forceinline NiPtr(const NiPtr& o) : ptr(o.ptr) {
        NiAVObject* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }

    __forceinline NiPtr& operator=(const NiPtr& o) {
        NiAVObject* old = ptr;
        NiAVObject* p = o.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

struct BSFlattenedBoneRef {
    NiPtr obj;
    uint32_t idx;

    __forceinline BSFlattenedBoneRef(const BSFlattenedBoneRef& o) : obj(o.obj), idx(o.idx) {}
    __forceinline BSFlattenedBoneRef& operator=(const BSFlattenedBoneRef& o) {
        obj = o.obj;
        idx = o.idx;
        return *this;
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSFlattenedBoneRef(ScatterEntry* dst, ScatterEntry* next, const NiPtr* key, const BSFlattenedBoneRef* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFlattenedBoneRef(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    NiPtr key;
    BSFlattenedBoneRef value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const NiPtr& newKey, const BSFlattenedBoneRef& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const NiPtr* key, const BSFlattenedBoneRef* value);
};

// src: PC_PDB_2019 0x141d6a420
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const NiPtr* aKey, const BSFlattenedBoneRef* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.ptr == aKey->ptr) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFlattenedBoneRef(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.ptr, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFlattenedBoneRef(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFlattenedBoneRef(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint

// @f4 0x141d6a5d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void BSTScatterTableBase_SetAtImpl_BSFlattenedBoneRef(const uint64_t& key, void* value, TableEntry** result);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void BSTScatterTableBase_Rehash_BSFlattenedBoneRef();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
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
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::BSTScatterTableBase_SetAtImpl_BSFlattenedBoneRef(const uint64_t& aKey, void* aValue, TableEntry** arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFlattenedBoneRef();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint

// @f4 0x141d6a670  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    void** unk00;
    void* unk08;
};

bool BSConnectPoint_GetNewName(void* target, void* key, void* value);
void NiObjectNET_SetName(NiAVObject* object, void* value);

int BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e(NiAVObject* apAVObject, Visitor* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (BSConnectPoint_GetNewName((uint8_t*)apAVObject + 0x10, *visitor->unk00, visitor->unk08))
            NiObjectNET_SetName(apAVObject, visitor->unk08);

        if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_aef4d95e

// @f4 0x141d6a720  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_439febf3 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSConnectPoint_lambda_439febf3_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_439febf3(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BSConnectPoint_lambda_439febf3_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_439febf3(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_439febf3

// @f4 0x141d6a800  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BSConnectPoint_lambda_778fbeb9_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BSConnectPoint_lambda_778fbeb9_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_778fbeb9

// @f4 0x141d6a8e0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSGeometry_ctor {
class BSGeometry;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSGeometry*>: a BSTArray<BSGeometry*, BSScrapArrayAllocator>.
class BSGeometryPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGeometryPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGeometryPtrScrapArray* BSGeometryPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSGeometry*));
    return this;
}
}   // namespace ns_BSScrapArray_BSGeometry_ctor

// @f4 0x141d6a950  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_ctor {
class BSGeometry;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSGeometry*, BSScrapArrayAllocator>
class BSGeometryPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGeometryPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGeometryPtrScrapBSTArray* BSGeometryPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BSGeometry*));
    return this;
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_ctor

// @f4 0x141d6a9c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x141d6abf0  bshavok/BSConnectPoint.h:123
namespace ns_BSConnectPoint_Children_ctor {
struct FixedString;
extern const FixedString BSConnectPoint_Children_TagS;
extern const void* const BSConnectPoint_Children_vftable[];

struct ExtraData;
struct ChildArray;
struct ChildArrayStorage;

ExtraData* NiExtraData_ctor_BSFixedString(ExtraData* extra, const FixedString& name);
ChildArray* BSTArrayHeapAllocator_ctor(ChildArray* children);
ChildArrayStorage* BSTArrayBase_ctor(ChildArrayStorage* storage);

struct ExtraData
{
    const void* dispatch;
    uint32_t references;
    const char* name;

    ExtraData()
    {
        NiExtraData_ctor_BSFixedString(this, BSConnectPoint_Children_TagS);
    }
};

struct ChildArray
{
    void* entries;
    uint32_t capacity;
    uint32_t size;

    ChildArray()
    {
        BSTArrayHeapAllocator_ctor(this);
    }
};

struct ChildArrayStorage
{
    uint64_t allocatorState;

    ChildArrayStorage()
    {
        BSTArrayBase_ctor(this);
    }
};

struct ChildrenExtraData : ExtraData
{
    ChildrenExtraData()
    {
        dispatch = BSConnectPoint_Children_vftable;
    }
};

struct ChildrenCollection
{
    ChildArray children;
    ChildArrayStorage storage;
};

struct ConnectPointChildren : ChildrenExtraData
{
    ChildrenCollection collection;
    bool includesRoot;

    ConnectPointChildren()
    {
        includesRoot = false;
    }

    ConnectPointChildren* BSConnectPoint_Children_ctor();
};

ConnectPointChildren* ConnectPointChildren::BSConnectPoint_Children_ctor()
{
    this->ConnectPointChildren::ConnectPointChildren();
    return this;
}
}   // namespace ns_BSConnectPoint_Children_ctor

// @f4 0x141d6ac40  bshavok/BSConnectPoint.cpp:55
namespace ns_BSConnectPoint_ConnectPointName_ctor {
void BSConnectPoint_ConnectPointName_Init(void* apThis);

void* BSConnectPoint_ConnectPointName_ctor(void* apThis)
{
	BSConnectPoint_ConnectPointName_Init(apThis);
	return apThis;
}
}   // namespace ns_BSConnectPoint_ConnectPointName_ctor

// @f4 0x141d6ac60  bshavok/BSConnectPoint.cpp:56
namespace ns_BSConnectPoint_ConnectPointName_ctor_char {
struct ConnectPointName
{
    char pad00[0x80];
    char name[0x80];            // 0x80
};

ConnectPointName* BSConnectPoint_ConnectPointName_Init(ConnectPointName* self, void* arg) throw();

ConnectPointName* BSConnectPoint_ConnectPointName_ctor_char(ConnectPointName* self, void* arName, const char* apSuffix)
{
    BSConnectPoint_ConnectPointName_Init(self, arName);
    if (apSuffix)
    {
        char* dst = self->name;
        char* end = dst + sizeof(self->name);
        const char* s = apSuffix;
        while (*s && dst < end)
        {
            char c = *s++;
            *dst++ = c;
        }
        *dst = 0;
    }
    return self;
}
}   // namespace ns_BSConnectPoint_ConnectPointName_ctor_char

// @f4 0x141d6ae40
namespace ns_BSScrapArray_BSGeometry_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSGeometry_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSGeometry_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSGeometry_dtor

// @f4 0x141d6ae70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSGeometry_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSGeometry_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_dtor

// @f4 0x141d6aef0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFlattenedBoneRef {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		T* pobject = m_pObject;
		if (pobject)
		{
			long lcount = _InterlockedDecrement(&pobject->m_uiRefCount);
			if (lcount == 0)
				pobject->DeleteThis();
		}
	}

	T* m_pObject;
};

class BSFlattenedBoneRef
{
public:
	void Release()
	{
		NiRefObject* pobject = pBone;
		if (pobject)
		{
			long lcount = _InterlockedDecrement(&pobject->m_uiRefCount);
			if (lcount == 0)
				pobject->DeleteThis();
		}
	}

	NiRefObject* pBone;
	uint64_t unk08;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	T value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class T, unsigned int N, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
	template <class Entry>
	struct Allocator
	{
		Entry kStorage[N];
	};
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef T ValueType;
	typedef BSTScatterTableEntry<Key, T, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::EntryType EntryType;

	static void NoOpFunctor(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue);

	uint32_t uiPad00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	const EntryType* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
protected:
	~BSTScatterTableBase();

	typename Traits::EntryType* pTable;
};

typedef BSTScatterTableEntry<NiPointer<NiAVObject>, BSFlattenedBoneRef, BSTScatterTableDefaultKVStorage> BoneMapEntry;
typedef BSTScatterTableTraits<NiPointer<NiAVObject>, BSFlattenedBoneRef, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >,
	BSTStaticHashMapBase<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256, BSTScatterTableDefaultHashPolicy>::Allocator<BoneMapEntry>, 256>
	BoneMapTraits;

// src: PC_PDB_2019 0x141d6aef0
template <>
BSTScatterTableBase<BoneMapTraits>::~BSTScatterTableBase()
{
	BoneMapEntry* pentry = pTable;
	if (pentry)
	{
		uint32_t uiRemaining = uiSize;
		while (uiRemaining)
		{
			--uiRemaining;
			if (pentry->pNext)
			{
				NoOpFunctor(pentry->key, pentry->value);
				pentry->pNext = 0;
				pentry->value.Release();
				pentry->key.Release();
			}
			++pentry;
		}
		uiSize = 0;
		uiFree = 0;
		pTable = 0;
		uiLastFree = 0;
	}
	else
	{
		uiSize = 0;
		uiFree = 0;
		uiLastFree = 0;
	}
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFlattenedBoneRef

// @f4 0x141d6afa0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_NiAVObject {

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

// Two reference-counted pointers; BSTScatterTableDefaultKVStorage_dtor_NiAVObject releases both, the second first.
struct PointerPair
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void BSTScatterTableDefaultKVStorage_dtor_NiAVObject();
};

void PointerPair::BSTScatterTableDefaultKVStorage_dtor_NiAVObject()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_NiAVObject

// @f4 0x141d6aff0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_NiAVObject {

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
// Two reference-counted pointers and a value at +0x18; BSTScatterTableEntry_dtor_NiAVObject clears the value, then releases the pointers,
// the second first.
struct PointerPairWithValue6aff0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	void*                  unk10;     // 10
	void*                  m_value;   // 18

	void BSTScatterTableEntry_dtor_NiAVObject();
};

void PointerPairWithValue6aff0::BSTScatterTableEntry_dtor_NiAVObject()
{
	m_value = 0;
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BSTScatterTableEntry_dtor_NiAVObject

// @f4 0x141d6b070
namespace ns_BSConnectPoint_Children_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class ChildArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            if (size) {
                size_t count = size;
                BSFixedString* e = static_cast<BSFixedString*>(data);
                for (size_t i = 0; i < count; ++i) {
                    e[i].~BSFixedString();
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct Children {
    uint8_t base[0x18];
    ChildArray ChildA;
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void NiExtraData_dtor(void*);

void BSConnectPoint_Children_dtor(Children* self)
{
    self->ChildA.Clear();
    BSTArrayBase_dtor(&self->ChildA.size);
    BSTArrayHeapAllocator_dtor(&self->ChildA);
    NiExtraData_dtor(self);
}
}   // namespace ns_BSConnectPoint_Children_dtor

// @f4 0x141d6b100
namespace ns_BSConnectPoint_Parents_dtor {
uint64_t BSTArray_Clear_BSConnectPoint(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

uint64_t BSConnectPoint_Parents_dtor(uint64_t self)
{
    BSTArray_Clear_BSConnectPoint((self + 0x18), 1);
    BSTArrayBase_dtor(self + 0x28);
    BSTArrayHeapAllocator_dtor(self + 0x18);
    return NiExtraData_dtor(self);
}
}   // namespace ns_BSConnectPoint_Parents_dtor

// @f4 0x141d6b140
uint64_t BSTScatterTableBase_dtor_BSFlattenedBoneRef(uint64_t);
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSConnectPoint_SkinAttach_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x2028);
    if (value1 == 0) {
        return BSTScatterTableBase_dtor_BSFlattenedBoneRef(self + 0x8);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return BSTScatterTableBase_dtor_BSFlattenedBoneRef(self + 0x8);
    }
    reinterpret_cast<DispatchInterface_1e*>(value1)->Invoke();
    return BSTScatterTableBase_dtor_BSFlattenedBoneRef(self + 0x8);
}

// @f4 0x141d6b170  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_BSConnectPoint_ChildOrigin_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141d6b1c0  bshavok/BSConnectPoint.cpp:147
struct Rec
{
    char name[0x80];
    char key[1];
};

bool BSConnectPoint_ConnectPointName_operator_eq(const Rec* a, const Rec* b)
{
    bool same = true;
    if (a->key[0] && b->key[0])
        same = _stricmp(a->key, b->key) == 0;
    if (same && strcmp(a->name, b->name) == 0)
        return true;
    return false;
}

// @f4 0x141d6b2c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFlattenedBoneRef {
struct Object;
struct NiAVObject;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
    NiAVObject* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct NiAVObject
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFlattenedBoneRef(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (apArg1->m8 != 0)
    {
        NiAVObject* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        NiRefObject* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m_uiRefCount) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFlattenedBoneRef

// @f4 0x141d6b350
namespace ns_BSConnectPoint_Children_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSConnectPoint_Children_dtor(void*, int);

void* BSConnectPoint_Children_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSConnectPoint_Children_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSConnectPoint_Children_scalar_deleting_dtor

// @f4 0x141d6b3b0
namespace ns_BSConnectPoint_Parents_scalar_deleting_dtor {
struct Parents;

struct Parents
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_Clear_BSConnectPoint(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* NiExtraData_dtor(void*);

void* BSConnectPoint_Parents_scalar_deleting_dtor(Parents* apArg1, int apArg2)
{
    BSTArray_Clear_BSConnectPoint(&apArg1->m18, 1);
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    NiExtraData_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSConnectPoint_Parents_scalar_deleting_dtor

// @f4 0x141d6b430  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_AddUninitialized {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_BSGeometry_BSScrapArrayAllocator_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d6b4f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSGeometry_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSGeometry_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_Clear

// @f4 0x141d6b550  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BSFlattenedBoneRef(int64_t *apEntry,int64_t apNext,int64_t *aKey,int64_t *aValue)

{
  int64_t value1;

  if (apEntry != (int64_t *)0x0) {
    *apEntry = *aKey;
    value1 = *aKey;
    if (value1 != 0) {
            _InterlockedIncrement((long *)((int *)(value1 + 8)));
    }
    *apEntry = value1;
    apEntry[1] = *aValue;
    value1 = *aValue;
    if (value1 != 0) {
            _InterlockedIncrement((long *)((int *)(value1 + 8)));
    }
    apEntry[1] = value1;
    *(int *)(apEntry + 2) = (int)aValue[1];
    apEntry[3] = apNext;
  }
  return;
}

// @f4 0x141d6b590  bscore/bststatichashmap.h:59
// Does nothing (an empty override or callback).
void StaticAllocator_Deallocate_NiPointer()
{
}

// @f4 0x141d6b5a0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_NiAVObject {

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
// Two reference-counted pointers and a value at +0x18; BSTScatterTableKernel_DestructEntry_NiAVObject clears the value, then releases the pointers,
// the second first.
struct PointerPairWithValue6b5a0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	void*                  unk10;     // 10
	void*                  m_value;   // 18

	void BSTScatterTableKernel_DestructEntry_NiAVObject();
};

void PointerPairWithValue6b5a0::BSTScatterTableKernel_DestructEntry_NiAVObject()
{
	m_value = 0;
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_NiAVObject

// @f4 0x141d6b680  bshavok/BSConnectPoint.cpp:163
namespace ns_BSConnectPoint_ConnectPointName_GetFullName {
class BSFixedString {
public:
    BSFixedString(const char* string);

    const char* data;
};

extern const char str_empty_5[];
extern const char str_empty[];

struct StringBuilder;
void BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(StringBuilder* builder, const char* text);

struct StringBuilder {
    StringBuilder() : data(0), length(0) {}

    void Append(const char* text) { BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(this, text); }
    const char* c_str() const { return data ? data : str_empty; }

    char buffer[0x100];
    char* data;
    uint32_t length;
};

struct ConnectPointName {
    BSFixedString BSConnectPoint_ConnectPointName_GetFullName(const char* prefix, const char* suffix);

    char directory[0x80];
    char name[0x80];
};

// prefix + directory + suffix + separator + name.
BSFixedString ConnectPointName::BSConnectPoint_ConnectPointName_GetFullName(const char* apPrefix, const char* apExtraBase) {
    StringBuilder fullName;
    if (apPrefix) {
        fullName.Append(apPrefix);
    }
    fullName.Append(directory);
    if (apExtraBase) {
        fullName.Append(apExtraBase);
    }
    fullName.Append(str_empty_5);
    fullName.Append(name);
    return BSFixedString(fullName.c_str());
}
}   // namespace ns_BSConnectPoint_ConnectPointName_GetFullName

// @f4 0x141d6b730  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFlattenedBoneRef {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSFlattenedBoneRef(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFlattenedBoneRef

// @f4 0x141d6b780  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSFlattenedBoneRef {
// BSTScatterTableKernel_GetOccupied_BSFlattenedBoneRef: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSFlattenedBoneRef(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSFlattenedBoneRef

// @f4 0x141d6b7a0  bshavok/BSConnectPoint.h:115
namespace ns_BSConnectPoint_Children_GetRTTI {
class NiRTTI;
extern char BSConnectPoint_Children_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSConnectPoint_Children_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSConnectPoint_Children_GetRTTI() const
{
    return &BSConnectPoint_Children_ms_RTTI;
}
}   // namespace ns_BSConnectPoint_Children_GetRTTI

// @f4 0x141d6b7b0  bshavok/BSConnectPoint.h:225
namespace ns_BSConnectPoint_Parents_GetRTTI {
class NiRTTI;
extern char BSConnectPoint_Parents_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSConnectPoint_Parents_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSConnectPoint_Parents_GetRTTI() const
{
    return &BSConnectPoint_Parents_ms_RTTI;
}
}   // namespace ns_BSConnectPoint_Parents_GetRTTI

// @f4 0x141d6b7c0  bscore/BSTScatterTable.h:217
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}

// @f4 0x141d6b7e0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2 {
// Hash-map kernel used by the BSConnectPoint bone parent/child tables
// (BSTScatterTableKernel<...>::HashToEntry) // src: PDB 1.10.155

// One key/value/storage slot pair; entries are 32 bytes apart in the table.
struct BSTScatterTableEntry { // src: PDB 1.10.155
    unsigned int uiSlotStorage[8];
};

// Kernel state: the map's entry capacity sits at offset 4.
struct BSTScatterTableKernel { // src: PDB 1.10.155
    char pad00[4];
    unsigned int uiSize; // src: PDB 1.10.155
    const BSTScatterTableEntry* HashToEntry(const BSTScatterTableEntry* apTable, unsigned int auiHashValue) const;
};

// Returns the entry that a hash value maps to in the table.
const BSTScatterTableEntry* BSTScatterTableKernel::HashToEntry( // src: PDB 1.10.155
                                          const BSTScatterTableEntry* apTable,  // src: PDB 1.10.155
                                          unsigned int auiHashValue) const            // src: PDB 1.10.155
{
    return &apTable[auiHashValue & (uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2

// @f4 0x141d6b800  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFlattenedBoneRef(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x141d6b810  bshavok/BSConnectPoint.cpp:60
namespace ns_BSConnectPoint_ConnectPointName_Init {
struct FixedString;
const char* BSFixedString_QString(const FixedString* string);

struct ConnectPointName
{
    char category[128];
    char name[128];
    void Init(const FixedString* input);
};

void ConnectPointName::Init(const FixedString* arName)
{
    const char* cursor = BSFixedString_QString(arName) + 2;
    char* category = this->category;
    char* name = this->name;
    const char* categoryEnd = category + sizeof(this->category) - 1;
    const char* nameEnd = name + sizeof(this->name) - 1;
    unsigned field = 0;
    bool keepReading = true;
    do
    {
        const char character = *cursor++;
        switch (field)
        {
        case 0:
            if (character == ',' || character == '|')
                field = 1;
            else
            {
                *category++ = character;
                keepReading = character && category < categoryEnd;
            }
            break;
        case 1:
            *name++ = character;
            keepReading = character && name < nameEnd;
            break;
        default:
            keepReading = false;
            break;
        }
    } while (keepReading);
    *name = '\0';
    *category = '\0';
}
}   // namespace ns_BSConnectPoint_ConnectPointName_Init

// @f4 0x141d6b890  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_InitialReserve {

extern uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of 8-byte elements: scrap allocator followed by the shared base.
struct BSScrapArray8 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void Reserve(uint32_t capacity);
};

// src: reasoned name (BSScrapArray::reserve for an 8-byte element)
void BSScrapArray8::Reserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSGeometry_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d6b8d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSConnectPoint {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSConnectPoint(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSConnectPoint(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSConnectPoint

// @f4 0x141d6b930  bshavok/BSConnectPoint.h:155
// Always true (a trivial override).
bool BSConnectPoint_Children_KeepForExport()
{
    return true;
}

// @f4 0x141d6b940  bshavok/BSConnectPoint.h:275
// Always true (a trivial override).
bool BSConnectPoint_Parents_KeepForExport()
{
    return true;
}

// @f4 0x141d6bb30  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFlattenedBoneRef()
{
}

// @f4 0x141d6bb40  bshavok/BSConnectPoint.cpp:110
// Returns its argument unchanged.
void* BSConnectPoint_ConnectPointName_QBaseName(void* object)
{
    return object;
}

// @f4 0x141d6bb50  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSFlattenedBoneRef {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef(void*);

void BSTHashMapBase_QContainsKey_BSFlattenedBoneRef(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSFlattenedBoneRef

// @f4 0x141d6bb60  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSFlattenedBoneRef {
struct NiPointer;

struct BSTScatterTableEntry
{
    NiPointer* key;
    uint8_t pad8[0x10];
    BSTScatterTableEntry* next;
};

struct NiPointer
{
    void* object;
};

struct BSTScatterTableKernel
{
    uint8_t pad0[0x4];
    unsigned int uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;

    bool QContainsKey(const BSTScatterTableEntry* apTable, unsigned int auiHashValue, const NiPointer& aKey) const;
};

bool BSTScatterTableKernel::QContainsKey(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable != 0)
    {
        BSTScatterTableEntry* entry;
        auto t1 = (uint8_t*)apTable;
        entry = (BSTScatterTableEntry*)((t1) + ((uint64_t)(uiSize - 1) & (uint64_t)auiHashValue) * 32);
        if (entry)
        {
            if (entry->next)
            {
                void* __restrict keyObject = aKey.object;
                do
                {
                    if (entry->key == keyObject)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSFlattenedBoneRef

// @f4 0x141d6bbb0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A slot of the table: key, 16 bytes of value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    TableEntry* next;
};

// A scatter table with its slots stored in place.  src: modding community (BSTScatterTable field names)
struct Table {
    bool BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef(const uint64_t& key) const;

    // Looks the key up by its hash; null when it is not in the table.
    TableEntry* Find(uint32_t hash, const uint64_t& key) const
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
    uint64_t unk18;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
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
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    TableEntry* entries;
};

// Whether the key is in the table.
bool Table::BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef(const uint64_t& aKey) const
{
    return Find(HashKey(aKey), aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFlattenedBoneRef

// @f4 0x141d6bcc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFlattenedBoneRef {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSFlattenedBoneRef(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x2018);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x2018) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x18;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x20;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x18) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2(self, *reinterpret_cast<void**>(base + 0x2018), hash, oldEntries);
            }
            oldEntries += 0x20;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFlattenedBoneRef

// @f4 0x141d6bd70  bshavok/BSConnectPoint.cpp:540
namespace ns_BSConnectPoint_SkinAttach_SaveOriginData {
extern __declspec(thread) unsigned int etMemContextS;  // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  unsigned int saved;
};

void MemoryManager_UpdateInitState(void *manager, int *state) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, unsigned int alignment, bool aligned) throw();
};

static __forceinline void *MemoryManagerAllocate(size_t size) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return ((MemoryManager *)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

extern const void *BSConnectPoint_ChildOrigin_vftable[];  // BSConnectPoint::ChildOrigin vftable

class NiRefObject {
public:
  typedef void (*DeleteThisFn)(NiRefObject *);
  void DeleteThis() throw() { ((DeleteThisFn)(vfptr)[1])(this); }
  void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() throw() {
    unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
    if (uiCount == 0)
      DeleteThis();
  }
  ~NiRefObject() throw();
  const void *const *vfptr;
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *pObject) throw() {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

class NiExtraData : public NiRefObject {
public:
  NiExtraData(const BSFixedString &kName) throw();
  BSFixedString m_kName;
};

class NiObjectNET : public NiRefObject {
public:
  bool AddExtraData(NiExtraData *pkExtra) throw();
};


extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

namespace BSConnectPoint {

class ChildOrigin : public NiExtraData {
public:
  ChildOrigin() throw() : NiExtraData(BSConnectPoint_ChildOrigin_TagS) {
    vfptr = BSConnectPoint_ChildOrigin_vftable;
    bIsBoneRef = true;
    pOrigin = 0;
    uiID = 0;
    ucIndex = 0;
    bKeptBones = false;
  }
  static void *operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
  static void operator delete(void *) throw();

  __forceinline void SetOrigin(NiNode *apOrigin) throw() {
    if (apOrigin)
      apOrigin->IncRefCount();
    NiNode *pOld = pOrigin;
    if (!bIsBoneRef && pOld)
      pOld->DecRefCount();
    bIsBoneRef = false;
    pOrigin = apOrigin;
  }

  bool bIsBoneRef;
  NiNode *pOrigin;
  unsigned int uiID;
  unsigned char ucIndex;
  bool bKeptBones;
};

class SkinAttach {
public:
  char KillMap[0x2028];
  NiPointer<ChildOrigin> spOriginData;

  void SaveOriginData(NiObjectNET *apObject, NiNode *apOrigin, unsigned int auiID, unsigned char aucIndex,
                      bool abKeptBones);
};

// src: PC_PDB_2019 0x141d6bd70
void SkinAttach::SaveOriginData(NiObjectNET *apObject, NiNode *apOrigin, unsigned int auiID,
                                unsigned char aucIndex, bool abKeptBones) {
  if (!spOriginData) {
    ScopedMemoryContext kContext(0x3c);
    spOriginData = new ChildOrigin;
    spOriginData->SetOrigin(apOrigin);
    spOriginData->uiID = auiID;
    spOriginData->ucIndex = aucIndex;
    spOriginData->bKeptBones = abKeptBones;
  }
  apObject->AddExtraData(spOriginData);
}

}  // namespace BSConnectPoint
}   // namespace ns_BSConnectPoint_SkinAttach_SaveOriginData

// @f4 0x141d6bf10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint_2

// @f4 0x141d6c0b0  bscore/BSTScatterTable.h:1077
extern "C" {
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash_BSFlattenedBoneRef(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x2018];
    void* entries;

    // src: PC_PDB_2019 0x141d6c0b0
    bool SetAtImpl(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint64_t* key, const void* val) {
    uint32_t hash;
    uint8_t functor;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash_BSFlattenedBoneRef(this);
        ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BSConnectPoint(this, entries, h, key, val, &functor);
    }
    return ok;
}

// @f4 0x141d6c1e0  bscore/BSTArray.inl:380
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
void __fastcall BSFixedString_dtor(void*);
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_BSConnectPoint(void*, uint32_t, uint32_t);
}

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x10);
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x8);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x141d6c1e0
    bool BSTArray_SetSize_BSConnectPoint(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_BSConnectPoint(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_BSConnectPoint(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}

// @f4 0x141d6c3c0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_NiPointer {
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
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct BSFlattenedBoneRef
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; BSTScatterTableDefaultKVStorage_SetValue_NiPointer copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c3c0
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void BSTScatterTableDefaultKVStorage_SetValue_NiPointer(const BSFlattenedBoneRef& a_source);
};

void PointerWithValue6c3c0::BSTScatterTableDefaultKVStorage_SetValue_NiPointer(const BSFlattenedBoneRef& aValue)
{
	NiRefObject* object = aValue.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = aValue.m_value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_NiPointer

// @f4 0x141d6c420  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_NiAVObject {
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
// The source of the copy: a reference-counted pointer and a 32-bit value.
struct BSFlattenedBoneRef
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

// A reference-counted pointer at +8 and a 32-bit value at +0x10; BSTScatterTableEntry_SetValue_NiAVObject copies both from a source, the pointer
// as a counted assignment written out (new reference taken before the old one is dropped).
struct PointerWithValue6c420
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
	unsigned int           m_value;   // 10

	void BSTScatterTableEntry_SetValue_NiAVObject(const BSFlattenedBoneRef& a_source);
};

void PointerWithValue6c420::BSTScatterTableEntry_SetValue_NiAVObject(const BSFlattenedBoneRef& aValue)
{
	NiRefObject* object = aValue.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = aValue.m_value;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_NiAVObject

// @f4 0x141d6c480  bshavok/BSConnectPoint.cpp:131
struct NamedObject;

// Returns the name stored inside object.
inline const char* GetName(const NamedObject* object) {
    return reinterpret_cast<const char*>(object) + 0x80;
}

// True when either name is empty or both name the same thing, ignoring case.
bool BSConnectPoint_ConnectPointName_SuffixEqual(const NamedObject* first, const NamedObject* second) {
    const char* firstName = GetName(first);
    if (*firstName) {
        const char* secondName = GetName(second);
        if (*secondName) {
            return _stricmp(firstName, secondName) == 0;
        }
    }
    return true;
}

// @f4 0x142af7300  bshavok/BSConnectPoint.cpp:1145
namespace ns_init_BSConnectPoint_ChildOrigin_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_ChildOrigin_TagS();

// src: The initializer's string literal supplies the name.
void InitializeChildOriginFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_ChildOrigin_TagS, "ChildOrigin");
    atexit_atonexit(atexit_BSConnectPoint_ChildOrigin_TagS);
}
}   // namespace ns_init_BSConnectPoint_ChildOrigin_TagS

// @f4 0x142af7330  bshavok/BSConnectPoint.cpp:191
namespace ns_init_BSConnectPoint_Children_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_Children_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_Children_TagS();

// src: The initializer's string literal supplies the name.
void InitializeCPTFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_Children_TagS, "CPT");
    atexit_atonexit(atexit_BSConnectPoint_Children_TagS);
}
}   // namespace ns_init_BSConnectPoint_Children_TagS

// @f4 0x142af7360  bshavok/BSConnectPoint.cpp:939
namespace ns_init_BSConnectPoint_Parents_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_Parents_TagS();

// src: The initializer's string literal supplies the name.
void InitializeCPAFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_Parents_TagS, "CPA");
    atexit_atonexit(atexit_BSConnectPoint_Parents_TagS);
}
}   // namespace ns_init_BSConnectPoint_Parents_TagS

// @f4 0x142af7390  bshavok/BSConnectPoint.cpp:1143
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_ChildOrigin_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::ChildOrigin type by name.  src: STRING "BSConnectPoint::ChildOrigin"
void init_BSConnectPoint_ChildOrigin_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_ChildOrigin_ms_RTTI, "BSConnectPoint::ChildOrigin", &NiExtraData_ms_RTTI);
}

// @f4 0x142af73b0  bshavok/BSConnectPoint.cpp:189
namespace ns_init_BSConnectPoint_Children_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_Children_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Children type by name.  src: STRING "BSConnectPoint::Children"
void init_BSConnectPoint_Children_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_Children_ms_RTTI, "BSConnectPoint::Children", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSConnectPoint_Children_ms_RTTI

// @f4 0x142af73d0  bshavok/BSConnectPoint.cpp:937
namespace ns_init_BSConnectPoint_Parents_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_Parents_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Parents type by name.  src: STRING "BSConnectPoint::Parents"
void init_BSConnectPoint_Parents_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_Parents_ms_RTTI, "BSConnectPoint::Parents", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSConnectPoint_Parents_ms_RTTI

// @f4 0x142bff9b0
namespace ns_atexit_BSConnectPoint_ChildOrigin_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSConnectPoint_ChildOrigin_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSConnectPoint_ChildOrigin_TagS() { BSFixedString_dtor(&BSConnectPoint_ChildOrigin_TagS); }
}   // namespace ns_atexit_BSConnectPoint_ChildOrigin_TagS

// @f4 0x142bff9c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSConnectPoint_Children_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSConnectPoint_Children_TagS() { BSFixedString_dtor(&BSConnectPoint_Children_TagS); }

// @f4 0x142bff9d0
namespace ns_atexit_BSConnectPoint_Parents_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSConnectPoint_Parents_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSConnectPoint_Parents_TagS() { BSFixedString_dtor(&BSConnectPoint_Parents_TagS); }
}   // namespace ns_atexit_BSConnectPoint_Parents_TagS
