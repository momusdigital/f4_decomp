// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/hkRefObj.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "hkbContext.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkClass.h"

// @f4 0x141de3b60  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:162
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlsModifierLeg() {
}

// @f4 0x141de3b70  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:168
namespace ns_cleanupLoadedObjecthkbFootIkControlsModifierLeg {
// src: PC_PDB_2019 0x141de3b70

struct hkbClipTrigger {
    uint8_t unk00[0x18];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkControlsModifierLeg

// @f4 0x141de3be0  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:278
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbFootIkControlsModifier_ctor(void* apThis);

void finishLoadedObjecthkbFootIkControlsModifier(void* apThis)
{
	if (apThis)
		hkbFootIkControlsModifier_ctor(apThis);
}

// @f4 0x141de3c00  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:284
namespace ns_cleanupLoadedObjecthkbFootIkControlsModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbFootIkControlsModifier;

struct hkbFootIkControlsModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbFootIkControlsModifier(hkbFootIkControlsModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkControlsModifier

// @f4 0x141de3c10  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:288
namespace ns_getVtablehkbFootIkControlsModifier {
// src: REASONED - constructs an hkbFootIkControlsModifier on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbFootIkControlsModifier
{
public:
    hkbFootIkControlsModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbFootIkControlsModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkControlsModifier u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbFootIkControlsModifier

// @f4 0x141de3c40
namespace ns_hkbFootIkControlsModifier_Leg_dtor {
// src: PC_PDB_2019 0x141de3c40

struct hkbClipTrigger {
    uint8_t unk00[0x18];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbFootIkControlsModifier_Leg_dtor

// @f4 0x141de3cd0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.h:73
namespace ns_hkbFootIkControlsModifier_Leg_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkbFootIkControlsModifier_Leg_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x30);
    }
}
}   // namespace ns_hkbFootIkControlsModifier_Leg_operator_delete

// @f4 0x141de3d10
namespace ns_hkbFootIkControlsModifier_Leg_scalar_deleting_dtor {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??_GLeg@hkbFootIkControlsModifier@@QEAAPEAXI@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Classes/Reflections/hkbFootIkControlsModifierReflection.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbEventBase;
class hkbEventPayload;
class hkbEventProperty;
struct hkbFootIkControlData;
class hkbFootIkControlsModifier;
struct hkbFootIkGains;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbModifier;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbEventBase
{
public:
	int m_id;
	hkbEventPayload* m_payload;
};
class hkbEventProperty : public hkbEventBase
{
public:
};
struct hkbFootIkGains
{
	float m_onOffGain;
	float m_groundAscendingGain;
	float m_groundDescendingGain;
	float m_footPlantedGain;
	float m_footRaisedGain;
	float m_footLockingGain;
	float m_worldFromModelFeedbackGain;
	float m_errorUpDownBias;
	float m_alignWorldFromModelGain;
	float m_hipOrientationGain;
	float m_maxKneeAngleDifference;
	float m_ankleOrientationGain;
};
struct hkbFootIkControlData
{
	hkbFootIkGains m_gains;
	float m_enabled[8];
};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	hkBool m_padModifier[3];
};
class hkbFootIkControlsModifier : public hkbModifier
{
public:
	struct Leg;
	struct Leg
	{
		hkVector4f m_groundPosition;
		hkbEventProperty m_ungroundedEvent;
		float m_verticalError;
		hkBool m_hitSomething;
		hkBool m_isPlantedMS;
		hkBool m_enabled;
	};
	unsigned char pad_0058[0x8];
	hkbFootIkControlData m_controlData;
	hkArray<hkbFootIkControlsModifier::Leg,hkContainerHeapAllocator> m_legs;
	hkVector4f m_errorOutTranslation;
	hkQuaternionf m_alignWithGroundRotation;
};
class hkbEventPayload : public hkReferencedObject
{
public:
};
void* hkl_legSdd(hkbFootIkControlsModifier::Leg* leg, unsigned int flags)
{
    hkbEventBase* ev = &leg->m_ungroundedEvent;
    hkbEventPayload* payload = ev->m_payload;
    if (payload)
    {
        payload->removeReference();
    }
    ev->m_payload = 0;
    if (flags & 1)
    {
        if (leg)
        {
            hkMemoryRouter::getInstance().heap().blockFree(leg, 0x30);
        }
    }
    return leg;
}
}   // namespace ns_hkbFootIkControlsModifier_Leg_scalar_deleting_dtor

// @f4 0x142afc3e0  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:268
extern unsigned char hkbFootIkControlsModifierClass_Members[];
extern unsigned char hkbFootIkControlsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierClass()
{
    hkClass_ctor(hkbFootIkControlsModifierClass, "hkbFootIkControlsModifier", hkbModifierClass, 224, 0, 0, 0, 0, hkbFootIkControlsModifierClass_Members, 4, hkbFootIkControlsModifier_Default, 0, 0, 1);
}

// @f4 0x142afc450  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:152
extern unsigned char hkbFootIkControlsModifier_LegClass_Members[];
extern unsigned char hkbFootIkControlsModifierLeg_Default[];
extern unsigned char hkbFootIkControlsModifierLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierLegClass()
{
    hkClass_ctor(hkbFootIkControlsModifierLegClass, "hkbFootIkControlsModifierLeg", 0, 48, 0, 0, 0, 0, hkbFootIkControlsModifier_LegClass_Members, 6, hkbFootIkControlsModifierLeg_Default, 0, 0, 1);
}

// @f4 0x142afc4c0  Havok/behavior/behavior/classes/reflections/hkbFootIkControlsModifierReflection.cpp:310
extern const void* hkbFootIkControlsModifierTypeInfo;
extern const void* hkbFootIkControlsModifierTypeInfo_m_scopedName;
extern void (*hkbFootIkControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbFootIkControlsModifierTypeInfo_m_size;
extern char str_hkbFootIkControlsModifier[];
extern char str_hkbFootIkControlsModifier_2[];
void* getVtablehkbFootIkControlsModifier();
void finishLoadedObjecthkbFootIkControlsModifier();
void cleanupLoadedObjecthkbFootIkControlsModifier();

void init_hkbFootIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkControlsModifier();
	hkbFootIkControlsModifierTypeInfo = str_hkbFootIkControlsModifier;
	hkbFootIkControlsModifierTypeInfo_m_scopedName = str_hkbFootIkControlsModifier_2;
	hkbFootIkControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkControlsModifier;
	hkbFootIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkControlsModifier;
	hkbFootIkControlsModifierTypeInfo_m_vtable = pResult;
	hkbFootIkControlsModifierTypeInfo_m_size = 0xe0;
}
