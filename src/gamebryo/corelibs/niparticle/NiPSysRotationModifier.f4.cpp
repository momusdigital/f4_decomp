// Functions of gamebryo/corelibs/niparticle/NiPSysRotationModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c78420  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:170
namespace ns_NiPSysRotationModifier_CreateObject {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiPSysRotationModifier {
    void* vtable;
    uint64_t field_08;
    uint64_t m_kName_pData;
    uint64_t field_18;
    uint64_t m_pkTarget;
    uint64_t field_28;
    void* initialAxis;
    void* randomAxis;
    float rotationSpeed;
    float rotationSpeedVariation;
    float rotationAngle;
    bool randomInitialAxis;
    bool hasInitialAxis;
};

struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* NiPSysRotationModifier_vftable;
extern float NiPoint3_UNIT_X;
extern float NiPoint3_UNIT_X_y;
extern float NiPoint3_UNIT_X_z;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, size_t alignment, bool aligned);
void NiPSysModifier_ctor(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() {
        etMemContextS = previous;
    }
};

// Allocates and constructs a particle-system rotation modifier under allocation tag 0x3e.
NiPSysRotationModifier* NiPSysRotationModifier_CreateObject() {
    AllocationTagScope tag(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2u) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiPSysRotationModifier* modifier;
    modifier = static_cast<NiPSysRotationModifier*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false));
    if (modifier) {
        NiPSysModifier_ctor(modifier);
        modifier->vtable = &NiPSysRotationModifier_vftable;
        modifier->initialAxis = 0;
        modifier->randomAxis = 0;
        modifier->rotationSpeed = NiPoint3_UNIT_X;
        (&modifier->rotationSpeedVariation)[0] = NiPoint3_UNIT_X_y;
        modifier->rotationAngle = NiPoint3_UNIT_X_z;
        (&modifier->randomInitialAxis)[0] = true;
        modifier->hasInitialAxis = false;
    }
    return modifier;
}

}   // namespace ns_NiPSysRotationModifier_CreateObject

// @f4 0x141c78500  gamebryo/corelibs/niparticle/NiPSysRotationModifier.cpp:35
namespace ns_NiPSysRotationModifier_ctor_char {
struct NiPSysRotationModifier;
struct Arg8;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct NiPSysRotationModifier
{
	void** pVtable;
	char pad08[0x28];
	float m_fInitialRotSpeed;
	float m_fInitialRotSpeedVar;
	float m_fInitialRotAngle;
	float m_fInitialRotAngleVar;
	unsigned int m_kInitialAxis_x;
	unsigned int m_kInitialAxis_y;
	unsigned int m_kInitialAxis_z;
	unsigned char m_bRandomInitialAxis;
	unsigned char m_bRandomRotSpeedSign;
};

struct Arg8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* NiPSysRotationModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString(NiPSysRotationModifier*, const BSFixedString&, unsigned int);

NiPSysRotationModifier* NiPSysRotationModifier_ctor(NiPSysRotationModifier* apThis, const char* pcName, float fInitialRotSpeed, float fInitialRotSpeedVar, bool bRandomRotSpeedSign, float fInitialRotAngle, float fInitialRotAngleVar, bool bRandomInitialAxis, Arg8* kInitialAxis)
{
	NiPSysModifier_ctor_BSFixedString(apThis, BSFixedString(pcName), 0xbb8);
	apThis->m_fInitialRotSpeed = fInitialRotSpeed;
	apThis->pVtable = NiPSysRotationModifier_vftable;
	apThis->m_fInitialRotSpeedVar = fInitialRotSpeedVar;
	apThis->m_fInitialRotAngle = fInitialRotAngle;
	apThis->m_fInitialRotAngleVar = fInitialRotAngleVar;
	apThis->m_kInitialAxis_x = kInitialAxis->u0;
	apThis->m_kInitialAxis_y = kInitialAxis->u4;
	apThis->m_kInitialAxis_z = kInitialAxis->u8;
	apThis->m_bRandomInitialAxis = (unsigned char)((unsigned char)bRandomInitialAxis);
	apThis->m_bRandomRotSpeedSign = (unsigned char)((unsigned char)bRandomRotSpeedSign);
	return apThis;
}
}   // namespace ns_NiPSysRotationModifier_ctor_char
