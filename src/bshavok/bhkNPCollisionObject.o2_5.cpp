// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7910  bshavok/bhkNPCollisionObject.cpp:20
namespace ns_init_bhkNPCollisionObject_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObject_ms_RTTI;
extern TypeInfo bhkNPCollisionObjectBase_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObject type by name.  src: STRING "bhkNPCollisionObject"
void init_bhkNPCollisionObject_ms_RTTI()
{
    NiRTTI_ctor(&bhkNPCollisionObject_ms_RTTI, "bhkNPCollisionObject", &bhkNPCollisionObjectBase_ms_RTTI);
}
}   // namespace ns_init_bhkNPCollisionObject_ms_RTTI

// @f4 0x142af7930  bshavok/bhkNPCollisionObject.cpp:18
namespace ns_init_bhkNPCollisionObjectBase_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObjectBase_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectBase type by name.  src: STRING "bhkNPCollisionObjectBase"
void init_bhkNPCollisionObjectBase_ms_RTTI()
{
    NiRTTI_ctor(&bhkNPCollisionObjectBase_ms_RTTI, "bhkNPCollisionObjectBase", &NiCollisionObject_ms_RTTI);
}
}   // namespace ns_init_bhkNPCollisionObjectBase_ms_RTTI

// @f4 0x142af7950  bshavok/bhkNPCollisionObject.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionObjectUnlinked_ms_RTTI;
extern TypeInfo bhkNPCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectUnlinked type by name.  src: STRING "bhkNPCollisionObjectUnlinked"
void init_bhkNPCollisionObjectUnlinked_ms_RTTI()
{
    NiRTTI_ctor(&bhkNPCollisionObjectUnlinked_ms_RTTI, "bhkNPCollisionObjectUnlinked", &bhkNPCollisionObject_ms_RTTI);
}

// @f4 0x142af7970  bshavok/bhkNPCollisionObject.cpp:19
namespace ns_init_bhkNPCollisionProxyObject_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkNPCollisionProxyObject_ms_RTTI;
extern TypeInfo bhkNPCollisionObjectBase_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionProxyObject type by name.  src: STRING "bhkNPCollisionProxyObject"
void init_bhkNPCollisionProxyObject_ms_RTTI()
{
    NiRTTI_ctor(&bhkNPCollisionProxyObject_ms_RTTI, "bhkNPCollisionProxyObject", &bhkNPCollisionObjectBase_ms_RTTI);
}
}   // namespace ns_init_bhkNPCollisionProxyObject_ms_RTTI

// @f4 0x142af7990  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkNPCollisionObject;
extern float fBS2HkScaleSC_bhkNPCollisionObject;

void init_bhkConvert_fBS2HkScaleSC_bhkNPCollisionObject()
{
    fBS2HkScaleSC_bhkNPCollisionObject = 1.0f / fHk2BSScaleSC_bhkNPCollisionObject;
}

// @f4 0x142af79b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkNPCollisionObject {
extern float fBS2HkScaleSC_bhkNPCollisionObject;
extern float vBS2HkScaleSC_bhkNPCollisionObject;
extern float vBS2HkScaleSC_m128_f32_1_bhkNPCollisionObject;
extern float vBS2HkScaleSC_m128_f32_2_bhkNPCollisionObject;

void init_bhkConvert_vBS2HkScaleSC_bhkNPCollisionObject()
{
	vBS2HkScaleSC_bhkNPCollisionObject = fBS2HkScaleSC_bhkNPCollisionObject;
	vBS2HkScaleSC_m128_f32_1_bhkNPCollisionObject = fBS2HkScaleSC_bhkNPCollisionObject;
	vBS2HkScaleSC_m128_f32_2_bhkNPCollisionObject = fBS2HkScaleSC_bhkNPCollisionObject;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkNPCollisionObject

// @f4 0x142af79e0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_bhkNPCollisionObject;
extern float vHk2BSScaleSC_bhkNPCollisionObject;
extern float vHk2BSScaleSC_m128_f32_1_bhkNPCollisionObject;
extern float vHk2BSScaleSC_m128_f32_2_bhkNPCollisionObject;

void init_bhkConvert_vHk2BSScaleSC_bhkNPCollisionObject()
{
	vHk2BSScaleSC_bhkNPCollisionObject = fHk2BSScaleSC_bhkNPCollisionObject;
	vHk2BSScaleSC_m128_f32_1_bhkNPCollisionObject = fHk2BSScaleSC_bhkNPCollisionObject;
	vHk2BSScaleSC_m128_f32_2_bhkNPCollisionObject = fHk2BSScaleSC_bhkNPCollisionObject;
}
