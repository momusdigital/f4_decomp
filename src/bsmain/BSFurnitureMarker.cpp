// Functions of bsmain/BSFurnitureMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/StringHandle.h"
#include "types/BGSKeyword.h"
#include "types/NiRTTI.h"
#include "types/BSFurnitureMarkerNode.h"
#include "types/NiStream.h"

// @f4 0x141cc6620  bsmain/BSFurnitureMarker.cpp:31
namespace ns_BSFurnitureMarkerUtils_InitSDM {
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_1_pData[];
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_2_pData[];
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_3_pData[];
extern unsigned char BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_4_pData[];
void BSFixedString_operator_shl(void*, const char*);

void BSFurnitureMarkerUtils_InitSDM()
{
    BSFixedString_operator_shl(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames, "Front");
    BSFixedString_operator_shl(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_1_pData, "Rear");
    BSFixedString_operator_shl(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_2_pData, "Right");
    BSFixedString_operator_shl(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_3_pData, "Left");
    BSFixedString_operator_shl(BSFurnitureMarkerUtils_FurnitureAnimationFilterNames_4_pData, "Other");
}
}   // namespace ns_BSFurnitureMarkerUtils_InitSDM

// @f4 0x141cc6690  bsmain/BSFurnitureMarker.cpp:42
namespace ns_BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString {
extern uint64_t BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[5];

uint32_t BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(const uint64_t* arString)
{
    uint32_t i;
    for (i = 0; i < 5; ++i)
        if (BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[i] == *arString)
            break;
    uint32_t result = 0;
    if (i < 5)
        result = 1u << i;
    return result;
}
}   // namespace ns_BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString

// @f4 0x141cc6750  bsmain/BSFurnitureMarker.cpp:292
namespace ns_BSFurnitureMarker_LoadBinary {
uint64_t NiPoint3_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc6750_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t BSFurnitureMarker_LoadBinary(uint64_t self, NiStream* aStream)
{
    uint32_t outputValue1;
    NiPoint3_LoadBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(aStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(self + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = reinterpret_cast<uint64_t>(aStream->m_pkIstr);
    outputValue1 = 0;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc6750_58*>(value6)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_BSFurnitureMarker_LoadBinary

// @f4 0x141cc67d0  bsmain/BSFurnitureMarker.cpp:302
namespace ns_BSFurnitureMarker_SaveBinary {
uint64_t NiPoint3_SaveBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc67d0_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t BSFurnitureMarker_SaveBinary(uint64_t self, NiStream* aStream)
{
    uint32_t outputValue1;
    NiPoint3_SaveBinary();
    const uint64_t value2 = reinterpret_cast<uint64_t>(aStream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoWrite(self + 0x18, 4);
    outputValue1 = 0;
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value7 = reinterpret_cast<uint64_t>(aStream->m_pkOstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc67d0_58*>(value7)->DoWrite(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_BSFurnitureMarker_SaveBinary

// @f4 0x141cc6850  bsmain/BSFurnitureMarker.cpp:94
namespace ns_BSFurnitureMarkerNode_CreateClone {
class BSFurnitureMarkerNode;

BSFurnitureMarkerNode* BSFurnitureMarkerNode_CreateClone(BSFurnitureMarkerNode* self)
{
    return self;
}
}   // namespace ns_BSFurnitureMarkerNode_CreateClone

// @f4 0x141cc6980  bsmain/BSFurnitureMarker.cpp:124
namespace ns_BSFurnitureMarkerNode_LoadBinary {
struct Object_141cc6980 {
    float unk00;
    float unk04;
    float unk08;
    uint64_t unk10;
    float unk18;
    uint32_t unk1c;
};

struct NiBinaryStream {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual uint64_t DoRead(void* buffer, uint32_t size) = 0;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk00[0x398];
    NiBinaryStream* m_pkIstr;
};

struct BSFurnitureMarkerNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    Object_141cc6980* MarkersA_pBuffer;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void NiExtraData_LoadBinary(void* object, void* stream);
void BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetSize(Object_141cc6980** entries, uint32_t count);
void NiPoint3_LoadBinary(Object_141cc6980* entry, NiStream* stream);

void BSFurnitureMarkerNode_LoadBinary(BSFurnitureMarkerNode* self, NiStream& stream)
{
    NiExtraData_LoadBinary(self, &stream);

    NiBinaryStream* reader = stream.m_pkIstr;
    uint32_t count;
    reader->m_uiAbsoluteCurrentPos += reader->DoRead(&count, 4);

    if (count == 0)
        return;

    BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetSize(&self->MarkersA_pBuffer, count);

    Object_141cc6980 loadedMarker;
    loadedMarker.unk1c = -1;
    loadedMarker.unk00 = NiPoint3_ZERO;
    loadedMarker.unk04 = NiPoint3_ZERO_y;
    loadedMarker.unk08 = NiPoint3_ZERO_z;
    loadedMarker.unk10 = 0;
    loadedMarker.unk18 = 0.0f;

    uint32_t index = 0;
    while (index < count) {
        NiPoint3_LoadBinary(&loadedMarker, &stream);

        reader = stream.m_pkIstr;
        reader->m_uiAbsoluteCurrentPos += reader->DoRead(&loadedMarker.unk18, 4);

        uint32_t skipped = 0;
        reader = stream.m_pkIstr;
        reader->m_uiAbsoluteCurrentPos += reader->DoRead(&skipped, 4);

        Object_141cc6980* dest = &self->MarkersA_pBuffer[index];
        dest->unk00 = loadedMarker.unk00;
        dest->unk04 = loadedMarker.unk04;
        dest->unk08 = loadedMarker.unk08;
        dest->unk18 = loadedMarker.unk18;
        dest->unk10 = loadedMarker.unk10;
        dest->unk1c = loadedMarker.unk1c;

        ++index;
    }
}
}   // namespace ns_BSFurnitureMarkerNode_LoadBinary

// @f4 0x141cc6af0  bsmain/BSFurnitureMarker.cpp:150
void NiExtraData_LinkObject();

void BSFurnitureMarkerNode_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141cc6b00  bsmain/BSFurnitureMarker.cpp:163
void NiExtraData_RegisterStreamables();

void BSFurnitureMarkerNode_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141cc6b10  bsmain/BSFurnitureMarker.cpp:172
namespace ns_BSFurnitureMarkerNode_SaveBinary {
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

// src: RTTI
class NiStream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    NiBinaryStream* writer;
};

struct Marker_141cc6b10 {
    uint64_t unk00, unk08, unk10;
    uint32_t value18;
    uint32_t unk1c;
};

void NiPoint3_SaveBinary(Marker_141cc6b10* marker, NiStream* stream);

// src: RTTI
class NiExtraData {
public:
    uint64_t unk00, unk08, unk10;

    void SaveBinary(NiStream& stream);
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->writer;
    writer->m_uiAbsoluteCurrentPos += writer->Write(buffer, size);
}

static inline void WriteValue(NiStream* stream, uint32_t value)
{
    WriteBytes(stream, &value, 4);
}

// src: RTTI
class BSFurnitureMarkerNode : public NiExtraData {
public:
    Marker_141cc6b10* markers;
    uint64_t unk20;
    uint32_t markerCount;

    void BSFurnitureMarkerNode_SaveBinary(NiStream& stream);
};

void BSFurnitureMarkerNode::BSFurnitureMarkerNode_SaveBinary(NiStream& aStream)
{
    SaveBinary(aStream);
    uint32_t uimarks = markerCount;
    WriteBytes(&aStream, &uimarks, 4);
    for (uint32_t i = 0; i < uimarks; i++) {
        Marker_141cc6b10* marker = &markers[i];
        NiPoint3_SaveBinary(marker, &aStream);
        WriteBytes(&aStream, &marker->value18, 4);
        WriteValue(&aStream, 0);
    }
}
}   // namespace ns_BSFurnitureMarkerNode_SaveBinary

// @f4 0x141cc6be0  bsmain/BSFurnitureMarker.cpp:192
void NiExtraData_IsEqual();

void BSFurnitureMarkerNode_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141cc6d00  bsmain/BSFurnitureMarker.cpp:252
namespace ns_BSFurnitureMarkerNode_FindBSFurnitureMarkerNode {
// src: PC_PDB_2019 0x141cc6d00 (BSFurnitureMarkerNode::FindBSFurnitureMarkerNode)
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSFurnitureMarkerNode_ms_RTTI;
extern NiFixedName BSFurnitureMarkerNode_TagS;

struct BSFurnitureMarkerNode
{
    virtual void*      Unknown0();
    virtual void*      DeleteThis() throw();
    virtual RTTIEntry* GetList();
};

BSFurnitureMarkerNode* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(BSFurnitureMarkerNode* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSFurnitureMarkerNode_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline BSFurnitureMarkerNode* DynamicCast(BSFurnitureMarkerNode* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

BSFurnitureMarkerNode* BSFurnitureMarkerNode_FindBSFurnitureMarkerNode(NiObjectNET* apObject)
{
    BSFurnitureMarkerNode* result = 0;

    if (apObject)
        result = DynamicCast(NiObjectNET_GetExtraData(apObject, &BSFurnitureMarkerNode_TagS));

    return result;
}
}   // namespace ns_BSFurnitureMarkerNode_FindBSFurnitureMarkerNode

// @f4 0x141cc6d80  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFurnitureMarker_BSTArrayHeapAllocator {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Arr { BSTArrayHeapAllocator allocator; BSTArrayBase base; };

void AllocateSufficient_BSFurnitureMarker_BSTArrayHeapAllocator(Arr* arArray, uint32_t auiNumToAdd) {
    uint32_t need = arArray->base.size + auiNumToAdd;
    uint32_t cap = arArray->allocator.capacity;
    if (need <= cap) return;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
    BSTArrayBase_SetAllocSize(&arArray->base, functor, cap, need, 0x20);
}
}   // namespace ns_AllocateSufficient_BSFurnitureMarker_BSTArrayHeapAllocator

// @f4 0x141cc6dc0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFurnitureMarker {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
class BSFurnitureMarker {
public:
    NiPoint3 position;
    BGSKeyword* actorMustHaveKeyword;
    float heading;
    unsigned allowedAnimations;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141cc6dc0
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructItems<const BSFurnitureMarker&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFurnitureMarker& aP0)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSFurnitureMarker

// @f4 0x141cc7040
namespace ns_BSFurnitureMarkerNode_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Stand-in for the base class of BSFurnitureMarkerNode; its destructor is NiExtraData_dtor.
class NodeBase_NiExtraData_dtor
{
public:
    virtual ~NodeBase_NiExtraData_dtor() throw();

    char pad08[0x18 - 0x8];
};

// src: RTTI (class name)
class BSFurnitureMarkerNode : public NodeBase_NiExtraData_dtor
{
public:
    virtual ~BSFurnitureMarkerNode() throw() {}
    void* BSFurnitureMarkerNode_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    LocalBSTArray<void*> markers;   // 0x18
};

void* BSFurnitureMarkerNode::BSFurnitureMarkerNode_scalar_deleting_dtor(uint32_t flags)
{
    this->BSFurnitureMarkerNode::~BSFurnitureMarkerNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSFurnitureMarkerNode_scalar_deleting_dtor

// @f4 0x141cc70e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_Add {
// BSFurnitureMarker
struct BSFurnitureMarker {
    BSFurnitureMarker(const BSFurnitureMarker& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
        value5 = other.value5;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
    uint32_t value5;
};

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSFurnitureMarker& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSFurnitureMarkerArray::Add(const BSFurnitureMarker& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSFurnitureMarker));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSFurnitureMarker*>(data)[index]) BSFurnitureMarker(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_Add

// @f4 0x141cc7160  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141cc71a0  bsmain/BSFurnitureMarker.h:143
extern const NiRTTI BSFurnitureMarkerNode_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFurnitureMarkerNode::GetRTTI() const
{
    return &BSFurnitureMarkerNode_ms_RTTI;
}

// @f4 0x141cc71b0  bsmain/BSFurnitureMarker.h:165
namespace ns_BSFurnitureMarkerNode_GetTag {
extern char BSFurnitureMarkerNode_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSFurnitureMarkerNode_GetTag() const;
};

const void* BGSProcedureRangeExecState::BSFurnitureMarkerNode_GetTag() const
{
    return &BSFurnitureMarkerNode_TagS;
}
}   // namespace ns_BSFurnitureMarkerNode_GetTag

// @f4 0x141cc71c0  bsmain/BSFurnitureMarker.h:168
namespace ns_BSFurnitureMarkerNode_KeepForExport {
class BSFurnitureMarkerNode;

bool BSFurnitureMarkerNode_KeepForExport(const BSFurnitureMarkerNode*)
{
    return true;
}
}   // namespace ns_BSFurnitureMarkerNode_KeepForExport

// @f4 0x141cc71d0  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}

// @f4 0x141cc71e0  bsmain/BSFurnitureMarker.h:153
struct Object
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t BSFurnitureMarkerNode_QNumMarkers(const Object* object)
{
    return object->value;
}

// @f4 0x141cc71f0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142af4a10  bsmain/BSFurnitureMarker.cpp:72
class BSFixedString;

extern BSFixedString BSFurnitureMarkerNode_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSFurnitureMarkerNode_TagS();

// src: The initializer's string literal supplies the name.
void InitializeFRNFixedString()
{
    BSFixedString_ctor_char(&BSFurnitureMarkerNode_TagS, "FRN");
    atexit_atonexit(atexit_BSFurnitureMarkerNode_TagS);
}

// @f4 0x142af4a40  bsmain/BSFurnitureMarker.cpp:70
namespace ns_init_BSFurnitureMarkerNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFurnitureMarkerNode_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFurnitureMarkerNode type by name.  src: STRING "BSFurnitureMarkerNode"
void init_BSFurnitureMarkerNode_ms_RTTI()
{
    NiRTTI_ctor(&BSFurnitureMarkerNode_ms_RTTI, "BSFurnitureMarkerNode", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSFurnitureMarkerNode_ms_RTTI

// @f4 0x142af4a60  bsmain/BSFurnitureMarker.cpp:28
namespace ns_init_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void atexit_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames();
extern "C" void atexit_atonexit(void* fn);
extern "C" uint8_t BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];

extern "C" void init_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames()
{
    uint8_t* p = BSFurnitureMarkerUtils_FurnitureAnimationFilterNames;
    int32_t count = 4;
    do {
        BSFixedString_ctor(p);
        p += 8;
        --count;
    } while (count >= 0);
    atexit_atonexit(&atexit_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames);
}
}   // namespace ns_init_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames

// @f4 0x142bfe5d0
namespace ns_atexit_BSFurnitureMarkerNode_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFurnitureMarkerNode_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSFurnitureMarkerNode_TagS() { BSFixedString_dtor(&BSFurnitureMarkerNode_TagS); }
}   // namespace ns_atexit_BSFurnitureMarkerNode_TagS

// @f4 0x142bfe5e0
extern StringHandle BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[5];
void BSFixedString_dtor(StringHandle* string);  // releases a string

// Destroys the 5 strings of the global array at 0x146098d50 at exit, last first.
void atexit_BSFurnitureMarkerUtils_FurnitureAnimationFilterNames()
{
    StringHandle* string = BSFurnitureMarkerUtils_FurnitureAnimationFilterNames + 5;
    int count = 4;
    do {
        --string;
        BSFixedString_dtor(string);
    } while (--count >= 0);
}
