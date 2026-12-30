// hkbEvaluateExpressionModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkStringBuf;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;

class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    virtual ~hkbEvaluateExpressionModifier();
    virtual void update(const hkbContext &, float);
    virtual void activate(const hkbContext &);
    virtual void precompute(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    static bool parseLHS(hkStringBuf &, hkStringBuf &, int &, int &, const hkbContext *, void *);
    static int getEventId(hkbBehaviorGraph *, const char *);
    static void setVariableValue(int, const hkbContext &, float);
    static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf &);
    virtual hkReferencedObject *createInternalState();
    virtual void setInternalState(const hkReferencedObject &);

    __declspec(align(8)) uint8_t m_expressions[0x8];   // hkRefPtr<hkbExpressionDataArray>, 0x58
    __declspec(align(8)) uint8_t m_compiledExpressionSet[0x8];   // hkRefPtr<hkbCompiledExpressionSet>, 0x60
    __declspec(align(8)) uint8_t m_internalExpressionsData[0x10];   // hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>, 0x68
};   // 0x78
