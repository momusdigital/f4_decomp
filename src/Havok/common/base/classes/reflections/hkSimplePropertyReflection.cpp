// Functions of Havok/common/base/classes/reflections/hkSimplePropertyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8ca0  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:114
extern unsigned char hkSimplePropertyValueClass[];

void* hkSimplePropertyValue_staticClass()
{
    return hkSimplePropertyValueClass;
}

// @f4 0x141de8cb0  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:63
extern unsigned char hkSimplePropertyClass[];

void* hkSimpleProperty_staticClass()
{
    return hkSimplePropertyClass;
}

// @f4 0x141de8cc0  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:70
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSimpleProperty() {
}

// @f4 0x141de8cd0  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:76
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimpleProperty() {
}

// @f4 0x141de8ce0  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:121
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSimplePropertyValue() {
}

// @f4 0x141de8cf0  Havok/common/base/types/properties/hkSimpleProperty.h:79
struct Obj
{
    void* hkSimpleProperty_ctor();
};

void* Obj::hkSimpleProperty_ctor()
{
    return this;
}

// @f4 0x141de8d00  Havok/common/base/types/properties/hkSimpleProperty.h:31
class hkSimplePropertyValue {
public:
    hkSimplePropertyValue();
};

hkSimplePropertyValue::hkSimplePropertyValue()
{
}

// @f4 0x141de8d10  Havok/common/base/types/properties/hkSimpleProperty.h:53
// src: PC_PDB_2019 0x141de8d10
class hkSimpleProperty {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkSimpleProperty::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b00b00  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:60
extern unsigned char hkSimplePropertyClass_Members[];
extern unsigned char hkSimplePropertyClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyClass()
{
    hkClass_ctor(hkSimplePropertyClass, "hkSimpleProperty", 0, 16, 0, 0, 0, 0, hkSimplePropertyClass_Members, 3, 0, 0, 0, 2);
}

// @f4 0x142b00b70  Havok/common/base/classes/reflections/hkSimplePropertyReflection.cpp:111
extern unsigned char hkSimplePropertyValueClass_Members[];
extern unsigned char hkSimplePropertyValueClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimplePropertyValueClass()
{
    hkClass_ctor(hkSimplePropertyValueClass, "hkSimplePropertyValue", 0, 8, 0, 0, 0, 0, hkSimplePropertyValueClass_Members, 1, 0, 0, 0, 1);
}
