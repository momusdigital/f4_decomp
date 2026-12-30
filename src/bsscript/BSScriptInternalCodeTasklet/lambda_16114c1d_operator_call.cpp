template<class HsT> __forceinline HsT& hs_bind(HsT& x) { HsT& r = x; return r; }
template<class HsT> __forceinline HsT hs_id(HsT x) { return x; }
template<class HsT> __forceinline HsT hs_cp(HsT x) { HsT r = x; return r; }
template<class HsT> __forceinline void hs_nop(HsT) { }
template<class HsT> __forceinline void hs_nopr(const HsT&) { }
#include "f4_common.h"

struct Lambda;

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    RawType GetRawType() const;

    bool IsArray() const
    {
        return (rawType32 >= 0xb && rawType32 <= 0x11) || (rawType32 >= 0x12 && (rawType32 & 1) != 0);
    }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

namespace Internal {

class CodeTasklet {
    friend struct ::Lambda;
private:
    int CompareVariables(const Variable& akVar1, const Variable& akVar2) const;
};

}  // namespace Internal
}  // namespace BSScript

struct Lambda {
    const unsigned char* pbFindNone;
    const BSScript::Internal::CodeTasklet* pTasklet;
    const BSScript::Variable* pkTargetVar;

    bool operator()(const BSScript::Variable& arVar) const;
};

// src: PC_PDB_2019 0x14277b460
bool Lambda::operator()(const BSScript::Variable& arVar) const
{
    int rawType = 0;
    return (*pbFindNone != 0
            && ((hs_bind(rawType) = arVar.VarType.GetRawType()) == 0
                || ((arVar.VarType.IsArray()
                     || rawType == 1
                     || (unsigned int)(rawType - 6) <= 1)
                    && arVar.uiValue == 0)))
           || pTasklet->CompareVariables(arVar, *pkTargetVar) == 0;
}
