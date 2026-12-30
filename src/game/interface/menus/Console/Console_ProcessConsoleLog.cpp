#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "Scaleform_GFx_Value.h"
#include "shared/DynamicMemoryManagementPol.h"


template <class T, int N, class Alloc>
class BSStringT
{
public:
    bool Set(const char* apString, unsigned __int64 auiSize = 0);

    const char* c_str() const
    {
        return pData ? pData : "";
    }

    unsigned short Length() const
    {
        return sLen;
    }

    char* pData;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>
{
public:
    const char* GetBuffer() const
    {
        if (Buffer.Length() == 0)
            return 0;
        return Buffer.c_str();
    }

    BSStringT<char, -1, DynamicMemoryManagementPol> Buffer;
    bool bUseConsoleOverlay;
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

namespace Scaleform {
namespace GFx {

class Value::ObjectInterface
{
public:
    bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
    void ObjectRelease(Value* pval, void* pdata);
};

} // namespace GFx
} // namespace Scaleform

static inline void InitValueString(Scaleform::GFx::Value& val, const char* pstr)
{
    val.pObjectInterface = 0;
    val.Type = Scaleform::GFx::Value::VT_String;
    val.mValue.pString = pstr;
}

static inline bool IsManagedValue(const Scaleform::GFx::Value& val)
{
    return (val.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
}

static inline bool IsDisplayObject(const Scaleform::GFx::Value& val)
{
    return (val.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_DisplayObject;
}

static inline bool InvokeValue(Scaleform::GFx::Value& val, const char* name, Scaleform::GFx::Value* presult, const Scaleform::GFx::Value* pargs, unsigned __int64 nargs)
{
    return val.pObjectInterface->Invoke(val.mValue.pData, presult, name, pargs, nargs, IsDisplayObject(val));
}

static inline void ReleaseValue(Scaleform::GFx::Value& val)
{
    if (IsManagedValue(val))
        val.pObjectInterface->ObjectRelease(&val, val.mValue.pData);
}

namespace Rumble {
class AutoRumblePause;
}

class GameMenuBase
{
public:
    void* pVtbl;
    void* pMovie;
    void* pMenuMovie;
    void* unk18;
    Scaleform::GFx::Value MenuObj;
    unsigned __int64 pUIMovie_pObject;
    unsigned __int64 CustomRendererName_pData;
    unsigned __int64 MenuName_pData;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 ShaderFXObjectsA_pBuffer;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 pFilterHolder__Myptr;
    unsigned __int64 pButtonHintBar_mc__Myptr;
    unsigned __int64 CachedColorFXInfosA_pBuffer;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 CachedBackgroundFXInfosA_pBuffer;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 MenuHUDMode_AlignedBuffer;
    unsigned __int64 unkD8;
};

class Console : public GameMenuBase
{
public:
    void ProcessConsoleLog();

    Rumble::AutoRumblePause* pRumbleLock;
    bool bMinimized;
};

// src: PC_PDB_2019 0x14125d5f0
void Console::ProcessConsoleLog()
{
    if (BSTSingletonSDMBase_pinstanceS_ConsoleLog->GetBuffer())
    {
        Scaleform::GFx::Value stringArg;
        InitValueString(stringArg, BSTSingletonSDMBase_pinstanceS_ConsoleLog->GetBuffer());
        InvokeValue(MenuObj, "AddHistory", 0, &stringArg, 1);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->Buffer.Set("", 0);
        ReleaseValue(stringArg);
    }
}
