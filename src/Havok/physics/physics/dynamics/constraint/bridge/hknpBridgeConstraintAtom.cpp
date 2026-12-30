// Functions of Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkpConstraintInfo.h"
#include "types/hkpConstraintData.h"
#include "types/hkpWrappedConstraintData.h"
#include "types/hknpBridgeConstraintAtom.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpJacobianSchema.h"
#include "types/hkpConstraintQueryOut.h"

// @f4 0x141f93370  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:17
namespace ns_hknpBridgeConstraintAtom_ctor {
struct hknpBridgeConstraintAtom;

struct hknpBridgeConstraintAtom
{
    unsigned short m_type;
    uint8_t pad2[0x6];
    unsigned char m8[8];
};

hknpBridgeConstraintAtom* hknpBridgeConstraintAtom_ctor(hknpBridgeConstraintAtom* apArg1)
{
    apArg1->m_type = 1;
    apArg1->m8[0] = 0;
    apArg1->m8[1] = 0;
    apArg1->m8[2] = 0;
    apArg1->m8[3] = 0;
    apArg1->m8[4] = 0;
    apArg1->m8[5] = 0;
    apArg1->m8[6] = 0;
    apArg1->m8[7] = 0;
    return apArg1;
}
}   // namespace ns_hknpBridgeConstraintAtom_ctor

// @f4 0x141f93390  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:21
namespace ns_hknpBridgeConstraintAtom_init {
struct hkpConstraintData {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getConstraintInfo();
    virtual void isValid();
    virtual void setMaximumLinearImpulse();
    virtual void setMaximumAngularImpulse();
    virtual void setBreachImpulse();
    virtual void getMaximumLinearImpulse();
    virtual void getMaximumAngularImpulse();
    virtual void getBreachImpulse();
    virtual void setBodyToNotify();
    virtual void getNotifiedBodyIndex();
    virtual void setSolvingMethod();
    virtual void setInertiaStabilizationFactor();
    virtual void getInertiaStabilizationFactor();
    virtual void getRuntimeInfo(uint8_t flag, void* out);
};

struct hknpBridgeConstraintAtom {
    uint32_t unk00;
    uint32_t m_numSolverResults;
    hkpConstraintData* m_constraintData;
    void init(hkpConstraintData* target, bool flag);
};

void hknpBridgeConstraintAtom::init(hkpConstraintData* ctData, bool wantsRuntime)
{
    m_constraintData = ctData;
    uint32_t rti[2];
    ctData->getRuntimeInfo(wantsRuntime, rti);
    m_numSolverResults = rti[1];
}
}   // namespace ns_hknpBridgeConstraintAtom_init

// @f4 0x141f933d0  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:33
namespace ns_hknpMalleableConstraintData_ctor_hkpConstraintData {
struct Holder;
struct Target;

extern uint64_t hknpMalleableConstraintData_vftable[];


struct hknpMalleableConstraintData
{
    uint64_t* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpBridgeConstraintAtom sub;
    uint8_t flag;
    float value;
};

void hkpWrappedConstraintData_ctor_hkpConstraintData(void* self, void* arg2);
void hknpBridgeConstraintAtom_ctor(hknpBridgeConstraintAtom* sub);
void hknpBridgeConstraintAtom_init(Holder*, Target*, uint8_t);

hknpMalleableConstraintData* hknpMalleableConstraintData_ctor_hkpConstraintData(hknpMalleableConstraintData* self, hkpConstraintData* constraintData, bool wantsRuntime)
{
    bool savedFlag = wantsRuntime;
    hkpWrappedConstraintData_ctor_hkpConstraintData(self, constraintData);
    self->vtable = hknpMalleableConstraintData_vftable;
    hknpBridgeConstraintAtom_ctor(&self->sub);
    (&self->flag)[0] = savedFlag;
    self->value = 0.01f;
    hknpBridgeConstraintAtom_init(reinterpret_cast<Holder*>(&self->sub), reinterpret_cast<Target*>(self), savedFlag);
    return self;
}
}   // namespace ns_hknpMalleableConstraintData_ctor_hkpConstraintData

// @f4 0x141f93490  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:46
namespace ns_hknpMalleableConstraintData_dtor {
struct hknpMalleableConstraintData;

struct hknpMalleableConstraintData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpMalleableConstraintData_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hknpMalleableConstraintData_dtor(hknpMalleableConstraintData* apArg1)
{
    apArg1->m0 = hknpMalleableConstraintData_vftable;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpMalleableConstraintData_dtor

// @f4 0x141f93510  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:73
namespace ns_hknpMalleableConstraintData_setStrength {
    struct hknpMalleableConstraintData { unsigned int prefix[15]; float value;
    void setStrength(float value);
};
void hknpMalleableConstraintData::setStrength(float tau) { this->value = tau; }
}   // namespace ns_hknpMalleableConstraintData_setStrength

// @f4 0x141f93520  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:78
namespace ns_hknpMalleableConstraintData_getStrength {


class hknpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    float getStrength() const;

private:
    hknpBridgeConstraintAtom m_atom;
    int m_wantsRuntime;
    float m_strength;
};

// src: PC_PDB_2019 0x141f93520
float hknpMalleableConstraintData::getStrength() const {
    return m_strength;
}
}   // namespace ns_hknpMalleableConstraintData_getStrength

// @f4 0x141f93530  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:88
// hknpMalleableConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier (hknpConstraintDataTypes enum value).
// src: PC_PDB_2019 0x141f93530
int hknpMalleableConstraintData_getType()
{
    return 13;
}

// @f4 0x141f93540  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:50
namespace ns_hknpMalleableConstraintData_getConstraintInfo {
struct hknpMalleableConstraintData;
struct hkpConstraintData;
struct ConstraintInfo;

struct hknpMalleableConstraintData
{
    uint8_t pad0[0x18];
    hkpConstraintData* m18; // +0x18
    unsigned char m20; // +0x20
};

struct hkpConstraintData
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getConstraintInfo(void*);
};

struct ConstraintInfo
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};


void* hknpMalleableConstraintData_getConstraintInfo(hknpMalleableConstraintData* apArg1, ConstraintInfo* info)
{
    apArg1->m18->getConstraintInfo(info);
    info->m10 = &apArg1->m20;
    info->m18 = 0x18;
    return &apArg1->m20;
}
}   // namespace ns_hknpMalleableConstraintData_getConstraintInfo

// @f4 0x141f93580  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:83
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* hknpMalleableConstraintData_isValid(Object* apArg1, void* apArg2)
{
    apArg1->m18->vf6(apArg2);
    return apArg2;
}

// @f4 0x141f935b0  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:58
namespace ns_hknpMalleableConstraintData_getRuntimeInfo {
// src: PC_PDB_2019 0x141f935b0


// The constraint data interface; only the runtime-info slot this forwarder reaches is described.
class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;  // 0x00
        int m_numSolverResults;       // 0x04
    };

    virtual void V00();
    virtual void V01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getConstraintInfo();
    virtual void isValid();
    virtual void setMaximumLinearImpulse();
    virtual void setMaximumAngularImpulse();
    virtual void setBreachImpulse();
    virtual void getMaximumLinearImpulse();
    virtual void getMaximumAngularImpulse();
    virtual void getBreachImpulse();
    virtual void setBodyToNotify();
    virtual void getNotifiedBodyIndex();
    virtual void setSolvingMethod();
    virtual void setInertiaStabilizationFactor();
    virtual void getInertiaStabilizationFactor();
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;  // 0x90
};

// The wrapper keeps the constraint data it stands for.
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    unsigned char m_unk010[0x10];        // 0x08
    hkpConstraintData* m_constraintData;  // 0x18
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

void hknpMalleableConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}
}   // namespace ns_hknpMalleableConstraintData_getRuntimeInfo

// @f4 0x141f935d0  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:63
namespace ns_hknpMalleableConstraintData_buildJacobian {
struct hkpVelocityAccumulator;
class hkpConstraintInstance;
struct hkpViolatedConstraintArray;
class hkpConstraintRuntime;


// src: PC_PDB_2019 (hkpConstraintQueryStepInfo)
class hkpConstraintQueryStepInfo
{
public:
    float m_substepDeltaTime;               // 00
    float m_microStepDeltaTime;             // 04
    float m_substepInvDeltaTime;            // 08
    float m_frameDeltaTime;                 // 0c
    float m_frameInvDeltaTime;              // 10
    float m_invNumSteps;                    // 14
    float m_invNumStepsTimesMicroSteps;     // 18
    float m_maxConstraintViolationSqrd;     // 1c
    float m_rhsFactor;                      // 20
    float m_virtMassFactor;                 // 24
    float m_frictionRhsFactor;              // 28
};

// src: PC_PDB_2019 (hkpConstraintQueryIn)
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    const hkpVelocityAccumulator* m_bodyA;              // 30
    const hkpVelocityAccumulator* m_bodyB;              // 38
    const hkTransformf* m_transformA;                   // 40
    const hkTransformf* m_transformB;                   // 48
    float m_tau;                                        // 50
    float m_damping;                                    // 54
    hkSimdFloat32 m_maxConstraintViolationSqrdSimd;     // 60
    hkpConstraintInstance* m_constraintInstance;        // 70
    hkpViolatedConstraintArray* m_violatedConstraints;  // 78
    unsigned int m_accumulatorAIndex;                   // 80
    unsigned int m_accumulatorBIndex;                   // 84
    void* m_beginConstraints;                           // 88
};


// src: Havok (hkpConstraintData)
class hkpConstraintData
{
public:
    // src: Havok (hkpConstraintData::ConstraintInfo)
    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaInfo(0) {}

        hkpConstraintAtom* m_atoms;     // 10
        int m_sizeOfAllAtoms;           // 18
        int m_extraSchemaInfo;          // 1c
    };

    virtual ~hkpConstraintData();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const;

    unsigned int m_memSizeAndRefCount;  // 08
    unsigned __int64 m_userData;        // 10
};

// src: Havok (hkpWrappedConstraintData)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    hkpConstraintData* m_constraintData;    // 18
};

// src: Havok (hknpBridgeConstraintAtom)
struct hknpBridgeConstraintAtom
{
    unsigned short m_type;                  // 00
    hkpConstraintData* m_buildJacobianFunc;              // 08
    hkpConstraintData* m_constraintData;    // 10
};

// src: PC_PDB_2019 (hknpMalleableConstraintData)
class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

    hknpBridgeConstraintAtom m_atom;    // 20
    bool m_wantsRuntime;                // 38
    float m_strength;                   // 3c
};

// src: Havok
void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

// src: PC_PDB_2019 0x141f935d0
void hknpMalleableConstraintData::buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpConstraintQueryIn min = in;
    min.m_virtMassFactor = min.m_virtMassFactor * m_strength;

    ConstraintInfo info;
    m_constraintData->getConstraintInfo(info);
    hknpSolverBuildJacobianFromAtomsNotContact(info.m_atoms, info.m_sizeOfAllAtoms, min, out);
}
}   // namespace ns_hknpMalleableConstraintData_buildJacobian

// @f4 0x141f93680  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:95
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index


namespace hkpConstraintDataUtils
{
hkpConstraintData* deepClone(const hkpConstraintData* data);
}


class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    hknpMalleableConstraintData(hkpConstraintData* constraintData, bool wantsRuntime) throw();
    virtual hkpWrappedConstraintData* deepClone() const;
    float getStrength() const throw();

    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char m_atom[0x18];                  // 0x20
    hkBool m_wantsRuntime;              // 0x38
    float m_strength;                   // 0x3c
};

void hknpMalleableConstraintData_setStrength(hknpMalleableConstraintData* data, float strength) throw();   // setStrength

// src: PC_PDB_2019 0x141f93680
hkpWrappedConstraintData* hknpMalleableConstraintData::deepClone() const
{
    hkpConstraintData* clonedData = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpMalleableConstraintData* clone = new hknpMalleableConstraintData(clonedData, m_wantsRuntime);
    clonedData->removeReference();
    hknpMalleableConstraintData_setStrength(clone, getStrength());
    return clone;
}

// @f4 0x141f93740  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.h:56
namespace ns_hknpMalleableConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpMalleableConstraintData_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpMalleableConstraintData_operator_new

// @f4 0x141f93770  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.h:56
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpMalleableConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f937c0
namespace ns_hknpMalleableConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMalleableConstraintData_dtor(void* self);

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
    hknpMalleableConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpMalleableConstraintData_scalar_deleting_dtor
