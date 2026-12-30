// Functions of Havok/common/serialize/util/hkBuiltinTypeRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkStringMapOperations.h"
#include "types/hkClass.h"

// @f4 0x141505530  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:81
namespace ns_hkCreateBuiltInTypeRegistry {
extern void* hkSingleton_hkVtableClassRegistry_s_instance;
extern void* hkSingleton_hkDefaultClassNameRegistry_s_instance;
extern void* hkSingleton_hkTypeInfoRegistry_s_instance;

class hkDefaultBuiltinTypeRegistry : public hkReferencedObject {
public:
    hkDefaultBuiltinTypeRegistry() { init(); }
    virtual ~hkDefaultBuiltinTypeRegistry();

    void init();
};

// src: PC_PDB_2019 0x141505530
hkDefaultBuiltinTypeRegistry* hkCreateBuiltInTypeRegistry()
{
    if (hkSingleton_hkVtableClassRegistry_s_instance && hkSingleton_hkDefaultClassNameRegistry_s_instance && hkSingleton_hkTypeInfoRegistry_s_instance)
        return new hkDefaultBuiltinTypeRegistry();
    return 0;
}
}   // namespace ns_hkCreateBuiltInTypeRegistry

// @f4 0x141506830  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:71
namespace ns_hkDefaultBuiltinTypeRegistry_reinitialize {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);





// The string-keyed hash map that caches each key's hash.
template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    char m_ops[8];
};

// Class name to hkClass lookup, filled at run time.
class hkDynamicClassNameRegistry : public hkReferencedObject {
public:
    hkDynamicClassNameRegistry(const char* name = "hk_2014.1.0-r1") : m_name(name) {}
    virtual ~hkDynamicClassNameRegistry();

    const char* m_name;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    void* m_next;
};

// The registry of the classes built into the game.
class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry {
public:
    hkDefaultClassNameRegistry() {}
    virtual ~hkDefaultClassNameRegistry();
};

// Class name to finish-loading function lookup.
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    hkTypeInfoRegistry() : m_finishFlag(1), m_loadFlag(1) {}
    virtual ~hkTypeInfoRegistry();

    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    int m_finishFlag;
    int m_loadFlag;
};

// An open-addressing pointer map.
template <typename K, typename V>
class hkPointerMap {
public:
    hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};


// Vtable address to hkClass lookup.
class hkVtableClassRegistry : public hkReferencedObject {
public:
    hkVtableClassRegistry() {}
    virtual ~hkVtableClassRegistry();

    hkPointerMap<const void*, const hkClass*> m_map;
};

// The current registries: hkSingleton<T>::s_instance of each type.
extern hkDefaultClassNameRegistry* hkSingleton_hkDefaultClassNameRegistry_s_instance;
extern hkTypeInfoRegistry* hkSingleton_hkTypeInfoRegistry_s_instance;
extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;

// hkSingleton<T>::replaceInstance: drop the old instance, keep the new one.
template <class T>
inline void replaceInstance(T*& instance, T* t)
{
    if (instance)
        instance->removeReference();
    instance = t;
}

class hkBuiltinTypeRegistry {
public:
    virtual ~hkBuiltinTypeRegistry();
};

class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void reinitialize();
    void init();
};

// src: PC_PDB_2019 0x141506830
void hkDefaultBuiltinTypeRegistry::reinitialize()
{
    replaceInstance(hkSingleton_hkDefaultClassNameRegistry_s_instance, new hkDefaultClassNameRegistry());
    replaceInstance(hkSingleton_hkTypeInfoRegistry_s_instance, new hkTypeInfoRegistry());
    replaceInstance(hkSingleton_hkVtableClassRegistry_s_instance, new hkVtableClassRegistry());
    init();
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_reinitialize
