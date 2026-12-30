// Functions of Havok/physics/physics/dynamics/constraint/hknpConstraint in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <windows.h>
#include "shared/hkpConstraintInfo.h"
#include "hknpCollisionTypes.h"
#include "shared/hkpSolverResults.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkpConstraintQueryOut.h"

// @f4 0x141760e00  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:91
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_hknpConstraint_init {
#define HKVOLATILE_SPECIAL_MEMBERS

typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hkpConstraintAtom {
public:
  enum SolvingMethod { METHOD_STABILIZED, METHOD_OLD };
};
class hkpConstraintRuntime;
class hkpConstraintData : public hkReferencedObject {
public:
  struct ConstraintInfo {
    int m_maxSizeOfSchema, m_sizeOfSchemas, m_numSolverResults,
        m_numSolverElemTemps;
    hkpConstraintAtom *m_atoms;
    unsigned m_sizeOfAllAtoms, m_extraSchemaSize;
    ConstraintInfo() : m_extraSchemaSize(0) {}
  };
  struct RuntimeInfo {
    int m_sizeOfExternalRuntime, m_numSolverResults;
  };
  enum { BREAKABLE = 12, MALLEABLE = 13 };
  virtual int getType() const;
  virtual void getConstraintInfo(ConstraintInfo &) const;
  virtual hkBool isValid() const;
  virtual void setMaximumLinearImpulse(float);
  virtual void setMaximumAngularImpulse(float);
  virtual void setBreachImpulse(float);
  virtual float getMaximumLinearImpulse() const;
  virtual float getMaximumAngularImpulse() const;
  virtual float getBreachImpulse() const;
  virtual void setBodyToNotify(int);
  virtual hkUint8 getNotifiedBodyIndex() const;
  virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
  virtual hkResult setInertiaStabilizationFactor(float);
  virtual hkResult getInertiaStabilizationFactor(float &) const;
  virtual void getRuntimeInfo(hkBool, RuntimeInfo &) const;
  virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
  virtual void addInstance(hkpConstraintRuntime *, int) const;
  virtual void buildJacobian(const class hkpConstraintQueryIn &,
                             class hkpConstraintQueryOut &);
  virtual hkBool isBuildJacobianCallbackRequired() const;
  virtual void buildJacobianCallback(const hkpConstraintQueryIn &,
                                     const hkpConstraintQueryOut &);
};
class hkpWrappedConstraintData : public hkpConstraintData {
public:
  virtual const hkpConstraintData *getWrappedConstraintData() const;
};
class hknpConstraintCinfo;
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkRefPtr<hkpConstraintData> m_data;
  hknpConstraintId m_id;
  typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant>
      ImmediateId;
  ImmediateId m_immediateId;
  enum FlagsEnum { WANT_RUNTIME = 1, IS_IMMEDIATE = 2, IS_BREAKABLE = 0x80 };
  typedef hkFlags<FlagsEnum, hkUint8> Flags;
  Flags m_flags;
  hkUint8 m_type;
  hkpConstraintAtom *m_atoms;
  hkUint16 m_sizeOfAtoms, m_sizeOfSchemas;
  hkUint8 m_numSolverResults, m_numSolverElemTemps;
  hkUint16 m_runtimeSize;
  void *m_runtime;
  __forceinline void _initPermanent(hknpBodyId bodyA, hknpBodyId bodyB,
                                    hkpConstraintData *data,
                                    hknpConstraintId id, Flags flags) {
    m_data = data;
    m_bodyIdA = bodyA;
    m_bodyIdB = bodyB;
    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;
    if (data->getType() == hkpConstraintData::BREAKABLE ||
        data->getType() == hkpConstraintData::MALLEABLE)
      m_type =
          static_cast<hkUint8>(static_cast<hkpWrappedConstraintData *>(data)
                                   ->getWrappedConstraintData()
                                   ->getType());
    else
      m_type = static_cast<hkUint8>(data->getType());
    m_sizeOfAtoms = static_cast<hkUint16>(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas =
        static_cast<hkUint16>(info.m_sizeOfSchemas + info.m_extraSchemaSize);
    m_numSolverElemTemps = static_cast<hkUint8>(info.m_numSolverElemTemps);
    m_id = id;
    m_immediateId = ImmediateId::invalid();
    m_flags = flags;
    m_flags.clear(IS_IMMEDIATE);
    if (data->getType() == hkpConstraintData::BREAKABLE)
      m_flags.orWith(IS_BREAKABLE | WANT_RUNTIME);
    hkpConstraintData::RuntimeInfo runtime;
    data->getRuntimeInfo(m_flags.get(WANT_RUNTIME), runtime);
    m_numSolverResults = static_cast<hkUint8>(runtime.m_numSolverResults);
    m_runtime = 0;
    unsigned runtimeSize = runtime.m_sizeOfExternalRuntime;
    if (runtimeSize) {
      m_runtime = hkMemoryRouter::getInstance().heap().blockAlloc(runtimeSize);
      hkString::memSet4(m_runtime, 0, runtimeSize / 4);
    }
    m_runtimeSize = static_cast<hkUint16>(runtimeSize);
  }
  void init(const hknpConstraintCinfo &, hknpConstraintId);
};
class hknpConstraintCinfo {
public:
  hkRefPtr<hkpConstraintData> m_constraintData;
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hknpConstraint::Flags m_flags;
};

// src: shared symbol map 0x141760e00
void hknpConstraint::init(const hknpConstraintCinfo &cinfo,
                          hknpConstraintId id) {
  _initPermanent(cinfo.m_bodyIdA, cinfo.m_bodyIdB, cinfo.m_constraintData, id,
                 cinfo.m_flags);
}
}   // namespace ns_hknpConstraint_init
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x141760fd0  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:96
namespace ns_hknpConstraint_initImmediate {
class hkpConstraintAtom;
class hkpConstraintRuntime;

struct hknpBodyIdBaseDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;



class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13
    };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() { m_extraSchemaSize = 0; }

        hkpConstraintAtom* m_atoms; // 10
        hkUint32 m_sizeOfAllAtoms;  // 18
        hkUint32 m_extraSchemaSize; // 1c
    };

    virtual int getType() const;                                  // 20
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const; // 28
    virtual hkBool isValid() const;                               // 30
    virtual void getRuntimeInfo(hkBool wantRuntime, void* infoOut) const; // 38
    virtual void addInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 40
    virtual void removeInstance(void* constraint, void* runtime, int sizeOfRuntime) const; // 48
    virtual void buildJacobian(const void* in, void* out);        // 50
    virtual hkBool isBuildJacobianCallbackRequired() const;       // 58
    virtual void buildJacobianCallback(const void* in, const void* out); // 60
    virtual void setSolvingMethod(int method);                    // 68
    virtual int setInertiaStabilizationFactor(float factor);      // 70
    virtual int getInertiaStabilizationFactor(float& factorOut) const; // 78
    virtual void setMaximumLinearImpulse(float maxImpulse);       // 80
    virtual void setMaximumAngularImpulse(float maxImpulse);      // 88
    virtual void setBreachImpulse(float breachImpulse);           // 90
    virtual float getMaximumLinearImpulse() const;                // 98
    virtual float getMaximumAngularImpulse() const;               // a0
    virtual float getBreachImpulse() const;                       // a8
    virtual void setBodyToNotify(int bodyIdx);                    // b0
    virtual unsigned char getNotifiedBodyIndex() const;           // b8
    virtual hkpConstraintData* getWrappedConstraintData() const;  // c0

    hkUlong m_userData; // 10
};

class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_IMMEDIATE = 2
    };

    void initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;                  // 00
    hknpBodyId m_bodyIdB;                  // 04
    hkRefPtr<hkpConstraintData> m_data;    // 08
    hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> m_id;                        // 10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId;    // 14
    hkFlags<FlagsEnum, unsigned char> m_flags;                                                // 16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type;                          // 17
    const hkpConstraintAtom* m_atoms;      // 18
    unsigned short m_sizeOfAtoms;          // 20
    unsigned short m_sizeOfSchemas;        // 22
    unsigned char m_numSolverResults;      // 24
    unsigned char m_numSolverElemTemps;    // 25
    unsigned short m_runtimeSize;          // 26
    hkpConstraintRuntime* m_runtime;       // 28
    hkUint64 m_userData;                   // 30
};

// src: PC_PDB_2019 0x141760fd0
void hknpConstraint::initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hknpBodyId idB = bodyIdB;
    hknpBodyId idA = bodyIdA;
    m_data = data;
    m_bodyIdA = idA;
    m_bodyIdB = idB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getWrappedConstraintData()->getType());
    }
    else
    {
        m_type = static_cast<hkpConstraintData::ConstraintType>(data->getType());
    }

    m_sizeOfAtoms = static_cast<unsigned short>(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = static_cast<unsigned short>(info.m_sizeOfSchemas + info.m_extraSchemaSize);
    m_numSolverElemTemps = static_cast<unsigned char>(info.m_numSolverElemTemps);
    m_id = m_id.invalid();
    m_immediateId = m_immediateId.invalid();
    m_numSolverResults = 0;
    m_runtimeSize = 0;
    m_runtime = 0;
    m_flags.setAll(IS_IMMEDIATE);
}
}   // namespace ns_hknpConstraint_initImmediate

// @f4 0x141761120  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:106
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraint_initImmediateExportable {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;


typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

struct hkpConstraintAtom;
class hkpConstraintRuntime;

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { CONSTRAINT_TYPE_BREAKABLE = 12, CONSTRAINT_TYPE_MALLEABLE = 13 };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaSize(0) {}
        const hkpConstraintAtom* m_atoms;
        hkUint32 m_sizeOfAllAtoms;
        hkUint32 m_extraSchemaSize;
    };

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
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
    virtual void getRuntimeInfo();
    virtual void getSolverResults();
    virtual void addInstance();
    virtual void buildJacobian();
    virtual void isBuildJacobianCallbackRequired();
    virtual void buildJacobianCallback();
    virtual hkpConstraintData* getWrappedConstraintData() const;

    hkUint64 m_userData;
};

class hknpConstraint
{
public:
    void initImmediateExportable(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    void _initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    __forceinline void initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<hkUint8, hkUint8> m_flags;
    hkEnum<hkpConstraintData::ConstraintType, hkUint8> m_type;
    const hkpConstraintAtom* m_atoms;
    hkUint16 m_sizeOfAtoms;
    hkUint16 m_sizeOfSchemas;
    hkUint8 m_numSolverResults;
    hkUint8 m_numSolverElemTemps;
    hkUint16 m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    hkUint64 m_userData;
};

__forceinline void hknpConstraint::initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    int type;
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        type = data->getWrappedConstraintData()->getType();
    }
    else
    {
        type = data->getType();
    }
    m_type = hkpConstraintData::ConstraintType(type);
    m_sizeOfAtoms = hkUint16(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = hkUint16(info.m_extraSchemaSize + info.m_sizeOfSchemas);
    m_numSolverElemTemps = hkUint8(info.m_numSolverElemTemps);
}

// src: PC_PDB_2019 0x141761120
void hknpConstraint::initImmediateExportable(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpImmediateConstraintId immId)
{
    initCommon(bodyIdA, bodyIdB, data);
    m_id = hknpConstraintId::invalid();
    m_immediateId = immId;
    m_numSolverResults = 0;
    m_runtimeSize = 0;
    m_flags = 3;
    m_runtime = reinterpret_cast<hkpConstraintRuntime*>(1);
}
}   // namespace ns_hknpConstraint_initImmediateExportable
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141761270  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_char(uint32_t numberOfObjects)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(numberOfObjects));
  return;
}
}   // namespace ns_hkAllocateChunk_char

// @f4 0x1417612e0  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:15
namespace ns_hknpConstraint_initCommon {
// src: PC_PDB_2019 0x1417612e0


// hknpBodyId: hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
typedef struct { unsigned int m_value; } hknpBodyId;

// hkpConstraintData::ConstraintInfo
struct hkpConstraintInfo
{
    int                      m_maxSizeOfSchema;    // 0x00
    int                      m_sizeOfSchemas;      // 0x04
    int                      m_numSolverResults;   // 0x08
    int                      m_numSolverElemTemps; // 0x0c
    const hkpConstraintAtom* m_atoms;              // 0x10
    int                      m_sizeOfAtoms;        // 0x18
    int                      m_sizeOfRuntime;      // 0x1c
};

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALL_AND_SOCKET = 0,
        CONSTRAINT_TYPE_WHEEL           = 1,
        CONSTRAINT_TYPE_LIMITED_HINGE   = 2,
        CONSTRAINT_TYPE_RAGDOLL         = 7,
        CONSTRAINT_TYPE_FIXED           = 8,
        CONSTRAINT_TYPE_STIFF_SPRING    = 9,
        CONSTRAINT_TYPE_POINT_TO_PLANE  = 10,
        CONSTRAINT_TYPE_HINGE           = 11,
        CONSTRAINT_TYPE_PRISMATIC       = 12,
        CONSTRAINT_TYPE_PULLEY          = 13
    };

    virtual int getType() const;                                // +0x20
    virtual void getConstraintInfo(hkpConstraintInfo& info) const; // +0x28
    virtual bool isValid() const;                               // +0x30
    virtual void setBreachImpulse(float v);                     // +0x38
    virtual void setMaximumAngularImpulse(float v);             // +0x40
    virtual void setBodyToNotify(int index);                    // +0x48
    virtual float getMaximumLinearImpulse() const;              // +0x50
    virtual float getMaximumPointImpulse() const;               // +0x58
    virtual float getBreachImpulse() const;                     // +0x60
    virtual void  setMinimumPointImpulse(float v);              // +0x68
    virtual unsigned char getNotifiedBodyIndex() const;         // +0x70
    virtual void  setSolvingMethod(int method);                 // +0x78
    virtual void  setInertiaStabilizationFactor(float v);       // +0x80
    virtual void  getInertiaStabilizationFactor(float& v) const; // +0x88
    virtual void  getRuntimeInfo(bool, void* info) const;       // +0x90
    virtual void* getSolverResults(void* runtime) const;        // +0x98
    virtual void  addInstance(void* runtime, int n) const;      // +0xa0
    virtual void  buildJacobian(void* in, void* out);           // +0xa8
    virtual bool  isBuildJacobianCallbackRequired() const;      // +0xb0
    virtual void  buildJacobianCallback(const void* in, const void* out); // +0xb8

    unsigned __int64 m_userData;                                // +0x10
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraint() const;    // +0xc0

    hkRefPtr<hkpConstraintData> m_wrappedConstraintData;        // +0x18
};

class hknpConstraint
{
private:
    void _initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    unsigned int                m_id;                   // 0x10
    unsigned short              m_immediateId;          // 0x14
    unsigned char               m_flags;                // 0x16
    unsigned char               m_type;                 // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    void*                       m_runtime;              // 0x28
    unsigned __int64            m_userData;             // 0x30
};

void hknpConstraint::_initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    hkpConstraintInfo constraintInfo;

    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    constraintInfo.m_sizeOfRuntime = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.m_atoms;

    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_PULLEY)
    {
        m_type = (unsigned char)((const hkpWrappedConstraintData*)data)->getWrappedConstraint()->getType();
    }
    else
    {
        m_type = (unsigned char)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.m_sizeOfAtoms;

    // m_sizeOfSchemas holds the schema size plus the runtime size
    unsigned short schemas = (unsigned short)constraintInfo.m_sizeOfRuntime;
    schemas += (unsigned short)constraintInfo.m_sizeOfSchemas;
    m_sizeOfSchemas = schemas;

    m_numSolverElemTemps = (unsigned char)constraintInfo.m_numSolverElemTemps;
}
}   // namespace ns_hknpConstraint_initCommon

// @f4 0x141761400  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:77
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraint_initImmediate_hkHandle {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;


typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;

struct hkpConstraintAtom;
class hkpConstraintRuntime;

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { CONSTRAINT_TYPE_BREAKABLE = 12, CONSTRAINT_TYPE_MALLEABLE = 13 };

    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaSize(0) {}
        const hkpConstraintAtom* m_atoms;
        hkUint32 m_sizeOfAllAtoms;
        hkUint32 m_extraSchemaSize;
    };

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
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
    virtual void getRuntimeInfo();
    virtual void getSolverResults();
    virtual void addInstance();
    virtual void buildJacobian();
    virtual void isBuildJacobianCallbackRequired();
    virtual void buildJacobianCallback();
    virtual hkpConstraintData* getWrappedConstraintData() const;

    hkUint64 m_userData;
};

class hknpConstraint
{
public:
    void _initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpImmediateConstraintId immId);
    __forceinline void initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data);

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<hkUint8, hkUint8> m_flags;
    hkEnum<hkpConstraintData::ConstraintType, hkUint8> m_type;
    const hkpConstraintAtom* m_atoms;
    hkUint16 m_sizeOfAtoms;
    hkUint16 m_sizeOfSchemas;
    hkUint8 m_numSolverResults;
    hkUint8 m_numSolverElemTemps;
    hkUint16 m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    hkUint64 m_userData;
};

__forceinline void hknpConstraint::initCommon(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data)
{
    m_data = data;
    m_bodyIdA = bodyIdA;
    m_bodyIdB = bodyIdB;

    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;

    int type;
    if (data->getType() == hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE ||
        data->getType() == hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE)
    {
        type = data->getWrappedConstraintData()->getType();
    }
    else
    {
        type = data->getType();
    }
    m_type = hkpConstraintData::ConstraintType(type);
    m_sizeOfAtoms = hkUint16(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas = hkUint16(info.m_extraSchemaSize + info.m_sizeOfSchemas);
    m_numSolverElemTemps = hkUint8(info.m_numSolverElemTemps);
}

// src: PC_PDB_2019 0x141761400
void hknpConstraint::_initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpImmediateConstraintId immId)
{
    initCommon(bodyIdA, bodyIdB, data);
    m_id = hknpConstraintId::invalid();
    m_immediateId = immId;
}
}   // namespace ns_hknpConstraint_initImmediate_hkHandle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141761540  Havok/physics/physics/dynamics/constraint/hknpConstraint.cpp:41
namespace ns_hknpConstraint_initPermanent {
// src: PC_PDB_2019 0x141761540

struct hkpConstraintRuntime;


typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hkpConstraintInfo
{
    int uiUnknown00;
    int sizeOfSchemas;
    int uiUnknown08;
    int numSolverElemTemps;
};

class hkpConstraintQueryIn;
struct hkpConstraintAtom { enum SolvingMethod; };

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType { kTypeBreakable = 12, kTypeMalleable = 13 };  // reasoned: hknpBreakable/MalleableConstraintData wrap a constraint
    struct ConstraintInfo : hkpConstraintInfo
    {
        const hkpConstraintAtom* atoms;
        int sizeOfAtoms;
        int extraSizeOfSchemas;
    };
    struct RuntimeInfo
    {
        int runtimeSize;
        int numSolverResults;
    };

    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(float);
    virtual hkResult getInertiaStabilizationFactor(float&) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn&, hkpConstraintQueryOut&);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* GetWrappedConstraintData() const;  // name inferred from SetWrappedConstraintData
};

class hknpConstraint
{
public:
    enum FlagsEnum;
private:
    void _initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
        hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags);

    hknpBodyId                  m_bodyIdA;              // 0x00
    hknpBodyId                  m_bodyIdB;              // 0x04
    hkRefPtr<hkpConstraintData> m_data;                 // 0x08
    hknpConstraintId            m_id;                   // 0x10
    hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> m_immediateId; // 0x14
    hkFlags<FlagsEnum, unsigned char> m_flags; // 0x16
    hkEnum<hkpConstraintData::ConstraintType, unsigned char> m_type; // 0x17
    const hkpConstraintAtom*    m_atoms;                // 0x18
    unsigned short              m_sizeOfAtoms;          // 0x20
    unsigned short              m_sizeOfSchemas;        // 0x22
    unsigned char               m_numSolverResults;     // 0x24
    unsigned char               m_numSolverElemTemps;   // 0x25
    unsigned short              m_runtimeSize;          // 0x26
    hkpConstraintRuntime*       m_runtime;              // 0x28
};

void hknpConstraint::_initPermanent(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData* data,
    hknpConstraintId id, hkFlags<FlagsEnum, unsigned char> flags)
{
    const hknpBodyId secondBody = bodyIdB;
    const hknpBodyId firstBody = bodyIdA;
    m_data = data;

    m_bodyIdA = firstBody;
    m_bodyIdB = secondBody;

    hkpConstraintData::ConstraintInfo constraintInfo;
    constraintInfo.extraSizeOfSchemas = 0;
    data->getConstraintInfo(constraintInfo);

    m_atoms = constraintInfo.atoms;

    if (data->getType() == hkpConstraintData::kTypeBreakable ||
        data->getType() == hkpConstraintData::kTypeMalleable)
    {
        m_type = (hkpConstraintData::ConstraintType)((const hkpWrappedConstraintData*)data)->GetWrappedConstraintData()->getType();
    }
    else
    {
        m_type = (hkpConstraintData::ConstraintType)data->getType();
    }

    m_sizeOfAtoms = (unsigned short)constraintInfo.sizeOfAtoms;
    m_sizeOfSchemas = static_cast<unsigned short>(constraintInfo.sizeOfSchemas + constraintInfo.extraSizeOfSchemas);
    m_numSolverElemTemps = (unsigned char)constraintInfo.numSolverElemTemps;

    m_id = id;
    m_immediateId = hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant>(0xffff);
    m_flags = hkFlags<FlagsEnum, unsigned char>(flags.get() & 0xfd);

    if (data->getType() == hkpConstraintData::kTypeBreakable)
        m_flags.orWith(0x81);

    hkpConstraintData::RuntimeInfo runtimeInfo;
    data->getRuntimeInfo((m_flags.get() & 1) != 0, runtimeInfo);

    const unsigned int runtimeSize = runtimeInfo.runtimeSize;
    m_numSolverResults = (unsigned char)runtimeInfo.numSolverResults;
    m_runtime = 0;

    if (runtimeSize)
    {
        m_runtime = static_cast<hkpConstraintRuntime*>(hkMemoryRouter::getInstance().heap().blockAlloc(runtimeSize));
        hkString::memSet4(m_runtime, 0, runtimeSize / 4);
    }

    m_runtimeSize = (unsigned short)runtimeSize;
}
}   // namespace ns_hknpConstraint_initPermanent
