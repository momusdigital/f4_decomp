// Functions of Havok/behavior/utilities/modifier/gravity/hkbGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "types/hkbNodeInfo.h"
#include "enums/hkbNodeType.h"

// @f4 0x141f50b40  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.cpp:20
namespace ns_hkbGravityModifier_ctor {
struct hkbGravityModifier;

struct hkbGravityModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    int m90; // +0x90
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbGravityModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbGravityModifier_ctor(hkbGravityModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_OTHER_MODIFIER);
    apArg1->m50 = 1;
    apArg1->m0 = hkbGravityModifier_vftable;
    apArg1->m60 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m70)[0] = 0x411ccccd;
    apArg1->m80 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbGravityModifier_ctor

// @f4 0x141f50ba0  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.cpp:33
namespace ns_hkbGravityModifier_activate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkbGravityModifier
{
public:
    virtual void activate(const hkbContext& context);

    uint8_t unknown008[0x58];
    __m128 unknown060;
    uint8_t unknown070[0x10];
    __m128 unknown080;
    uint32_t m_secondsElapsed;
};

void hkbGravityModifier_activate(hkbGravityModifier* object, const hkbContext& context)
{
    __m128 value = object->unknown060;
    object->m_secondsElapsed = 0;
    object->unknown080 = value;
}
}   // namespace ns_hkbGravityModifier_activate

// @f4 0x141f50bc0  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.cpp:65
namespace ns_hkbGravityModifier_update {
struct hkbGravityModifier
{
    uint8_t unk00[0x90];
    float value;
};

void hkbGravityModifier_update(hkbGravityModifier* object, float context, float timestep)
{
    object->value += timestep;
}
}   // namespace ns_hkbGravityModifier_update

// @f4 0x141f50be0  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.cpp:39
namespace ns_hkbGravityModifier_modify {
// src: PC_PDB_2019 0x141f50be0
// hkbGravityModifier::modify


class hkbGeneratorOutput
{
public:
	struct TrackHeader
	{
		int16_t m_capacity;
		int16_t m_numData;
		int16_t m_dataOffset;
		int16_t m_elementSizeBytes;
		float m_onFraction;
		int8_t m_flags;
		int8_t m_type;
	};

	struct TrackMasterHeader
	{
		int32_t m_numBytes;
		int32_t m_numTracks;
		int8_t m_unused[8];
	};

	struct Tracks
	{
		TrackMasterHeader m_masterHeader;
		TrackHeader m_trackHeaders[1];
	};

	struct WorldFromModel
	{
		hkVector4f m_translation;
		hkQuaternionf m_rotation;
	};

	WorldFromModel& accessWorldFromModel()
	{
		return *reinterpret_cast<WorldFromModel*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
	}

	Tracks* m_tracks;
	bool m_deleteTracks;
};

class hkbVariableBindingSet;
class hkbModifier
{
public:
	virtual ~hkbModifier();

	void* m_memSizeAndFlags;
	hkbVariableBindingSet* m_variableBindingSet;
	void* m_cachedBindables[3];
	void* m_name;
	void* m_userData;
	void* m_id;
	hkbNodeInfo* m_enable;
	void* m_padModifier;
	void* m_reserved;
};

class hkbGravityModifier : public hkbModifier
{
public:
	virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

	hkVector4f m_initialVelocityInMS;
	float m_gravityConstant;
	hkVector4f m_currentVelocityInMS;
	float m_secondsElapsed;
};

void hkbGravityModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
	if (!(m_secondsElapsed <= 0.0f))
	{
		const hkVector4f& up = context.getWorldUpWS();

		const hkSimdFloat32 scale = -(m_gravityConstant * m_secondsElapsed);
		hkVector4f velocityDueToGravityInWS;
		velocityDueToGravityInWS.setMul(scale, up);

		hkVector4f velocityDueToGravity;
		velocityDueToGravity.setRotatedInverseDir(inOut.accessWorldFromModel().m_rotation, velocityDueToGravityInWS);
		m_currentVelocityInMS.add(velocityDueToGravity);

		hkVector4f currentVelocityInWS;
		currentVelocityInWS.setRotatedDir(inOut.accessWorldFromModel().m_rotation, m_currentVelocityInMS);

		hkSimdFloat32 elapsed;
		elapsed.setFromFloat(m_secondsElapsed);
		inOut.accessWorldFromModel().m_translation.addMul(elapsed, currentVelocityInWS);

		m_secondsElapsed = 0.0f;
	}
}
}   // namespace ns_hkbGravityModifier_modify

// @f4 0x141f50cc0  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.cpp:25
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbGravityModifier : public hkbModifier {
public:
  virtual ~hkbGravityModifier();
  hkbGravityModifier(hkFinishLoadedObjectFlag f);
};
hkbGravityModifier::hkbGravityModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x67;
}

// @f4 0x141f50d00  Havok/behavior/utilities/modifier/gravity/hkbGravityModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbGravityModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f50d50
namespace ns_hkbGravityModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGravityModifier_scalar_deleting_dtor
