// Functions of bsmenu/SWFToCodeFunctionHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/DispatchObject.h"

// @f4 0x142110090  bsmenu/SWFToCodeFunctionHandler.cpp:27
extern const char Scaleform_GFx_FunctionHandler_vftable[];
void Scaleform_RefCountImplCore_dtor(DispatchObject* self);

void SWFToCodeFunctionHandler_dtor(DispatchObject* self)
{
    self->dispatch = Scaleform_GFx_FunctionHandler_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}

// @f4 0x1421100b0  bsmenu/SWFToCodeFunctionHandler.cpp:34
namespace ns_SWFToCodeFunctionHandler_RegisterCodeObject {
struct Value;
struct SWFToCodeFunctionHandler;

struct Value
{
    void* pObjectInterface;
    int Type;
    uint8_t padc[0x4];
    void* mValue;
};

struct SWFToCodeFunctionHandler
{
    virtual void vf0();
    virtual void Call();
    virtual void* MapCodeObjectFunctions();
    void RegisterCodeObject(void* apArg2, Value* apArg3);
};

extern unsigned char strCodeObjName[];
extern unsigned char strCreateFuncName[];
extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern int nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;
void* BSFixedString_QString(void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Scaleform_GFx_Value_ObjectInterface_HasMember(void*, void*, void*, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, void*, __int64, __int64, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Movie_Release(void*);
void* Scaleform_RefCountImpl_AddRef(void*);

void SWFToCodeFunctionHandler::RegisterCodeObject(void* arMovie, Value* arMenuObj)
{
    if ((arMenuObj->Type & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName);
        unsigned char isDisplayObject = ((arMenuObj->Type & 0x8f) == 0xa) ? 1 : 0;
        unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_GetMember(arMenuObj->pObjectInterface, arMenuObj->mValue, result, &nsSWFFunctionHandler_CodeObj, isDisplayObject);
        if (result2 != 0)
        {
            if ((nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1)
            {
                if (arMovie != 0)
                {
                    Scaleform_RefCountImpl_AddRef(arMovie);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = arMovie;
                MapCodeObjectFunctions();
                void* result6 = BSFixedString_QString(strCreateFuncName);
                unsigned char isDisplayObject2 = ((arMenuObj->Type & 0x8f) == 0xa) ? 1 : 0;
                unsigned char result7 = Scaleform_GFx_Value_ObjectInterface_HasMember(arMenuObj->pObjectInterface, arMenuObj->mValue, result6, isDisplayObject2);
                if (result7 != 0)
                {
                    void* result8 = BSFixedString_QString(strCreateFuncName);
                    unsigned char isDisplayObject3 = ((arMenuObj->Type & 0x8f) == 0xa) ? 1 : 0;
                    Scaleform_GFx_Value_ObjectInterface_Invoke(arMenuObj->pObjectInterface, arMenuObj->mValue, 0, result8, 0, 0, isDisplayObject3);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = 0;
                unsigned int flags = nsSWFFunctionHandler_CodeObj_Type;
                if ((((uint8_t)(flags >> 6) & 1)) != 0)
                {
                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                nsSWFFunctionHandler_CodeObj_Type = 0;
            }
        }
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_RegisterCodeObject

// @f4 0x142110220  bsmenu/SWFToCodeFunctionHandler.cpp:54
namespace ns_SWFToCodeFunctionHandler_UnregisterCodeObject {
class SWFToCodeFunctionHandler;
struct Value;

struct Value
{
    void* pObjectInterface; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* mValue; // +0x10
};

extern unsigned int nsSWFFunctionHandler_CodeObj_Type;
extern unsigned char strCodeObjName[];
extern unsigned char strCleanupFuncName[];
extern void* nsSWFFunctionHandler_CodeObj;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;
void* BSFixedString_QString(void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Scaleform_GFx_Value_ObjectInterface_HasMember(void*, void*, void*, bool);
void* Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, void*, __int64, __int64, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, void*, void*, unsigned char);

void SWFToCodeFunctionHandler_UnregisterCodeObject(SWFToCodeFunctionHandler* apArg1, Value* arMenuObj)
{
    if ((arMenuObj->m8 & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName);
        unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_GetMember(arMenuObj->pObjectInterface, arMenuObj->mValue, result, &nsSWFFunctionHandler_CodeObj, (((*(int*)&arMenuObj->m8) & 0x8f) == 0xa));
        if (result2 != 0)
        {
            if ((nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1)
            {
                void* result3 = BSFixedString_QString(strCleanupFuncName);
                unsigned char result4 = Scaleform_GFx_Value_ObjectInterface_HasMember(arMenuObj->pObjectInterface, arMenuObj->mValue, result3, (((*(int*)&arMenuObj->m8) & 0x8f) == 0xa));
                if (result4 != 0)
                {
                    void* result5 = BSFixedString_QString(strCleanupFuncName);
                    Scaleform_GFx_Value_ObjectInterface_Invoke(arMenuObj->pObjectInterface, arMenuObj->mValue, 0, result5, 0, 0, (((*(int*)&arMenuObj->m8) & 0x8f) == 0xa));
                }
                if ((((uint8_t)(nsSWFFunctionHandler_CodeObj_Type >> 6) & 1)) != 0)
                {
                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                nsSWFFunctionHandler_CodeObj_Type = 0;
                void* result8 = BSFixedString_QString(strCodeObjName);
                Scaleform_GFx_Value_ObjectInterface_SetMember(arMenuObj->pObjectInterface, arMenuObj->mValue, result8, &nsSWFFunctionHandler_CodeObj, (((*(int*)&arMenuObj->m8) & 0x8f) == 0xa));
            }
        }
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_UnregisterCodeObject

// @f4 0x142110370  bsmenu/SWFToCodeFunctionHandler.cpp:84
namespace ns_SWFToCodeFunctionHandler_MapCodeObjectFunctions {
class ButtonBarMenu;

// src: RTTI (slot 2 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_MapCodeObjectFunctions(ButtonBarMenu* object)
{
}
}   // namespace ns_SWFToCodeFunctionHandler_MapCodeObjectFunctions

// @f4 0x142110380  bsmenu/SWFToCodeFunctionHandler.cpp:93
namespace ns_SWFToCodeFunctionHandler_Call {
class ButtonBarMenu;

// src: RTTI (slot 1 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_Call(ButtonBarMenu* object)
{
}
}   // namespace ns_SWFToCodeFunctionHandler_Call

// @f4 0x142110390  bsmenu/SWFToCodeFunctionHandler.cpp:71
namespace ns_SWFToCodeFunctionHandler_MapCodeMethodToASFunction {
class SWFToCodeFunctionHandler;
struct Value {
    void* data;
    uint32_t flags;
    void* owner;

    bool IsHeapAllocated() const
    {
        return (flags >> 6) & 1;
    }

    Value()
        : data(0)
    {
        flags = 0;
    }
};

extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;

void Scaleform_GFx_Movie_CreateFunction(void* context, Value* buffer, void* source, int64_t length);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* target, void* extra, void* destination, Value* buffer, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, Value* buffer, void* owner);

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(SWFToCodeFunctionHandler* source, void* astrFuncName, int aiFuncID)
{
    if (nsSWFFunctionHandler_spMovie && (nsSWFFunctionHandler_CodeObj_Type & 0x8f) != 1) {
        Value tempFuncVal;
        Scaleform_GFx_Movie_CreateFunction(nsSWFFunctionHandler_spMovie, &tempFuncVal, source, aiFuncID);
        Scaleform_GFx_Value_ObjectInterface_SetMember(nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue, astrFuncName, &tempFuncVal, (nsSWFFunctionHandler_CodeObj_Type & 0x8f) == 10);
        if (tempFuncVal.IsHeapAllocated())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tempFuncVal.data, &tempFuncVal, tempFuncVal.owner);
    }
}
}   // namespace ns_SWFToCodeFunctionHandler_MapCodeMethodToASFunction

// @f4 0x142b153f0  bsmenu/SWFToCodeFunctionHandler.cpp:22
namespace ns_init_nsSWFFunctionHandler_CodeObj {
void atexit_nsSWFFunctionHandler_CodeObj();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsSWFFunctionHandler_CodeObj()
{
    atexit_atonexit(atexit_nsSWFFunctionHandler_CodeObj);
}
}   // namespace ns_init_nsSWFFunctionHandler_CodeObj

// @f4 0x142b15400  bsmenu/SWFToCodeFunctionHandler.cpp:21
namespace ns_init_nsSWFFunctionHandler_spMovie {
void atexit_nsSWFFunctionHandler_spMovie();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsSWFFunctionHandler_spMovie()
{
    atexit_atonexit(atexit_nsSWFFunctionHandler_spMovie);
}
}   // namespace ns_init_nsSWFFunctionHandler_spMovie

// @f4 0x142b15410  bsmenu/SWFToCodeFunctionHandler.cpp:19
namespace ns_init_nsSWFFunctionHandler_strCleanupFuncName {
class BSFixedString;

extern BSFixedString strCleanupFuncName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCleanupFuncName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCleanupFuncName()
{
    BSFixedString_ctor_char(&strCleanupFuncName, "onCodeObjDestruction");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCleanupFuncName);
}
}   // namespace ns_init_nsSWFFunctionHandler_strCleanupFuncName

// @f4 0x142b15440  bsmenu/SWFToCodeFunctionHandler.cpp:17
namespace ns_init_nsSWFFunctionHandler_strCodeObjName {
class BSFixedString;

extern BSFixedString strCodeObjName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCodeObjName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCodeObjName()
{
    BSFixedString_ctor_char(&strCodeObjName, "BGSCodeObj");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCodeObjName);
}
}   // namespace ns_init_nsSWFFunctionHandler_strCodeObjName

// @f4 0x142b15470  bsmenu/SWFToCodeFunctionHandler.cpp:18
class BSFixedString;

extern BSFixedString strCreateFuncName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsSWFFunctionHandler_strCreateFuncName();
extern int atexit_atonexit(void (*cleanup)());

void init_nsSWFFunctionHandler_strCreateFuncName()
{
    BSFixedString_ctor_char(&strCreateFuncName, "onCodeObjCreate");
    atexit_atonexit(atexit_nsSWFFunctionHandler_strCreateFuncName);
}

// @f4 0x142c01180
namespace ns_atexit_nsSWFFunctionHandler_CodeObj {
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t nsSWFFunctionHandler_CodeObj_Type;
extern void* nsSWFFunctionHandler_CodeObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_nsSWFFunctionHandler_CodeObj()
{
    const bool isSet = (nsSWFFunctionHandler_CodeObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, nsSWFFunctionHandler_CodeObj_mValue_IValue);
        nsSWFFunctionHandler_CodeObj = 0;
    }
    nsSWFFunctionHandler_CodeObj_Type = 0;
}
}   // namespace ns_atexit_nsSWFFunctionHandler_CodeObj

// @f4 0x142c011d0
namespace ns_atexit_nsSWFFunctionHandler_spMovie {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* nsSWFFunctionHandler_spMovie;

void Scaleform_GFx_Movie_Release(void* instance);

void atexit_nsSWFFunctionHandler_spMovie()
{
    if (nsSWFFunctionHandler_spMovie) {
        Scaleform_GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
    }
}
}   // namespace ns_atexit_nsSWFFunctionHandler_spMovie

// @f4 0x142c011f0
namespace ns_atexit_nsSWFFunctionHandler_strCleanupFuncName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCleanupFuncName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCleanupFuncName() { BSFixedString_dtor(&strCleanupFuncName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCleanupFuncName

// @f4 0x142c01200
namespace ns_atexit_nsSWFFunctionHandler_strCodeObjName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCodeObjName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCodeObjName() { BSFixedString_dtor(&strCodeObjName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCodeObjName

// @f4 0x142c01210
namespace ns_atexit_nsSWFFunctionHandler_strCreateFuncName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCreateFuncName;
void BSFixedString_dtor(void *object);

void atexit_nsSWFFunctionHandler_strCreateFuncName() { BSFixedString_dtor(&strCreateFuncName); }
}   // namespace ns_atexit_nsSWFFunctionHandler_strCreateFuncName
