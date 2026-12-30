#include "f4_common.h"

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

// src: Havok 2014.1.0 SDK
class hkTypeInfo
{
public:
    typedef void (*FinishLoadedObjectFunction)(void*, int);
    typedef void (*CleanupLoadedObjectFunction)(void*);

    hkTypeInfo(const char* name, const char* scopedName, FinishLoadedObjectFunction finish,
               CleanupLoadedObjectFunction cleanup, const void* vtable, size_t size)
        : m_typeName(name), m_scopedName(scopedName), m_finishLoadedObjectFunction(finish),
          m_cleanupLoadedObjectFunction(cleanup), m_vtable(vtable), m_size(size)
    {
    }

private:
    const char* m_typeName;
    const char* m_scopedName;
    FinishLoadedObjectFunction m_finishLoadedObjectFunction;
    CleanupLoadedObjectFunction m_cleanupLoadedObjectFunction;
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkbVariableValueSetTypeInfo;
void finishLoadedObjecthkbVariableValueSet(void* object, int flag);
void cleanupLoadedObjecthkbVariableValueSet(void* object);
const void* getVtablehkbVariableValueSet();

// Fills in a static type-information record.
void init_hkbVariableValueSetTypeInfo()
{
    new (&hkbVariableValueSetTypeInfo) hkTypeInfo("hkbVariableValueSet", "!hkbVariableValueSet", finishLoadedObjecthkbVariableValueSet, cleanupLoadedObjecthkbVariableValueSet, getVtablehkbVariableValueSet(), 0x40);
}
