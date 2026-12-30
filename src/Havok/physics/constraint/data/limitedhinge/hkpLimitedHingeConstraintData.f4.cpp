// Functions of Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hkpSolverResults.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpAngFrictionConstraintAtom.h"
#include "types/hkpAngLimitConstraintAtom.h"
#include "types/hkp2dAngConstraintAtom.h"
#include "types/hkpConstraintMotor.h"

// @f4 0x14192a700  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:17
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpLimitedHingeConstraintData_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    // Sets the identity rotation.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setIdentity();
};
// The first three rows of Havok's constant table: the identity rotation's columns.  src: reasoned
extern const hkRotationf g_vectorfConstants_29_m128_f32_0;
HK_FORCE_INLINE void hkRotationf::setIdentity()
{
    m_col0.m_quad = g_vectorfConstants_29_m128_f32_0.m_col0.m_quad;
    m_col1.m_quad = g_vectorfConstants_29_m128_f32_0.m_col1.m_quad;
    m_col2.m_quad = g_vectorfConstants_29_m128_f32_0.m_col2.m_quad;
}
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
class hkTransformf {
public:
    // Sets no rotation and no translation.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.m_quad = _mm_setzero_ps();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// The base of the old physics constraint data classes.  src: modding community (Buffout 4 PDB); fields src: modding
// community (Havok headers)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};
// A hinge with a limited angle range, friction and an optional motor.  src: PC_PDB_2019 0x14192a700 (class, field)
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    // The atoms of the constraint.  src: PC_PDB_2019 (type name); fields src: modding community (Havok headers),
    // types not needed here kept as bytes
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        struct __declspec(align(16)) {
            unsigned short m_type;                  // +00
            unsigned char pad02[0xe];
            hkTransformf m_transformA;              // +10
            hkTransformf m_transformB;              // +50
        } m_transforms;
        unsigned char m_setupStabilization[0x10];  // +90
        struct {
            unsigned short m_type;                  // +A0
            hkBool m_isEnabled;                     // +A2
            unsigned char m_motorAxis;              // +A3
            short m_initializedOffset;              // +A4
            short m_previousTargetAngleOffset;      // +A6
            short m_correspondingAngLimitSolverResultOffset;    // +A8
            unsigned char padAA[0x2];
            float m_targetAngle;                    // +AC
            hkpConstraintMotor* m_motor;            // +B0
            unsigned char padB8[0x10];
        } m_angMotor;
        struct {
            unsigned short m_type;                  // +C8
            hkBool m_isEnabled;                     // +CA
            unsigned char m_firstFrictionAxis;      // +CB
            unsigned char m_numFrictionAxes;        // +CC
            unsigned char padCD[0x3];
            float m_maxFrictionTorque;              // +D0
            unsigned char padD4[0x4];
        } m_angFriction;
        struct {
            unsigned short m_type;                  // +D8
            unsigned char m_isEnabled;              // +DA
            unsigned char m_limitAxis;              // +DB
            float m_minAngle;                       // +DC
            float m_maxAngle;                       // +E0
            float m_angularLimitsTauFactor;         // +E4
        } m_angLimit;
        struct {
            unsigned short m_type;                  // +E8
            unsigned char m_freeRotationAxis;       // +EA
            unsigned char padEB[0x5];
        } m_2dAng;
        unsigned char m_ballSocket[0x20];           // +F0
    };
    // src: PC_PDB_2019 (bound name)
    hkpLimitedHingeConstraintData();

    Atoms m_atoms;    // +20
};

// Identity frames, no motor, no friction about the first axis, limits of minus to plus pi, and the second axis
// left free.  src: PC_PDB_2019 0x14192a700
hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
    m_atoms.m_angLimit.m_limitAxis = 0;
    m_atoms.m_angLimit.m_minAngle = -3.14159265358979f;
    m_atoms.m_angLimit.m_maxAngle = 3.14159265358979f;
    m_atoms.m_angLimit.m_angularLimitsTauFactor = 1.0f;
    m_atoms.m_angFriction.m_firstFrictionAxis = 0;
    m_atoms.m_angFriction.m_numFrictionAxes = 1;
    m_atoms.m_angFriction.m_maxFrictionTorque = 0.0f;
    m_atoms.m_angMotor.m_initializedOffset = 0x50;
    m_atoms.m_angMotor.m_previousTargetAngleOffset = 0x54;
    m_atoms.m_angMotor.m_correspondingAngLimitSolverResultOffset = 0x20;
    m_atoms.m_angMotor.m_isEnabled = false;
    m_atoms.m_angMotor.m_motorAxis = 0;
    m_atoms.m_angMotor.m_targetAngle = 0.0f;
    m_atoms.m_angMotor.m_motor = 0;
}
}   // namespace ns_hkpLimitedHingeConstraintData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192a800  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:70
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_OFFSET_OF")
namespace ns_hkpLimitedHingeConstraintData_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;



// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    hkBool m_isEnabled;                                 // +02
    unsigned char m_motorAxis;                          // +03
    short m_initializedOffset;                          // +04
    short m_previousTargetAngleOffset;                  // +06
    short m_correspondingAngLimitSolverResultOffset;    // +08
    float m_targetAngle;                                // +0C
    hkpConstraintMotor* m_motor;                        // +10
    unsigned char m_padding[16];                        // +18
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    unsigned char m_padding[14];
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    virtual ~hkpConstraintData() {}
    unsigned __int64 m_userData;    // +10
};

// A hinge with an angle limit, friction and an optional motor.  src: PC_PDB_2019 (class name)
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    // The solver rows of the hinge, in order.  src: modding community (Havok headers)
    enum {
        SOLVER_RESULT_MOTOR = 0,
        SOLVER_RESULT_MOTOR_INTERNAL = 1,
        SOLVER_RESULT_FRICTION = 2,
        SOLVER_RESULT_FRICTION_INTERNAL = 3,
        SOLVER_RESULT_LIMIT = 4,
        SOLVER_RESULT_ANG_0 = 5,
        SOLVER_RESULT_ANG_1 = 6,
        SOLVER_RESULT_LIN_0 = 7,
        SOLVER_RESULT_LIN_1 = 8,
        SOLVER_RESULT_LIN_2 = 9,
        SOLVER_RESULT_MAX = 10
    };

    // The block of solver state kept for each constraint instance.  src: modding community (Havok headers);
    // offsets src: reasoned (from the stores)
    struct Runtime {
        hkpSolverResults m_solverResults[SOLVER_RESULT_MAX];    // +00
        unsigned char m_initialized;                            // +50
        float m_previousTargetAngle;                            // +54
    };

    // The atoms of the hinge, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpAngMotorConstraintAtom m_angMotor;                 // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +C8
        hkpAngLimitConstraintAtom m_angLimit;                 // +D8
        hkp2dAngConstraintAtom m_2dAng;                       // +E8
        hkpBallSocketConstraintAtom m_ballSocket;             // +F8
    };

    hkpLimitedHingeConstraintData();
    // src: PC_PDB_2019 (bound name)
    virtual ~hkpLimitedHingeConstraintData();

    Atoms m_atoms;    // +20
};

// Releases the motor.  src: PC_PDB_2019 0x14192a800
hkpLimitedHingeConstraintData::~hkpLimitedHingeConstraintData()
{
    if (m_atoms.m_angMotor.m_motor) {
        m_atoms.m_angMotor.m_motor->removeReference();
    }
}
}   // namespace ns_hkpLimitedHingeConstraintData_dtor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_OFFSET_OF")
