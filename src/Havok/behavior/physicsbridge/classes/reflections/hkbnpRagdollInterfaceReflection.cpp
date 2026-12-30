// Functions of Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df3de0  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:69
namespace ns_hkbnpRagdollInterface_staticClass {
extern char hkbnpRagdollInterfaceClass;

class BGSProcedureRangeExecState
{
public:
    const void* hkbnpRagdollInterface_staticClass() const;
};

const void* BGSProcedureRangeExecState::hkbnpRagdollInterface_staticClass() const
{
    return &hkbnpRagdollInterfaceClass;
}
}   // namespace ns_hkbnpRagdollInterface_staticClass

// @f4 0x141df3df0  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:76
namespace ns_finishLoadedObjecthkbnpRagdollInterface {
void hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(void* object);

// Hands the object to hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag unless it is null.
void finishLoadedObjecthkbnpRagdollInterface(void* p)
{
    if (p) {
        hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(p);
    }
}
}   // namespace ns_finishLoadedObjecthkbnpRagdollInterface

// @f4 0x141df3e10  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:82
namespace ns_cleanupLoadedObjecthkbnpRagdollInterface {
struct hkbnpRagdollInterface
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkbnpRagdollInterface();
};

// Calls virtual function 0 with 0.
void hkbnpRagdollInterface::cleanupLoadedObjecthkbnpRagdollInterface()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkbnpRagdollInterface

// @f4 0x141df3e20  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:86
namespace ns_getVtablehkbnpRagdollInterface {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkbnpRagdollInterface()
{
    Result u;
    hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehkbnpRagdollInterface

// @f4 0x142b0a580  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:66
extern unsigned char hkbnpRagdollInterface_Members[];
extern unsigned char hkbRagdollInterfaceClass[];
extern unsigned char hkbnpRagdollInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbnpRagdollInterfaceClass()
{
    hkClass_ctor(hkbnpRagdollInterfaceClass, "hkbnpRagdollInterface", hkbRagdollInterfaceClass, 96, 0, 0, 0, 0, hkbnpRagdollInterface_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b0a5f0  Havok/behavior/physicsbridge/classes/reflections/hkbnpRagdollInterfaceReflection.cpp:108
// Registration record for the hkbnpRagdollInterface type. Returns the instance
// obtained from the engine so the caller can use the same pointer.
extern "C" {
    extern const char* hkbnpRagdollInterfaceTypeInfo;
    extern const char* hkbnpRagdollInterfaceTypeInfo_m_scopedName;
    extern void*       hkbnpRagdollInterfaceTypeInfo_m_finishLoadedObjectFunction;
    extern void*       hkbnpRagdollInterfaceTypeInfo_m_cleanupLoadedObjectFunction;
    extern void*       hkbnpRagdollInterfaceTypeInfo_m_vtable;
    extern uint64_t    hkbnpRagdollInterfaceTypeInfo_m_size;

    void* getVtablehkbnpRagdollInterface();
    void  finishLoadedObjecthkbnpRagdollInterface();
    void  cleanupLoadedObjecthkbnpRagdollInterface();
}

void* init_hkbnpRagdollInterfaceTypeInfo()
{
    void* instance = getVtablehkbnpRagdollInterface();
    hkbnpRagdollInterfaceTypeInfo_m_size = 0x60;
    hkbnpRagdollInterfaceTypeInfo = "hkbnpRagdollInterface";
    hkbnpRagdollInterfaceTypeInfo_m_vtable = instance;
    hkbnpRagdollInterfaceTypeInfo_m_scopedName = "!hkbnpRagdollInterface";
    hkbnpRagdollInterfaceTypeInfo_m_finishLoadedObjectFunction = (void*)&finishLoadedObjecthkbnpRagdollInterface;
    hkbnpRagdollInterfaceTypeInfo_m_cleanupLoadedObjectFunction = (void*)&cleanupLoadedObjecthkbnpRagdollInterface;
    return instance;
}
