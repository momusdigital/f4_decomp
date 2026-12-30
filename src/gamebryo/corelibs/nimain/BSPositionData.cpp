// Functions of gamebryo/corelibs/nimain/BSPositionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/NiBinaryStream.h"
#include "NiExtraData.h"

// @f4 0x141baa230  gamebryo/corelibs/nimain/BSPositionData.cpp:56
namespace ns_BSPositionData_CreateClone {
class BSPositionData;

BSPositionData* BSPositionData_CreateClone(BSPositionData* self)
{
    return self;
}
}   // namespace ns_BSPositionData_CreateClone

// @f4 0x141baa240  gamebryo/corelibs/nimain/BSPositionData.cpp:80
namespace ns_BSPositionData_LoadBinary {
uint64_t NiExtraData_LoadBinary();
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
uint64_t BSPositionData_LoadData(uint64_t, uint64_t, uint32_t);

uint64_t BSPositionData_LoadBinary(uint64_t self, uint64_t arStream)
{
    uint32_t uisize;
    NiExtraData_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arStream + 0x398);
    uisize = 0;
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value2)->DoRead(reinterpret_cast<uintptr_t>(&uisize), 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint32_t value7 = uisize;
    const uint64_t callResult3 = BSPositionData_LoadData(self, arStream, value7);
    return callResult3;
}
}   // namespace ns_BSPositionData_LoadBinary

// @f4 0x141baa2b0  gamebryo/corelibs/nimain/BSPositionData.cpp:95
void NiExtraData_LinkObject();

void BSPositionData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141baa2c0  gamebryo/corelibs/nimain/BSPositionData.cpp:107
void NiExtraData_RegisterStreamables();

void BSPositionData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141baa2d0  gamebryo/corelibs/nimain/BSPositionData.cpp:116
namespace ns_BSPositionData_SaveBinary {

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    NiBinaryStream* output;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void SaveBinary(NiStream& stream);
};

class BSPositionData : public NiExtraData {
public:
    uint16_t* positions;        // 0x18
    uint8_t pad20[8];
    uint32_t count;             // 0x28

    void SaveBinary(NiStream& stream);
};

void BSPositionData::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    arStream.output->Write(&count, sizeof(count));
    uint32_t n = count;
    if (n)
    {
        uint32_t bytes = n * sizeof(uint16_t);
        arStream.output->Write(positions, bytes);
    }
}
}   // namespace ns_BSPositionData_SaveBinary

// @f4 0x141baa350  gamebryo/corelibs/nimain/BSPositionData.cpp:134
void NiExtraData_IsEqual();

void BSPositionData_IsEqual(void)
{
    NiExtraData_IsEqual();
    return;
}

// @f4 0x141baa360  gamebryo/corelibs/nimain/BSPositionData.cpp:143
namespace ns_BSPositionData_CreateObject {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSPositionData_TagS;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;
extern void* BSPositionData_vftable[];

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor_BSFixedString(void* object, const void* source);
void atexit_atonexit(void* object);
void NiExtraData_SetName(void* object, const void* name);

struct Object
{
    uint8_t unk00[8];
};

extern Object BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(Object* string, const char* text);

struct PositionData
{
    void* vtable;
    uint8_t unk08[0x10];
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
};

void* BSPositionData_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    PositionData* data = (PositionData*)memory;

    if (memory)
    {
        NiExtraData_ctor_BSFixedString(memory, &BSPositionData_TagS);
        data->unk30 = 1;
        data->vtable = BSPositionData_vftable;
        data->unk18 = 0;
        data->unk20 = 0;
        data->unk28 = 0;
    }
    else
    {
        data = 0;
    }

    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    NiExtraData_SetName(data, &BSFixedString_QEmptyString_empty);
    return data;
}
}   // namespace ns_BSPositionData_CreateObject

// @f4 0x141baa530  gamebryo/corelibs/nimain/BSPositionData.cpp:41
namespace ns_BSPositionData_dtor {
struct BSPositionData;

struct BSPositionData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pData;
	unsigned __int64 pSkinningData;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSPositionData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(BSPositionData*);

void BSPositionData_dtor(BSPositionData* apThis)
{
	unsigned __int64 u182 = apThis->pData;
	apThis->pVtable = BSPositionData_vftable;
	if (u182)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u182, false);
	}
	unsigned __int64 u202 = apThis->pSkinningData;
	if (u202)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u202, false);
	}
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BSPositionData_dtor

// @f4 0x141baa5d0  gamebryo/corelibs/nimain/BSPositionData.cpp:159
namespace ns_BSPositionData_CreateFromEarlyVersion {
struct NiStream;
struct Local10;
class NiBinaryStream;
struct BSPositionData;

struct NiStream
{
	char pad00[0x398];
	NiBinaryStream* m_pkIstr;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class NiBinaryStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual unsigned __int64 DoRead(void*, unsigned int);
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

struct BSPositionData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pData;
	unsigned __int64 pSkinningData;
	unsigned __int64 u28;
	unsigned int uiUsers;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char BSPositionData_TagS[];
extern void* BSPositionData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_ctor_BSFixedString(BSPositionData*, void*);
void BSPositionData_LoadData(BSPositionData*, NiStream*, unsigned int);
void NiObjectNET_AddExtraData(unsigned __int64, BSPositionData*);

BSPositionData* BSPositionData_CreateFromEarlyVersion(unsigned __int64 arGeom, NiStream& apArg1)
{
	Local10 kLocal10;
	NiBinaryStream* p3982 = apArg1.m_pkIstr;
	kLocal10.u0 = 0;
	unsigned __int64 r0 = p3982->DoRead(&kLocal10, 4);
	p3982->m_uiAbsoluteCurrentPos = p3982->m_uiAbsoluteCurrentPos + r0;
	BSPositionData* v2;
	if (kLocal10.u0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSPositionData* r2 = static_cast<BSPositionData*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	BSPositionData* v1;
	if (r2)
	{
	NiExtraData_ctor_BSFixedString(r2, BSPositionData_TagS);
	r2->pData = 0;
	r2->pVtable = BSPositionData_vftable;
	r2->pSkinningData = 0;
	r2->u28 = 0;
	r2->uiUsers = 1;
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	BSPositionData_LoadData(v1, &apArg1, kLocal10.u0);
	NiObjectNET_AddExtraData(arGeom, v1);
	v2 = v1;
	}
	else
	{
	v2 = 0;
	}
	return v2;
}
}   // namespace ns_BSPositionData_CreateFromEarlyVersion

// @f4 0x141baa6c0  gamebryo/corelibs/nimain/BSPositionData.cpp:213
namespace ns_BSPositionData_CreateFromVertexIndexData {
// The normalized byte input is finite and nonzero. Its magnitude is always
// representable as a normal half, but the older half converter includes the
// general saturation and denormal branches.
static uint16_t FloatToHalf(float value)
{
  uint32_t bits;
  memcpy(&bits, &value, sizeof(bits));
  const uint32_t sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  uint32_t magnitude;
  if (bits > 0x47ffefff) {
    magnitude = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      const unsigned shift = 113 - (bits >> 23);
      bits = (0x800000 | (bits & 0x7fffff)) >> shift;
    } else {
      bits += 0xc8000000;
    }
    magnitude = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<uint16_t>(sign | magnitude);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HalfPoint {
  unsigned short x, y, z;
};
struct VertexDescInfo {
  unsigned stride, position, normal, skin;
};
struct SkinVertex {
  unsigned short weights[4];
  unsigned char indices[4];
};
struct BSPositionData : NiExtraData {
  unsigned short *data;
  SkinVertex *skin;
  unsigned dataLength, skinLength, flags;
};
extern BSPositionData *BSPositionData_ctor_uint(void *, unsigned, unsigned);

// src: RTTI identifies BSPositionData and its NiExtraData base.
BSPositionData *BSPositionData_CreateFromVertexIndexData(const unsigned char *apVertexData,
                              const unsigned short *apIndexData,
                              unsigned aNumVertex, unsigned aNumIndices,
                              const VertexDescInfo &arVertexDesc, bool aHasSkinData) {
  const unsigned vertexWords = 6 * aNumVertex;
  const unsigned totalWords = 6 * aNumVertex + aNumIndices;
  const unsigned skinWords = 12 * aNumVertex;
  BSPositionData *result = 0;
  if (apVertexData && apIndexData) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage =
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPositionData), 0, false);
    result = storage ? BSPositionData_ctor_uint(storage, totalWords + 2, skinWords) : 0;

    unsigned short *data = result->data;
    const unsigned stride = arVertexDesc.stride;
    for (unsigned i = 0; i < aNumVertex; ++i) {
      const unsigned char *source = apVertexData + i * stride + arVertexDesc.position;
      memcpy(data + 3u * i, source, sizeof(HalfPoint));
    }
    for (unsigned i = 0; i < aNumVertex; ++i) {
      unsigned short *dest = data + aNumVertex * 3u + 3u * i;
      const unsigned char *normal = apVertexData + i * stride + arVertexDesc.normal;
      dest[0] = FloatToHalf(
          normal[0] * (2.0f / 255.0f) - 1.0f);
      dest[1] = FloatToHalf(
          normal[1] * (2.0f / 255.0f) - 1.0f);
      dest[2] = FloatToHalf(
          normal[2] * (2.0f / 255.0f) - 1.0f);
    }
    memcpy(data + vertexWords, apIndexData, sizeof(*apIndexData) * aNumIndices);
    if (aHasSkinData) {
      const unsigned char *skin = apVertexData + arVertexDesc.skin;
      SkinVertex *output = result->skin;
      for (unsigned i = 0; i < aNumVertex; ++i) {
        const unsigned char *source = skin + i * stride;
        memcpy(output + i, source, sizeof(*output));
      }
    }
  }
  return result;
}
}   // namespace ns_BSPositionData_CreateFromVertexIndexData

// @f4 0x141baab20  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_unsigned_short_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_short_uint

// @f4 0x141baab50  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_unsigned_short_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint16_t>(NiStream& stream, uint16_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_short_uint

// @f4 0x141baab80  gamebryo/corelibs/nimain/BSPositionData.h:64
namespace ns_BSPositionData_ctor {
struct BSPositionData;

struct BSPositionData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pData;
	unsigned __int64 pSkinningData;
	unsigned __int64 u28;
	unsigned int uiUsers;
};

extern char BSPositionData_TagS[];
extern void* BSPositionData_vftable[];
void NiExtraData_ctor_BSFixedString(BSPositionData*, void*);

BSPositionData* BSPositionData_ctor(BSPositionData* apThis)
{
	NiExtraData_ctor_BSFixedString(apThis, BSPositionData_TagS);
	apThis->uiUsers = 1;
	apThis->pVtable = BSPositionData_vftable;
	apThis->pData = 0;
	apThis->pSkinningData = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BSPositionData_ctor

// @f4 0x141baabc0
namespace ns_BSPositionData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPositionData;

void BSPositionData_dtor(BSPositionData* object);  // BSPositionData's destructor

// src: RTTI (slot 0 of BSPositionData's vtable, .?AVBSPositionData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPositionData* object, unsigned int flags)
{
    BSPositionData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSPositionData_scalar_deleting_dtor

// @f4 0x141baac20  gamebryo/corelibs/nimain/BSPositionData.h:50
namespace ns_BSPositionData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPositionData_ms_RTTI;

class BSPositionData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPositionData::GetRTTI() const
{
    return &BSPositionData_ms_RTTI;
}
}   // namespace ns_BSPositionData_GetRTTI

// @f4 0x141baac30  gamebryo/corelibs/nimain/BSPositionData.h:87
class BSPositionData;

bool BSPositionData_KeepForExport(const BSPositionData*)
{
    return true;
}

// @f4 0x141baac40  gamebryo/corelibs/nimain/BSPositionData.h:69
namespace ns_BSPositionData_QDataForWrite {
struct BSPositionData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    void* pData;
    void* QDataForWrite();
};

void* BSPositionData::QDataForWrite() {
    return pData;
}
}   // namespace ns_BSPositionData_QDataForWrite

// @f4 0x141baac50  gamebryo/corelibs/nimain/BSPositionData.h:73
namespace ns_BSPositionData_QSkinningDataForWrite {
struct BSPositionData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t pData;
    void* pSkinningData;
    void* QSkinningDataForWrite();
};

void* BSPositionData::QSkinningDataForWrite() {
    return pSkinningData;
}
}   // namespace ns_BSPositionData_QSkinningDataForWrite

// @f4 0x142aeef00  gamebryo/corelibs/nimain/BSPositionData.cpp:25
namespace ns_init_BSPositionData_TagS {
class BSFixedString;

extern BSFixedString BSPositionData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPositionData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPosDataFixedString()
{
    BSFixedString_ctor_char(&BSPositionData_TagS, "BSPosData");
    atexit_atonexit(atexit_BSPositionData_TagS);
}
}   // namespace ns_init_BSPositionData_TagS

// @f4 0x142aeef30  gamebryo/corelibs/nimain/BSPositionData.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPositionData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPositionData type by name.  src: STRING "BSPositionData"
void init_BSPositionData_ms_RTTI()
{
    NiRTTI_ctor(&BSPositionData_ms_RTTI, "BSPositionData", &NiExtraData_ms_RTTI);
}

// @f4 0x142bfe050
namespace ns_atexit_BSPositionData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPositionData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSPositionData_TagS() { BSFixedString_dtor(&BSPositionData_TagS); }
}   // namespace ns_atexit_BSPositionData_TagS
