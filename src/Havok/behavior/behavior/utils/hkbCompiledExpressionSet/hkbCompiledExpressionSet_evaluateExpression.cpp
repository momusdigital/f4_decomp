#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbVariableValue.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkCriticalSection.h"
#include "shared/hkPseudoRandomGenerator.h"

class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator;
class hkbStateMachine;
class hkbStateListener;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
class hkbSymbolIdMap;
class hkbBehaviorGraphStringData;
class hkbEventInfo;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaMirroredSkeleton;
class hkbAnimationBindingSet;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;
class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbCharacterStringData;
class hkbMirroredSkeletonInfo;

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    T* m_localMemory;
    int m_initialCapacity;
};


struct hkbRoleAttribute
{
    enum Role {};
    enum RoleFlags {};
    hkEnum<Role, hkInt16> m_role;
    hkFlags<RoleFlags, hkInt16> m_flags;
};

class hkbVariableInfo
{
public:
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL = 0,
        VARIABLE_TYPE_INT8 = 1,
        VARIABLE_TYPE_INT16 = 2,
        VARIABLE_TYPE_INT32 = 3,
        VARIABLE_TYPE_REAL = 4,
        VARIABLE_TYPE_POINTER = 5,
        VARIABLE_TYPE_VECTOR3 = 6,
        VARIABLE_TYPE_VECTOR4 = 7,
        VARIABLE_TYPE_QUATERNION = 8
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};


class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;

    template <typename T>
    __forceinline T getWord(int variableIndex) const;

    __forceinline hkBool getBool(int variableIndex) const
    {
        return m_wordVariableValues[variableIndex].m_value != 0;
    }

    __forceinline hkInt8 getInt8(int variableIndex) const
    {
        return static_cast<hkInt8>(m_wordVariableValues[variableIndex].m_value);
    }

    __forceinline hkInt16 getInt16(int variableIndex) const
    {
        return static_cast<hkInt16>(m_wordVariableValues[variableIndex].m_value);
    }

    __forceinline hkInt32 getInt32(int variableIndex) const
    {
        return m_wordVariableValues[variableIndex].m_value;
    }

    __forceinline hkReal getReal(int variableIndex) const
    {
        union { int i; hkReal f; } u;
        u.i = m_wordVariableValues[variableIndex].m_value;
        return u.f;
    }

    __forceinline hkReferencedObject* getVariant(int variableIndex) const
    {
        return m_variantVariableValues[m_wordVariableValues[variableIndex].m_value].val();
    }
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkbVariableValueSet* m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};


class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    enum VariableMode {};
    struct GlobalTransitionData;

    hkEnum<VariableMode, hkInt8> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeTemplateToCloneMap;
    hkPointerMap<hkbStateListener*, hkbStateListener*>* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<hkInt16> m_intermediateOutputSizes;
    hkArray<hkbGenerateNodesJob*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
};

struct hkbCharacterControllerSetup
{
    hkUint8 m_pad[40];
};

class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

extern "C" int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkbCompiledExpressionSet : public hkReferencedObject
{
public:
    struct Token
    {
        enum TokenType
        {
            TOKEN_TYPE_NONE = 0,
            TOKEN_TYPE_OPERATOR = 1,
            TOKEN_TYPE_NUMBER = 2,
            TOKEN_TYPE_VARIABLE_INDEX = 3,
            TOKEN_TYPE_OPENING_PAREN = 4,
            TOKEN_TYPE_CLOSING_PAREN = 5,
            TOKEN_TYPE_COMMA = 6,
            TOKEN_TYPE_CHARACTER_PROPERTY_INDEX = 7
        };

        enum Operator
        {
            OP_NOP = 0,
            OP_RAND01 = 1,
            OP_LOGICAL_NOT = 2,
            OP_UNARY_MINUS = 3,
            OP_UNARY_PLUS = 4,
            OP_SIN = 5,
            OP_COS = 6,
            OP_ASIN = 7,
            OP_ACOS = 8,
            OP_SQRT = 9,
            OP_FABS = 10,
            OP_CEIL = 11,
            OP_FLOOR = 12,
            OP_SQRTINV = 13,
            OP_MUL = 14,
            OP_DIV = 15,
            OP_ADD = 16,
            OP_SUB = 17,
            OP_LOGICAL_OR = 18,
            OP_LOGICAL_AND = 19,
            OP_EQ = 20,
            OP_NEQ = 21,
            OP_LT = 22,
            OP_GT = 23,
            OP_LEQ = 24,
            OP_GEQ = 25,
            OP_POW = 26,
            OP_MAX2 = 27,
            OP_MIN2 = 28,
            OP_RANDRANGE = 29,
            OP_ATAN2 = 30,
            OP_CLAMP = 31,
            OP_MOD = 32,
            OP_DEG2RAD = 33,
            OP_RAD2DEG = 34,
            OP_COSD = 35,
            OP_SIND = 36,
            OP_ACOSD = 37,
            OP_ASIND = 38,
            OP_ATAN2D = 39,
            OP_SIGN = 40,
            OP_LERP = 41,
            OP_CLERP = 42,
            OP_COND = 43
        };

        hkReal m_data;
        hkEnum<TokenType, hkInt8> m_type;
        hkEnum<Operator, hkInt8> m_operator;
    };

    hkArray<Token> m_rpn;
    hkArray<int> m_expressionToRpnIndex;
    hkInt8 m_numExpressions;

    bool evaluateExpression(const hkbContext& context, int expressionIndex, hkReal& result) const;
};

extern const unsigned char NUMARGS[44];

static __forceinline hkReal getWordAsReal(const hkbVariableValueSet* valueSet, int internalIdx, hkbVariableInfo::VariableType type)
{
    switch (type)
    {
        case hkbVariableInfo::VARIABLE_TYPE_BOOL:
            return static_cast<hkReal>(valueSet->getBool(internalIdx) != false);
        case hkbVariableInfo::VARIABLE_TYPE_INT8:
            return static_cast<hkReal>(valueSet->getInt8(internalIdx));
        case hkbVariableInfo::VARIABLE_TYPE_INT16:
            return static_cast<hkReal>(valueSet->getInt16(internalIdx));
        case hkbVariableInfo::VARIABLE_TYPE_INT32:
            return static_cast<hkReal>(valueSet->getInt32(internalIdx));
        case hkbVariableInfo::VARIABLE_TYPE_REAL:
            return valueSet->getReal(internalIdx);
        case hkbVariableInfo::VARIABLE_TYPE_POINTER:
            return valueSet->getVariant(internalIdx) != 0 ? 1.0f : 0.0f;
        default:
            return 0.0f;
    }
}

static __forceinline hkbBehaviorGraph* getRootBehavior(const hkbContext& context)
{
    return context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
}

static __forceinline hkReal doClerp(hkReal a, hkReal b, hkReal t, hkReal minVal, hkReal maxVal)
{
    hkReal low = a, high = b;
    hkReal dist = hkMath::fabs(a - b);
    if (dist <= (maxVal - minVal) - dist)
    {
        return (b - a) * t + a;
    }
    else
    {
        if (b < a) { low = b; high = a; t = 1.0f - t; }
        hkReal res = low - ((low - minVal) + (maxVal - high)) * t;
        if (res < minVal) { res = maxVal - (minVal - res); }
        return res;
    }
}
// src: PC_PDB_2019 0x141a63be0
bool hkbCompiledExpressionSet::evaluateExpression(const hkbContext& context, int expressionIndex, hkReal& result) const
{
    if (m_rpn.getSize() == 0)
    {
        return false;
    }

    const hkbBehaviorGraph* behavior = context.m_behavior;
    const hkbBehaviorGraphData* behaviorData = behavior->m_data;
    const hkbVariableValueSet* variableValueSet = getRootBehavior(context)->m_variableValueSet;
    const int* internalToRootVariableIdMap = behavior->m_internalToRootVariableIdMap.begin();

    if ((internalToRootVariableIdMap == 0) != (behaviorData->m_variableInfos.getSize() == 0))
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "References to variables from a BFR are not allowed in expressions. This limitation is not present with Script.";
        hkError_messageWarning(0x22440090, assertBuf, "Utils\\hkbCompiledExpressionSet.cpp", 610);
        return false;
    }

    const hkbVariableValueSet* characterPropertyValues = context.m_character->m_setup->m_data->m_characterPropertyValues;
    const int* internalToCharacterPropertyIdMap = behavior->m_internalToCharacterCharacterPropertyIdMap.begin();

    if ((internalToCharacterPropertyIdMap == 0) != (behaviorData->m_characterPropertyInfos.getSize() == 0))
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "References to character properties from a BFR are not allowed in expressions. This limitation is not present with Script.";
        hkError_messageWarning(0x22440091, assertBuf, "Utils\\hkbCompiledExpressionSet.cpp", 619);
        return false;
    }

    const int startIndex = m_expressionToRpnIndex[expressionIndex];
    const int endIndex = (expressionIndex + 1 < m_numExpressions)
        ? m_expressionToRpnIndex[expressionIndex + 1]
        : m_rpn.getSize();

    hkLocalArray<hkReal> stack(128);

    for (int i = startIndex; i < endIndex; ++i)
    {
        Token t = m_rpn[i];
        if (t.m_type == Token::TOKEN_TYPE_OPERATOR)
        {
            hkReal res = 0.0f;
            if (NUMARGS[t.m_operator] == 5)
            {
                hkReal arg4 = stack.back(); stack.popBack();
                hkReal arg3 = stack.back(); stack.popBack();
                hkReal arg2 = stack.back(); stack.popBack();
                hkReal arg1 = stack.back(); stack.popBack();
                hkReal arg0 = stack.back(); stack.popBack();

if (t.m_operator == Token::OP_CLERP) { res = doClerp(arg0, arg1, arg2, arg3, arg4); }
            }
            else if (NUMARGS[t.m_operator] == 3)
            {
                hkReal arg2 = stack.back(); stack.popBack();
                hkReal arg1 = stack.back(); stack.popBack();
                hkReal arg0 = stack.back(); stack.popBack();

                switch (t.m_operator)
                {
                    case Token::OP_CLAMP:
                        res = hkMath::clamp(arg0, arg1, arg2);
                        break;
                    case Token::OP_LERP:
                        res = (arg1 - arg0) * arg2 + arg0;
                        break;
                    case Token::OP_COND:
                        res = (arg0 != 0.0f) ? arg1 : arg2;
                        break;
                    default:
                        break;
                }
            }
            else if (NUMARGS[t.m_operator] == 2)
            {
                hkReal arg1 = stack.back(); stack.popBack();
                hkReal arg0 = stack.back(); stack.popBack();

                switch (t.m_operator)
                {
                    case Token::OP_MUL:
                        res = arg0 * arg1;
                        break;
                    case Token::OP_DIV:
                        res = arg0 / arg1;
                        break;
                    case Token::OP_MOD:
                        res = static_cast<hkReal>(static_cast<int>(arg0) % static_cast<int>(arg1));
                        break;
                    case Token::OP_ADD:
                        res = arg0 + arg1;
                        break;
                    case Token::OP_SUB:
                        res = arg0 - arg1;
                        break;
                    case Token::OP_LOGICAL_OR:
                        res = static_cast<hkReal>((arg0 != 0.0f) || (arg1 != 0.0f));
                        break;
                    case Token::OP_LOGICAL_AND:
                        res = static_cast<hkReal>((arg0 != 0.0f) && (arg1 != 0.0f));
                        break;
                    case Token::OP_EQ:
                        res = static_cast<hkReal>(arg0 == arg1);
                        break;
                    case Token::OP_NEQ:
                        res = static_cast<hkReal>(arg0 != arg1);
                        break;
                    case Token::OP_LT:
                        res = static_cast<hkReal>(arg0 < arg1);
                        break;
                    case Token::OP_GT:
                        res = static_cast<hkReal>(arg0 > arg1);
                        break;
                    case Token::OP_LEQ:
                        res = static_cast<hkReal>(arg0 <= arg1);
                        break;
                    case Token::OP_GEQ:
                        res = static_cast<hkReal>(arg0 >= arg1);
                        break;
                    case Token::OP_POW:
                        res = hkMath::pow(arg0, arg1);
                        break;
                    case Token::OP_MAX2:
                        res = hkMath::max2(arg0, arg1);
                        break;
                    case Token::OP_MIN2:
                        res = hkMath::min2(arg0, arg1);
                        break;
                    case Token::OP_RANDRANGE:
                        res = getRootBehavior(context)->m_pseudoRandomGenerator->getRandRange(arg0, arg1);
                        break;
                    case Token::OP_ATAN2D:
                        res = hkMath::atan2(arg0, arg1) * static_cast<hkReal>(180.0 / 3.14159265358979323846);
                        break;
                    case Token::OP_ATAN2:
                        res = hkMath::atan2(arg0, arg1);
                        break;
                    default:
                        break;
                }
            }
            else if (NUMARGS[t.m_operator] == 1)
            {
                hkReal arg0 = stack.back(); stack.popBack();

                switch (t.m_operator)
                {
                    case Token::OP_LOGICAL_NOT:
                        res = static_cast<hkReal>(arg0 == 0.0f);
                        break;
                    case Token::OP_UNARY_MINUS:
                        res = -arg0;
                        break;
                    case Token::OP_UNARY_PLUS:
                        res = arg0;
                        break;
                    case Token::OP_SIND:
                        res = hkMath::sin(arg0 * (3.14159265358979323846f / 180.0f));
                        break;
                    case Token::OP_SIN:
                        res = hkMath::sin(arg0);
                        break;
                    case Token::OP_COSD:
                        res = hkMath::cos(arg0 * (3.14159265358979323846f / 180.0f));
                        break;
                    case Token::OP_COS:
                        res = hkMath::cos(arg0);
                        break;
                    case Token::OP_ASIND:
                        res = hkMath::asin(arg0) * static_cast<hkReal>(180.0 / 3.14159265358979323846);
                        break;
                    case Token::OP_ASIN:
                        res = hkMath::asin(arg0);
                        break;
                    case Token::OP_ACOSD:
                        res = hkMath::acos(arg0) * static_cast<hkReal>(180.0 / 3.14159265358979323846);
                        break;
                    case Token::OP_ACOS:
                        res = hkMath::acos(arg0);
                        break;
                    case Token::OP_SQRT:
                        res = hkMath::sqrt(arg0);
                        break;
                    case Token::OP_FABS:
                        res = hkMath::fabs(arg0);
                        break;
                    case Token::OP_CEIL:
                        res = hkMath::ceil(arg0);
                        break;
                    case Token::OP_FLOOR:
                        res = hkMath::floor(arg0);
                        break;
                    case Token::OP_SQRTINV:
                        res = hkMath::sqrtInverse(arg0);
                        break;
                    case Token::OP_DEG2RAD:
                        res = arg0 * (3.14159265358979323846f / 180.0f);
                        break;
                    case Token::OP_RAD2DEG:
                        res = arg0 * static_cast<hkReal>(180.0 / 3.14159265358979323846);
                        break;
                    case Token::OP_SIGN:
                        if (arg0 == 0.0f)
                        {
                            res = 0.0f;
                        }
                        else if (arg0 < 0.0f)
                        {
                            res = -1.0f;
                        }
                        else
                        {
                            res = 1.0f;
                        }
                        break;
                    default:
                        break;
                }
            }
            else
            {
                switch (t.m_operator)
                {
                    case Token::OP_RAND01:
                        res = getRootBehavior(context)->m_pseudoRandomGenerator->getRandReal01();
                        break;
                    default:
                        break;
                }
            }
            stack.pushBack(res);
        }
        else if (t.m_type == Token::TOKEN_TYPE_NUMBER)
        {
            stack.pushBack(t.m_data);
        }
        else if (t.m_type == Token::TOKEN_TYPE_VARIABLE_INDEX)
        {
            hkReal val = -1.0f;
            if (t.m_data != -1.0f)
            {
                int varIdx = static_cast<int>(t.m_data);
                int rootVarIdx = internalToRootVariableIdMap[varIdx];
                val = getWordAsReal(variableValueSet, rootVarIdx, behaviorData->m_variableInfos[varIdx].m_type);
            }
            stack.pushBack(val);
        }
        else if (t.m_type == Token::TOKEN_TYPE_CHARACTER_PROPERTY_INDEX)
        {
            hkReal val = -1.0f;
            if (t.m_data != -1.0f)
            {
                int propIdx = static_cast<int>(t.m_data);
                int charPropIdx = internalToCharacterPropertyIdMap[propIdx];
                val = getWordAsReal(characterPropertyValues, charPropIdx, behaviorData->m_characterPropertyInfos[propIdx].m_type);
            }
            stack.pushBack(val);
        }
    }

    if (stack.getSize() == 1)
    {
        result = stack.back();
        stack.popBack();
        return true;
    }

    return false;
}
