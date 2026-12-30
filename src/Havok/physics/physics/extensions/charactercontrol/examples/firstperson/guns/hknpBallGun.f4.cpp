// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "types/hknpFirstPersonGunBulletListener.h"
#include "types/hkLocalFrame.h"
#include "types/hknpMaterialLibrary.h"

// @f4 0x141f8aaa0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.cpp:30
namespace ns_hknpBallGun_ctor_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;






template <class T>
class hkQueue {
public:
    hkQueue();
    void setCapacity(int n);

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(numBytes)); }
    static void operator delete(void*, size_t) {}

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hknpShape;

template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

struct hknpMaterialId {
    hknpMaterialId() : m_value(0xffff) {}
    unsigned short m_value;
};

struct hknpMotionPropertiesId {
    hknpMotionPropertiesId() : m_value(0xffff) {}
    unsigned short m_value;
};

class hknpFirstPersonGun {
public:
    hknpFirstPersonGun();
    virtual ~hknpFirstPersonGun();

    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    uint8_t m_type;
    hkStringPtr m_name;
    void* m_listeners[4];
};

class hknpBallGun : public hknpFirstPersonGun {
public:
    hknpBallGun(int numBullets, unsigned int raiseContactEvents);
    virtual ~hknpBallGun();

    float m_bulletRadius;
    float m_bulletVelocity;
    float m_bulletMass;
    float m_damageMultiplier;
    int m_maxBulletsInWorld;
    hkVector4f m_bulletOffsetFromCenter;
    hkQueue<hknpBodyId>* m_addedBodyIds;
    hknpMaterialId m_materialId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkRefPtr<hknpShape> m_bulletShape;
    unsigned int m_raiseContactEvents;
};

// src: PC_PDB_2019 0x141f8aaa0
hknpBallGun::hknpBallGun(int numBullets, unsigned int raiseContactEvents)
    : m_bulletRadius(0.2f),
      m_bulletVelocity(40.0f),
      m_bulletMass(50.0f),
      m_damageMultiplier(50.0f),
      m_maxBulletsInWorld(numBullets),
      m_raiseContactEvents(raiseContactEvents) {
    m_bulletOffsetFromCenter.setZero();
    m_type = 1;
    m_name = "BallGun";
    m_addedBodyIds = new hkQueue<hknpBodyId>();
    m_addedBodyIds->setCapacity(numBullets);
}
}   // namespace ns_hknpBallGun_ctor_int

// @f4 0x141f8ab70  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.cpp:43
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBallGun_ctor_hkFinishLoadedObjectFlag {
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
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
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






// A first-in, first-out queue in a ring buffer.  src: modding community (Havok headers)
template <class T>
class hkQueue {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkQueue();
    // src: PC_PDB_2019 (bound name)
    void setCapacity(int n);
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkQueue)); }
    // src: PC_PDB_2019 (bound name)
    ~hkQueue();
    HK_FORCE_INLINE bool isEmpty() const { return m_elementsInUse == 0; }
    // Takes the oldest element out.  src: modding community (Havok headers)
    HK_FORCE_INLINE void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    T* m_data;              // +00
    int m_capacity;         // +08
    int m_head;             // +0C
    int m_tail;             // +10
    int m_elementsInUse;    // +14
};
class hknpWorld;
// The base of the demo guns.  src: modding community (Buffout 4 PDB); fields before the listeners src: reasoned
class hknpFirstPersonGun : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpFirstPersonGun();
    // src: PC_PDB_2019 (bound name)
    hknpFirstPersonGun(hkFinishLoadedObjectFlag flag);
    // The kinds of gun.  src: reasoned (the ball gun's value)
    enum Type { TYPE_BALL_GUN = 1 };
    hkEnum<Type, unsigned char> m_type;    // +10
    unsigned char pad11[0x17];
    hkArray<hknpFirstPersonGunBulletListener*> m_listeners;    // +28
    unsigned char pad38[0x8];
};
// A gun that shoots balls.  src: PC_PDB_2019 0x141f8abf0 (class, field names and types)
class hknpBallGun : public hknpFirstPersonGun {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpBallGun();
    // src: PC_PDB_2019 (bound name)
    hknpBallGun(hkFinishLoadedObjectFlag flag);

    float m_bulletRadius;                          // +40
    float m_bulletVelocity;                        // +44
    float m_bulletMass;                            // +48
    float m_damageMultiplier;                      // +4C
    int m_maxBulletsInWorld;                       // +50
    hkVector4f m_bulletOffsetFromCenter;           // +60
    hkQueue<hknpBodyId>* m_addedBodyIds;           // +70
    hknpMaterialId m_materialId;                   // +78
    hknpMotionPropertiesId m_motionPropertiesId;   // +7A
    hkRefPtr<hknpShape> m_bulletShape;             // +80
    unsigned int m_raiseContactEvents;             // +88
};

// A loaded gun gets its type and a new queue for the bullets it fires.  src: PC_PDB_2019 0x141f8ab70
hknpBallGun::hknpBallGun(hkFinishLoadedObjectFlag flag) : hknpFirstPersonGun(flag), m_bulletShape(0)
{
    if (flag.m_finishing) {
        m_type = TYPE_BALL_GUN;
        m_addedBodyIds = new hkQueue<hknpBodyId>();
        m_addedBodyIds->setCapacity(m_maxBulletsInWorld);
    }
}
}   // namespace ns_hknpBallGun_ctor_hkFinishLoadedObjectFlag
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f8abf0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.cpp:56
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBallGun_dtor {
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
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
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
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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


template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// A first-in, first-out queue in a ring buffer.  src: modding community (Havok headers)
template <class T>
class hkQueue {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkQueue)); }
    // src: PC_PDB_2019 (bound name)
    ~hkQueue();
    HK_FORCE_INLINE bool isEmpty() const { return m_elementsInUse == 0; }
    // Takes the oldest element out.  src: modding community (Havok headers)
    HK_FORCE_INLINE void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    T* m_data;              // +00
    int m_capacity;         // +08
    int m_head;             // +0C
    int m_tail;             // +10
    int m_elementsInUse;    // +14
};
class hknpWorld;
class hknpShape : public hkReferencedObject {
};
// Hears about a gun's bullets.  src: modding community (Buffout 4 PDB); slot order src: reasoned
class hknpFirstPersonGunBulletListener : public hkReferencedObject {
public:
    virtual void bulletCreatedCallback(hknpBodyId bullet, hknpWorld* world);
    virtual void bulletDeletedCallback(hknpBodyId bullet, hknpWorld* world);
};
// The base of the demo guns.  src: modding community (Buffout 4 PDB); fields before the listeners src: reasoned
class hknpFirstPersonGun : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpFirstPersonGun();
    unsigned char pad10[0x18];
    hkArray<hknpFirstPersonGunBulletListener*> m_listeners;    // +28
    unsigned char pad38[0x8];
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpMotionPropertiesId {
    unsigned short m_value;
};
// A gun that shoots balls.  src: PC_PDB_2019 0x141f8abf0 (class, field names and types)
class hknpBallGun : public hknpFirstPersonGun {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpBallGun();

    float m_bulletRadius;                          // +40
    float m_bulletVelocity;                        // +44
    float m_bulletMass;                            // +48
    float m_damageMultiplier;                      // +4C
    int m_maxBulletsInWorld;                       // +50
    hkVector4f m_bulletOffsetFromCenter;           // +60
    hkQueue<hknpBodyId>* m_addedBodyIds;           // +70
    hknpMaterialId m_materialId;                   // +78
    hknpMotionPropertiesId m_motionPropertiesId;   // +7A
    hkRefPtr<hknpShape> m_bulletShape;             // +80
    unsigned int m_raiseContactEvents;             // +88
};

// Tells the listeners about every bullet still out, then frees the queue.  src: PC_PDB_2019 0x141f8abf0
hknpBallGun::~hknpBallGun()
{
    while (!m_addedBodyIds->isEmpty()) {
        hknpBodyId id;
        m_addedBodyIds->dequeue(id);
        for (int i = m_listeners.getSize() - 1; i >= 0; i--) {
            m_listeners[i]->bulletDeletedCallback(id, 0);
        }
    }
    delete m_addedBodyIds;
}
}   // namespace ns_hknpBallGun_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f8ad10  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.cpp:84
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpBallGun_fireGun {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
class hknpSphereShape : public hknpShape {
public:
  static hknpSphereShape *createSphereShape(const hkVector4f &, float);
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {
  enum Preset { DYNAMIC = 1 };
};
struct hknpBodyCinfo {
  hknpBodyCinfo();
  const hknpShape *m_shape;
  hknpBodyId m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  unsigned m_collisionFilterInfo;
  hknpCollisionFlags m_flags;
  float m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
  hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo {
  hknpMotionCinfo();
  void initializeWithMass(const hknpBodyCinfo *, int, float);
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass;
  float m_massFactor;
  float m_maxLinearAccelerationDistancePerStep;
  float m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal;
  hkVector4f m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity;
  hkVector4f m_angularVelocity;
};
class hknpMotionProperties {
public:
  unsigned m_isExclusive;
  unsigned m_flags;
  float m_gravityFactor, m_timeFactor, m_maxLinearSpeed, m_maxAngularSpeed;
  float m_linearDamping, m_angularDamping;
  float m_solverStabilizationSpeedThreshold, m_solverStabilizationSpeedReduction, m_maxDistSqrd,
      m_maxRotSqrd, m_invBlockSize;
  short m_pathingUpperThreshold, m_pathingLowerThreshold;
  unsigned char m_numDeactivationFrequencyPasses, m_deactivationVelocityScaleSquare,
      m_minimumPathingVelocityScaleSquare, m_spikingVelocityScaleThresholdSquared,
      m_minimumSpikingVelocityScaleSquared;
  explicit hknpMotionProperties(hknpMotionPropertiesId::Preset preset) : m_isExclusive(0) {
    setPreset(preset, 9.81f, 1.0f);
  }
  void setPreset(hknpMotionPropertiesId::Preset, float, float);
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
  hknpMotionPropertiesId addEntry(const hknpMotionProperties &);
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  void checkRead() { Accessor<0> read(*this); }
  template <int WRITE> struct Accessor {
    hknpThreadSafetyCheck &m_owner;
    explicit Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
      if (WRITE)
        m_owner.acquireWriteAccess();
      else
        m_owner.acquireReadAccess();
    }
    ~Accessor() {
      if (WRITE)
        m_owner.releaseWriteAccess();
      else
        m_owner.releaseReadAccess();
    }
  };
};
namespace hknpActivationMode {
enum Enum { ACTIVATE = 1 };
}
typedef hknpThreadSafetyCheck::Accessor<1> WriteAccess;

class hknpWorld : public hkReferencedObject {
public:
  enum AdditionMode { ADD_IMMEDIATELY = 2 };
  enum AdditionFlagsEnum { DEFAULT_FLAGS = 0 };
  char m_managersAndSimulation[0x5a0];
  hkVector4f m_gravity;
  hkReferencedObject* m_defaultModifierSet;
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char m_qualityAndDispatchState[0xb8];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hkVector4f &getGravity() const {
    m_threadSafetyCheck.checkRead();
    return m_gravity;
  }
  hknpMotionId createMotion(const hknpMotionCinfo &);
  hknpBodyId createBody(const hknpBodyCinfo &, AdditionMode,
                        hkFlags<AdditionFlagsEnum, unsigned char>);
  __forceinline hknpBodyId createDynamicBody(const hknpBodyCinfo &body,
                                             const hknpMotionCinfo &motion, AdditionMode mode,
                                             hkFlags<AdditionFlagsEnum, unsigned char> flags) {
    WriteAccess access(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    hknpBodyCinfo copy(body);
    copy.m_motionId = createMotion(motion);
    return createBody(copy, mode, flags);
  }
  void destroyBodies(const hknpBodyId *, int, hknpActivationMode::Enum);
  hknpMaterialLibrary *accessMaterialLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_materialLibrary;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    m_threadSafetyCheck.checkRead();
    return m_motionPropertiesLibrary;
  }
};
class hknpFirstPersonGunBulletListener : public hkReferencedObject {
public:
  virtual ~hknpFirstPersonGunBulletListener();

  // The first two callbacks receive a body ID and a world. The last receives two vectors.
  virtual void bulletCreatedCallback(hknpBodyId, hknpWorld *);
  virtual void bulletDeletedCallback(hknpBodyId, hknpWorld *);
  virtual void fireGunCallback(const hkVector4f &, const hkVector4f &);
};
template <class T> class hkQueue {
public:
  T *m_data;
  int m_capacity, m_head, m_tail, m_elementsInUse;
  void setCapacity(int);
  void enqueue(const T &id) {
    if (m_elementsInUse >= m_capacity) {
      if (m_capacity == 0)
        setCapacity(8);
      else
        setCapacity(m_capacity + m_capacity);
    }
    if (m_tail == m_capacity)
      m_tail = 0;
    m_data[m_tail++] = id;
    ++m_elementsInUse;
  }
  T dequeue() {
    T result = m_data[m_head++];
    if (m_head == m_capacity)
      m_head = 0;
    --m_elementsInUse;
    return result;
  }
};
class hknpFirstPersonGun : public hkReferencedObject {
public:
  unsigned char m_type;
  hkStringPtr m_name;
  unsigned char m_keyboardKey;
  hkArray<hknpFirstPersonGunBulletListener *> m_listeners;
  unsigned m_collisionFilterInfo;
  struct SweepSphereOut {
    hkVector4f m_position, m_normal;
    unsigned m_shapeKey;
    hknpBodyId m_bodyId;
  };
  static hkResult sweepSphere(const hknpWorld *, const hkVector4f &, float, const hkVector4f &,
                              SweepSphereOut &, unsigned);
  static void calcVelocityToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &,
                                   float, hkVector4f &);
};
extern const float real_43480000;
class hknpBallGun : public hknpFirstPersonGun {
public:
  virtual void fireGun(hknpWorld *, const hkTransformf &);
  float m_bulletRadius, m_bulletVelocity, m_bulletMass, m_damageMultiplier;
  int m_maxBulletsInWorld;
  hkVector4f m_bulletOffsetFromCenter;
  hkQueue<hknpBodyId> *m_addedBodyIds;
  hknpMaterialId m_materialId;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkRefPtr<hknpShape> m_bulletShape;
  unsigned m_raiseContactEvents;
};
// src: PC_PDB_2019 0x141f8ad10
void hknpBallGun::fireGun(hknpWorld *world, const hkTransformf &viewTransform) {
  hkVector4f from = viewTransform.getTranslation();
  hkVector4f direction = viewTransform.getColumn<0>();
  hkVector4f sweepStart, sweepEnd;
  sweepStart.setAdd(from, direction);
  const float distance = real_43480000;
  sweepEnd.setAddMul(sweepStart, direction, hkSimdReal::fromFloat(distance));
  if (!m_materialId.isValid()) {
    hknpMaterial mtl;
    mtl.m_restitution.setZero();
    mtl.m_dynamicFriction.setOne();
    m_materialId = world->accessMaterialLibrary()->addEntry(mtl);
  }
  if (!m_motionPropertiesId.isValid()) {
    hknpMotionProperties mpi(hknpMotionPropertiesId::DYNAMIC);
    mpi.m_linearDamping = 0;
    mpi.m_angularDamping = 0.4f;
    m_motionPropertiesId = world->accessMotionPropertiesLibrary()->addEntry(mpi);
  }
  if (!m_bulletShape.val()) {
    hkVector4f vZero;
    vZero.setZero();
    m_bulletShape.setAndDontIncrementRefCount(
        hknpSphereShape::createSphereShape(vZero, m_bulletRadius));
  }
  hknpBodyCinfo bi;
  bi.m_shape = m_bulletShape.val();
  bi.m_qualityId.m_value = 11;
  bi.m_materialId = m_materialId;
  bi.m_position.setAdd(m_bulletOffsetFromCenter, sweepStart);
  bi.m_orientation.setIdentity();
  if (m_raiseContactEvents)
    bi.m_flags.orWith(0x80);
  hknpMotionCinfo mi;
  mi.initializeWithMass(&bi, 1, m_bulletMass);
  mi.m_motionPropertiesId = m_motionPropertiesId;
  SweepSphereOut target;
  if (sweepSphere(world, sweepStart, m_bulletRadius, sweepEnd, target, 0) == HK_SUCCESS) {
    calcVelocityToTarget(bi.m_position, target.m_position, world->getGravity(), m_bulletVelocity,
                         mi.m_linearVelocity);
  } else
    mi.m_linearVelocity.setMul(hkSimdReal::fromFloat(m_bulletVelocity), direction);
  hkVector4f targetPos = target.m_position;
  for (int i = 0; i < m_listeners.getSize(); ++i)
    m_listeners[i]->fireGunCallback(from, targetPos);
  hknpBodyId bulletId =
      world->createDynamicBody(bi, mi, hknpWorld::ADD_IMMEDIATELY, hknpWorld::DEFAULT_FLAGS);
  m_addedBodyIds->enqueue(bulletId);
  for (int i = 0; i < m_listeners.getSize(); ++i)
    m_listeners[i]->bulletCreatedCallback(bulletId, world);
  if (m_addedBodyIds->m_elementsInUse > m_maxBulletsInWorld) {
    hknpBodyId rbId = m_addedBodyIds->dequeue();
    for (int i = m_listeners.getSize() - 1; i >= 0; --i)
      m_listeners[i]->bulletDeletedCallback(rbId, world);
    world->destroyBodies(&rbId, 1, hknpActivationMode::ACTIVATE);
  }
}
}   // namespace ns_hknpBallGun_fireGun
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
