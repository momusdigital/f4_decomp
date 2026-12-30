// Functions of gamebryo/corelibs/nimain/NiSwitchStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141bd5480  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:88
namespace ns_NiSwitchStringExtraData_CopyMembers {
void* NiMalloc_uint64(unsigned __int64 bytes);
struct NiSwitchStringExtraData
{
    virtual void slot0();
    void* field08;
    void* m_kName;
    unsigned int m_uiSize;
    char** strings;
    int selected;
    void NiExtraData_CopyMembers(NiSwitchStringExtraData* destination,void* cloning);
    void NiSwitchStringExtraData_CopyMembers(NiSwitchStringExtraData* destination,void* cloning);
};
void NiSwitchStringExtraData::NiSwitchStringExtraData_CopyMembers(NiSwitchStringExtraData* pDest,void* kCloning)
{
    unsigned int i;
    size_t length;
    NiExtraData_CopyMembers(pDest,kCloning);
    if(strings && m_uiSize>0)
    {
        pDest->m_uiSize=m_uiSize;
        if(selected>-1 && selected<static_cast<int>(m_uiSize))
            pDest->selected=selected;
        else pDest->selected=-1;
        pDest->strings=static_cast<char**>(NiMalloc_uint64(m_uiSize*sizeof(char*)));
        for(i=0;i<m_uiSize;++i)
        {
            if(strings[i])
            {
                length=strlen(strings[i])+1;
                pDest->strings[i]=static_cast<char*>(NiMalloc_uint64(length));
                strcpy_s(pDest->strings[i],length,strings[i]);
            }
            else pDest->strings[i]=0;
        }
    }
    else
    {
        pDest->strings=0;
        pDest->m_uiSize=0;
    }
}
}   // namespace ns_NiSwitchStringExtraData_CopyMembers

// @f4 0x141bd55a0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:136
namespace ns_NiSwitchStringExtraData_LoadBinary {
// Reference: FNV niswitchstringextradata.cpp counted link-array load; target uses x64 virtual stream Read and position accounting.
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
struct NiSwitchStringExtraData {void* field0;void* field8;void* field10;unsigned int count;void** objects;unsigned int value;void NiExtraData_LoadBinary(NiStream&);void NiSwitchStringExtraData_LoadBinary(NiStream&);};
void NiSwitchStringExtraData::NiSwitchStringExtraData_LoadBinary(NiStream& kStream){NiExtraData_LoadBinary(kStream);Load(kStream.m_pkIstr,&count,1);if(count>0){objects=(void**)NiMalloc_uint64(count*sizeof(void*));for(unsigned int i=0;i<count;++i)kStream.NiStream_LoadCString(&objects[i]);}else objects=0;Load(kStream.m_pkIstr,&value,1);}
}   // namespace ns_NiSwitchStringExtraData_LoadBinary

// @f4 0x141bd5660  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:158
void NiExtraData_LinkObject();

void NiSwitchStringExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd5670  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:163
void NiExtraData_RegisterStreamables();

void NiSwitchStringExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd5680  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:168
namespace ns_NiSwitchStringExtraData_SaveBinary {
struct NiBinaryStream{virtual void v0();virtual void v1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual void DoRead();virtual size_t Write(const void*,unsigned);size_t written;};struct NiStream{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void RegisterFixedString();virtual void RegisterSaveObject();virtual void ChangeObject();virtual void GetLinkIDFromObject();virtual void SaveLink(void*);void NiStream_SaveCString(void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;NiBinaryStream* writer;};struct NiSwitchStringExtraData{void* vtable;void* field08;void* field10;unsigned count,field1c;void** links;unsigned count28;void NiExtraData_SaveBinary(NiStream*);void NiSwitchStringExtraData_SaveBinary(NiStream*);};void NiSwitchStringExtraData::NiSwitchStringExtraData_SaveBinary(NiStream* kStream){NiExtraData_SaveBinary(kStream);NiBinaryStream* writer=kStream->writer;writer->written+=writer->Write(&count,4);for(unsigned i=0;i<count;++i)kStream->NiStream_SaveCString(links[i]);writer=kStream->writer;writer->written+=writer->Write(&count28,4);}
}   // namespace ns_NiSwitchStringExtraData_SaveBinary

// @f4 0x141bd5720  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:182
// Reference: FNV niswitchstringextradata.cpp; reference type identity unconfirmed.
struct StringData {void* field00;void* field08;void* field10;unsigned int m_uiSize;char** m_ppcStrings;int m_iType;bool NiSwitchStringExtraData_IsEqual(StringData*);};
bool StringData::NiSwitchStringExtraData_IsEqual(StringData* pkOther)

{

    if (!pkOther)

        return false;

    if (m_uiSize != pkOther->m_uiSize)

        return false;

    if (m_iType != pkOther->m_iType)

        return false;

    if ((m_ppcStrings && !pkOther->m_ppcStrings) || (!m_ppcStrings && pkOther->m_ppcStrings))

        return false;

    if (m_ppcStrings)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcStrings[i] && !pkOther->m_ppcStrings[i]) || (!m_ppcStrings[i] && pkOther->m_ppcStrings[i]))

                return false;

            if (m_ppcStrings[i] && strcmp(m_ppcStrings[i], pkOther->m_ppcStrings[i]) != 0)

                return false;

        }

    }

    return true;

}

// @f4 0x141bd5810  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:133
namespace ns_NiSwitchStringExtraData_CreateObject {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

class NiSwitchStringExtraData;

void NiExtraData_ctor(NiSwitchStringExtraData* data) throw(); // base class constructor (NiExtraData)

// src: RTTI
class NiSwitchStringExtraData
{
public:
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable and members.
    NiSwitchStringExtraData()
    {
        strings = NULL;
        count = 0;
        index = -1;
    }
    virtual void unk00();

    uint8_t  unk08[0x10];
    uint32_t count;   // 0x18
    uint32_t unk1C;
    void*    strings; // 0x20
    int32_t  index;   // 0x28
    uint32_t unk2C;
};

// Creates an empty switch string extra data in memory context 0x3C.
NiSwitchStringExtraData* NiSwitchStringExtraData_CreateObject()
{
    MemoryContextScope scope(0x3C);
    NiSwitchStringExtraData* data =
        static_cast<NiSwitchStringExtraData*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiSwitchStringExtraData), 0, false));
    if (data)
    {
        NiExtraData_ctor(data);
        data->NiSwitchStringExtraData::NiSwitchStringExtraData();
        return data;
    }
    return NULL;
}
}   // namespace ns_NiSwitchStringExtraData_CreateObject

// @f4 0x141bd58e0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:25
namespace ns_NiSwitchStringExtraData_ctor_uint {
class NiExtraData_ctor_ {
public:
    NiExtraData_ctor_() throw();
    virtual ~NiExtraData_ctor_();
    char pad[0x18];
};

class NiSwitchStringExtraData : public NiExtraData_ctor_ {
public:
    NiSwitchStringExtraData(uint32_t count, char** strings, uint32_t flag) throw();
    virtual ~NiSwitchStringExtraData();
    void SetValue(uint32_t count, char** strings, uint32_t flag) throw();

    char** stringArray;     // 0x20
};

NiSwitchStringExtraData::NiSwitchStringExtraData(uint32_t uiSize, char** ppcValue, uint32_t iIndex) throw()
{
    stringArray = 0;
    SetValue(uiSize, ppcValue, iIndex);
}
}   // namespace ns_NiSwitchStringExtraData_ctor_uint

// @f4 0x141bd5950  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:33
// src: PC_PDB_2019 0x141bd5950

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSwitchStringExtraData {
public:
    uint64_t f00[3];      // +0x00..+0x17
    unsigned int m_uiSize; // +0x18
    uint32_t pad1C;        // +0x1C
    char** m_ppcData;      // +0x20
    int m_iIndex;          // +0x28

    void SetValue(unsigned int uiSize, const char** ppcData, int iIndex);
};

// src: PC_PDB_2019 0x141bd5950
void NiSwitchStringExtraData::SetValue(unsigned int uiSize, const char** ppcData, int iIndex)
{
    for (unsigned int i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcData[i]);
    }
    NiFree(m_ppcData);

    if (ppcData && uiSize) {
        m_uiSize = uiSize;
        if (iIndex > -1 && iIndex < static_cast<int>(uiSize)) {
            m_iIndex = iIndex;
        } else {
            m_iIndex = -1;
        }
        m_ppcData = static_cast<char**>(NiMalloc(sizeof(char*) * uiSize));
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (ppcData[i]) {
                size_t stLen = strlen(ppcData[i]) + 1;
                m_ppcData[i] = static_cast<char*>(NiMalloc(stLen));
                strcpy_s(m_ppcData[i], stLen, ppcData[i]);
            } else {
                m_ppcData[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcData = 0;
        m_iIndex = -1;
    }
}

// @f4 0x141bd5a80  gamebryo/corelibs/nimain/NiSwitchStringExtraData.inl:18
namespace ns_NiSwitchStringExtraData_ctor {
struct NiSwitchStringExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiSize;
	char pad1c[0x4];
	unsigned __int64 m_ppcValue;
	unsigned int m_iIndex;
};
extern void* NiSwitchStringExtraData_vftable[];
void NiExtraData_ctor(NiSwitchStringExtraData* apThis);

NiSwitchStringExtraData* NiSwitchStringExtraData_ctor(NiSwitchStringExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = NiSwitchStringExtraData_vftable;
	apThis->m_iIndex = 0xffffffff;
	apThis->m_ppcValue = 0;
	apThis->m_uiSize = 0;
	return apThis;
}
}   // namespace ns_NiSwitchStringExtraData_ctor

// @f4 0x141bd5ac0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.inl:25
namespace ns_NiSwitchStringExtraData_dtor {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int NiSwitchStringExtraData_vftable;
void __cdecl NiFree_NiMemoryDefines(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall NiSwitchStringExtraData_dtor();
    void __thiscall NiExtraData_dtor();
};

void __thiscall NiStringsExtraData::NiSwitchStringExtraData_dtor()
{
    m_vtbl = &NiSwitchStringExtraData_vftable;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        NiFree_NiMemoryDefines(m_ppData[i]);
    NiFree_NiMemoryDefines(m_ppData);
    m_ppData = 0;
    NiExtraData_dtor();
}
}   // namespace ns_NiSwitchStringExtraData_dtor

// @f4 0x141bd5b20
namespace ns_NiSwitchStringExtraData_scalar_deleting_dtor {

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
class NiSwitchStringExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (NiExtraData_dtor).
    virtual ~NiSwitchStringExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            NiFree_NiMemoryDefines(strings[i]);
        NiFree_NiMemoryDefines(strings);
        strings = 0;
        NiExtraData_dtor(this);
    }

    NiSwitchStringExtraData* NiSwitchStringExtraData_scalar_deleting_dtor(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiSwitchStringExtraData* NiSwitchStringExtraData::NiSwitchStringExtraData_scalar_deleting_dtor(uint32_t flags)
{
    this->NiSwitchStringExtraData::~NiSwitchStringExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiSwitchStringExtraData_scalar_deleting_dtor

// @f4 0x141bd5bd0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.h:23
namespace ns_NiSwitchStringExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSwitchStringExtraData_ms_RTTI;

class NiSwitchStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSwitchStringExtraData::GetRTTI() const
{
    return &NiSwitchStringExtraData_ms_RTTI;
}
}   // namespace ns_NiSwitchStringExtraData_GetRTTI

// @f4 0x142af0150  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSwitchStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchStringExtraData type by name.  src: STRING "NiSwitchStringExtraData"
void init_NiSwitchStringExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiSwitchStringExtraData_ms_RTTI, "NiSwitchStringExtraData", &NiExtraData_ms_RTTI);
}
