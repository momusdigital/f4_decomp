// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "types/hkbBehaviorGraphStringData.h"
#include "types/hkbEventInfo.h"

// @f4 0x1419af870  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData.cpp:26
class hkbBehaviorGraphData {
public:
    void setStringData(hkbBehaviorGraphStringData* stringData);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_attributeDefaults_m_data;
    uint64_t unk18;
    uint64_t m_variableInfos_m_data;
    uint64_t unk28;
    uint64_t m_characterPropertyInfos_m_data;
    uint64_t unk38;
    uint64_t m_eventInfos_m_data;
    uint64_t unk48;
    uint64_t m_variableBounds_m_data;
    uint64_t unk58;
    uint64_t m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 68
};

// src: PC_PDB_2019 0x1419af870
void hkbBehaviorGraphData::setStringData(hkbBehaviorGraphStringData* stringData) {
    m_stringData = stringData;
}

// @f4 0x1419afa20  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData.cpp:49
namespace ns_hkbBehaviorGraphData_removeLastVariable {
struct hkbRoleAttribute
{
    hkInt16 m_role;
    hkInt16 m_flags;
};

class hkbVariableInfo
{
public:
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

class hkbVariableValue
{
public:
    int getInt() const { return m_value; }

private:
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void removeLastWord()
    {
        m_wordVariableValues.removeAt(m_wordVariableValues.getSize() - 1);
    }

    __forceinline void removeLastObject()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_variantVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

    __forceinline void removeLastQuad()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_quadVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

private:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};



class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    void removeLastVariable();

private:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkRefPtr<hkbVariableValueSet> m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

// src: symbol map 0x1419afa20
void hkbBehaviorGraphData::removeLastVariable()
{
    const int variableIndex = m_stringData->m_variableNames.getSize() - 1;
    m_stringData->m_variableNames.removeAt(variableIndex);

    const hkInt8 type = m_variableInfos[variableIndex].m_type.val();
    if (type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastWord();
    } else if (type == hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastObject();
    } else {
        m_variableInitialValues->removeLastQuad();
    }

    m_variableInfos.removeAt(variableIndex);
}
}   // namespace ns_hkbBehaviorGraphData_removeLastVariable

// @f4 0x1419afe50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419afe50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_dtor

// @f4 0x1419afeb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkbEventInfo_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_dtor

// @f4 0x1419aff30  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBehaviorGraphStringData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphStringData_dtor

// @f4 0x1419aff90  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData.h:30
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorGraphData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419affe0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbBehaviorGraphStringData_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1419affe0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphStringData_operator_assign

// @f4 0x1419b0080
namespace ns_hkbBehaviorGraphData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraphData_dtor(void* self);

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
    hkbBehaviorGraphData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraphData_scalar_deleting_dtor

// @f4 0x1419b00e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbVariableBounds_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbVariableBounds_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbVariableBounds_clearAndDeallocate

// @f4 0x1419b0140  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbEventInfo_clearAndDeallocate {


template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419b0140
template <>
void hkArrayBase<hkbEventInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkbEventInfo));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbEventInfo_clearAndDeallocate

// @f4 0x1419b01b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419b01b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419b0210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_clearAndDeallocate {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hkbEventInfo_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419b03d0  Havok/behavior/behavior/variables/hkbVariableValueSet.inl:139
namespace ns_hkbVariableValueSet_removeLastObject {
// Removing the last object variable of a behavior variable value set: its word value gives the variant entry, which
// is released and removed (the last entry moves into its place), then the word value itself is removed.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};


class hkbVariableValueSet : public hkReferencedObject
{
public:
    void removeLastObject();

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1419b03d0
void hkbVariableValueSet::removeLastObject()
{
    const int lastIndex = m_wordVariableValues.getSize() - 1;
    const int variantIndex = m_wordVariableValues[lastIndex].m_value;
    m_variantVariableValues.removeAt(variantIndex);
    m_wordVariableValues.removeAt(lastIndex);
}
}   // namespace ns_hkbVariableValueSet_removeLastObject
