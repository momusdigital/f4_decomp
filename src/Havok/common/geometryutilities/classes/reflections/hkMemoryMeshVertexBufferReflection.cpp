// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0a30  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection.cpp:77
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryMeshVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMemoryMeshVertexBuffer(void* apThis)
{
	if (apThis)
		hkMemoryMeshVertexBuffer_ctor(apThis);
}

// @f4 0x141df0a50  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection.cpp:83
namespace ns_cleanupLoadedObjecthkMemoryMeshVertexBuffer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkMemoryMeshVertexBuffer;

struct hkMemoryMeshVertexBuffer
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshVertexBuffer(hkMemoryMeshVertexBuffer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshVertexBuffer

// @f4 0x141df0a60  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection.cpp:87
namespace ns_getVtablehkMemoryMeshVertexBuffer {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1b8];
};

void hkMemoryMeshVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMemoryMeshVertexBuffer()
{
    Result u;
    hkMemoryMeshVertexBuffer_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehkMemoryMeshVertexBuffer

// @f4 0x142b062f0  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection.cpp:67
extern unsigned char hkMemoryMeshVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMemoryMeshVertexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshVertexBufferClass()
{
    hkClass_ctor(hkMemoryMeshVertexBufferClass, "hkMemoryMeshVertexBuffer", hkMeshVertexBufferClass, 440, 0, 0, 0, 0, hkMemoryMeshVertexBuffer_Members, 8, 0, 0, 0, 1);
}

// @f4 0x142b06360  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshVertexBufferReflection.cpp:109
extern const char* hkMemoryMeshVertexBufferTypeInfo;
extern const char* hkMemoryMeshVertexBufferTypeInfo_m_scopedName;
extern void* hkMemoryMeshVertexBufferTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryMeshVertexBufferTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryMeshVertexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshVertexBufferTypeInfo_m_size;
void* getVtablehkMemoryMeshVertexBuffer();
void finishLoadedObjecthkMemoryMeshVertexBuffer(void* apObject);
void cleanupLoadedObjecthkMemoryMeshVertexBuffer(void* apObject);

void init_hkMemoryMeshVertexBufferTypeInfo()
{
	void* pType = getVtablehkMemoryMeshVertexBuffer();
	hkMemoryMeshVertexBufferTypeInfo = "hkMemoryMeshVertexBuffer";
	hkMemoryMeshVertexBufferTypeInfo_m_scopedName = "!hkMemoryMeshVertexBuffer";
	hkMemoryMeshVertexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshVertexBuffer;
	hkMemoryMeshVertexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshVertexBuffer;
	hkMemoryMeshVertexBufferTypeInfo_m_vtable = pType;
	hkMemoryMeshVertexBufferTypeInfo_m_size = 0x1b8;
}
