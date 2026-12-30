// Functions of gamebryo/corelibs/nianimation/BSTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "shared/Pointer.h"
#include "fields/BSTreadTransfInterpolator.h"
#include "types/NiFloatData.h"
#include "BSFixedString.h"
#include "types/NiStream.h"
#include "types/NiQuatTransform.h"
#include "shared/NiAnimationKey.h"

// @f4 0x141c49c10  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:76
void NiKeyBasedInterpolator_LinkObject();

void BSTreadTransfInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c49c20  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:86
namespace ns_BSTreadTransfInterpolator_RegisterStreamables {



// src: reasoned layout from this function: one 0x48-byte tread, its name at +0x40
struct LinkInfo {
    uint8_t unk00[0x40];
    BSFixedString* nameStorage[1];  // 40 (a BSFixedString)
};

// src: RTTI (.?AVBSTreadTransfInterpolator@@, a NiKeyBasedInterpolator); fields from this function
struct BSTreadTransfInterpolator {
    uint8_t unk00[0x18];
    LinkInfo* Links;    // 18
    uint32_t uiNumLinks;   // 20
    uint32_t fCurrLerp;
    void* unk28;
    NiFloatData* spLerpData;       // 30
};

bool NiKeyBasedInterpolator_RegisterStreamables(BSTreadTransfInterpolator* interpolator, NiStream& stream);  // the base RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSTreadTransfInterpolator) and RTTI.
// Registers the base part, every tread's name, and the data.
bool RegisterStreamables(BSTreadTransfInterpolator* interpolator, NiStream& arStream)
{
    bool result = NiKeyBasedInterpolator_RegisterStreamables(interpolator, arStream);
    if (result) {
        for (unsigned int i = 0; i < interpolator->uiNumLinks; ++i) {
            arStream.RegisterFixedString(*reinterpret_cast<BSFixedString*>(interpolator->Links[i].nameStorage));
        }
        if (interpolator->spLerpData) {
            interpolator->spLerpData->RegisterStreamables(arStream);
        }
    }
    return result;
}
}   // namespace ns_BSTreadTransfInterpolator_RegisterStreamables

// @f4 0x141c49cb0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:106
namespace ns_BSTreadTransfInterpolator_SaveBinary {
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveRef(void* object);

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t unk108, unk110, unk118, unk120;
    uint64_t unk128, unk130, unk138, unk140;
    uint64_t unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0;
    uint64_t unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200;
    uint64_t unk208, unk210, unk218, unk220;
    uint64_t unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280;
    uint64_t unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0;
    uint64_t unk2c8, unk2d0, unk2d8, unk2e0;
    uint64_t unk2e8, unk2f0, unk2f8, unk300;
    uint64_t unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340;
    uint64_t unk348, unk350, unk358, unk360;
    uint64_t unk368, unk370, unk378, unk380;
    uint64_t unk388, unk390, unk398;
    NiBinaryStream* m_pkOstr;
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->m_pkOstr;
    writer->m_uiAbsoluteCurrentPos += writer->Write(buffer, size);
}


struct LinkInfo {
    NiQuatTransform first;
    NiQuatTransform second;
    uint64_t third;
};

// src: RTTI
class BSTreadTransfInterpolator;
void NiKeyBasedInterpolator_SaveBinary(BSTreadTransfInterpolator* self, NiStream* stream);
void NiStream_SaveFixedString(NiStream* stream, uint64_t* value);
void NiQuatTransform_SaveBinary(NiQuatTransform* part, NiStream* stream);

// src: RTTI
class BSTreadTransfInterpolator {
public:
    uint64_t unk00, unk08, unk10;
    LinkInfo* items;
    uint32_t itemCount;
    uint32_t fCurrLerp;
    uint64_t unk28;
    NiFloatData* target;

    void SaveBinary(NiStream& stream);
};

void BSTreadTransfInterpolator::SaveBinary(NiStream& arStream)
{
    NiKeyBasedInterpolator_SaveBinary(this, &arStream);
    WriteBytes(&arStream, &itemCount, 4);
    for (uint32_t i = 0; i < itemCount; i++) {
        NiStream_SaveFixedString(&arStream, &items[i].third);
        NiQuatTransform_SaveBinary(&items[i].first, &arStream);
        NiQuatTransform_SaveBinary(&items[i].second, &arStream);
    }
    arStream.SaveRef(target);
}
}   // namespace ns_BSTreadTransfInterpolator_SaveBinary

// @f4 0x141c49d80  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:128
void NiKeyBasedInterpolator_IsEqual();

void BSTreadTransfInterpolator_IsEqual(void)
{
    NiKeyBasedInterpolator_IsEqual();
    return;
}

// @f4 0x141c4a170  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:31
namespace ns_BSTreadTransfInterpolator_ctor {
struct BSTreadTransfInterpolator
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 Links;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 spLerpData;
};
extern void* BSTreadTransfInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor(BSTreadTransfInterpolator* apThis);

BSTreadTransfInterpolator* BSTreadTransfInterpolator_ctor(BSTreadTransfInterpolator* apThis)
{
	NiKeyBasedInterpolator_ctor(apThis);
	apThis->pVtable = BSTreadTransfInterpolator_vftable;
	apThis->Links = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->spLerpData = 0;
	return apThis;
}
}   // namespace ns_BSTreadTransfInterpolator_ctor

// @f4 0x141c4a1b0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:36
extern uint8_t BSTreadTransfInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

uint64_t *
BSTreadTransfInterpolator_ctor_uint(uint64_t *self,uint32_t auiNumLinks,uint64_t apLinks,int64_t apLerpData)

{
  NiKeyBasedInterpolator_ctor();
  *self = (uint64_t)BSTreadTransfInterpolator_vftable;
  self[3] = apLinks;
  *(uint64_t *)((int64_t)self + 0x24) = 0;
  ((fields::BSTreadTransfInterpolator *)self)->uiLastLerpIdx = 0;
  *(uint32_t *)(self + 4) = auiNumLinks;
  self[6] = apLerpData;
  if (apLerpData != 0) {
        _InterlockedIncrement((long *)((int *)(apLerpData + 8)));
  }
  return self;
}

// @f4 0x141c4a220  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:43
namespace ns_BSTreadTransfInterpolator_dtor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(char* manager, unsigned int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* pData;
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;         // 0x08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    T* m_pObject;
};

class NiFloatData : public NiRefObject {};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;                  // 0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual ~NiKeyBasedInterpolator();
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    struct LinkInfo
    {
        char pad[0x40];
        BSFixedString name;             // 0x40
    };

    virtual ~BSTreadTransfInterpolator();

    LinkInfo* Links;                    // 0x18
    unsigned int uiNumLinks;            // 0x20
    float fCurrLerp;                    // 0x24
    float fDiffLerp;                    // 0x28
    unsigned int uiLastLerpIdx;         // 0x2c
    NiPointer<NiFloatData> spLerpData;  // 0x30
};

// src: PC_PDB_2019 0x141c4a220
BSTreadTransfInterpolator::~BSTreadTransfInterpolator()
{
    if (Links)
    {
        void* block = (char*)Links - 8;
        int count = *(int*)block;
        LinkInfo* link = Links + count;
        while (--count >= 0)
        {
            --link;
            link->name.~BSFixedString();
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
}
}   // namespace ns_BSTreadTransfInterpolator_dtor

// @f4 0x141c4a2e0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:213
class BSTreadTransfInterpolator;

unsigned int BSTreadTransfInterpolator_GetKeyChannelCount(const BSTreadTransfInterpolator*)
{
    return 0x1u;
}

// @f4 0x141c4a2f0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:223
namespace ns_BSTreadTransfInterpolator_GetKeyCount {
// Returns the count held by the +0x30 object for index 0; any other index, or no object, gives 0.
// src: reasoned name unknown; kept as the placeholder.

struct NiFloatData {
    uint8_t unk00[0x10];
    uint32_t count;
};

struct BSTreadTransfInterpolator {
    uint8_t unk00[0x30];
    NiFloatData* spLerpData;

    uint32_t BSTreadTransfInterpolator_GetKeyCount(uint16_t index);
};

uint32_t BSTreadTransfInterpolator::BSTreadTransfInterpolator_GetKeyCount(uint16_t usChannel)
{
    if (usChannel == 0 && spLerpData)
        return spLerpData->count;
    return 0;
}
}   // namespace ns_BSTreadTransfInterpolator_GetKeyCount

// @f4 0x141c4a310  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:245
namespace ns_BSTreadTransfInterpolator_GetKeyType {
// The key type of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint32_t GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint32_t BSTreadTransfInterpolator::GetKeyType(uint16_t usChannel) const
{
    if (usChannel == 0 && data)
        return data->data.interpolation;
    return NiAnimationKey::NOINTERP;
}
}   // namespace ns_BSTreadTransfInterpolator_GetKeyType

// @f4 0x141c4a330  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:270
namespace ns_BSTreadTransfInterpolator_GetKeyContent {
// The kind of key content of a channel: 0 for channel 0, the only one; 6 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint32_t GetKeyContent(uint16_t channel) const;

};

uint32_t BSTreadTransfInterpolator::GetKeyContent(uint16_t usChannel) const
{
    return usChannel == 0 ? 0 : 6;
}
}   // namespace ns_BSTreadTransfInterpolator_GetKeyContent

// @f4 0x141c4a340  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:283
namespace ns_BSTreadTransfInterpolator_GetKeyArray {
class NiAnimationKey;
// The key array of a channel: the data's for channel 0, the only one; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    void* GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

void* BSTreadTransfInterpolator::GetKeyArray(uint16_t usChannel) const
{
    if (usChannel == 0 && data)
        return data->data.keys;
    return NULL;
}
}   // namespace ns_BSTreadTransfInterpolator_GetKeyArray

// @f4 0x141c4a360  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:308
namespace ns_BSTreadTransfInterpolator_GetKeyStride {
// The size of one key of a channel: the data's for channel 0, the only one; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (BSTreadTransfInterpolator); its data field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSTreadTransfInterpolator : public NiObject
{
public:
    uint8_t GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x20];
    NiFloatData* data;   // 030
};

uint8_t BSTreadTransfInterpolator::GetKeyStride(uint16_t usChannel) const
{
    if (usChannel == 0 && data)
        return data->data.keySize;
    return 0;
}
}   // namespace ns_BSTreadTransfInterpolator_GetKeyStride

// @f4 0x141c4a380  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:333
namespace ns_BSTreadTransfInterpolator_GetChannelPosed {
class BSTreadTransfInterpolator;

class BSTreadTransfInterpolator
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void IsBoolValueSupported();
	virtual void IsFloatValueSupported();
	virtual void IsQuaternionValueSupported();
	virtual void IsPoint3ValueSupported();
	virtual void IsColorAValueSupported();
	virtual void IsTransformValueSupported();
	virtual void Collapse();
	virtual void GuaranteeTimeRange();
	virtual void GetSequenceInterpolator();
	virtual void ResolveDependencies();
	virtual void SetUpDependencies();
	virtual void AlwaysUpdate();
	virtual void IsNiBoolInterpolator();
	virtual void GetActiveTimeRangeImpl();
	virtual void GetKeyChannelCount();
	virtual void GetKeyCount();
	char pad08[0x28];
	unsigned __int64 spLerpData;
};

unsigned char BSTreadTransfInterpolator_GetChannelPosed(BSTreadTransfInterpolator* apThis)
{
	if (apThis->spLerpData)
	{
	apThis->GetKeyCount();
	}
	return 0;
}
}   // namespace ns_BSTreadTransfInterpolator_GetChannelPosed

// @f4 0x141c4a460  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:348
class BSTreadTransfInterpolator;

bool BSTreadTransfInterpolator_IsTransformValueSupported(const BSTreadTransfInterpolator*)
{
    return true;
}

// @f4 0x141c4a470  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:48
void BSTreadTransfInterpolator_CreateObject();

void CreateNS_BSTreadTransfInterpolator_Create(void)
{
    BSTreadTransfInterpolator_CreateObject();
    return;
}

// @f4 0x141c4a480  gamebryo/corelibs/nimain/nismartpointer.h:36
Pointer* NiPointer_NiFloatData_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x141c4a490
namespace ns_BSTreadTransfInterpolator_LinkInfo_ctor {
// src: PC_PDB_2019 0x141c4a490 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern float NiQuatTransform_INVALID_SCALE;
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fX;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fY;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fZ;

void* BSFixedString_ctor(void* self);

namespace BSTreadTransfInterpolator {
class LinkInfo
{
public:
    LinkInfo();

    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } Start;   // 00 NiQuatTransform
    struct { float unk00; float unk04; float unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; float unk1C; } End;   // 20 NiQuatTransform
    uint8_t Name[0x8];   // 40 BSFixedString
};
}


BSTreadTransfInterpolator::LinkInfo::LinkInfo()
{
    Start.unk00 = NiQuatTransform_INVALID_TRANSLATE;
    Start.unk04 = NiQuatTransform_INVALID_TRANSLATE_y;
    Start.unk08 = NiQuatTransform_INVALID_TRANSLATE_z;
    Start.unk0C = NiQuatTransform_INVALID_ROTATE;
    Start.unk10 = NiQuatTransform_INVALID_ROTATE_m_fX;
    Start.unk14 = NiQuatTransform_INVALID_ROTATE_m_fY;
    Start.unk18 = NiQuatTransform_INVALID_ROTATE_m_fZ;
    Start.unk1C = NiQuatTransform_INVALID_SCALE;
    End.unk00 = NiQuatTransform_INVALID_TRANSLATE;
    End.unk04 = NiQuatTransform_INVALID_TRANSLATE_y;
    End.unk08 = NiQuatTransform_INVALID_TRANSLATE_z;
    End.unk0C = NiQuatTransform_INVALID_ROTATE;
    End.unk10 = NiQuatTransform_INVALID_ROTATE_m_fX;
    End.unk14 = NiQuatTransform_INVALID_ROTATE_m_fY;
    End.unk18 = NiQuatTransform_INVALID_ROTATE_m_fZ;
    End.unk1C = NiQuatTransform_INVALID_SCALE;
    BSFixedString_ctor(&Name);
}
}   // namespace ns_BSTreadTransfInterpolator_LinkInfo_ctor

// @f4 0x141c4a660
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreadTransfInterpolator_dtor(void*, int);

void* BSTreadTransfInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTreadTransfInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c4a6c0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:42
namespace ns_BSTreadTransfInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTreadTransfInterpolator_ms_RTTI;

class BSTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTreadTransfInterpolator::GetRTTI() const
{
    return &BSTreadTransfInterpolator_ms_RTTI;
}
}   // namespace ns_BSTreadTransfInterpolator_GetRTTI

// @f4 0x141c4a6d0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:80
void NiInterpolator_Update();

void BSTreadTransfInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c4a6e0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:83
void NiInterpolator_Update_NiColorA();

void BSTreadTransfInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c4a6f0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:82
void NiInterpolator_Update_NiPoint3();

void BSTreadTransfInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c4a700  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:81
void NiInterpolator_Update_NiQuaternion();

void BSTreadTransfInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c4a710  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:79
void NiInterpolator_Update_bool();

void BSTreadTransfInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1e40  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreadTransfInterpolator type by name.  src: STRING "BSTreadTransfInterpolator"
void init_BSTreadTransfInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&BSTreadTransfInterpolator_ms_RTTI, "BSTreadTransfInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
