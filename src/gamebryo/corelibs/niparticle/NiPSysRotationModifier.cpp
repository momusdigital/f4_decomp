// Functions of gamebryo/corelibs/niparticle/NiPSysRotationModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"

// @f4 0x141c780d0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:154
namespace ns_NiPSysRotationModifier_CopyMembers {
struct NiPSysRotationModifier;
struct Arg1;

struct NiPSysRotationModifier
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int m_kInitialAxis_z;
	unsigned char u4c;
	unsigned char u4d;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

void NiPSysModifier_CopyMembers();

void NiPSysRotationModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u30 = u30;
	pkDest->u34 = u34;
	pkDest->u4d = (unsigned char)u4d;
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	pkDest->u4c = (unsigned char)u4c;
	pkDest->u40 = u40;
	pkDest->u44 = u44;
	unsigned int u482 = m_kInitialAxis_z;
	pkDest->u48 = u482;
}
}   // namespace ns_NiPSysRotationModifier_CopyMembers

// @f4 0x141c78130  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:173
namespace ns_NiPSysRotationModifier_LoadBinary {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t byteCount);

    size_t bytesRead;
};

struct NiStream {
    uint8_t padding_0[0x200];
    uint32_t nifVersion;
    uint8_t padding_204[0x194];
    NiBinaryStream* binaryStream;

    void ReadBytes(void* buffer, size_t byteCount) {
        NiBinaryStream* source = binaryStream;
        source->bytesRead += source->Read(buffer, byteCount);
    }
};

struct NiPSysRotationModifier;

void NiPSysModifier_LoadBinary(NiPSysRotationModifier* modifier, NiStream* stream);
void NiPoint3_LoadBinary(void* axis, NiStream* stream);

struct NiPSysRotationModifier {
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
    virtual void LoadBinary(NiStream& stream);

    uint8_t base_8[0x28];
    float initialRotSpeed;
    float initialRotSpeedVar;
    float initialRotAngle;
    float initialRotAngleVar;
    float initialAxis[3];
    bool randomRotSpeedSign;
    bool randomInitialAxis;
};

// src: RTTI (NiPSysRotationModifier, virtual function slot 27); field names from the New Vegas twin; the method name is reasoned from what the slot does (it reads the object from a stream)
void NiPSysRotationModifier::LoadBinary(NiStream& stream)
{
    NiPSysModifier_LoadBinary(this, &stream);
    stream.ReadBytes(&initialRotSpeed, 4);
    if (stream.nifVersion >= 0x14000002) {
        stream.ReadBytes(&initialRotSpeedVar, 4);
        stream.ReadBytes(&initialRotAngle, 4);
        stream.ReadBytes(&initialRotAngleVar, 4);
        uint8_t bRandomRotSpeedSign;
        stream.ReadBytes(&bRandomRotSpeedSign, 1);
        randomInitialAxis = bRandomRotSpeedSign != 0;
    }
    uint8_t signFlag;
    stream.ReadBytes(&signFlag, 1);
    randomRotSpeedSign = signFlag != 0;
    NiPoint3_LoadBinary(initialAxis, &stream);
}
}   // namespace ns_NiPSysRotationModifier_LoadBinary

// @f4 0x141c78250  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:196
void NiPSysModifier_LinkObject();

void NiPSysRotationModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141c78260  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:221
void NiPSysModifier_RegisterStreamables();

void NiPSysRotationModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c78270  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:226
namespace ns_NiPSysRotationModifier_SaveBinary {
class LocalStream;

// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class NiBinaryStream {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    NiBinaryStream* m_pkOstr;
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->m_pkOstr;
    writer->m_uiAbsoluteCurrentPos += writer->DoWrite(buffer, size);
}

static inline void WriteByte(NiStream* stream, uint8_t value)
{
    WriteBytes(stream, &value, 1);
}

struct Record;

struct NiPSysRotationModifier {
    uint8_t field00[0x30];
    uint32_t m_fInitialRotSpeed;
    uint32_t m_fInitialRotSpeedVar;
    uint32_t m_fInitialRotAngle;
    uint32_t m_fInitialRotAngleVar;
    uint64_t unk40;
    uint8_t unk48[4];
    uint8_t m_bRandomInitialAxis;
    uint8_t m_bRandomRotSpeedSign;
};

void NiPSysModifier_SaveBinary(NiPSysRotationModifier* self, NiStream* stream);
void NiPoint3_SaveBinary(Record*,LocalStream*);

void NiPSysRotationModifier_SaveBinary(NiPSysRotationModifier* self, NiStream& kStream)
{
    NiPSysModifier_SaveBinary(self, &kStream);
    WriteBytes(&kStream, &self->m_fInitialRotSpeed, 4);
    WriteBytes(&kStream, &self->m_fInitialRotSpeedVar, 4);
    WriteBytes(&kStream, &self->m_fInitialRotAngle, 4);
    WriteBytes(&kStream, &self->m_fInitialRotAngleVar, 4);
    WriteByte(&kStream, self->m_bRandomRotSpeedSign);
    WriteByte(&kStream, self->m_bRandomInitialAxis);
    NiPoint3_SaveBinary((Record*)&self->unk40, (LocalStream*)&kStream);
}
}   // namespace ns_NiPSysRotationModifier_SaveBinary

// @f4 0x141c78b60  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:201
namespace ns_NiPSysRotationModifier_PostLinkObject {
// src: modding community (Gamebryo NiPSysData: the active particle count and the per-particle rotation speeds)
struct NiPSysData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;     // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* m_pkParticleInfo;
    float* rotationSpeeds;    // 98
};

// src: modding community (NiParticleSystem: its particle data at +0x160)
struct NiParticleSystem {
    void* unk00;
    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* spSkinInstance_m_pObject;
    void* pRendererData;
    void* uiVertexDesc;
    void* unk158;
    NiPSysData* data;         // 160
};

// src: modding community (NiStream: the version of the file being read at +0x200)
struct NiStream {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    uint32_t fileVersion;     // 200
};

// src: RTTI (.?AVNiPSysRotationModifier@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysRotationModifier {
public:
    virtual ~NiPSysRotationModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* target;      // 20
    void* unk28;
    float initialRotationSpeed;    // 30
};

void NiObject_PostLinkObject(NiPSysRotationModifier* modifier, NiStream& stream);  // the base PostLinkObject

// src: modding community (NiObject::PostLinkObject, slot 33, overridden by NiPSysRotationModifier) and RTTI. Files
// older than 20.0.0.2 have no per-particle rotation speeds, so every particle gets the initial speed.
void PostLinkObject(NiPSysRotationModifier* modifier, NiStream& kStream)
{
    NiObject_PostLinkObject(modifier, kStream);
    if (kStream.fileVersion < 0x14000002) {
        float* speeds = modifier->target->data->rotationSpeeds;
        if (speeds) {
            for (uint16_t i = 0; i < modifier->target->data->activeCount; ++i) {
                speeds[i] = modifier->initialRotationSpeed;
            }
        }
    }
}
}   // namespace ns_NiPSysRotationModifier_PostLinkObject

// @f4 0x141c78bd0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:43
namespace ns_NiPSysRotationModifier_ctor {
// src: PC_PDB_2019 0x141c78bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysRotationModifier : public NiPSysModifier
{
public:
protected:
    NiPSysRotationModifier();

public:
    float m_fInitialRotSpeed;   // 30
    float m_fInitialRotSpeedVar;   // 34
    float m_fInitialRotAngle;   // 38
    float m_fInitialRotAngleVar;   // 3C
    NiPoint3 m_kInitialAxis;   // 40 NiPoint3
    bool m_bRandomInitialAxis;   // 4C
    bool m_bRandomRotSpeedSign;   // 4D
};

NiPSysRotationModifier::NiPSysRotationModifier()
    : NiPSysModifier(), m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f), m_fInitialRotAngleVar(0.0f), m_kInitialAxis(NiPoint3_UNIT_X), m_bRandomInitialAxis(true), m_bRandomRotSpeedSign(false)
{
}
}   // namespace ns_NiPSysRotationModifier_ctor

// @f4 0x141c78c30  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:170
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysRotationModifier_CreateObject();

void CreateNS_NiPSysRotationModifier_Create(void)
{
    NiPSysRotationModifier_CreateObject();
    return;
}

// @f4 0x141c78c50
extern "C" void NiPSysModifier_dtor(void *obj);
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct ObjStub
{
    // src: reasoned name - runs the base teardown, then returns the block to the pool when the flag asks for it.
    void *DestroyAndRelease(unsigned int mode);
};

void *ObjStub::DestroyAndRelease(unsigned int mode)
{
    NiPSysModifier_dtor(this);

    if (mode & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}

// @f4 0x141c78cc0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.h:26
namespace ns_NiPSysRotationModifier_GetRTTI {
extern const NiRTTI NiPSysRotationModifier_ms_RTTI;

class NiPSysRotationModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysRotationModifier::GetRTTI() const
{
    return &NiPSysRotationModifier_ms_RTTI;
}
}   // namespace ns_NiPSysRotationModifier_GetRTTI

// @f4 0x142af3c50  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysRotationModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysRotationModifier type by name.  src: STRING "NiPSysRotationModifier"
void init_NiPSysRotationModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysRotationModifier_ms_RTTI, "NiPSysRotationModifier", &NiPSysModifier_ms_RTTI);
}
