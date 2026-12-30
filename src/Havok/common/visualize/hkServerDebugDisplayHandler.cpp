// Functions of Havok/common/visualize/hkServerDebugDisplayHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hkServerDebugDisplayHandler.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkDisplayGeometryBuilder.h"
#include "types/hkProcessHandler.h"
#include "types/hkCriticalSection.h"

// @f4 0x141a92410  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:80
namespace ns_hkServerDebugDisplayHandler_addGeometry {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
public:
	void writeTransform(const hkTransformf& t);
};

// hkOArchive::write8u, write32, write64u (not bound in the shared map)
void hkOArchive_write8u(hkOArchive* ar, hkUint8 v);
void hkOArchive_write32(hkOArchive* ar, hkInt32 v);
void hkOArchive_write64u(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkGeometry.h
class hkGeometry
{
public:
	enum GeometryType
	{
		GEOMETRY_STATIC,
		GEOMETRY_DYNAMIC_VERTICES,
	};
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum ServerToClientCommands
	{
		HK_ADD_GEOMETRY = 0x01,
		HK_ADD_DYNAMIC_VERTICES_GEOMETRY = 0xD2,
	};
}

class hkDisplayGeometry;

// byte size of the serialized geometry list (file-local helper in hkServerDebugDisplayHandler.cpp, not in the shared map)
int getGeometryByteSize(const hkArrayBase<hkDisplayGeometry*>& geometries);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler();
	virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType);

protected:
	void sendGeometryData(const hkArrayBase<hkDisplayGeometry*>& geometries);

	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a92410
hkResult hkServerDebugDisplayHandler::addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType geomType)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		// command, transform (7 floats), id, tag
		const int packetSize = getGeometryByteSize(geometries) + 1 + 7 * 4 + 8 + 4;
		hkOArchive_write32(m_outStream, packetSize);
		if (geomType == hkGeometry::GEOMETRY_DYNAMIC_VERTICES)
		{
			hkOArchive_write8u(m_outStream, hkVisualDebuggerProtocol::HK_ADD_DYNAMIC_VERTICES_GEOMETRY);
		}
		else
		{
			hkOArchive_write8u(m_outStream, hkVisualDebuggerProtocol::HK_ADD_GEOMETRY);
		}
		sendGeometryData(geometries);
		m_outStream->writeTransform(transform);
		hkOArchive_write64u(m_outStream, id);
		hkOArchive_write32(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometry

// @f4 0x141a924f0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:113
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeTransform(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_addGeometryInstance(int64_t self,uint32_t *originalInstanceID,uint64_t transform,uint64_t id, uint64_t tag,uint32_t shapeIdHint)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(self + 8)));
  if (*(int64_t *)(self + -0x18) != 0) {
    hkOArchive_write32((uint64_t)(*(int64_t *)(self + -0x18)), (uint64_t)(0x31));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(self + -0x18)), (uint8_t)(0x10));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(self + -0x18)), (uint64_t)(transform));
    hkDisplaySerializeOStream_writeTransform((uint64_t)(*(uint64_t *)(self + -0x18)), (uint64_t)(id));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(self + -0x18)), (uint64_t)(tag));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(self + -0x18)), (uint64_t)(shapeIdHint));
  }
  if (*(int64_t *)(self + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(self + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(self + 8)));
  *originalInstanceID = (uint32_t)!value1;
  return originalInstanceID;
}

// @f4 0x141a925c0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:138
namespace ns_hkServerDebugDisplayHandler_setGeometryPickable {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// hkOArchive::write8u, write32, write64u (not bound in the shared map)
void hkOArchive_write8u(hkOArchive* ar, hkUint8 v);
void hkOArchive_write32(hkOArchive* ar, hkInt32 v);
void hkOArchive_write64u(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler();
	virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag);

protected:
	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a925c0
hkResult hkServerDebugDisplayHandler::setGeometryPickable(hkBool isPickable, hkUlong id, int tag)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		const int packetSize = 1 + 1 + 8 + 4;
		hkOArchive_write32(m_outStream, packetSize);
		hkOArchive_write8u(m_outStream, 0x12); // hkVisualDebuggerProtocol::HK_SET_GEOMETRY_PICKABLE
		hkOArchive_write8u(m_outStream, isPickable);
		hkOArchive_write64u(m_outStream, id);
		hkOArchive_write32(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_setGeometryPickable

// @f4 0x141a92680  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:216
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_setGeometryColor(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint64_t argument4, uint32_t argument5)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x11));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(3));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a92740  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:240
namespace ns_hkServerDebugDisplayHandler_setGeometryTransparency {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj40
{
};

extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* hkOArchive_write8u(void*, unsigned char);
void* hkOArchive_write32(void*, int);
void* hkOArchive_write32u(void*, int);
void* hkOArchive_write64u(void*, void*);
void* hkOArchive_writeFloat32(void*, float);
Object2* hkOArchive_isOk(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void* hkServerDebugDisplayHandler_setGeometryTransparency(Object* apArg1, Object3* apArg2, float alpha, void* id, int tag)
{
    StackObj40 tmp;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    Object2* result7;
    void* result8;
    result = EnterCriticalSection(((Object*)((uint8_t*)apArg1 - 0x18))->m20);
    if ((((Object*)((uint8_t*)apArg1 - 0x18))->m0) != 0)
    {
        result2 = hkOArchive_write32u(((Object*)((uint8_t*)apArg1 - 0x18))->m0, 0x11);
        result3 = hkOArchive_write8u(((Object*)((uint8_t*)apArg1 - 0x18))->m0, 0x1f);
        result4 = hkOArchive_writeFloat32(((Object*)((uint8_t*)apArg1 - 0x18))->m0, alpha);
        result5 = hkOArchive_write64u(((Object*)((uint8_t*)apArg1 - 0x18))->m0, id);
        result6 = hkOArchive_write32(((Object*)((uint8_t*)apArg1 - 0x18))->m0, tag);
    }
    unsigned char value8;
    if ((((Object*)((uint8_t*)apArg1 - 0x18))->m0) != 0)
    {
        result7 = (Object2*)(hkOArchive_isOk(((Object*)((uint8_t*)apArg1 - 0x18))->m0, &tmp));
        if (result7->m0 == 0)
        {
            goto L_8a;
        }
        value8 = 1;
    }
    else
    {
        L_8a: ;
        value8 = 0;
    }
    result8 = LeaveCriticalSection(((Object*)((uint8_t*)apArg1 - 0x18))->m20);
    apArg2->m0 = (value8 == 0);
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_setGeometryTransparency

// @f4 0x141a92800  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:276
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeTransform(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_updateGeometry_hkTransformf(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  int64_t value1;
  bool value2;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  value1 = *(int64_t *)(argument1 + -0x18);
  if (value1 != 0) {
    hkOArchive_write32u((uint64_t)(value1), (uint64_t)(0x29));
    hkOArchive_write8u((uint64_t)(value1), (uint8_t)(2));
    hkDisplaySerializeOStream_writeTransform((uint64_t)(value1), (uint64_t)(argument3));
    hkOArchive_write64u((uint64_t)(value1), (uint64_t)(argument4));
    hkOArchive_write32((uint64_t)(value1), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value2 = true;
      goto finish;
    }
  }
  value2 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value2;
  return argument2;
}

// @f4 0x141a928c0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:328
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern void hkOArchive_writeArrayFloat32(uint64_t, uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_updateGeometry_hkMatrix4f(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x4d));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x17));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_writeArrayFloat32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint64_t)(0x10));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a92990  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:289
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeTransform(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_updateGeometries(int64_t argument1,uint32_t *argument2,int64_t argument3,uint64_t *argument4, uint32_t argument5,uint32_t argument6)
{
  uint64_t value1;
  uint64_t value2;
  bool value3;
  char *value4;
  uint64_t value5;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if ((*(int64_t *)(argument1 + -0x18) != 0) && (0 < (int)argument5)) {
    value5 = (uint64_t)argument5;
    do {
      value1 = *(uint64_t *)(argument1 + -0x18);
      value2 = *argument4;
      hkOArchive_write32u((uint64_t)(value1), (uint64_t)(0x29));
      hkOArchive_write8u((uint64_t)(value1), (uint8_t)(2));
      hkDisplaySerializeOStream_writeTransform((uint64_t)(value1), (uint64_t)(argument3));
      hkOArchive_write64u((uint64_t)(value1), (uint64_t)(value2));
      hkOArchive_write32((uint64_t)(value1), (uint32_t)(argument6));
      argument3 = argument3 + 0x40;
      argument4 = argument4 + 1;
      value5 = value5 - 1;
    } while (value5 != 0);
  }
  if ((*(int64_t *)(argument1 + -0x18) == 0) ||
     (value4 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8)), *value4 == '\0')) {
    value3 = false;
  }
  else {
    value3 = true;
  }
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value3;
  return argument2;
}

// @f4 0x141a92a90  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:305
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_updateGeometryVerts(int64_t argument1,uint32_t *argument2,uint64_t argument3,int64_t *argument4, uint32_t argument5)
{
  bool value1;
  char *value2;
  int index;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)((int)argument4[1] * 0xc + 0x11));
  hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xd3));
  hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
  hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)((int)argument4[1]));
  index = 0;
  if (0 < (int)argument4[1]) {
    do {
      hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)index * 0x10 + *argument4));
      index = index + 1;
    } while (index < (int)argument4[1]);
  }
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  if ((*(int64_t *)(argument1 + -0x18) == 0) ||
     (value2 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8)), *value2 == '\0')) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a92b80  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:352
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hkServerDebugDisplayHandler_skinGeometry {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// hkOArchive::write8u, write32, write32u, write64u, writeArrayFloat32 (not bound in the shared map)
void hkOArchive_write8u(hkOArchive* ar, hkUint8 v);
void hkOArchive_write32(hkOArchive* ar, hkInt32 v);
void hkOArchive_write32u(hkOArchive* ar, hkUint32 v);
void hkOArchive_write64u(hkOArchive* ar, hkUint64 v);
void hkOArchive_writeArrayFloat32(hkOArchive* ar, const hkFloat32* buf, int nelem);

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum ServerToClientCommands
	{
		HK_SKIN_GEOMETRY = 0x18,
	};
}

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

class hkProcess
{
public:
	virtual ~hkProcess() {}
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler() {}
	virtual hkResult skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag ) = 0;
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag );

protected:
	mutable hkCriticalSection* m_outstreamLock;
};

// src: PC_PDB_2019 0x141a92b80
hkResult hkServerDebugDisplayHandler::skinGeometry(hkUlong* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag )
{
	HK_TIMER_BEGIN("send skin", 0);

	m_outstreamLock->enter();
	if (m_outStream)
	{
		// command, numIds, ids, numPoseModel, poses, worldFromModel, tag
		const int numPoseFloats = numPoseModel * 16;
		const int packetSize = 1 + 4 + 8 * numIds + 4 + numPoseFloats * 4 + 16 * 4 + 4;
		hkOArchive_write32u(m_outStream, packetSize);
		hkOArchive_write8u(m_outStream, hkVisualDebuggerProtocol::HK_SKIN_GEOMETRY);
		hkOArchive_write32u(m_outStream, numIds);
		for (int i = 0; i < numIds; ++i)
		{
			hkOArchive_write64u(m_outStream, ids[i]);
		}
		hkOArchive_write32u(m_outStream, numPoseModel);
		hkOArchive_writeArrayFloat32(m_outStream, reinterpret_cast<const hkFloat32*>(poseModel), numPoseFloats);
		hkOArchive_writeArrayFloat32(m_outStream, reinterpret_cast<const hkFloat32*>(&worldFromModel), 16);
		hkOArchive_write32(m_outStream, tag);

		HK_MONITOR_ADD_VALUE("bytes", float(packetSize), HK_MONITOR_TYPE_INT);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();

	HK_TIMER_END();
	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_skinGeometry
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a92d70  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:388
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_removeGeometry(int64_t self,uint32_t *id,uint64_t tag,uint32_t shapeIdHint)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(self + 8)));
  if (*(int64_t *)(self + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(self + -0x18)), (uint64_t)(0xd));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(self + -0x18)), (uint8_t)(4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(self + -0x18)), (uint64_t)(tag));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(self + -0x18)), (uint32_t)(shapeIdHint));
  }
  if (*(int64_t *)(self + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(self + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(self + 8)));
  *id = (uint32_t)!value1;
  return id;
}

// @f4 0x141a92e30  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:412
namespace ns_hkServerDebugDisplayHandler_updateCamera {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

class hkVector4f;

class hkOArchive {
public:
    int writeRaw(const void* data, int length);
    hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeQuadVector4(const hkVector4f& v);
};

extern "C" {
void hkOArchive_write8u(hkOArchive* stream, unsigned char value);
void hkOArchive_write16u(hkOArchive* stream, unsigned short value);
void hkOArchive_write32u(hkOArchive* stream, unsigned int value);
void hkOArchive_writeFloat32(hkOArchive* stream, float value);
}

class hkCriticalSection;

class hkStreamHolder {
public:
    virtual void streamSlot() = 0;
    hkDisplaySerializeOStream* m_stream;
    char m_padding[16];
};

class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                  float nearPlane, float farPlane, float fov, const char* name) = 0;
    hkCriticalSection* m_outstreamLock;
};

class hkServerDebugDisplayHandler : public hkStreamHolder, public hkDebugDisplayHandler {
public:
    // src: PC_PDB_2019 0x141a92e30
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                  float nearPlane, float farPlane, float fov, const char* name);
};

hkResult hkServerDebugDisplayHandler::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up,
                                                   float nearPlane, float farPlane, float fov, const char* name)
{
    EnterCriticalSection(m_outstreamLock);
    bool ok;
    if (m_stream)
    {
        int length = hkString::strLen(name);
        hkOArchive_write32u(m_stream, length + 0x33);
        hkOArchive_write8u(m_stream, 13);
        m_stream->writeQuadVector4(from);
        m_stream->writeQuadVector4(to);
        m_stream->writeQuadVector4(up);
        hkOArchive_writeFloat32(m_stream, nearPlane);
        hkOArchive_writeFloat32(m_stream, farPlane);
        hkOArchive_writeFloat32(m_stream, fov);
        hkOArchive_write16u(m_stream, static_cast<unsigned short>(length));
        m_stream->writeRaw(name, length);
    }
    if (m_stream && static_cast<bool>(m_stream->isOk()))
        ok = true;
    else
        ok = false;
    LeaveCriticalSection(m_outstreamLock);
    return ok ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_updateCamera

// @f4 0x141a92f50  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:443
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayPoint(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x1d));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(7));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93020  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:468
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayLine(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x29));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(8));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93100  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:494
namespace ns_hkServerDebugDisplayHandler_displayTriangle {
struct hkServerDebugDisplayHandler;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

class hkDisplaySerializeIStream;
struct hkServerDebugDisplayHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    hkDisplaySerializeIStream* m_inStream; // +0x20
    void* displayTriangle(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8);
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    unsigned char m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct StackObj90
{
};

struct StackObj20
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    inline StackObj20(const StackObj20& rhs_) : m0(rhs_.m0), m10(rhs_.m10), m20(rhs_.m20), m30(rhs_.m30) {  }
    StackObj20() {}
};


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void hkOArchive_write8u(void*, unsigned char);
extern "C" void hkOArchive_write32(void*, int);
void hkOArchive_write32u(void*, int);
void hkOArchive_write64u(void*, __int64);
Object5* hkOArchive_isOk(void*, void*);
void hkDisplaySerializeOStream_writeQuadVector4(void*, void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

static __forceinline void Help_1(StackObj20& tmp, __m128& value2, __m128& value3)
{
    tmp.m20 = value2;
    tmp.m30 = value3;
}

void* hkServerDebugDisplayHandler::displayTriangle(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8)
{
    StackObj20 p;
    StackObj90 tmp2;
    EnterCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m_inStream);
    void* value6 = c;
    unsigned __int64 value7 = (unsigned __int64)b;
    if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0)
    {
        __m128 value = c->m0;
        __m128 value2;
        value2 = color->m0;
        p.m0 = b->m0;
        __m128 value3 = b->m0;
        p.m10 = value;
        Help_1(p, value2, value3);

        void* cur2 = &p;
        __int64 cur = 3;
        do
        {
            hkOArchive_write32u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 0x29);
            hkOArchive_write8u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 8);
            hkDisplaySerializeOStream_writeQuadVector4(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, cur2);
            hkDisplaySerializeOStream_writeQuadVector4(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (uint8_t*)cur2 + 0x10);
            hkOArchive_write32u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, id);
            hkOArchive_write64u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (__int64)tag);
            auto t1 = (uint8_t*)this;
            hkOArchive_write32(((hkServerDebugDisplayHandler*)(t1 - 0x18))->m0, apArg8);
            cur = cur - 1;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((cur) != 0);
        value6 = cur2;
        value7 = cur;
    }
    {
      unsigned char value8;
      if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0 && ((hkOArchive_isOk(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, &tmp2))->m0) != 0)
      {
          value8 = 1;
      }
      else
      {
          value8 = 0;
      }
      LeaveCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m_inStream);
      a->m0 = (value8 == 0);
    }
    return a;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayTriangle

// @f4 0x141a93250  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:528
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkString_strLen(uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayText(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  uint32_t strLen;
  char *isOk;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    strLen = (uint32_t)hkString_strLen((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)strLen < 0xffff) {
      value4 = strLen;
    }
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0x13));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(9));
    hkOArchive_write16u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93340  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:555
namespace ns_hkServerDebugDisplayHandler_display3dText {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Object
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
};

struct hkVector4f
{
    float x;
    float y;
    float z;
};

struct hkResult
{
    int m_result;
    hkResult(int value) : m_result(value) {}
};

struct Object3
{
    uint8_t m0;
};

struct StackObj40
{
};

int hkString_strLen(const char* text);
void hkOArchive_write32u(void* archive, int size);
void hkOArchive_write8u(void* archive, uint8_t value);
void hkOArchive_write16u(void* archive, uint16_t length);
int hkOArchive_writeRaw(void* archive, const char* text, int length);
void hkOArchive_write32(void* archive, uint32_t value);
void hkOArchive_write64u(void* archive, int64_t value);
void hkOArchive_writeFloat32(void* archive, float value);
Object3* hkOArchive_isOk(void* archive, void* result);

class hkServerDebugDisplayHandler
{
public:
    hkResult display3dText(const char* text, const hkVector4f& pos, uint32_t color, int32_t arg1, uint32_t arg2);
};

hkResult hkServerDebugDisplayHandler::display3dText(const char* text, const hkVector4f& pos, uint32_t color, int32_t id, uint32_t tag)
{
    StackObj40 tmp;

    EnterCriticalSection(((Object*)(this - 0x18))->m20);

    if (((Object*)(this - 0x18))->m0 != 0)
    {
        int textLength = hkString_strLen(text);
        int length = 0xffff;
        if (textLength < length)
            length = textLength;

        hkOArchive_write32u(((Object*)(this - 0x18))->m0, length + 0x1f);
        hkOArchive_write8u(((Object*)(this - 0x18))->m0, 0x11);
        hkOArchive_write16u(((Object*)(this - 0x18))->m0, (uint16_t)length);
        hkOArchive_writeRaw(((Object*)(this - 0x18))->m0, text, length);
        hkOArchive_write32(((Object*)(this - 0x18))->m0, color);
        hkOArchive_write64u(((Object*)(this - 0x18))->m0, (int64_t)id);
        hkOArchive_write32(((Object*)(this - 0x18))->m0, tag);
        hkOArchive_writeFloat32(((Object*)(this - 0x18))->m0, pos.x);
        hkOArchive_writeFloat32(((Object*)(this - 0x18))->m0, pos.y);
        hkOArchive_writeFloat32(((Object*)(this - 0x18))->m0, pos.z);
    }

    bool ok;
    if (((Object*)(this - 0x18))->m0 != 0)
    {
        Object3* status = hkOArchive_isOk(((Object*)(this - 0x18))->m0, &tmp);
        if (status->m0 == 0)
            goto L_e5;
        ok = true;
    }
    else
    {
    L_e5:
        ok = false;
    }

    LeaveCriticalSection(((Object*)(this - 0x18))->m20);

    int result = ok ? 0 : 1;
    return hkResult(result);
}
}   // namespace ns_hkServerDebugDisplayHandler_display3dText

// @f4 0x141a93460  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:586
namespace ns_hkServerDebugDisplayHandler_displayPoint2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayPoint2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayPoint2d

// @f4 0x141a93470  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:591
namespace ns_hkServerDebugDisplayHandler_displayLine2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayLine2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayLine2d

// @f4 0x141a93480  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:596
namespace ns_hkServerDebugDisplayHandler_displayTriangle2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayTriangle2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayTriangle2d

// @f4 0x141a93490  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:601
namespace ns_hkServerDebugDisplayHandler_displayText2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayText2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayText2d

// @f4 0x141a934a0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:606
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkString_strLen(uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayAnnotation(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t argument5)
{
  bool value1;
  uint32_t strLen;
  char *isOk;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    strLen = (uint32_t)hkString_strLen((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)strLen < 0xffff) {
      value4 = strLen;
    }
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0xf));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x14));
    hkOArchive_write16u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93580  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:632
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_writeArrayFloat32(uint64_t, uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayBone(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6,uint32_t argument7)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x31));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x1e));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_writeArrayFloat32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5), (uint64_t)(4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93660  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:162
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeTransform(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayGeometry_hkTransformf(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  int value2;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x2d));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(5));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeTransform((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93750  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:189
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayGeometry(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  int value2;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x11));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(6));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93830  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:657
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_sendMemStatsDump(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint32_t)(argument4 + 5));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xf));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(argument4));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a938f0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:680
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_holdImmediate(int64_t argument1,uint32_t *argument2)
{
  bool value1;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(1));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xb));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a93980  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:706
namespace ns_hkServerDebugDisplayHandler_getConsumableCommands {
class hkServerDebugDisplayHandler;
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char serverDebugDisplayHandler_cmds[];

void* hkServerDebugDisplayHandler_getConsumableCommands(hkServerDebugDisplayHandler* apArg1, Object* commands, Object2* numCommands)
{
    commands->m0 = serverDebugDisplayHandler_cmds;
    numCommands->m0 = 3;
    return serverDebugDisplayHandler_cmds;
}
}   // namespace ns_hkServerDebugDisplayHandler_getConsumableCommands

// @f4 0x141a93a90  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:974
namespace ns_hkServerDebugDisplayHandler_step {
class hkProcess {
public:
    virtual ~hkProcess();
    virtual void step(float frameTimeInMs);
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess {
public:
    virtual void step(float frameTimeInMs);
protected:
    void buildAndSendGeometries();
};

// src: PC_PDB_2019 0x141a93a90
void hkServerDebugDisplayHandler::step(float frameTimeInMs) {
    (void)frameTimeInMs;
    buildAndSendGeometries();
}
}   // namespace ns_hkServerDebugDisplayHandler_step

// @f4 0x141a93aa0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:67
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkDisplaySerializeOStream_writeDisplayGeometry(uint64_t, uint64_t);

void hkServerDebugDisplayHandler_sendGeometryData(int64_t self,int64_t *geometries)
{
  int index;
  int64_t index2;

  EnterCriticalSection((void *)(*(uint64_t *)&((fields::hkServerDebugDisplayHandler *)self)->m_outstreamLock));
  hkOArchive_write32((uint64_t)(*(uint64_t *)&((fields::hkServerDebugDisplayHandler *)self)->m_outStream), (uint32_t)((int)geometries[1]));
  index = 0;
  if (0 < (int)geometries[1]) {
    index2 = 0;
    do {
      hkDisplaySerializeOStream_writeDisplayGeometry((uint64_t)(*(uint64_t *)&((fields::hkServerDebugDisplayHandler *)self)->m_outStream), (uint64_t)(*(uint64_t *)(*geometries + index2)));
      index = index + 1;
      index2 = index2 + 8;
    } while (index < (int)geometries[1]);
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)&((fields::hkServerDebugDisplayHandler *)self)->m_outstreamLock));
  return;
}

// @f4 0x141a93b20  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:1022
namespace ns_hkServerDebugDisplayHandler_addGeometryLazily {
class hkProcess {
public:
    virtual ~hkProcess();
    uint64_t unk08;
    uint64_t m_inStream;
    uint64_t m_outStream;
    uint64_t m_displayHandler;
    uint64_t m_processHandler;
};
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
protected:
    hkResult addGeometryInParts(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
public:
    uint64_t m_outstreamLock;
    uint64_t m_geometriesAwaitingRequests_m_data;
    uint64_t unk58;
    uint64_t m_geometriesAwaitingDeparture_m_data;
    uint64_t unk68;
    uint64_t m_continueData;
    uint64_t m_hashCountMap_m_map_m_elem;
    uint64_t unk80;
    int m_partsMode;   // 88
};

// src: PC_PDB_2019 0x141a93b20
hkResult hkServerDebugDisplayHandler::addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint) {
    hkResult res;
    if (m_partsMode)
        res = addGeometryInParts(source, builder, transform, id, tag, shapeIdHint);
    else
        res = hkDebugDisplayHandler::addGeometryLazily(source, builder, transform, id, tag, shapeIdHint);
    return res;
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryLazily

// @f4 0x141a93b90  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:979
namespace ns_hkServerDebugDisplayHandler_doesSupportHashes {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkServerDebugDisplayHandler_doesSupportHashes(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m50;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_doesSupportHashes

// @f4 0x141a93ba0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:767
namespace ns_hkServerDebugDisplayHandler_addGeometryHash {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
public:
	void writeTransform(const hkTransformf& t);
	void writeHash(const hkUint64& hash);
	void writeAabb(const hkAabb& aabb);
};

// hkOArchive::write8u, write32, write32u, write64u (not bound in the shared map)
void hkOArchive_write8u(hkOArchive* ar, hkUint8 v);
void hkOArchive_write32(hkOArchive* ar, hkInt32 v);
void hkOArchive_write32u(hkOArchive* ar, hkUint32 v);
void hkOArchive_write64u(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};


// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
	// color is hkColor::Argb (hkUint32)
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag) { return HK_FAILURE; }
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag);

protected:
	mutable hkCriticalSection* m_outstreamLock;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
	hkReferencedObject* m_continueData;

	typedef hkPointerMap<Hash, int> HashCountMap;
	HashCountMap m_hashCountMap;
};

// src: PC_PDB_2019 0x141a93ba0
hkResult hkServerDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		const int packetSize = 1 + 8 + 6 * 4 + 4 + 7 * 4 + 8 + 4;
		hkOArchive_write32(m_outStream, packetSize);
		hkOArchive_write8u(m_outStream, 0x1b); // hkVisualDebuggerProtocol::HK_ADD_GEOMETRY_HASH
		m_outStream->writeHash(hash);
		m_outStream->writeAabb(aabb);
		hkOArchive_write32u(m_outStream, color);
		m_outStream->writeTransform(transform);
		hkOArchive_write64u(m_outStream, id);
		hkOArchive_write32(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();

	HashCountMap::Iterator it = m_hashCountMap.findOrInsertKey(hash, 0);
	int count = m_hashCountMap.getValue(it);
	if (count == 0)
	{
		UnbuiltGeometryInfo& info = m_geometriesAwaitingRequests.expandOne();
		info.m_hash = hash;
		info.m_source = source;
		info.m_builder = builder;
		source->addReference();
		builder->addReference();
	}
	m_hashCountMap.setValue(it, count + 1);

	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryHash

// @f4 0x141a93d80  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:984
namespace ns_hkServerDebugDisplayHandler_addGeometryPart {
// Stand-ins for the Havok visualization types used by this unit.
class hkDisplayGeometry;


class hkBool {
public:
    hkBool() : m_bool(0) {}
    char m_bool;
};





extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(hkCriticalSection*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(hkCriticalSection*);
}

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(hkTransformf const& transform);
};

extern "C" void hkOArchive_write8u(hkOArchive* archive, unsigned char value);
extern "C" void hkOArchive_write32(hkOArchive* archive, unsigned int value);
extern "C" void hkOArchive_write64u(hkOArchive* archive, unsigned __int64 value);
extern "C" unsigned __int64 getGeometryByteSize(hkArrayBase<hkDisplayGeometry*> const& geometries);

class hkServerDebugDisplayHandler {
public:
    char m_padding0[0x28];                       // +0x00..+0x27
    hkDisplaySerializeOStream* m_outstream;      // +0x28
    char m_padding1[0x18];                       // +0x30..+0x47
    hkCriticalSection* m_outstreamLock;   // +0x48

protected:
    void sendGeometryData(hkArrayBase<hkDisplayGeometry*> const& geometries);

    // src: PC_PDB_2019 0x141a93d80
    hkResult addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                             hkTransformf const& transform,
                             unsigned __int64 id,
                             int tag,
                             unsigned __int64 shapeIdHint,
                             hkBool final);
};

hkResult hkServerDebugDisplayHandler::addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                                                     hkTransformf const& transform,
                                                     unsigned __int64 id,
                                                     int tag,
                                                     unsigned __int64 shapeIdHint,
                                                     hkBool final)
{
    EnterCriticalSection(m_outstreamLock);

    if (m_outstream)
    {
        if (final.m_bool)
        {
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(getGeometryByteSize(geometries) + 0x29));
            hkOArchive_write8u(m_outstream, 0x1a);
            sendGeometryData(geometries);
            m_outstream->writeTransform(transform);
            hkOArchive_write64u(m_outstream, id);
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(tag));
        }
        else
        {
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(getGeometryByteSize(geometries) + 1));
            hkOArchive_write8u(m_outstream, 0x19);
            sendGeometryData(geometries);
        }
    }

    bool ok = (m_outstream != 0) && (m_outstream->isOk().m_bool != 0);

    LeaveCriticalSection(m_outstreamLock);

    return hkResult(ok ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryPart

// @f4 0x141a940b0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:814
namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashRequested {
// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkDisplayGeometryBuilder;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
protected:
	mutable class hkCriticalSection* m_outstreamLock;

	void processGeometryWithHashRequested(const Hash& hash);
	int findIndexForGeometryAwaitingRequest(const Hash& m_hash) const;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
};

// src: PC_PDB_2019 0x141a940b0
void hkServerDebugDisplayHandler::processGeometryWithHashRequested(const Hash& hash)
{
	int index = findIndexForGeometryAwaitingRequest(hash);
	m_geometriesAwaitingDeparture.expandOne() = m_geometriesAwaitingRequests[index];
	m_geometriesAwaitingRequests.removeAt(index);
}
}   // namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashRequested

// @f4 0x141a941b0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:825
namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashNotRequested {
class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        hkUint64 m_hash;
        hkReferencedObject* m_geometry;
        hkReferencedObject* m_displayGeometry;
        __forceinline ~UnbuiltGeometryInfo()
        {
            m_displayGeometry->removeReference();
            m_geometry->removeReference();
        }
    };

protected:
    int findIndexForGeometryAwaitingRequest(const hkUint64& hash) const;
    void processGeometryWithHashNotRequested(const hkUint64& hash);

public:
    char m_pad[0x50];
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator> m_hashCountMap;
};

// src: PC_PDB_2019 0x141a941b0
void hkServerDebugDisplayHandler::processGeometryWithHashNotRequested(const hkUint64& hash)
{
    hkPointerMap<hkUint64, int, hkContainerHeapAllocator>::Iterator it = m_hashCountMap.findKey(hash);
    int count = m_hashCountMap.getValue(it) - 1;
    m_hashCountMap.setValue(it, count);
    if (count == 0)
    {
        int index = findIndexForGeometryAwaitingRequest(hash);
        m_geometriesAwaitingRequests.removeAt(index);
        m_hashCountMap.remove(it);
    }
}
}   // namespace ns_hkServerDebugDisplayHandler_processGeometryWithHashNotRequested

// @f4 0x141a94760  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:743
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeHash(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_useGeometryForHash(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, char argument5)
{
  bool value1;
  int value2;
  char *isOk;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint32_t)(value2 + 9));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint8_t)((argument5 != '\0') + '\x1c'));
    hkDisplaySerializeOStream_writeHash((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument4));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1), (uint64_t)(argument3));
  }
  if (*(int64_t *)(argument1 + 0x28) != 0) {
    isOk = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + 0x28)), (uint64_t)(buffer8));
    if (*isOk != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}

// @f4 0x141a94830  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:846
struct LookupTable {
    uint8_t unk00[0x50];
    uint8_t* entries;
    int32_t count;
};

int32_t hkServerDebugDisplayHandler_findIndexForGeometryAwaitingRequest(LookupTable* table, void** key)
{
    int64_t count = table->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        void* target = *key;
        uint8_t* entry = table->entries;
        do {
            if (target == *(void**)entry)
                return index;
            ++i;
            ++index;
            entry += 0x18;
        } while (i < count);
    }
    return -1;
}

// @f4 0x141a94870  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:57
namespace ns_getGeometryByteSize {
struct EntryList {
    void** entries;
    int count;
};

int hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry(void* entry);

int getGeometryByteSize(EntryList* geometries)
{
    int total = 4;
    for (int i = 0; i < geometries->count; ++i) {
        void** entries = geometries->entries;
        void* entry = entries[i];
        total += hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry(entry);
    }
    return total;
}
}   // namespace ns_getGeometryByteSize

// @f4 0x141a948e0  Havok/common/visualize/hkServerDebugDisplayHandler.cpp:264
void hkOArchive_write8u(void*, unsigned char);
void hkOArchive_write32(void*, int);
void hkOArchive_write32u(void*, int, void*, int);
void hkOArchive_write64u(void*, void*);
void hkDisplaySerializeOStream_writeTransform(void*, void*);

void updateGeometry(void* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    hkOArchive_write32u(apArg1, 0x29, apArg3, apArg4);
    hkOArchive_write8u(apArg1, 2);
    hkDisplaySerializeOStream_writeTransform(apArg1, apArg2);
    hkOArchive_write64u(apArg1, apArg3);
    hkOArchive_write32(apArg1, apArg4);
}

// @f4 0x141a94a00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkServerDebugDisplayHandler {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94a00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkServerDebugDisplayHandler

// @f4 0x141a94a70  Havok/common/visualize/hkServerDebugDisplayHandler.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkServerDebugDisplayHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a94af0
namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor {
struct hkServerDebugDisplayHandlerPrimaryBase {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase();
    char pad[0x8];
};

struct hkServerDebugDisplayHandlerSecondaryBase {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase, public hkServerDebugDisplayHandlerSecondaryBase {
public:
    // src: RTTI 0x141a94af0
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkServerDebugDisplayHandler>();
}   // namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor

// @f4 0x141a94afc
namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor_2 {
struct hkServerDebugDisplayHandlerPrimaryBase {
    virtual ~hkServerDebugDisplayHandlerPrimaryBase();
    char pad[0x38];
};

struct hkServerDebugDisplayHandlerSecondaryBase {
    virtual ~hkServerDebugDisplayHandlerSecondaryBase();
};

class hkServerDebugDisplayHandler : public hkServerDebugDisplayHandlerPrimaryBase, public hkServerDebugDisplayHandlerSecondaryBase {
public:
    // src: RTTI 0x141a94afc
    virtual ~hkServerDebugDisplayHandler();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkServerDebugDisplayHandler>();
}   // namespace ns_hkServerDebugDisplayHandler_vector_deleting_dtor_2

// @f4 0x141a94b10
namespace ns_hkServerDebugDisplayHandler_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkServerDebugDisplayHandler_dtor(void* self);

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
    hkServerDebugDisplayHandler_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkServerDebugDisplayHandler_scalar_deleting_dtor

// @f4 0x141a94b70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkServerDebugDisplayHandler {

namespace hkServerDebugDisplayHandler
{
    struct UnbuiltGeometryInfo // src: PDB 1.10.155
    {
        char data[24];
    };
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc); // src: PC_PDB_2019 0x141a94b70
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    int capacityAndFlags = m_capacityAndFlags;
    if (capacityAndFlags >= 0)
        alloc.bufFree(m_data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::_clearAndDeallocate(hkMemoryAllocator&);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkServerDebugDisplayHandler

// @f4 0x141a94bc0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkServerDebugDisplayHandler
{
	struct UnbuiltGeometryInfo
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a94bc0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>;
}   // namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_expandOne

// @f4 0x141a94c20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkServerDebugDisplayHandler {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a94c20)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkServerDebugDisplayHandler

// @f4 0x141a94c80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkServerDebugDisplayHandler {
class hkDisplayGeometryBuilder;

class hkServerDebugDisplayHandler
{
public:
    struct UnbuiltGeometryInfo
    {
        unsigned __int64 m_hash;
        const hkReferencedObject* m_source;
        hkDisplayGeometryBuilder* m_builder;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a94c80
template <>
hkServerDebugDisplayHandler::UnbuiltGeometryInfo& hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkServerDebugDisplayHandler::UnbuiltGeometryInfo));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkServerDebugDisplayHandler

// @f4 0x141a94d20  Havok/common/visualize/hkServerDebugDisplayHandler.h:74
// src: PC_PDB_2019 0x141a94d20
int hkServerDebugDisplayHandler_getProcessTag()
{
    return -1;
}

// @f4 0x141a94d30  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_getSize {
// src: PC_PDB_2019 0x141a94d30  int hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkServerDebugDisplayHandler_UnbuiltGeometryInfo_getSize

// @f4 0x141a94d40  Havok/common/base/container/pointermap/hkpointermap.h:257
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getValue {
// src: PC_PDB_2019 0x141a94d40

class Dummy;


template <typename K, typename V>
struct hkMapPair
{
    K key;
    V value;
};

template <typename K, typename V>
class hkMapOperations
{
};

template <typename K, typename V, typename Ops, typename Alloc>
class hkMap
{
public:
    hkMapPair<K, V>* m_items;
};

template <typename K, typename V, typename Alloc>
class hkPointerMap
{
public:
    int getValue(Dummy* i) const
    {
        return (int)m_map.m_items[(int)i].value;
    }

private:
    hkMap<K, V, hkMapOperations<K, V>, Alloc> m_map;
};

template class hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>;
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getValue

// @f4 0x141a94d50  Havok/common/base/container/pointermap/hkpointermap.h:203
void hkMapBase_remove_uint64_Dummy();

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_remove_Dummy(void)
{
    hkMapBase_remove_uint64_Dummy();
    return;
}

// @f4 0x141a94e10  Havok/common/visualize/hkServerDebugDisplayHandler.h:36
namespace ns_hkServerDebugDisplayHandler_setGeometryVisibility {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_setGeometryVisibility(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_setGeometryVisibility

// @f4 0x141a94e20  Havok/common/base/container/pointermap/hkpointermap.h:263
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Dummy
{
    uint64_t* entries;
};

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue(Dummy* object, int i, int val)
{
    object->entries[i * 2 + 1] = val;
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_setValue
