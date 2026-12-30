// Functions of bsshader/BSShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "types/BSShaderMaterial.h"

// @f4 0x14283ab50  bsshader/BSShaderMaterial.cpp:54
namespace ns_BSShaderMaterial_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// The settings a shader draws with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    BSShaderMaterial();

    virtual ~BSShaderMaterial();
    NiPoint2 texCoordOffset[2];
    NiPoint2 texCoordScale[2];
    int32_t hashKey;
    uint32_t uniqueCode;
};

// src: modding community (Buffout 4 PDB)
BSShaderMaterial::BSShaderMaterial() : hashKey(-1), uniqueCode(0)
{
    texCoordOffset[0].x = 0.0f;
    texCoordOffset[0].y = 0.0f;
    texCoordOffset[1].x = 0.0f;
    texCoordOffset[1].y = 0.0f;
    texCoordScale[0].x = 1.0f;
    texCoordScale[1].x = 1.0f;
    texCoordScale[0].y = 1.0f;
    texCoordScale[1].y = 1.0f;
}
}   // namespace ns_BSShaderMaterial_ctor

// @f4 0x14283aba0  bsshader/BSShaderMaterial.cpp:69
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSShaderMaterial_vftable[];
}

void BSShaderMaterial_dtor(void* self)
{
    *(void**)self = BSShaderMaterial_vftable;
}

// @f4 0x14283ac80  bsshader/BSShaderMaterial.cpp:86
namespace ns_BSShaderMaterial_Create {
// src: PC_PDB_2019 0x14283ac80 (BSShaderMaterial::Create, BSShader/BSShaderMaterial.cpp): makes a new default material.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();   // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();   // MemoryManager::Allocate

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* p);

    BSShaderMaterial() : uiHashKey(0xffffffff), uiUniqueCode(0)
    {
        kTexCoordOffset[0].x = 0.0f;
        kTexCoordOffset[0].y = 0.0f;
        kTexCoordOffset[1].x = 0.0f;
        kTexCoordOffset[1].y = 0.0f;
        kTexCoordScale[0].x = 1.0f;
        kTexCoordScale[1].x = 1.0f;
        kTexCoordScale[0].y = 1.0f;
        kTexCoordScale[1].y = 1.0f;
    }

    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;

    NiPoint2 kTexCoordOffset[2];   // 0c
    NiPoint2 kTexCoordScale[2];    // 1c
    unsigned int uiHashKey;        // 2c
    unsigned int uiUniqueCode;     // 30
};

BSShaderMaterial* BSShaderMaterial::Create() const
{
    MemoryContextScope scope(0x1c);
    return new BSShaderMaterial;
}
}   // namespace ns_BSShaderMaterial_Create

// @f4 0x14283ad60  bsshader/BSShaderMaterial.cpp:97
struct RecordPayload
{
    uint32_t firstWordPair[2];
    uint32_t secondWordPair[2];
    uint32_t thirdWordPair[2];
    uint32_t fourthWordPair[2];
};

struct Record
{
    uint32_t header[3];
    RecordPayload payload;
};

void BSShaderMaterial_CopyMembers(Record* destination, const Record& source)
{
    memcpy(destination->payload.firstWordPair, source.payload.firstWordPair, sizeof(source.payload.firstWordPair));
    memcpy(destination->payload.secondWordPair, source.payload.secondWordPair, sizeof(source.payload.secondWordPair));
    memcpy(destination->payload.thirdWordPair, source.payload.thirdWordPair, sizeof(source.payload.thirdWordPair));
    memcpy(destination->payload.fourthWordPair, source.payload.fourthWordPair, sizeof(source.payload.fourthWordPair));
}

// @f4 0x14283ad90  bsshader/BSShaderMaterial.cpp:127
namespace ns_BSShaderMaterial_ComputeCRC32 {
class BSShaderMaterial;
struct Localm28;

#pragma pack(push, 1)
class BSShaderMaterial
{

public:
	virtual void V0();
	virtual void Create();
	virtual void CopyMembers();
	virtual void ComputeCRC32();
	virtual void GetDefault();
	virtual void GetFeature();
	virtual unsigned int GetType();
	char pad08[0x4];
	unsigned __int64 uc;
	char pad14[0x8];
	unsigned __int64 u1c;
};
#pragma pack(pop)

struct Localm28
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

void BSCRC32_GenerateCRC_2(void*, unsigned int, unsigned int);
void BSCRC32_GenerateCRC(void*, void*, unsigned int, unsigned int);

unsigned int BSShaderMaterial_ComputeCRC32(BSShaderMaterial* apThis, unsigned int auiArg1)
{
	Localm28 db;
	db.u10 = auiArg1;
	db.u14 = 0;
	db.u0 = apThis->uc;
	db.u8 = apThis->u1c;
	unsigned int r0 = apThis->GetType();
	unsigned int uiHash;
	BSCRC32_GenerateCRC_2(&uiHash, r0, 0);
	unsigned int uiResult;
	BSCRC32_GenerateCRC(&uiResult, &db, 0x18, uiHash);
	return uiResult;
}
}   // namespace ns_BSShaderMaterial_ComputeCRC32

// @f4 0x14283adf0  bsshader/BSShaderMaterial.cpp:77
namespace ns_BSShaderMaterial_GetDefault {
extern void* BSShaderMaterial_pDefault;

void* BSShaderMaterial_GetDefault()
{
    return BSShaderMaterial_pDefault;
}
}   // namespace ns_BSShaderMaterial_GetDefault

// @f4 0x14283ae00  bsshader/BSShaderMaterial.cpp:30
namespace ns_BSShaderMaterial_CreateDefault {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    int m30; // +0x30
};

extern unsigned char BSShaderMaterial_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSShaderMaterial_pDefault;
void* BSMaterialManager_RegisterMaterial(void*, void*, int, int);

void BSShaderMaterial_CreateDefault()
{
    StackObj20 def;
    if (BSShaderMaterial_pDefault == 0)
    {
        def.m8 = 0;
        def.m30 = 0;
        def.m10 = 0;
        def.m0 = BSShaderMaterial_vftable;
        def.m18 = 0;
        def.m2c = 0xffffffff;
        def.m1c = 0x3f800000;
        def.m24 = 0x3f800000;
        def.m20 = 0x3f800000;
        def.m28 = 0x3f800000;
        BSShaderMaterial_pDefault = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, &def, 0, 0);
    }
}
}   // namespace ns_BSShaderMaterial_CreateDefault

// @f4 0x14283ae80  bsshader/BSShaderMaterial.cpp:43

extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSShaderMaterial_pDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSShaderMaterial::DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, BSShaderMaterial_pDefault);
    BSShaderMaterial_pDefault = 0;
}


// @f4 0x14283aeb0  bsshader/BSShaderMaterial.cpp:106
class BSShaderMaterial;

bool BSShaderMaterial_DoIsCopy(const BSShaderMaterial*)
{
    return true;
}

// @f4 0x14283aec0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-24 handle for the object and value.
uint32_t BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer(Object* aData, uint32_t aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, aData, 24, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer

// @f4 0x14283aef0  bscore/BSCRC32.h:71
namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x18-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24(const void* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC(&uiCRC, aData, 0x18, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24

// @f4 0x14283af20
namespace ns_BSShaderMaterial_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSShaderMaterial, vtable slot 0 is its scalar deleting destructor)
class BSShaderMaterial
{
public:
	virtual ~BSShaderMaterial() {}

	void* BSShaderMaterial_scalar_deleting_dtor(unsigned int flags);
};

void* BSShaderMaterial::BSShaderMaterial_scalar_deleting_dtor(unsigned int flags)
{
	this->BSShaderMaterial::~BSShaderMaterial();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSShaderMaterial_scalar_deleting_dtor

// @f4 0x14283afa0  bsshader/BSShaderMaterial.h:78
namespace ns_BSShaderMaterial_GetFeature {
class BSShaderMaterial;

int BSShaderMaterial_GetFeature(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSShaderMaterial_GetFeature

// @f4 0x14283afb0  bsshader/BSShaderMaterial.h:79
namespace ns_BSShaderMaterial_GetType {
class BSShaderMaterial;

int BSShaderMaterial_GetType(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSShaderMaterial_GetType

// @f4 0x14283afc0  bsshader/BSShaderMaterial.h:82
namespace ns_BSShaderMaterial_ReceiveValuesFromRootMaterial {
class BSShaderProperty;

class BSShaderMaterial {
public:
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* property);
};

// src: RTTI identifies the owner. The modding community documents this BSShaderMaterial slot.
void BSShaderMaterial::ReceiveValuesFromRootMaterial(BSShaderProperty* apProp)
{
}
}   // namespace ns_BSShaderMaterial_ReceiveValuesFromRootMaterial

// @f4 0x142b4be20  bsshader/BSShaderMaterial.cpp:23
class BSFixedString;

extern BSFixedString BSShaderMaterialExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSShaderMaterialExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeSMEDFixedString()
{
    BSFixedString_ctor_char(&BSShaderMaterialExtraData_TagS, "SMED");
    atexit_atonexit(atexit_BSShaderMaterialExtraData_TagS);
}

// @f4 0x142b4be50  bsshader/BSShaderMaterial.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderMaterialExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderMaterialExtraData type by name.  src: STRING "BSShaderMaterialExtraData"
void init_BSShaderMaterialExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderMaterialExtraData_ms_RTTI, "BSShaderMaterialExtraData", &NiExtraData_ms_RTTI);
}

// @f4 0x142c094b0
namespace ns_atexit_BSShaderMaterialExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSShaderMaterialExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSShaderMaterialExtraData_TagS() { BSFixedString_dtor(&BSShaderMaterialExtraData_TagS); }
}   // namespace ns_atexit_BSShaderMaterialExtraData_TagS
