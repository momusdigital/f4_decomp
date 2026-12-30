// Functions of gamebryo/corelibs/nimain/NiTriBasedGeomData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "shared/DispatchObject.h"
#include "fields/NiTriBasedGeomData.h"

// @f4 0x141bdafe0  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:62
namespace ns_NiTriBasedGeomData_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 2-byte field at +0x70.  src: reasoned name
struct NiTriBasedGeomData {
    char unknown000[0x70];
    uint16_t m_usTriangles;

    void NiTriBasedGeomData_LoadBinary(NiStream& file);
};

void NiGeometryData_LoadBinary(NiTriBasedGeomData* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiTriBasedGeomData::NiTriBasedGeomData_LoadBinary(NiStream& kStream)
{
    NiGeometryData_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_usTriangles, 2);
}
}   // namespace ns_NiTriBasedGeomData_LoadBinary

// @f4 0x141bdb030  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:69
void NiGeometryData_LinkObject();

void NiTriBasedGeomData_LinkObject(void)
{
    NiGeometryData_LinkObject();
    return;
}

// @f4 0x141bdb040  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:74
void NiGeometryData_RegisterStreamables();

void NiTriBasedGeomData_RegisterStreamables(void)
{
    NiGeometryData_RegisterStreamables();
    return;
}

// @f4 0x141bdb050  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:79
namespace ns_NiTriBasedGeomData_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 2-byte field at +0x70.  src: reasoned name
struct NiTriBasedGeomData {
    char unknown000[0x70];
    uint16_t m_usTriangles;

    void NiTriBasedGeomData_SaveBinary(NiStream& file);
};

void NiGeometryData_SaveBinary(NiTriBasedGeomData* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiTriBasedGeomData::NiTriBasedGeomData_SaveBinary(NiStream& kStream)
{
    NiGeometryData_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_usTriangles, 2);
}
}   // namespace ns_NiTriBasedGeomData_SaveBinary

// @f4 0x141bdb0a0  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:86
extern uint64_t NiGeometryData_IsEqual(void);

uint8_t NiTriBasedGeomData_IsEqual(int64_t self,int64_t pkObject)
{
  uint64_t equal;

  equal = NiGeometryData_IsEqual();
  if ((char)equal == '\0') {
    return (uint8_t)(equal);
  }
  return (*(short *)&((fields::NiTriBasedGeomData *)self)->m_usTriangles == *(short *)(pkObject + 0x70));
}

// @f4 0x141bdb0e0  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:40
extern const char NiTriBasedGeomData_vftable[];
void NiGeometryData_dtor(DispatchObject* self);

void NiTriBasedGeomData_dtor(DispatchObject* self)
{
    self->dispatch = NiTriBasedGeomData_vftable;
    NiGeometryData_dtor(self);
}

// @f4 0x141bdb100  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:46
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetTriangleIndices(NiTriBasedGeomData*)
{
}

// @f4 0x141bdb110  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:54
class NiTriBasedGeomData;

void NiTriBasedGeomData_GetStripData(NiTriBasedGeomData*)
{
}

// @f4 0x141bdb120  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:30
namespace ns_NiTriBasedGeomData_ctor_ushort {
struct NiTriBasedGeomData;

struct NiTriBasedGeomData
{
	void** pVtable;
	char pad08[0x68];
	unsigned short m_usTriangles;
};

extern void* NiTriBasedGeomData_vftable[];
void NiGeometryData_ctor_ushort(NiTriBasedGeomData*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned short, unsigned int);

NiTriBasedGeomData* NiTriBasedGeomData_ctor_ushort(NiTriBasedGeomData* apThis, unsigned __int64 usVertices, unsigned __int64 pkVertex, unsigned __int64 pkNormal, unsigned __int64 pkColor, unsigned __int64 pkTexture, unsigned short usNumTextureSets, unsigned int eNBTMethod, unsigned short usTriangles)
{
	NiGeometryData_ctor_ushort(apThis, usVertices, pkVertex, pkNormal, pkColor, pkTexture, (unsigned short)((unsigned short)usNumTextureSets), (unsigned int)eNBTMethod);
	apThis->pVtable = NiTriBasedGeomData_vftable;
	apThis->m_usTriangles = (unsigned short)((unsigned short)usTriangles);
	return apThis;
}
}   // namespace ns_NiTriBasedGeomData_ctor_ushort

// @f4 0x141bdb180  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:35
namespace ns_NiTriBasedGeomData_ctor {
struct NiTriBasedGeomData
{
	void** pVtable;
	char pad08[0x68];
	unsigned short m_usTriangles;
};
extern void* NiTriBasedGeomData_vftable[];
void NiGeometryData_ctor(NiTriBasedGeomData* apThis);

NiTriBasedGeomData* NiTriBasedGeomData_ctor(NiTriBasedGeomData* apThis)
{
	NiGeometryData_ctor(apThis);
	apThis->pVtable = NiTriBasedGeomData_vftable;
	apThis->m_usTriangles = 0;
	return apThis;
}
}   // namespace ns_NiTriBasedGeomData_ctor

// @f4 0x141bdb1b0
namespace ns_NiTriBasedGeomData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiGeometryData_dtor(void* object);

// src: RTTI (NiTriBasedGeomData, vtable slot 0 is its scalar deleting destructor)
class NiTriBasedGeomData
{
public:
	virtual ~NiTriBasedGeomData() { NiGeometryData_dtor(this); }

	void* NiTriBasedGeomData_scalar_deleting_dtor(unsigned int flags);
};

void* NiTriBasedGeomData::NiTriBasedGeomData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiTriBasedGeomData::~NiTriBasedGeomData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiTriBasedGeomData_scalar_deleting_dtor

// @f4 0x141bdb210  gamebryo/corelibs/nimain/NiTriBasedGeomData.h:29
namespace ns_NiTriBasedGeomData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriBasedGeomData_ms_RTTI;

class NiTriBasedGeomData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeomData::GetRTTI() const
{
    return &NiTriBasedGeomData_ms_RTTI;
}
}   // namespace ns_NiTriBasedGeomData_GetRTTI

// @f4 0x142af0440  gamebryo/corelibs/nimain/NiTriBasedGeomData.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeomData_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeomData type by name.  src: STRING "NiTriBasedGeomData"
void init_NiTriBasedGeomData_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeomData_ms_RTTI, "NiTriBasedGeomData", &NiGeometryData_ms_RTTI);
}
