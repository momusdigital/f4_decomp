// Functions of Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141aa9190  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:75
namespace ns_finishLoadedObjecthkMonitorStreamColorTableColorPair {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamColorTableColorPair(void* p)
{
    if (p != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamColorTableColorPair

// @f4 0x141aa91b0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:81
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamColorTableColorPair(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x141aa91c0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:130
namespace ns_finishLoadedObjecthkMonitorStreamColorTable {
extern uint8_t hkMonitorStreamColorTable_vftable;

void finishLoadedObjecthkMonitorStreamColorTable(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkMonitorStreamColorTable_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamColorTable

// @f4 0x141aa91e0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:136
namespace ns_cleanupLoadedObjecthkMonitorStreamColorTable {
struct hkMonitorStreamColorTable;

struct hkMonitorStreamColorTable
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMonitorStreamColorTable(hkMonitorStreamColorTable* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamColorTable

// @f4 0x141aa91f0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:140
extern unsigned char hkMonitorStreamColorTable_vftable[];

void* getVtablehkMonitorStreamColorTable()
{
    return hkMonitorStreamColorTable_vftable;
}

// @f4 0x141aa9200  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:219
namespace ns_finishLoadedObjecthkMonitorStreamFrameInfo {
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* obj);

void finishLoadedObjecthkMonitorStreamFrameInfo(void* p) {
    if (p) {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p);
    }
}
}   // namespace ns_finishLoadedObjecthkMonitorStreamFrameInfo

// @f4 0x141aa9220  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:225
void hkStringPtr_dtor();

void cleanupLoadedObjecthkMonitorStreamFrameInfo(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x141aa9230  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:271
void hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamStringMapStringMap(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_StringMap_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141aa9250  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:277
namespace ns_cleanupLoadedObjecthkMonitorStreamStringMapStringMap {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkMonitorStreamStringMapStringMap(Object* p)
{
    hkStringPtr_dtor(&p->m8);
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamStringMapStringMap

// @f4 0x141aa9260  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:324
void hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkMonitorStreamStringMap(void* object)
{
    if (object != 0)
        hkMonitorStreamStringMap_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141aa9280  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:330
namespace ns_cleanupLoadedObjecthkMonitorStreamStringMap {
void hkMonitorStreamStringMap_dtor();

void cleanupLoadedObjecthkMonitorStreamStringMap(void)
{
    hkMonitorStreamStringMap_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkMonitorStreamStringMap

// @f4 0x141aa9290  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMonitorStreamColorTable_ColorPair {

namespace hkMonitorStreamColorTable
{
	class ColorPair
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~ColorPair();
}

template void hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamColorTable_ColorPair

// @f4 0x141aa9300  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:155
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamColorTable_ColorPair_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x141aa9330  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:122
namespace ns_hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkMonitorStreamFrameInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x141aa94c0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:144
namespace ns_hkMonitorStreamColorTable_ColorPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamColorTable_ColorPair_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_operator_delete

// @f4 0x141aa9500  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:133
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMonitorStreamColorTable_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141aa9550  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:25
namespace ns_hkMonitorStreamStringMap_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamStringMap_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMonitorStreamStringMap_operator_delete

// @f4 0x141aa9590
namespace ns_hkMonitorStreamColorTable_ColorPair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_scalar_deleting_dtor

// @f4 0x141aa95e0
namespace ns_hkMonitorStreamColorTable_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamColorTable_dtor(void* self);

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
    hkMonitorStreamColorTable_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamColorTable_scalar_deleting_dtor

// @f4 0x141aa9640
namespace ns_hkMonitorStreamStringMap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMonitorStreamStringMap_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkMonitorStreamStringMap_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkMonitorStreamStringMap_scalar_deleting_dtor

// @f4 0x141aa9690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clearAndDeallocate {

namespace hkMonitorStreamColorTable
{
	struct ColorPair
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void hknpShapeScalingUtil_ShapePair_dtor(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamColorTable::ColorPair>;
}   // namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clearAndDeallocate

// @f4 0x141aa9720  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141aa9720
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMonitorStreamColorTable
{
    struct ColorPair
    {
        hkStringPtr m_colorName;
        uint32_t    m_color;
    };
}

template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear();
}   // namespace ns_hkArrayBase_hkMonitorStreamColorTable_ColorPair_clear

// @f4 0x142aea1d0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:120
namespace ns_init_hkMonitorStreamColorTableClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkMonitorStreamColorTableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkMonitorStreamColorTableClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkMonitorStreamColorTableClass()
{
    hkClass_ctor(hkMonitorStreamColorTableClass, "hkMonitorStreamColorTable", hkReferencedObjectClass_2, 40,
                  0, 0, 0, 0, hkMonitorStreamColorTableClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamColorTableClass

// @f4 0x142aea240  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:65
extern unsigned char hkMonitorStreamColorTable_ColorPairClass_Members[];
extern unsigned char hkMonitorStreamColorTableColorPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamColorTableColorPairClass()
{
    hkClass_ctor(hkMonitorStreamColorTableColorPairClass, "hkMonitorStreamColorTableColorPair", 0, 16, 0, 0, 0, 0, hkMonitorStreamColorTable_ColorPairClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142aea2a0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:162
namespace ns_init_hkMonitorStreamColorTableTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkMonitorStreamColorTableTypeInfo;

void finishLoadedObjecthkMonitorStreamColorTable(void* object, int finishing);
void cleanupLoadedObjecthkMonitorStreamColorTable(void* object);
const void* getVtablehkMonitorStreamColorTable();

// Start-up construction of the type description of hkMonitorStreamColorTable.
// src: STRING "hkMonitorStreamColorTable"
void init_hkMonitorStreamColorTableTypeInfo()
{
    const void* vtable = getVtablehkMonitorStreamColorTable();
    hkMonitorStreamColorTableTypeInfo.m_typeName = "hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_scopedName = "!hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_vtable = vtable;
    hkMonitorStreamColorTableTypeInfo.m_size = 0x28;
}
}   // namespace ns_init_hkMonitorStreamColorTableTypeInfo

// @f4 0x142aea300  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:209
namespace ns_init_hkMonitorStreamFrameInfoClass {
extern unsigned char hkMonitorStreamFrameInfoEnums[];
extern unsigned char hkMonitorStreamFrameInfoClass_Members[];
extern unsigned char hkMonitorStreamFrameInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamFrameInfoClass()
{
    hkClass_ctor(hkMonitorStreamFrameInfoClass, "hkMonitorStreamFrameInfo", 0, 40, 0, 0, hkMonitorStreamFrameInfoEnums, 1, hkMonitorStreamFrameInfoClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamFrameInfoClass

// @f4 0x142aea370  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:188
extern uint64_t hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern uint64_t hkMonitorStreamFrameInfoClass_Members_3_m_enum;

void init_hkMonitorStreamFrameInfoClass_Members()
{
    hkMonitorStreamFrameInfoClass_Members_3_m_enum = hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
}

// @f4 0x142aea380  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:314
namespace ns_init_hkMonitorStreamStringMapClass {
extern unsigned char hkMonitorStreamStringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapClass, "hkMonitorStreamStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMapClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamStringMapClass

// @f4 0x142aea3e0  Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp:261
extern unsigned char hkMonitorStreamStringMap_StringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapStringMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapStringMapClass, "hkMonitorStreamStringMapStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMap_StringMapClass_Members, 2, 0, 0, 0, 0);
}
