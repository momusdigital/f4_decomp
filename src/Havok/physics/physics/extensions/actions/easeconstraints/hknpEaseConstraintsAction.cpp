// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpAction.h"

// @f4 0x141884710  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:172
namespace ns_hknpEaseConstraintsAction_loosenConstraints {
// src: reasoned layout from this function
struct hknpEaseConstraintsAction {
    char unk00[0x28];
    float m_duration;      // 28
    float m_timePassed;     // 2c
    char data[8];     // 30
    void* loosenConstraints(void* source);
};

void* hknpEaseConstraintsAction_loosenConstraints_hkArray(void* source, void* data);

// src: reasoned; resets scale to -1 and offset to 0, then fills the +0x30 data from the source. Name unknown.
void*hknpEaseConstraintsAction::loosenConstraints(void* world)
{
    m_duration = -1.0f;
    m_timePassed = 0.0f;
    return hknpEaseConstraintsAction_loosenConstraints_hkArray(world, data);
}
}   // namespace ns_hknpEaseConstraintsAction_loosenConstraints

// @f4 0x141884770  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:259
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float hknpEaseConstraintsAction_getDuration(Self* self)
{
    return self->value;
}

// @f4 0x141884950  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:18
namespace ns_hknpEaseConstraintsAction_saveLimits {
// Havok types (not in shared headers - Q5 flagged, accepted)

// hkArrayBase<T>: m_data (ptr, 0), m_size (int32, 8), m_capacityAndFlags (int32, 0xC)
template<typename T>
struct hkArrayBase
{
    T*            m_data;
    int32_t       m_size;
    int32_t       m_capacityAndFlags;
};


template<typename T, typename Alloc>
struct hkArray : hkArrayBase<T>
{
};

// hkResult enum for _reserve
struct hkResult
{
    int32_t m_enum;
};

// hkRefPtr<T> - just a raw pointer (offset 0: m_pntr)
template<typename T>
struct hkRefPtr
{
    T* m_pntr;
};

// hkpConstraintData - base of constraint data hierarchy
// vtable at offset 0, getType at vtable slot 4 (offset 0x20)
// Slots: 0=__first_virtual_table_function__, 1=~hkBaseObject, 2=getClassType, 3=~hkReferencedObject, 4=getType
struct hkpConstraintData
{
    void* __vftable;
    int16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    // ... derived fields extend beyond here ...
    virtual void __first_virtual_table_function__() {}
    virtual ~hkpConstraintData() {}
    virtual void* getClassType() const { return nullptr; }
    virtual void __destructor_3__() {}
    virtual int getType() const = 0;
};

// hknpConstraint (PDB layout, size 56)
struct hknpConstraint
{
    char        pad0[8];       // m_bodyIdA + m_bodyIdB
    hkRefPtr<hkpConstraintData> m_data;  // offset 8
    // ... rest not needed for this function ...
};

// hknpArrayAction (base of hknpEaseConstraintsAction)
struct hknpArrayAction
{
    char pad0[40];  // base class fields up to offset 40
};

// hknpEaseConstraintsAction (PDB layout, size 80)
struct hknpEaseConstraintsAction : hknpArrayAction
{
    float  m_duration;         // offset 40
    float  m_timePassed;       // offset 44
    char   pad48[32];          // m_constraintIds + m_originalLimits

    static void _saveLimits(hkArray<float, hkContainerHeapAllocator>& dst, hknpConstraint const& constraint);
};

// hkArrayUtil::_reserve
extern "C" void hkArrayUtil_reserve(
    hkResult* result,
    const void* allocator,
    hkArray<float, hkContainerHeapAllocator>* array,
    int newSize,
    int elementSize);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// src: PC_PDB_2019 0x141884950
void hknpEaseConstraintsAction::_saveLimits(
    hkArray<float, hkContainerHeapAllocator>& dst,
    hknpConstraint const& constraint)
{
    hkpConstraintData* m_pntr = constraint.m_data.m_pntr;
    int type = m_pntr->getType();

    if (type != 2)
    {
        if (type == 7)
        {
            __int64 m_size = dst.m_size;
            int needed = (int)m_size + 5;
            int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
            if (capacity < needed)
            {
                int doubled = capacity * 2;
                if (needed < doubled)
                    needed = doubled;
                hkResult result;
                hkArrayUtil_reserve(
                    &result,
                    hkContainerHeapAllocator_s_alloc,
                    &dst,
                    needed,
                    4);
            }
            dst.m_size += 5;
            float* m_data = dst.m_data;
            m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x15C);
            m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0x17C);
            m_data[m_size + 2] = *(float*)((uint8_t*)m_pntr + 0x178);
            m_data[m_size + 3] = *(float*)((uint8_t*)m_pntr + 0x13C);
            m_data[m_size + 4] = *(float*)((uint8_t*)m_pntr + 0x138);
        }
    }
    else
    {
        __int64 m_size = dst.m_size;
        int needed = (int)m_size + 2;
        int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
        if (capacity < needed)
        {
            int doubled = capacity * 2;
            if (needed < doubled)
                needed = doubled;
            hkResult result;
            hkArrayUtil_reserve(
                &result,
                hkContainerHeapAllocator_s_alloc,
                &dst,
                needed,
                4);
        }
        dst.m_size += 2;
        float* m_data = dst.m_data;
        m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x100);
        m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0xFC);
    }
}
}   // namespace ns_hknpEaseConstraintsAction_saveLimits

// @f4 0x141884cc0  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:102
namespace ns_hknpEaseConstraintsAction_partiallyRestoreConstraint {
struct Object
{
    uint8_t pad0[0xfc];
    float mfc;
    float m100;
    uint8_t pad104[0x34];
    float m138;
    float m13c;
    uint8_t pad140[0x1c];
    float m15c;
    uint8_t pad160[0x18];
    float m178;
    float m17c;
};

struct hknpConstraint
{
    void* m0;
    Object* m_data;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct AssertBuf
{
    uint8_t m0[0x20];
    uint8_t m20[0x200];
};

int hkError_messageError(int, const char*, const char*, int);
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_operator_shl_char_2(void*, const char*);

int hknpEaseConstraintsAction_partiallyRestoreConstraint(const hknpConstraint& apArg1, float* originalLimitsPtr, float restorationWeight)
{
    Object* constraint = apArg1.m_data;
    Object3* vtable = (Object3*)*(void**)constraint;
    int type = ((int (*)(Object*))*(void**)((uint8_t*)vtable + 0x20))(constraint);
    if (type != 2)
    {
        if (type != 7)
        {
            AssertBuf ostr;
            hkErrStream_ctor(&ostr.m0, &ostr.m20, 0x200);
            hkOstream_operator_shl_char_2(&ostr.m0, "hknpEaseConstraintsAction does not handle this type of constraint.");
            int result = hkError_messageError(0x2e7f44e3, (const char*)&ostr.m20, "Extensions\\Actions\\EaseConstraints\\hknpEaseConstraintsAction.cpp", 0x83);
            if (result == 0)
            {
            }
            else
            {
                __debugbreak();
            }
            hkErrStream_dtor(&ostr.m0);
            return 0;
        }
        float value = constraint->m15c;
        float target = originalLimitsPtr[0];
        constraint->m15c = (target - value) * restorationWeight + value;
        value = constraint->m17c;
        target = originalLimitsPtr[1];
        constraint->m17c = (target - value) * restorationWeight + value;
        value = constraint->m178;
        target = originalLimitsPtr[2];
        constraint->m178 = (target - value) * restorationWeight + value;
        value = constraint->m13c;
        target = originalLimitsPtr[3];
        constraint->m13c = (target - value) * restorationWeight + value;
        value = constraint->m138;
        target = originalLimitsPtr[4];
        constraint->m138 = (target - value) * restorationWeight + value;
        return 5;
    }
    float value = constraint->m100;
    float target = originalLimitsPtr[0];
    constraint->m100 = (target - value) * restorationWeight + value;
    value = constraint->mfc;
    target = originalLimitsPtr[1];
    constraint->mfc = (target - value) * restorationWeight + value;
    return 2;
}
}   // namespace ns_hknpEaseConstraintsAction_partiallyRestoreConstraint

// @f4 0x141884eb0
namespace ns_hknpArrayAction_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

class hknpBodyId;
struct hknpArrayAction {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_userData;
    hknpBodyId* data;
    uint32_t m_bodyIds_m_size;
    int32_t m_bodyIds_m_capacityAndFlags;
};

void hknpArrayAction_dtor(hknpArrayAction* buffer)
{
    int32_t count = buffer->m_bodyIds_m_capacityAndFlags;
    buffer->m_bodyIds_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->m_bodyIds_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpArrayAction_dtor

// @f4 0x141884f10
namespace ns_hknpEaseConstraintsAction_dtor {
struct hknpEaseConstraintsAction;
struct hkMemoryAllocator;

struct hknpEaseConstraintsAction
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    hknpBodyId* m_bodyIds_m_data; // +0x18
    int m_bodyIds_m_size; // +0x20
    int m_bodyIds_m_capacityAndFlags; // +0x24
    uint8_t pad28[0x8];
    void* m_constraintIds_m_data; // +0x30
    int m_constraintIds_m_size; // +0x38
    int m_constraintIds_m_capacityAndFlags; // +0x3c
    void* m_originalLimits_m_data; // +0x40
    int m_originalLimits_m_size; // +0x48
    int m_originalLimits_m_capacityAndFlags; // +0x4c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpEaseConstraintsAction_dtor(hknpEaseConstraintsAction* apArg1)
{
    int value = apArg1->m_originalLimits_m_capacityAndFlags;
    apArg1->m_originalLimits_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_originalLimits_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_originalLimits_m_data = 0;
    apArg1->m_originalLimits_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_constraintIds_m_capacityAndFlags)[0];
    apArg1->m_constraintIds_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_constraintIds_m_data, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m_constraintIds_m_data = 0;
    (&apArg1->m_constraintIds_m_capacityAndFlags)[0] = 0x80000000;
    int value3 = apArg1->m_bodyIds_m_capacityAndFlags;
    apArg1->m_bodyIds_m_size = 0;
    if (value3 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_bodyIds_m_data, (value3 & 0x3fffffff) * 4);
    }
    apArg1->m_bodyIds_m_data = 0;
    (&apArg1->m_bodyIds_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpEaseConstraintsAction_dtor

// @f4 0x141884fe0  Havok/physics/physics/extensions/actions/hknpAction.h:169
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpArrayAction_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141885030  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.h:40
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpEaseConstraintsAction_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141885120
namespace ns_hknpEaseConstraintsAction_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEaseConstraintsAction_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpEaseConstraintsAction_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpEaseConstraintsAction_scalar_deleting_dtor

// @f4 0x141885180  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_float_expandBy {


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141885180
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template float* hkArrayBase<float>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_float_expandBy

// @f4 0x1418851f0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_float_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_float_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_float_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_float_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_expandBy

// @f4 0x141885260  Havok/physics/physics/extensions/actions/hknpAction.h:186
namespace ns_hknpArrayAction_getBodies {
// Havok physics action types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141885260


template <typename T>
class hkArray
{
public:
    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacityAndFlags; // 0x0c
};


class hknpArrayAction : public hknpAction
{
public:
    virtual void getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const;

private:
    hkArray<hknpBodyId> m_bodyIds; // 0x18
};

void hknpArrayAction::getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = m_bodyIds.m_data;
    numBodiesOut = m_bodyIds.m_size;
}
}   // namespace ns_hknpArrayAction_getBodies

// @f4 0x141885270  Havok/physics/physics/extensions/actions/hknpAction.h:192
namespace ns_hknpArrayAction_removeBody {

struct BodyIdArray_hy73
{
	hknpBodyId* m_data;
	int m_size;

	int indexOf(hknpBodyId id) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i].m_value == id.m_value)
				return i;
		}
		return -1;
	}
};

struct hknpArrayAction
{
	void* unk00;
	void* unk08;
	void* m_userData;
	BodyIdArray_hy73 m_bodyIds;

	void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141885270
void hknpArrayAction::removeBody(hknpBodyId bodyId)
{
	for (;;)
	{
		int i = m_bodyIds.indexOf(bodyId);
		if (i == -1)
			return;
		m_bodyIds.m_data[i].m_value = 0x7fffffff;
	}
}
}   // namespace ns_hknpArrayAction_removeBody
