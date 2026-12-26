// src/f4staging/f4blk_140510000_6_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1405165f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1405165f0 {
// src: PC_PDB_2019 0x1405165f0
// `anonymous namespace'::SetAnimationGraphVarFunctor::operator()(BShkbAnimationGraph&) (TESScriptFunctions.cpp)
// Built without /EHsc (the game function has no exception frame). GraphVarTypeQuery is file-local (anonymous namespace).
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class hkbCharacter;
class hkbNode;

namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        kContinue = 0
    };

    class BShkbVisitor
    {
    public:
        BShkbVisitor() : pCharacter(0), uiDepth(0) {}
        virtual ~BShkbVisitor();
        virtual BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);

        hkbCharacter* pCharacter;
        unsigned int uiDepth;
    };
}

namespace hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL = 0,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION
    };
}

class BShkbAnimationGraph
{
public:
    void VisitGraph(BSAnimGraphVisit::BShkbVisitor& arVisitor) const;

    // SetVariableImpl(const BSFixedString&, bool) 0x141626a00 and (.., int) 0x141626a20 are not in the symbol map.
    bool FUN_141626a00(const BSFixedString& arName, bool abValue);
    bool FUN_141626a20(const BSFixedString& arName, int aiValue);

    __forceinline bool SetVariableBool(const BSFixedString& arName, bool abValue) { return FUN_141626a00(arName, abValue); }
    __forceinline bool SetVariableInt(const BSFixedString& arName, int aiValue) { return FUN_141626a20(arName, aiValue); }
    __forceinline bool SetVariableFloat(const BSFixedString& arName, float afValue) { return SetVariableImpl(arName, afValue); }
    __forceinline bool SetVariableVector(const BSFixedString& arName, const NiPoint3& arValue) { return SetVariableImpl(arName, arValue); }

private:
    bool SetVariableImpl(const BSFixedString& arName, float afValue);
    bool SetVariableImpl(const BSFixedString& arName, const NiPoint3& arValue);

};

// Private stand-in for the file-local visitor `anonymous namespace'::GraphVarTypeQuery (vftable 0x142c9b558).
extern "C" void* DAT_142c9b558[];

namespace
{
struct GraphVarTypeQuery : public BSAnimGraphVisit::BShkbVisitor
{
    GraphVarTypeQuery(const char* apName) : eType(hkbVariableInfo::VARIABLE_TYPE_INVALID), pName(apName) {}
    virtual BSAnimGraphVisit::BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);


    hkbVariableInfo::VariableType eType;
    const char* pName;
};
}

struct SetAnimationGraphVarFunctor
{
    BSContainer::ForEachResult FUN_1405165f0(BShkbAnimationGraph& arhkbGraph);

    BSFixedString sVariable;
    const char* pValueA[3];
    bool bSuccess;
};

BSContainer::ForEachResult SetAnimationGraphVarFunctor::FUN_1405165f0(BShkbAnimationGraph& arhkbGraph)
{
    GraphVarTypeQuery varType(sVariable.QString());
    arhkbGraph.VisitGraph(varType);

    bool bResult;
    switch (varType.eType)
    {
    case hkbVariableInfo::VARIABLE_TYPE_BOOL:
        bResult = arhkbGraph.SetVariableBool(sVariable, atoi(pValueA[0]) != 0);
        break;
    case hkbVariableInfo::VARIABLE_TYPE_INT8:
    case hkbVariableInfo::VARIABLE_TYPE_INT16:
    case hkbVariableInfo::VARIABLE_TYPE_INT32:
        bResult = arhkbGraph.SetVariableInt(sVariable, atoi(pValueA[0]));
        break;
    case hkbVariableInfo::VARIABLE_TYPE_REAL:
        bResult = arhkbGraph.SetVariableFloat(sVariable, (float)atof(pValueA[0]));
        break;
    case hkbVariableInfo::VARIABLE_TYPE_VECTOR3:
    case hkbVariableInfo::VARIABLE_TYPE_VECTOR4:
    case hkbVariableInfo::VARIABLE_TYPE_QUATERNION:
        {
            NiPoint3 vector((float)atof(pValueA[0]), (float)atof(pValueA[1]), (float)atof(pValueA[2]));
            bResult = arhkbGraph.SetVariableVector(sVariable, vector);
        }
        break;
    default:
        return BSContainer::kContinue;
    }
    bSuccess = bResult || bSuccess;
    return BSContainer::kContinue;
}
}   // namespace f4m_1405165f0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
