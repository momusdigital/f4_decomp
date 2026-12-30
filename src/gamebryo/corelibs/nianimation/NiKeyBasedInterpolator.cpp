// Functions of gamebryo/corelibs/nianimation/NiKeyBasedInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/NiStream.h"
#include "types/NiRTTI.h"

// @f4 0x141c2c970  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:100
void NiInterpolator_CopyMembers();

void NiKeyBasedInterpolator_CopyMembers(void)
{
    NiInterpolator_CopyMembers();
    return;
}

// @f4 0x141c2c980  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:109
void NiInterpolator_LoadBinary();

void NiKeyBasedInterpolator_LoadBinary(void)
{
    NiInterpolator_LoadBinary();
    return;
}

// @f4 0x141c2c990  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:114
// src: PC_PDB_2019 0x141c2c990

// src: PC_PDB_2019 0x141c2bce0
class NiInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c2c990
void NiKeyBasedInterpolator::LinkObject(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}

// @f4 0x141c2c9a0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:119
void NiInterpolator_RegisterStreamables();

void NiKeyBasedInterpolator_RegisterStreamables(void)
{
    NiInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c2c9b0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:124
void NiInterpolator_SaveBinary();

void NiKeyBasedInterpolator_SaveBinary(void)
{
    NiInterpolator_SaveBinary();
    return;
}

// @f4 0x141c2c9c0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:129
void NiInterpolator_IsEqual();

void NiKeyBasedInterpolator_IsEqual(void)
{
    NiInterpolator_IsEqual();
    return;
}

// @f4 0x141c2c9d0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:30
namespace ns_NiKeyBasedInterpolator_dtor {
struct NiKeyBasedInterpolator {
    void* m_value;
};

extern "C" char NiKeyBasedInterpolator_vftable;
extern "C" void NiInterpolator_dtor(NiKeyBasedInterpolator*);
void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* self) { self->m_value = &NiKeyBasedInterpolator_vftable; NiInterpolator_dtor(self); }
}   // namespace ns_NiKeyBasedInterpolator_dtor

// @f4 0x141c2c9f0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:35
namespace ns_NiKeyBasedInterpolator_GetAllocatedSize {
// Returns the number of bytes the keys of one channel of a key-based interpolator occupy.

// Key data returned for channels of key type 4: three sub-arrays, each a count and a per-item size.
struct UnkKeyData {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t counts[3];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t sizes[3];
};

// src: PC_PDB_2019 (class name)
class NiKeyBasedInterpolator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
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
    virtual uint16_t GetKeyChannelCount() const;
    virtual uint32_t GetKeyCount(uint16_t channel) const;
    virtual uint32_t GetKeyType(uint16_t channel) const;
    virtual uint32_t GetKeyContent(uint16_t channel) const;
    virtual UnkKeyData* GetKeyArray(uint16_t channel) const;
    virtual uint8_t GetKeyStride(uint16_t channel) const;

    uint32_t GetAllocatedSize(uint16_t channel) const;
};

// src: PC_PDB_2019 0x141c2c9f0
uint32_t NiKeyBasedInterpolator::GetAllocatedSize(uint16_t usChannel) const
{
    if (GetKeyType(usChannel) == 4) {
        UnkKeyData* data = GetKeyArray(usChannel);
        uint32_t size = 0;
        if (data) {
            size = 0x58;
            for (uint8_t i = 0; i < 3; ++i) {
                size += data->sizes[i] * data->counts[i];
            }
        }
        return size;
    }
    return GetKeyStride(usChannel) * GetKeyCount(usChannel);
}
}   // namespace ns_NiKeyBasedInterpolator_GetAllocatedSize

// @f4 0x141c2caa0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:58
// The address of one key: the channel's key array (slot 0x40) plus the index times the channel's key size (slot
// 0x41, read first).
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; its name is our own word, the virtual slots are named by their
// offsets.
class KeyOwner
{
public:
    virtual ~KeyOwner();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual uint8_t* unknown200(uint16_t channel) const;
    virtual uint8_t unknown208(uint16_t channel) const;

    uint8_t* NiKeyBasedInterpolator_GetKeyAt(uint32_t index, uint16_t channel) const;
};

uint8_t* KeyOwner::NiKeyBasedInterpolator_GetKeyAt(uint32_t index, uint16_t channel) const
{
    const uint8_t keySize = unknown208(channel);
    return unknown200(channel) + index * keySize;
}

// @f4 0x141c2cb00  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:76
namespace ns_NiKeyBasedInterpolator_FillDerivedValues {
class NiKeyBasedInterpolator
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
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
    virtual int GetA(uint16_t k);   // 61
    virtual int GetB(uint16_t k);   // 62
    virtual int GetC(uint16_t k);   // 63
    virtual void* GetPtr(uint16_t k);   // 64
    virtual uint8_t GetFlag(uint16_t k);   // 65

    int NiKeyBasedInterpolator_FillDerivedValues(uint16_t k);
};

extern int (*NiAnimationKey_ms_fillderived[])(void* p, int a, uint8_t flag);

int NiKeyBasedInterpolator::NiKeyBasedInterpolator_FillDerivedValues(uint16_t usChannel)
{
    int a = GetA(usChannel);
    int b = GetB(usChannel);
    uint8_t flag = GetFlag(usChannel);
    void* p = GetPtr(usChannel);
    int c = GetC(usChannel);
    return NiAnimationKey_ms_fillderived[b + (int64_t)c * 6](p, a, flag);
}
}   // namespace ns_NiKeyBasedInterpolator_FillDerivedValues

// @f4 0x141c2cbc0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:67
struct Iface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual uint32_t Get1e8(uint16_t id);
    virtual uint32_t Get1f0(uint16_t id);
    virtual void v63a();
    virtual uint32_t Get200(uint16_t id);
    virtual uint8_t Get208(uint16_t id);
};

uint32_t NiKeyBasedInterpolator_GetAnim(Iface* self, uint32_t* a, uint32_t* b, uint8_t* c, uint16_t id)
{
    *a = self->Get1e8(id);
    *b = self->Get1f0(id);
    *c = self->Get208(id);
    return self->Get200(id);
}

// @f4 0x141c2cc50  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:26
namespace ns_NiKeyBasedInterpolator_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiKeyBasedInterpolator_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiKeyBasedInterpolator_ctor();
};
// Base class constructor.
void NiInterpolator_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiKeyBasedInterpolator_ctor()
{
    NiInterpolator_ctor(this);
    vftable = NiKeyBasedInterpolator_vftable;
    return this;
}
}   // namespace ns_NiKeyBasedInterpolator_ctor

// @f4 0x141c2cc80  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:150
// Vertex data provider: per-channel count, format, data and stride.
class VertexSource
{
public:
    virtual ~VertexSource();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual uint32_t GetVertexCount(uint16_t channel);
    virtual uint32_t GetChannelFormat(uint16_t channel);
    virtual void Slot63();
    virtual const uint8_t* GetChannelData(uint16_t channel);
    virtual uint8_t GetChannelStride(uint16_t channel);

    // Address of vertex index in channel.
    const uint8_t* GetElement(uint16_t channel, uint32_t index)
    {
        uint8_t stride = GetChannelStride(channel);
        return GetChannelData(channel) + index * stride;
    }

    void NiKeyBasedInterpolator_GetChannelTimeRange(uint16_t channel, float* minValue, float* maxValue);
};

void NiEulerRotKey_GetActiveTimeRange(const uint8_t* first, float* minValue, float* maxValue);

// Range of a channel: the first and last vertex values (format 4 is decoded separately); stays inverted when empty.
void VertexSource::NiKeyBasedInterpolator_GetChannelTimeRange(uint16_t channel, float* minValue, float* maxValue)
{
    *minValue = 3.402823466e+38f;
    *maxValue = -3.402823466e+38f;
    uint32_t count = GetVertexCount(channel);
    if (count)
    {
        const uint8_t* first = GetElement(channel, 0);
        const uint8_t* last = GetElement(channel, count - 1);
        if (first && last)
        {
            if (GetChannelFormat(channel) == 4)
            {
                NiEulerRotKey_GetActiveTimeRange(first, minValue, maxValue);
            }
            else
            {
                *minValue = *reinterpret_cast<const float*>(first);
                *maxValue = *reinterpret_cast<const float*>(last);
            }
        }
    }
}

// @f4 0x141c2cef0
namespace ns_NiKeyBasedInterpolator_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

extern const void* NiKeyBasedInterpolator_vftable[];

struct NiKeyBasedInterpolator
{
    const void* dispatch;
    NiKeyBasedInterpolator* NiKeyBasedInterpolator_scalar_deleting_dtor(uint32_t flags);
};

void NiInterpolator_dtor(NiKeyBasedInterpolator* interpolator);

NiKeyBasedInterpolator* NiKeyBasedInterpolator::NiKeyBasedInterpolator_scalar_deleting_dtor(uint32_t flags)
{
    dispatch = NiKeyBasedInterpolator_vftable;
    NiInterpolator_dtor(this);
    if (flags & 1)
        FreeAllocation(this);
    return this;
}
}   // namespace ns_NiKeyBasedInterpolator_scalar_deleting_dtor

// @f4 0x141c2cf60  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.h:36
namespace ns_NiKeyBasedInterpolator_GetRTTI {
extern const NiRTTI NiKeyBasedInterpolator_ms_RTTI;

class NiKeyBasedInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiKeyBasedInterpolator::GetRTTI() const
{
    return &NiKeyBasedInterpolator_ms_RTTI;
}
}   // namespace ns_NiKeyBasedInterpolator_GetRTTI

// @f4 0x142af11a0  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiKeyBasedInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiKeyBasedInterpolator type by name.  src: STRING "NiKeyBasedInterpolator"
void init_NiKeyBasedInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiKeyBasedInterpolator_ms_RTTI, "NiKeyBasedInterpolator", &NiInterpolator_ms_RTTI);
}
