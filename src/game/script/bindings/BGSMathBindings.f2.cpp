// Functions of game/script/bindings/BGSMathBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

// @f4 0x1413d4de0  game/script/bindings/BGSMathBindings.cpp:24
namespace ns_GameScript_st_Math_acos {
extern float real_3f800000;
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[16];
extern unsigned char str_Argument_for_acos_out_of_range_Must_be_b[32];
extern float RAD_TO_DEG_BGSMathBindings;

void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

struct CachedError {
    void* mVtable;
    void* mMsg;
};

struct FixedString {
    void* m0;
    void* m8;
};

float GameScript_st_Math_acos(void* apVM, unsigned int auiStackID, void* __formal, float arg1)
{
    if (fabsf(arg1) > real_3f800000) {
        CachedError err;
        FixedString str;
        BSScript_ICachedErrorMessage_ctor(&err);
        err.mVtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        err.mMsg = str_Argument_for_acos_out_of_range_Must_be_b;
        BSFixedString_ctor(&str);
        void** vtbl = *(void***)apVM;
        ((void(__fastcall*)(void*, CachedError*, unsigned int, int))vtbl[60])(apVM, &err, auiStackID, 2);
        BSFixedString_dtor(&str);
        BSScript_ICachedErrorMessage_dtor(&err);
        return 0.0f;
    }
    return acosf(arg1) * RAD_TO_DEG_BGSMathBindings;
}
}   // namespace ns_GameScript_st_Math_acos

// @f4 0x1413d4e90  game/script/bindings/BGSMathBindings.cpp:39
namespace ns_GameScript_st_Math_asin {
typedef uint64_t vfunc_t(...);

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern float RAD_TO_DEG_BGSMathBindings;
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

float GameScript_st_Math_asin(int64_t *apVM,uint32_t auiStackID,uint64_t a3,float arg1)
{
    float v1;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (fabs(arg1) > 1.0f) {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
        m_s28.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
        m_s28.f1 = "Argument for asin out of range. Must be between -1 and 1";
        BSFixedString_ctor(s18);
        (*(vfunc_t *)(*(vfunc_t **)(*apVM + 0x1e0)))(apVM,&m_s28.f0,auiStackID,2);
        BSFixedString_dtor(s18);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
        return 0.0f;
    }
    v1 = (float)asinf(arg1);
    return v1 * RAD_TO_DEG_BGSMathBindings;
}
}   // namespace ns_GameScript_st_Math_asin

// @f4 0x1413d4f60  game/script/bindings/BGSMathBindings.cpp:66
namespace ns_GameScript_st_Math_Ceiling {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Ceiling" (native function of the script class Math)
int st_Math_Ceiling(BSScript::IVirtualMachine*, unsigned int, void*, float arg1)
{
    return static_cast<int>(ceilf(arg1));
}

}
}   // namespace ns_GameScript_st_Math_Ceiling

// @f4 0x1413d4fa0  game/script/bindings/BGSMathBindings.cpp:78
namespace ns_GameScript_st_Math_cos {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern float DEG_TO_RAD_BGSMathBindings;
extern float real_43838000;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_cos(void* apVM, uint32_t auiStackID, void* base, float arg1)
{
    arg1 *= DEG_TO_RAD_BGSMathBindings;
    if (fabsf(arg1) >= real_43838000) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)apVM;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(apVM, &message, auiStackID, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return cosf(arg1);
}
}   // namespace ns_GameScript_st_Math_cos

// @f4 0x1413d5070  game/script/bindings/BGSMathBindings.cpp:106
namespace ns_GameScript_st_Math_Floor {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

// src: STRING "Floor" (native function of the script class Math)
int st_Math_Floor(BSScript::IVirtualMachine*, unsigned int, void*, float arg1)
{
    return static_cast<int>(floorf(arg1));
}

}
}   // namespace ns_GameScript_st_Math_Floor

// @f4 0x1413d50b0  game/script/bindings/BGSMathBindings.cpp:119
extern float real_38d1b717;

void BSScript_IVirtualMachine_PostErrorToLogger_char_35(void*, void*, int, int);

float GameScript_st_Math_pow(void* apArg1, int apArg2, void* apArg3, float apArg4, float apArg5)
{
    float result = 0.0f;
    float exponent = apArg5;
    float magnitude = apArg4 < 0.0f ? -apArg4 : apArg4;
    if (magnitude < real_38d1b717 && exponent < 0.0f)
    {
        BSScript_IVirtualMachine_PostErrorToLogger_char_35(apArg1, "Cannot raise 0 to a negative power", apArg2, 2);
    }
    else
    {
        result = powf(apArg4, exponent);
    }
    return result;
}

// @f4 0x1413d5140  game/script/bindings/BGSMathBindings.cpp:146
namespace ns_GameScript_st_Math_sin {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern float DEG_TO_RAD_BGSMathBindings;
extern float real_43838000;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_sin(void* apVM, uint32_t auiStackID, void* base, float arg1)
{
    arg1 *= DEG_TO_RAD_BGSMathBindings;
    if (fabsf(arg1) >= real_43838000) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)apVM;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(apVM, &message, auiStackID, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return sinf(arg1);
}
}   // namespace ns_GameScript_st_Math_sin

// @f4 0x1413d51f0  game/script/bindings/BGSMathBindings.cpp:162
namespace ns_GameScript_st_Math_tan {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern float DEG_TO_RAD_BGSMathBindings;
extern float real_43838000;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

float GameScript_st_Math_tan(void* apVM, uint32_t auiStackID, void* base, float arg1)
{
    arg1 *= DEG_TO_RAD_BGSMathBindings;
    if (fabsf(arg1) >= real_43838000) {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.lambda = "Argument for cos out of range";
        BSFixedString_ctor(&message.cachedMessage);

        void** vmVtable = *(void***)apVM;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(apVM, &message, auiStackID, 2);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
        return 0.0f;
    }
    return tanf(arg1);
}
}   // namespace ns_GameScript_st_Math_tan

// @f4 0x1413d5dc0  game/script/bindings/BGSMathBindings.cpp:179
float GameScript_BindMathToScript_st_Math_abs_Math_abs(void*, void*, void*, float value)
{
    return fabsf(value);
}

// @f4 0x1413d5de0  game/script/bindings/BGSMathBindings.cpp:190
float GameScript_BindMathToScript_st_Math_sqrt_Math_sqrt(void*, void*, void*, float value)
{
    return sqrtf(value);
}
