// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#include "f4_common.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "NiExtraData.h"
#include "shared/NiTFlags.h"
#include "NiPointer.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSMultiBoundNode;
class NiTriStrips;
class BSGeometry;
class BSFadeNode;
class GeometryData;
class TESObjectCELL;
struct LOADED_REF_DATA;


class NiTimeController;
class NiObjectNET : public NiObject
{
public:
    // src: PDB 1.10.155 (member layout)
    BSFixedString m_kName;   // 0x10
    NiTimeController* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;   // 0x20
    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // src: PDB 1.10.155 0x141b97a10
};

class NiAVObject : public NiObjectNET
{
public:
    // src: PDB 1.10.155 (member layout)
    NiNode* m_pkParent;   // 0x28
    uint8_t unknown030[0xD0];   // 0x30..0x100
    NiCollisionObject* m_spCollisionObject;   // 0x100
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
    uint8_t unknown110[0x10];   // 0x110..0x120
};

class GeometryData
{
public:
    // Layout unproven: smallest stand-in for the fields this function reads.
    virtual ~GeometryData();   // slot 0 (+0x0)
    virtual void DeleteThis();   // slot 1 (+0x8)
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    uint8_t unknown008[0x28];   // 0x8..0x30
    unsigned __int64 unknown030;   // 0x30
};


class BSGeometry : public NiAVObject
{
public:
    // Layout unproven beyond the field this function reads.
    uint8_t unknown120[0x18];   // 0x120..0x138
    NiPointer<GeometryData> m_spGeometryData;   // 0x138
};

class BSFadeNode : public NiAVObject
{
};

extern const NiRTTI BSEffectShaderProperty_ms_RTTI;

class TESBoundObject : public TESForm
{
};

struct LOADED_REF_DATA
{
    // Layout unproven beyond the byte this function reads.
    uint8_t unknown000[0x20];   // 0x0..0x20
    struct
    {
        unsigned char unknownLo : 5;
        unsigned char bFlag005 : 1;
        unsigned char unknownHi : 2;
    } unknown020;   // 0x20
};

class lambda_093af637cfdd26c79d71b8c128ffd86f
{
public:
    // src: PDB 1.10.155 0x140535050
    void operator()(BSGeometry* apGeometry) const;
};

void TESScriptFunctions_Console_lambda_093af637_operator_call(lambda_093af637cfdd26c79d71b8c128ffd86f& arTintGeomFunc, BSGeometry* apGeometry);   // src: PDB 1.10.155 0x140535050

struct Functor
{
    lambda_093af637cfdd26c79d71b8c128ffd86f* pTintGeomFunc;   // 0x0
};

struct LocalNiAVObject;
unsigned int Traverse(LocalNiAVObject* apObject, Functor& arFunctor);   // src: PC_PDB_2019 0x140546210

class TESObjectREFR : public TESForm
{
public:
    // src: PDB 1.10.155 (member layout)
    uint8_t unknown020[0x98];   // 0x20..0xb8
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0

    bool IsMarker() const;   // src: PDB 1.10.155 0x14040ee40
    bool UsesStaticVisibility(bool* abOccludes) const;   // src: PDB 1.10.155 0x140401550
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);   // src: PDB 1.10.155 0x140408580
};

const char* BSstristr(const char* apString, const char* apSubString);   // src: PDB 1.10.155 0x140053f30
char* BSstristr(char* apString, const char* apSubString);   // src: PDB 1.10.155 0x140127220

class TESObjectCELL
{
public:
    static unsigned int QNonOccluderCombinedObjectBit();   // src: PDB 1.10.155 0x1403b7b20
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 2
    };
}

class lambda_509520d738032af47490ea18c99b4db1
{
public:
    // src: PDB 1.10.155 (member layout)
    BSFixedString& UndoTintExtraTag;   // 0x0
    lambda_093af637cfdd26c79d71b8c128ffd86f& tintgeomfunc;   // 0x8
    BSVisit::BSVisitControl operator()(NiAVObject* ap3D) const;   // src: PDB 1.10.155 0x140535120
};

// src: PDB 1.10.155 0x140535120
BSVisit::BSVisitControl lambda_509520d738032af47490ea18c99b4db1::operator()(NiAVObject* ap3D) const
{
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    bool bocclides = false;
    if (ap3D)
    {
        if (ap3D->IsGeometry())
        {
            BSGeometry* pGeometry = static_cast<BSGeometry*>(ap3D);
            if (!pGeometry->GetExtraData(UndoTintExtraTag))
            {
                bocclides = !((unsigned char)(pGeometry->m_uFlags.Flags >> 48) & 1);
                if (bocclides && !pGeometry->m_spGeometryData)
                    goto done;
                if (bocclides && pGeometry->m_spGeometryData->GetRTTI() != &BSEffectShaderProperty_ms_RTTI)
                    goto done;
                if (bocclides && !pGeometry->m_spGeometryData)
                    goto done;
                if (bocclides && (pGeometry->m_spGeometryData->unknown030 & 0x100000000ULL) > 0)
                    goto done;
            }
            TESScriptFunctions_Console_lambda_093af637_operator_call(tintgeomfunc, pGeometry);
        }
        else
        {
            BSFadeNode* pFadeNode = ap3D->IsFadeNode();
            if (pFadeNode)
            {
                TESObjectREFR* pReference = TESObjectREFR::FindReferenceFor3D(pFadeNode);
                char ptemp[260];
                if (pReference)
                {
                    if (pReference->IsMarker())
                    {
                        result = BSVisit::kStop;
                        goto done;
                    }
                    if (pReference->UsesStaticVisibility(0))
                    {
                        if (pReference->pLoadedData)
                        {
                            bocclides = (unsigned char)(pReference->pLoadedData->unknown020.bFlag005 ? 1 : 0);
                            if (bocclides)
                                goto traverse;
                        }
                        if (!bocclides)
                        {
                            TESBoundObject* pBaseObject = pReference->data.pObjectReference;
                            unsigned int uiFormType = pBaseObject->cFormType;
                            if (uiFormType == 0x1b || uiFormType == 0x24 || uiFormType == 0x25)
                                bocclides = !((pBaseObject->iFormFlags >> 4) & 1);
                        }
                    }
                }
                else
                {
                    const char* pcName = pFadeNode->m_kName.QString();
                    if (!BSstristr(pcName, "_OC_"))
                        goto done;
                    strcpy_s(ptemp, sizeof(ptemp), pcName);
                    char* pcOccluder = BSstristr(ptemp, "_OC_");
                    *pcOccluder = '\0';
                    char* pcUnderscore = BSstristr(ptemp, "_");
                    if (!pcUnderscore)
                        goto done;
                    unsigned int uiParsed = (unsigned int)_strtoui64(pcUnderscore + 1, 0, 16);
                    bocclides = (uiParsed & TESObjectCELL::QNonOccluderCombinedObjectBit()) == 0;
                }
                if (bocclides)
                    goto done;
            traverse:
                {
                    Functor functor;
                    functor.pTintGeomFunc = &tintgeomfunc;
                    Traverse(reinterpret_cast<LocalNiAVObject*>(pFadeNode), functor);
                    result = BSVisit::kStop;
                }
            }
        }
    }
done:
    return result;
}
