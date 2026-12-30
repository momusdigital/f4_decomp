// Functions of bsshader/shaders/BSSkyShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/FixedString.h"
#include "fields/BSSkyShaderProperty.h"

// @f4 0x14287beb0  bsshader/shaders/BSSkyShaderProperty.cpp:150
namespace ns_BSSkyShaderProperty_CreateClone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSSkyShaderProperty@@); the fields this function copies
struct BSSkyShaderProperty {
    uint8_t unk00[8];
};

BSSkyShaderProperty* BSSkyShaderProperty_ctor(void* memory);   // the constructor; returns the object
void BSSkyShaderProperty_CopyMembers(BSSkyShaderProperty* object, BSSkyShaderProperty* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSSkyShaderProperty's vtable) and Gamebryo (CreateClone): a new BSSkyShaderProperty on the engine heap (0xb0 bytes) with the base members copied.
BSSkyShaderProperty* CreateClone(BSSkyShaderProperty* object, NiCloningProcess& arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSSkyShaderProperty* clone = memory ? BSSkyShaderProperty_ctor(memory) : 0;
    BSSkyShaderProperty_CopyMembers(object, clone, arCloneData);
    return clone;
}
}   // namespace ns_BSSkyShaderProperty_CreateClone

// @f4 0x14287bf40  bsshader/shaders/BSSkyShaderProperty.cpp:161
namespace ns_BSSkyShaderProperty_CopyMembers {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};

void BSShaderProperty_CopyMembers();

int BSSkyShaderProperty_CopyMembers(__int64 obj, __int64 pDest)
{
    __int64 ptr2;
    __int64 ptr3;
    int value;
    BSShaderProperty_CopyMembers();
    __int64 cursor = obj + 128;
    __int64 count = 3;
    __int64 ptr = pDest - obj;
    do {
        ptr2 = *(__int64*)cursor;
        ptr3 = *(__int64*)(ptr + cursor);
        if (ptr2 != ptr3) {
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)(ptr3 + 8));
            }
            *(__int64*)cursor = ptr3;
            if (ptr2 != 0) {
                value = _InterlockedDecrement((long*)(ptr2 + 8));
                if (value == 0) {
                    ((NiRefObject*)ptr2)->DeleteThis();
                }
            }
        }
        cursor = cursor + 8;
        count = count - 1;
    } while (count != 0);
    *(int *)&((fields::BSSkyShaderProperty *)pDest)->fBlendValue = (unsigned int)*(int *)&((fields::BSSkyShaderProperty *)obj)->fBlendValue;
    unsigned int result = ((fields::BSSkyShaderProperty *)obj)->SkyObjectType;
    ((fields::BSSkyShaderProperty *)pDest)->SkyObjectType = result;
    return result;
}
}   // namespace ns_BSSkyShaderProperty_CopyMembers

// @f4 0x14287bfe0  bsshader/shaders/BSSkyShaderProperty.cpp:26
namespace ns_BSSkyShaderProperty_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Seek(); virtual void GetPosition(); virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void SkyShaderLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

// src: reasoned layout from this function: the load-time scratch data (built by BSShaderMaterial_ctor, destroyed by
// BSShaderMaterial_dtor)
struct SkyShaderLoadData {
    uint8_t unk00[0x40];
};

// src: RTTI (.?AVBSSkyShaderProperty@@, a BSShaderProperty); the fields this function loads
struct BSSkyShaderProperty {
    uint8_t unk00[0x98];
    uint8_t name[8];        // 98 (a BSFixedString)
    uint8_t unkA0[4];
    uint16_t usCloudLayer;    // A4
    uint8_t unkA6[2];
    uint32_t SkyObjectType;       // A8 (3: clouds, numbered as they load)
};

extern uint32_t BSSkyShaderProperty_uiCurrentCloudLayer;   // the next cloud number
void BSShaderMaterial_ctor(SkyShaderLoadData* data) throw();                                                 // builds the scratch data
void BSShaderMaterial_dtor(SkyShaderLoadData* data) throw();                                                 // destroys it
void BSShaderProperty_LoadBinary_BSShaderMaterial(BSSkyShaderProperty* property, NiStream& stream, SkyShaderLoadData* data) throw();  // BSShaderProperty's load
void NiStream_LoadCStringAsFixedString(NiStream& stream, void* name) throw();                                     // loads a fixed string
void BSShaderProperty_SetMaterial(BSSkyShaderProperty* property, SkyShaderLoadData* data, uint32_t flags) throw();  // finishes the load

// src: RTTI (slot 27 of BSSkyShaderProperty's vtable) and Gamebryo (LoadBinary): the base property, the texture
// name and the sky type; clouds get the next cloud number.
void LoadBinary(BSSkyShaderProperty* property, NiStream& kStream)
{
    SkyShaderLoadData mat;
    BSShaderMaterial_ctor(&mat);
    BSShaderProperty_LoadBinary_BSShaderMaterial(property, kStream, &mat);
    NiStream_LoadCStringAsFixedString(kStream, property->name);
    SkyShaderLoadBinary(kStream, property->SkyObjectType);
    if (property->SkyObjectType == 3) {
        property->usCloudLayer = static_cast<uint16_t>(BSSkyShaderProperty_uiCurrentCloudLayer++);
    }
    BSShaderProperty_SetMaterial(property, &mat, 0);
    BSShaderMaterial_dtor(&mat);
}
}   // namespace ns_BSSkyShaderProperty_LoadBinary

// @f4 0x14287c090  bsshader/shaders/BSSkyShaderProperty.cpp:39
void BSShaderProperty_LinkObject();

void BSSkyShaderProperty_LinkObject(void)
{
    BSShaderProperty_LinkObject();
    return;
}

// @f4 0x14287c0a0  bsshader/shaders/BSSkyShaderProperty.cpp:44
void BSShaderProperty_RegisterStreamables();

void BSSkyShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}

// @f4 0x14287c0b0  bsshader/shaders/BSSkyShaderProperty.cpp:49
namespace ns_BSSkyShaderProperty_SaveBinary {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    char unknown[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct BSSkyShaderProperty {
    char unknown0[0x98];
    const char* name;
    char unknown1[8];
    uint32_t propertyValue;

    void SaveBinary(NiStream& stream);
};

void BSShaderProperty_SaveBinary(BSSkyShaderProperty* property, NiStream* stream);
const char* BSFixedString_QString(const char* const* name);
void NiStream_SaveCString(NiStream* stream, const char* name);

void BSSkyShaderProperty::SaveBinary(NiStream& kStream)
{
    BSShaderProperty_SaveBinary(this, &kStream);
    NiStream_SaveCString(&kStream, BSFixedString_QString(&name));
    NiBinaryStream* output = kStream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&propertyValue, sizeof(propertyValue));
}
}   // namespace ns_BSSkyShaderProperty_SaveBinary

// @f4 0x14287c110  bsshader/shaders/BSSkyShaderProperty.cpp:56
void BSShaderProperty_IsEqual();

void BSSkyShaderProperty_IsEqual(void)
{
    BSShaderProperty_IsEqual();
    return;
}

// @f4 0x14287c120  bsshader/shaders/BSSkyShaderProperty.cpp:19
namespace ns_BSSkyShaderProperty_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSSkyShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0xb0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0xb0, 0, false);
    if (obj) {
        return BSSkyShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSSkyShaderProperty_CreateObject

// @f4 0x14287c260  bsshader/shaders/BSSkyShaderProperty.cpp:77
namespace ns_BSSkyShaderProperty_ctor {
class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

inline void Release(NiRefObject* p) throw()
{
    if (p)
    {
        unsigned newRefCount = (unsigned)_InterlockedDecrement(&p->refCount);
        if (newRefCount == 0)
            p->DeleteThis();
    }
}

extern "C" unsigned NiColorA_WHITE;
extern "C" unsigned NiColorA_WHITE_g;
extern "C" unsigned NiColorA_WHITE_b;
extern "C" unsigned NiColorA_WHITE_a;

void BSFixedString_ctor(void* self) throw();

class BSShaderProperty_ctor_
{
public:
    BSShaderProperty_ctor_() throw();
    virtual ~BSShaderProperty_ctor_() throw();
    char pad[0x70 - 8];
};

class BSSkyShaderProperty : public BSShaderProperty_ctor_
{
public:
    BSSkyShaderProperty();
    virtual ~BSSkyShaderProperty() throw();

    uint32_t color[4];                         // 0x70
    NiRefObject* textures[3];     // 0x80
    FixedString name;             // 0x98
    uint32_t fBlendValue;
    uint16_t usCloudLayer;
    uint16_t pad_a6;
    uint32_t SkyObjectType;
};

BSSkyShaderProperty::BSSkyShaderProperty()  // src: PC_PDB_2019 0x14287c260
{
    color[0] = 0; color[1] = 0; color[2] = 0; color[3] = 0;
    NiRefObject** tex = textures;
    tex[0] = 0;
    tex[1] = 0;
    tex[2] = 0;
    BSFixedString_ctor(&name);
    fBlendValue = 0;
    SkyObjectType = 8;
    usCloudLayer = 0;
    color[0] = NiColorA_WHITE;
    color[1] = NiColorA_WHITE_g;
    color[2] = NiColorA_WHITE_b;
    color[3] = NiColorA_WHITE_a;
    for (int i = 0; i < 3; ++i)
    {
        NiRefObject* p = textures[i];
        if (p)
        {
            textures[i] = 0;
            Release(p);
        }
    }
}
}   // namespace ns_BSSkyShaderProperty_ctor

// @f4 0x14287c330  bsshader/shaders/BSSkyShaderProperty.cpp:91
namespace ns_BSSkyShaderProperty_dtor {
struct BSSkyShaderProperty;
struct Object2;
struct NiRefObject;
struct Object4;
struct Object5;

struct BSSkyShaderProperty
{
    void* m0;
    uint8_t pad8[0x78];
    unsigned char m80;
    uint8_t pad81[0x17];
    unsigned char m98;
    uint8_t pad99[0x7];
    int fBlendValue;
    unsigned short usCloudLayer;
    uint8_t pada6[0x2];
    int SkyObjectType;
};

struct Object2
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

extern unsigned char BSSkyShaderProperty_vftable[];
void BSFixedString_dtor(void*);
void BSShaderProperty_dtor(BSSkyShaderProperty*);

void BSSkyShaderProperty_dtor(BSSkyShaderProperty* apArg1)
{
    int zero = 0;
    apArg1->SkyObjectType = 8;
    apArg1->m0 = BSSkyShaderProperty_vftable;
    apArg1->fBlendValue = zero;
    apArg1->usCloudLayer = (unsigned short)zero;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x80);
    uintptr_t count = (uintptr_t)zero + 3;
    do
    {
        if (cur->m0 != 0)
        {
            NiRefObject* value = cur->m0;
            cur->m0 = 0;
            long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
            if (refCount == 0)
            {
                value->DeleteThis();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        count = count - 1;
    } while (count != 0);
    Object4* cur2 = (Object4*)((uint8_t*)apArg1 + 0x98);
    BSFixedString_dtor(cur2);
    int count2 = 2;
    do
    {
        Object4* value2 = (Object4*)((uint8_t*)cur2 - 0x8);
        if (value2->m0 != 0)
        {
            Object5* ptr = value2->m0;
            long refCount2 = _InterlockedDecrement((long*)&ptr->m_uiRefCount);
            if (refCount2 == 0)
            {
                ptr->DeleteThis();
            }
        }
        cur2 = value2;
        count2 = count2 - 1;
    } while (count2 >= 0);
    BSShaderProperty_dtor(apArg1);
}
}   // namespace ns_BSSkyShaderProperty_dtor

// @f4 0x14287c3f0  bsshader/shaders/BSSkyShaderProperty.cpp:104
class BSSkyShaderProperty;

unsigned int BSSkyShaderProperty_QShader(const BSSkyShaderProperty*)
{
    return 7u;
}

// @f4 0x14287c620  bsshader/shaders/BSSkyShaderProperty.cpp:258
struct SkyTexture;
class SkyTextureVisitor {
public:
    virtual void Slot0();
    virtual int Visit(SkyTexture* texture);
};

struct SkyShaderProperty {
    char base[0x80];
    SkyTexture* textures[3];
};

int BSSkyShaderProperty_ForEachTexture(SkyShaderProperty* property, SkyTextureVisitor* visitor)
{
    int status;
    for (int i = 0; i < 3; ++i) {
        status = visitor->Visit(property->textures[i]);
        if (status <= 0)
            break;
    }
    return status;
}

// @f4 0x14287c680  bsshader/shaders/BSSkyShaderProperty.cpp:19
// Same code as 0x14019c020 (matched). Original name unknown.
void BSSkyShaderProperty_CreateObject();

void CreateNS_BSSkyShaderProperty_Create(void)
{
    BSSkyShaderProperty_CreateObject();
    return;
}

// @f4 0x14287c690
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSkyShaderProperty_dtor(void*, int);

void* BSSkyShaderProperty_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSkyShaderProperty_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14287c6f0  bsshader/shaders/BSSkyShaderProperty.h:65
namespace ns_BSSkyShaderProperty_GetBaseTexture {
class NiTexture;
struct BSSkyShaderProperty {
    uint8_t pad0[0x80];
    void* field;
};

void* BSSkyShaderProperty_GetBaseTexture(const BSSkyShaderProperty* obj)
{
    return obj->field;
}
}   // namespace ns_BSSkyShaderProperty_GetBaseTexture

// @f4 0x14287c700  bsshader/shaders/BSSkyShaderProperty.h:30
namespace ns_BSSkyShaderProperty_GetRTTI {
class NiRTTI;
class BSSkyShaderProperty;
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSSkyShaderProperty_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSSkyShaderProperty_GetRTTI(const BSSkyShaderProperty*)
{
    return &BSSkyShaderProperty_ms_RTTI;
}
}   // namespace ns_BSSkyShaderProperty_GetRTTI

// @f4 0x14287c710  bsshader/shaders/BSSkyShaderProperty.h:95
namespace ns_BSSkyShaderProperty_GetVCOnly {
struct BSSkyShaderProperty {
    char pad00[0xa8];
    uint32_t SkyObjectType;  // A8
    bool GetVCOnly();
};

// True when the state at +0xa8 is 2 or 4.
bool BSSkyShaderProperty::GetVCOnly()
{
    return ((SkyObjectType - 2) & ~2u) == 0;
}
}   // namespace ns_BSSkyShaderProperty_GetVCOnly

// @f4 0x142b4df00  bsshader/shaders/BSSkyShaderProperty.cpp:71
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkyShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkyShaderProperty type by name.  src: STRING "BSSkyShaderProperty"
void init_BSSkyShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSSkyShaderProperty_ms_RTTI, "BSSkyShaderProperty", &BSShaderProperty_ms_RTTI);
}
