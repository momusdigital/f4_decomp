// Functions of bspathfinding/MovementArbitrationVectorAdd in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14256a2e0  bspathfinding/MovementArbitrationVectorAdd.cpp:24
extern void* MovementArbitrationVectorAdd_vftable[];

void** MovementArbitrationVectorAdd_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = MovementArbitrationVectorAdd_vftable;
	return apThis;
}

// @f4 0x14256a300  bspathfinding/MovementArbitrationVectorAdd.cpp:29
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementArbitrationScheme_MovementVector_vftable[];
}

void MovementArbitrationVectorAdd_dtor(void* self)
{
    *(void**)self = MovementArbitrationScheme_MovementVector_vftable;
}

// @f4 0x14256a520
namespace ns_MovementArbitrationScheme_MovementVector_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationScheme_MovementVector_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::MovementArbitrationScheme_MovementVector_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationScheme_MovementVector_scalar_deleting_dtor

// @f4 0x14256a570
namespace ns_MovementArbitrationVectorAdd_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (MovementArbitrationScheme<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationVectorAdd_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<MovementVector>::MovementArbitrationVectorAdd_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationVectorAdd_scalar_deleting_dtor

// @f4 0x14256a5c0  bspathfinding/movementarbitrationmaxweight.h:73
namespace ns_MovementArbitrationMaxWeight_MovementVector_DoArbitrate {
extern NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z, w;
    NiPoint3A() {}
    NiPoint3A& operator=(const NiPoint3A& r) { _mm_store_ps(&x, _mm_load_ps(&r.x)); return *this; }
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
    MovementVector() : EulerAngles(NiPoint3_ZERO), fSpeed(0.0f) {}
    MovementVector& operator=(const MovementVector& r) { EulerAngles = r.EulerAngles; fSpeed = r.fSpeed; return *this; }
};

template <class T> class WeightedModifierVisitor {
public:
    struct Modifier {
        float fWeight;
        T Value;
        Modifier() : fWeight(0.0f) {}
    };
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(Modifier& arModifier) = 0;
    virtual bool GetNext(Modifier& arModifier) = 0;
};

template <class T> class MovementArbitrationScheme {
public:
    virtual ~MovementArbitrationScheme();
    char pad8[8];
};

template <class T> class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x14256a5c0
template <class T>
bool MovementArbitrationMaxWeight<T>::DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue)
{
    typename WeightedModifierVisitor<T>::Modifier modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Value;
        float fMax = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMax) {
                fMax = modifier.fWeight;
                arRetValue = modifier.Value;
            }
        }
        return (fMax > 0.0f) ? true : false;
    }
    return false;
}

template bool MovementArbitrationMaxWeight<MovementVector>::DoArbitrate(WeightedModifierVisitor<MovementVector>&, MovementVector&);
}   // namespace ns_MovementArbitrationMaxWeight_MovementVector_DoArbitrate

// @f4 0x142b40b40  bscore/bscoremath.h:47
extern float DEG_1_MovementArbitrationVectorAdd;
extern float DEG_15_MovementArbitrationVectorAdd;

// Derives one global setting from another at startup.
void init_DEG_15_MovementArbitrationVectorAdd()
{
    DEG_15_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd * 15.0f;
}

// @f4 0x142b40b60  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementArbitrationVectorAdd;
extern float DEG_1_MovementArbitrationVectorAdd;

void init_DEG_1_MovementArbitrationVectorAdd()
{
    DEG_1_MovementArbitrationVectorAdd = DEG_TO_RAD_MovementArbitrationVectorAdd;
}

// @f4 0x142b40b80  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementArbitrationVectorAdd;
extern float fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd()
{
    fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd = DEG_15_MovementArbitrationVectorAdd;
}

// @f4 0x142b40ba0  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementArbitrationVectorAdd;
extern float fSmallAngleS_MovementArbitrationVectorAdd;

void init_Movement_Constants_fSmallAngleS_MovementArbitrationVectorAdd()
{
    fSmallAngleS_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd;
}

// @f4 0x142b40bc0  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementArbitrationVectorAdd;
extern float fSmallAngleSpeedS_MovementArbitrationVectorAdd;

void init_Movement_Constants_fSmallAngleSpeedS_MovementArbitrationVectorAdd()
{
    fSmallAngleSpeedS_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd;
}
