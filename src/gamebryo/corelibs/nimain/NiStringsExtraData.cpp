// Functions of gamebryo/corelibs/nimain/NiStringsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "types/NiStringsExtraData.h"
#include "types/NiRTTI.h"

// @f4 0x141bd4bf0  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:117
namespace ns_NiStringsExtraData_CopyMembers {
// Reference: FNV nistringsextradata.cpp; target preserves null entries.

void* NiMalloc_uint64(unsigned __int64 bytes);
struct NiStringsExtraData
{
    virtual void slot0();
    void* field08;
    void* m_kName;
    unsigned int m_uiSize;
    char** m_ppcValue;
    void NiExtraData_CopyMembers(NiStringsExtraData* destination,void* cloning);
    void NiStringsExtraData_CopyMembers(NiStringsExtraData* destination,void* cloning);
};
void NiStringsExtraData::NiStringsExtraData_CopyMembers(NiStringsExtraData* pDest,void* kCloning)
{
    unsigned int i;
    size_t length;
    NiExtraData_CopyMembers(pDest,kCloning);
    if(m_ppcValue && m_uiSize>0)
    {
        pDest->m_uiSize=m_uiSize;
        pDest->m_ppcValue=static_cast<char**>(NiMalloc_uint64(m_uiSize*sizeof(char*)));
        for(i=0;i<m_uiSize;++i)
        {
            if(m_ppcValue[i])
            {
                length=strlen(m_ppcValue[i])+1;
                pDest->m_ppcValue[i]=static_cast<char*>(NiMalloc_uint64(length));
                strcpy_s(pDest->m_ppcValue[i],length,m_ppcValue[i]);
            }
            else pDest->m_ppcValue[i]=0;
        }
    }
    else
    {
        pDest->m_ppcValue=0;
        pDest->m_uiSize=0;
    }
}
}   // namespace ns_NiStringsExtraData_CopyMembers

// @f4 0x141bd4cf0  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:157
namespace ns_NiStringsExtraData_LoadBinary {
// Reference: saved FNV nistringsextradata.cpp nullable string-array load; stream ABI helper from task-0930; target uses x64 virtual stream Read and position accounting.
struct NiBinaryStream {virtual void slot0();virtual void slot1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual unsigned __int64 Read(void*,unsigned __int64);unsigned __int64 position;unsigned __int64 BinaryRead(void* p,unsigned __int64 bytes){unsigned __int64 read=Read(p,bytes);position+=read;return read;}};
template<class T>inline void Load(NiBinaryStream* stream,T* value,unsigned int n){stream->BinaryRead(value,n*sizeof(T));}
class NiSearchPath;
class BSFixedString;
struct NiStream {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* m_kGroups_ExtendedBuffer_Core_Buffer;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
NiSearchPath* m_pkSearchPath;
void* field318;
void* m_kObjects_m_pBase;
void* field328;
void* field330;
void* field338;
void* m_kObjectSizes_m_pBase;
void* field348;
void* field350;
void* field358;
void* m_kTopObjects_m_pBase;
void* field368;
void* field370;
void* field378;
BSFixedString* m_kFixedStrings_m_pBase;
void* field388;
void* field390;
NiBinaryStream* m_pkIstr;void NiStream_LoadCString(void**);};
extern void* NiMalloc_uint64(unsigned __int64);
struct NiStringsExtraData {void* field0;void* field8;void* field10;unsigned int count;void** objects;void NiExtraData_LoadBinary(NiStream&);void NiStringsExtraData_LoadBinary(NiStream&);};
void NiStringsExtraData::NiStringsExtraData_LoadBinary(NiStream& kStream){NiExtraData_LoadBinary(kStream);Load(kStream.m_pkIstr,&count,1);if(count>0){objects=(void**)NiMalloc_uint64(count*sizeof(void*));for(unsigned int i=0;i<count;++i){objects[i]=0;kStream.NiStream_LoadCString(&objects[i]);}}else objects=0;}
}   // namespace ns_NiStringsExtraData_LoadBinary

// @f4 0x141bd4db0  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:178
void NiExtraData_LinkObject();

void NiStringsExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd4dc0  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:183
void NiExtraData_RegisterStreamables();

void NiStringsExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd4dd0  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:188
struct SaveStream {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual int64_t Write(const void* data, uint32_t length);

    int64_t bytesWritten;
};

struct SaveContext {
    char unk00[0x3a0];
    SaveStream* stream;
};

struct ObjectList;
void NiExtraData_SaveBinary(ObjectList* list, SaveContext* context);
void NiStream_SaveCString(SaveContext* context, void* object);

struct ObjectList {
    char unk00[0x18];
    uint32_t count;
    void** objects;

    void Save(SaveContext* context);
};

// src: reasoned name (writes the base data, the object count, then each object)
void ObjectList::Save(SaveContext* context)
{
    NiExtraData_SaveBinary(this, context);
    SaveStream* stream = context->stream;
    stream->bytesWritten += stream->Write(&count, 4);
    for (uint32_t i = 0; i < count; ++i)
        NiStream_SaveCString(context, objects[i]);
}

// @f4 0x141bd4e60  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:200
struct Data { unsigned long long unk00,unk08,unk10;unsigned m_uiSize;unsigned unk1c;char** m_ppcValue;bool NiStringsExtraData_IsEqual(Data*);};
bool Data::NiStringsExtraData_IsEqual(Data* pkObject)

{

    if (!pkObject)

        return false;

    Data* pkExtra = pkObject;

    if (m_uiSize != pkExtra->m_uiSize)

        return false;

    if ((m_ppcValue && !pkExtra->m_ppcValue) || (!m_ppcValue && pkExtra->m_ppcValue))

        return false;

    if (m_ppcValue)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcValue[i] && !pkExtra->m_ppcValue[i]) || (!m_ppcValue[i] && pkExtra->m_ppcValue[i]))

            {

                return false;

            }

            if (m_ppcValue[i] && strcmp(m_ppcValue[i], pkExtra->m_ppcValue[i]) != 0)

                return false;

        }

    }

    return true;

}

// @f4 0x141bd4f40  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:153
namespace ns_NiStringsExtraData_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The extra-data base part; its constructor is the shared one.  src: RTTI NiExtraData
struct ExtraDataBase {
    void** vtable;
    char unknown008[0x10];
};

void NiExtraData_ctor(ExtraDataBase* base) throw();

// src: RTTI NiStringsExtraData
extern void* NiStringsExtraData_vftable[];

// A count and an array of values.  src: RTTI NiStringsExtraData
struct NiStringsExtraData : ExtraDataBase {
    NiStringsExtraData()
    {
        NiExtraData_ctor(this);
        vtable = NiStringsExtraData_vftable;
        values = 0;
        count = 0;
    }

    uint32_t count;
    void* values;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiStringsExtraData with the thread context set to 0x3c.
NiStringsExtraData* NiStringsExtraData_CreateObject()
{
    ContextScope scope(0x3c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiStringsExtraData), 0, false);
    if (memory)
        return new (memory) NiStringsExtraData();
    return nullptr;
}
}   // namespace ns_NiStringsExtraData_CreateObject

// @f4 0x141bd5000  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:24
namespace ns_NiStringsExtraData_ctor_uint {
struct NiStringsExtraData;

struct NiStringsExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiSize;
	char pad1c[0x4];
	unsigned __int64 m_ppcValue;
};

extern void* NiStringsExtraData_vftable[];
void NiExtraData_ctor();
void NiStringsExtraData_SetArray(NiStringsExtraData*, unsigned int, unsigned __int64);

NiStringsExtraData* NiStringsExtraData_ctor_uint(NiStringsExtraData* apThis, unsigned int uiSize, unsigned __int64 ppcValue)
{
	NiExtraData_ctor();
	apThis->pVtable = NiStringsExtraData_vftable;
	apThis->m_ppcValue = 0;
	apThis->m_uiSize = 0;
	NiStringsExtraData_SetArray(apThis, (unsigned int)uiSize, ppcValue);
	return apThis;
}
}   // namespace ns_NiStringsExtraData_ctor_uint

// @f4 0x141bd5060  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:32
// src: PC_PDB_2019 0x141bd5060

extern void* NiMalloc(size_t stSizeInBytes);
extern void NiFree(void* pvMem);



void NiStringsExtraData::SetArray(uint32_t uiSize, const char** ppcValue) {
    for (uint32_t i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcValue[i]);
    }
    NiFree(m_ppcValue);

    if (ppcValue && uiSize) {
        m_uiSize = uiSize;
        m_ppcValue = (char**)NiMalloc(sizeof(char*) * uiSize);
        for (uint32_t i = 0; i < uiSize; ++i) {
            if (ppcValue[i]) {
                size_t len = strlen(ppcValue[i]) + 1;
                m_ppcValue[i] = (char*)NiMalloc(len);
                strcpy_s(m_ppcValue[i], len, ppcValue[i]);
            } else {
                m_ppcValue[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcValue = 0;
    }
}

// @f4 0x141bd5160  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:75
namespace ns_NiStringsExtraData_SetValue {
void NiFree(void* memory);
void* NiMalloc_uint64(size_t size);

struct NiStringsExtraData {
    bool NiStringsExtraData_SetValue(uint32_t index, const char* name);

    uint8_t unk00[0x18];
    uint32_t m_uiSize;
    uint32_t unk1c;
    char** m_ppcValue;
};

// Replaces the name at index with a copy of name.
bool NiStringsExtraData::NiStringsExtraData_SetValue(uint32_t uiIndex, const char* pcValue) {
    if (uiIndex < m_uiSize) {
        if (m_ppcValue[uiIndex]) {
            NiFree(m_ppcValue[uiIndex]);
            m_ppcValue[uiIndex] = 0;
        }
        if (pcValue && strlen(pcValue)) {
            size_t size = strlen(pcValue) + 1;
            m_ppcValue[uiIndex] = static_cast<char*>(NiMalloc_uint64(size));
            strcpy_s(m_ppcValue[uiIndex], size, pcValue);
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiStringsExtraData_SetValue

// @f4 0x141bd5250  gamebryo/corelibs/nimain/NiStringsExtraData.inl:18
namespace ns_NiStringsExtraData_ctor {
extern void* NiStringsExtraData_vftable[];struct NiStringsExtraData{void* vtable;void* field8;void* field10;unsigned count;void* data;void NiExtraData_ctor();NiStringsExtraData* NiStringsExtraData_ctor();};NiStringsExtraData* NiStringsExtraData::NiStringsExtraData_ctor(){NiExtraData_ctor();vtable=NiStringsExtraData_vftable;data=0;count=0;return this;}
}   // namespace ns_NiStringsExtraData_ctor

// @f4 0x141bd5280  gamebryo/corelibs/nimain/NiStringsExtraData.inl:24
namespace ns_NiStringsExtraData_dtor {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int NiStringsExtraData_vftable;
void __cdecl NiFree_NiMemoryDefines(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall NiStringsExtraData_dtor();
    void __thiscall NiExtraData_dtor();
};

void __thiscall NiStringsExtraData::NiStringsExtraData_dtor()
{
    m_vtbl = &NiStringsExtraData_vftable;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        NiFree_NiMemoryDefines(m_ppData[i]);
    NiFree_NiMemoryDefines(m_ppData);
    m_ppData = 0;
    NiExtraData_dtor();
}
}   // namespace ns_NiStringsExtraData_dtor

// @f4 0x141bd52e0
namespace ns_NiStringsExtraData_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class NiExtraData;

void NiFree_NiMemoryDefines(void* memory);
void NiExtraData_dtor(NiExtraData* data);

// Named data attached to a scene-graph object (base of the extra-data types).
class NiExtraData
{
public:
    virtual void Slot00();

    uint8_t unk08[0x10];
};

// Extra data holding a list of strings selected by index.  src: RTTI
class NiStringsExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (NiExtraData_dtor).
    virtual ~NiStringsExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            NiFree_NiMemoryDefines(strings[i]);
        NiFree_NiMemoryDefines(strings);
        strings = 0;
        NiExtraData_dtor(this);
    }

    NiStringsExtraData* NiStringsExtraData_scalar_deleting_dtor(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiStringsExtraData* NiStringsExtraData::NiStringsExtraData_scalar_deleting_dtor(uint32_t flags)
{
    this->NiStringsExtraData::~NiStringsExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiStringsExtraData_scalar_deleting_dtor

// @f4 0x141bd5390  gamebryo/corelibs/nimain/NiStringsExtraData.h:23
namespace ns_NiStringsExtraData_GetRTTI {
extern const NiRTTI NiStringsExtraData_ms_RTTI;

class NiStringsExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringsExtraData::GetRTTI() const
{
    return &NiStringsExtraData_ms_RTTI;
}
}   // namespace ns_NiStringsExtraData_GetRTTI

// @f4 0x142af0130  gamebryo/corelibs/nimain/NiStringsExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringsExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringsExtraData type by name.  src: STRING "NiStringsExtraData"
void init_NiStringsExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiStringsExtraData_ms_RTTI, "NiStringsExtraData", &NiExtraData_ms_RTTI);
}
