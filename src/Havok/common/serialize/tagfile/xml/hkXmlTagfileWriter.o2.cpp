// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkDataObject_Handle.h"

// @f4 0x1417f3020  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_insert {
class Allocator;

struct Handle
{
    void* p0;
    void* p1;
};

struct Result
{
    int m_enum;
    Result() {}
    Result(int e) : m_enum(e) {}
};

template <typename T> struct MapOperations {};

template <typename K, typename V, typename Ops>
class MapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(Allocator& alloc, K key, V val);

protected:
    Result resizeTable(Allocator& alloc, int numElems);


public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

void* hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(void* self, void* out, Allocator& alloc, int numElems);

static inline bool IsEmpty(const Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const Handle& a, const Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de4e0
template <>
unsigned int MapBase<Handle, int, MapOperations<Handle> >::insert(Allocator& alloc, Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
    {
        char result[4];
        hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(this, result, alloc, m_hashMod * 2 + 2);
    }
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_insert

// @f4 0x1417f31d0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:148
namespace ns_Indenter_pop {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    class Indenter
    {
    public:
        void pop();

    private:
        char* m_data;
        int m_size;
        int m_capacityAndFlags;
        int m_indent;
    };

    // src: PC_PDB_2019 0x1417f31d0
    void Indenter::pop()
    {
        __int64 offset = (__int64)m_size - (__int64)m_indent;
        m_data[offset] = 0;
        int newSize = m_size - m_indent;
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < newSize)
        {
            int doubled = capacity + capacity;
            hkResult result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, newSize < doubled ? doubled : newSize, 1);
            m_size = newSize;
        }
        else
        {
            m_size = newSize;
        }
    }
}
}   // namespace ns_Indenter_pop

// @f4 0x1417f3250  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:142
namespace ns_Indenter_push {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <class T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int c = getCapacity() * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < c ? c : n, sizeof(T));
        }
    }
    void setSize(int n, const T& fill)
    {
        reserve(n);
        T* p = m_data + m_size;
        int count = n - m_size;
        for (int i = 0; i < count; ++i)
            p[i] = fill;
        m_size = n;
    }
    void reserveMore() { hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T)); }
    void pushBackUnchecked(const T& e) { hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e); m_size++; }
    void pushBack(const T& e) { if (m_size == getCapacity()) reserveMore(); pushBackUnchecked(e); }
    void popBack() { m_size--; }
};

namespace {
struct Indenter
{
    hkArray<char> m_string;
    int m_level;
    char m_char;
    void push();
};

// src: PC_PDB_2019 0x1417f3250
void Indenter::push()
{
    int n = m_string.m_size + m_level;
    m_string.reserve(n);
    int count = n - m_string.m_size;
    char* p = m_string.m_data + m_string.m_size;
    for (int i = 0; i < count; ++i)
        p[i] = m_char;
    m_string.m_size = n;
    m_string.pushBack(0);
    m_string.popBack();
}
}
}   // namespace ns_Indenter_push

// @f4 0x1417f3300  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkXmlTagfileWriter {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417f3300
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerHeapAllocator>::pushBack(char const& e);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkXmlTagfileWriter

// @f4 0x1417f3350  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_pushBack {
// addr: 0x1417f3350
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct PtrArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArray_hkDataClass_hkContainerHeapAllocator_pushBack(PtrArray* array, const uint64_t* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *e;
    ++array->size;
}
}   // namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_pushBack

// @f4 0x1417f33b0  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_remove_hkXmlTagfileWriter {
struct hkResult
{
    hkResult(int e) throw() : m_enum(e) {}
    int m_enum;
};

struct HandleMap
{
    unsigned long long hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(hkDataObject_Handle key);
    void hkMapBase_hkDataObject_Handle_int_HandleOps_remove_Dummy(unsigned long long it);
    hkResult hkMapBase_hkDataObject_Handle_int_HandleOps_remove_hkXmlTagfileWriter(hkDataObject_Handle key);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

hkResult HandleMap::hkMapBase_hkDataObject_Handle_int_HandleOps_remove_hkXmlTagfileWriter(hkDataObject_Handle key)
{
    unsigned long long it = hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(key);
    if ((int)it <= m_hashMod)
    {
        hkMapBase_hkDataObject_Handle_int_HandleOps_remove_Dummy(it);
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_remove_hkXmlTagfileWriter

// @f4 0x1417f3540  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_reserve {
namespace { struct HandleOps {}; }
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void reserve(hkMemoryAllocator& alloc, int numElements);   // reserve (unnamed instantiation)
protected:
    hkResult hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(hkMemoryAllocator& alloc, int capacity);  // resizeTable
};
typedef hkMapBase<hkDataObject_Handle, int, HandleOps> HandleMap;

// unnamed: hkMapBase<hkDataObject_Handle, int, (anonymous namespace)::HandleOps>::reserve
template <>
void HandleMap::reserve(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(alloc, cap);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_reserve

// @f4 0x1417f3bb0  Havok/common/base/container/array/hkarray.h:348
struct hkDataClass_MemberInfo {
 void* m_name; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():m_name(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f3bb0
void hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_setSize(hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator>* self,int size){self->setSize(size);}

// @f4 0x1417f3c80  Havok/common/base/container/pointermap/hkMap.h:243
namespace ns_hkMap_tryInsert_int_HandleOps {

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class hkResult
{
public:
    int m_enum;          // 0x00
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int hkMapBase_hkDataObject_Handle_int_HandleOps_tryInsert(MapGlobal& global, hkDataObject_Handle key, int value, hkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int hkMap_tryInsert_hkDataObject_Handle_int(hkDataObject_Handle key, int value, hkResult& result);
};

// src: PC_PDB_2019 0x1417f3c80
unsigned int Map::hkMap_tryInsert_hkDataObject_Handle_int(hkDataObject_Handle key, int val, hkResult& res)
{
    return hkMapBase_hkDataObject_Handle_int_HandleOps_tryInsert(hkContainerHeapAllocator_s_alloc, key, val, res);
}
}   // namespace ns_hkMap_tryInsert_int_HandleOps

// @f4 0x1417f3cb0  Havok/common/base/container/pointermap/hkMap.cxx:124
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_tryInsert {
struct Table
{
    uint64_t unk00;
    int32_t count;
    int32_t capacity;
};


struct GrowContext
{
    uint64_t unk00;
};

struct GrowResult
{
    uint32_t status;
};

extern GrowResult* hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(Table* table, GrowContext* context, void* allocator, int32_t newCapacity);
extern int32_t hkMapBase_hkDataObject_Handle_int_HandleOps_insert(Table* table, void* allocator, hkDataObject_Handle key, int32_t arg);

int32_t hkMapBase_hkDataObject_Handle_int_HandleOps_tryInsert(Table* table, void* alloc, const hkDataObject_Handle* key, int32_t val, uint32_t* res)
{
    if ((table->count & 0x7fffffff) * 2 > table->capacity)
    {
        GrowContext context;
        GrowResult* result = hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(table, &context, alloc, table->capacity * 2 + 2);
        uint32_t status = result->status;
        *res = status;
        if (status != 0)
            return 0;
    }
    else
    {
        *res = 0;
    }
    return hkMapBase_hkDataObject_Handle_int_HandleOps_insert(table, alloc, *key, val);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_tryInsert

// @f4 0x1417f3d60  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:588
struct Node
{
    uint32_t tag;
};

struct Container;

struct Wrapper
{
    Container* container;
};

struct Context
{
    void* unk00;
};

struct ItemRef
{
    Container* container;
    uint32_t index;
};

struct Container
{
    virtual void unk00() = 0;
    virtual Node* unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void* unk68(uint32_t index) = 0;
};

int calcWrapMod(Node* node);
const char* nameFromType(Node* node);
void hkOstream_printf(void* buffer, const char* format, ...);
void Context_writeValue_hkDataArray_Value(Context* context, ItemRef* item, void* buffer);

extern const char str_s_8[];
extern const char str_empty_11[];

void Context_writeArray(Context* context, Wrapper* wrapper, void* buffer)
{
    Node* node = wrapper->container->unk08();
    int interval = calcWrapMod(node);
    int countdown = 1;
    int count = wrapper->container->unk28();
    const char* name = nameFromType(node);
    if (node->tag - 2 <= 2)
        name = 0;

    for (int index = 0; index < count; ++index)
    {
        if (--countdown == 0)
        {
            hkOstream_printf(buffer, str_s_8, context->unk00);
            countdown = interval;
        }
        if (name)
        {
            if (node->tag == 5 && !wrapper->container->unk68(index))
            {
                hkOstream_printf(buffer, "<null/>");
            }
            else
            {
                hkOstream_printf(buffer, "<%s>", name);
                ItemRef item = { wrapper->container, static_cast<uint32_t>(index) };
                Context_writeValue_hkDataArray_Value(context, &item, buffer);
                hkOstream_printf(buffer, "</%s>", name);
            }
        }
        else
        {
            ItemRef item = { wrapper->container, static_cast<uint32_t>(index) };
            Context_writeValue_hkDataArray_Value(context, &item, buffer);
            hkOstream_printf(buffer, str_empty_11);
        }
    }
}
