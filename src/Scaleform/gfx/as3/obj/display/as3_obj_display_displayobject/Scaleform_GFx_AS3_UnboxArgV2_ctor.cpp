#include "f4_common.h"

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue<T2>(argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
template class UnboxArgV2<const Value, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142243e90
