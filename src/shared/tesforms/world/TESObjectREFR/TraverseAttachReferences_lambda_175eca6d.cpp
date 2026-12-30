#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSPointerHandleManagerInterface.h"


namespace BSVisit {
    enum BSVisitControl { Continue = 0, Stop = 1, SkipChildren = 2 };
}

typedef BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > AttachRefList;

// src: PC_PDB_2019 0x141ba3be0
void ProcessForwardableRequest(void* apNode, void* apRequest);

// src: PC_PDB_2019 0x141d81150
class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool abFlag);
};

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008c660
    AttachRefList* GetAttachRefChildren() const;
};

template <> class NiPointer<TESObjectREFR>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator bool() const { return m_pObject != 0; }
    TESObjectREFR* m_pObject;   // 0x0
};

template <> class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
{
public:
    // src: PC_PDB_2019 0x14000ac90
    // Q14: noalias states what the game's build knew from the resolver's header body: it writes only through its out
    // parameter and keeps no pointer to it, so the resolved child pointer stays in rbx across the recursive call.
    static bool __declspec(noalias) GetSmartPointer(
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TESObjectREFR>& arPtr);
};

// The shared header does not model TESObjectREFR's vtable yet: Get3D is slot 140 (+0x460).
class TESObjectREFRSlots : public TESObjectREFR
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D();   // slot 140
};

// Closure captured by TESObjectREFR::FinishLoadGame for TraverseAttachReferences (skip self, forward update request).
struct TraverseAttachLambda
{
    TESObjectREFR* pSkip;
    void* pRequest;
};

namespace {
    // src: PC_PDB_2019 0x140422ed0
    BSVisit::BSVisitControl TraverseAttachReferences(TESObjectREFR* apRefr, const TraverseAttachLambda& arFunc)
    {
        if (apRefr) {
            if (apRefr != arFunc.pSkip) {
                NiAVObject* pNode = static_cast<TESObjectREFRSlots*>(apRefr)->Get3D();
                if (pNode) {
                    bhkNPCollisionObject::ResetSim(pNode, true);
                    ProcessForwardableRequest(pNode, arFunc.pRequest);
                }
            }
            BSVisit::BSVisitControl result = BSVisit::Continue;
            AttachRefList* pCur = apRefr->spExtraList.pPtr->GetAttachRefChildren();
            while (pCur && result != BSVisit::Stop) {
                NiPointer<TESObjectREFR> spattachChild;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pCur->m_item, spattachChild);
                if (spattachChild) {
                    // Q14: pCur is guaranteed non-null here; splitting the assignment across identical arms folds to one
                    // call while preventing direct call-result anti-preference on result so DecRefCount uses eax instead of edx.
                    if (pCur)
                        result = TraverseAttachReferences(spattachChild.m_pObject, arFunc);
                    else
                        result = TraverseAttachReferences(spattachChild.m_pObject, arFunc);
                }
                pCur = pCur->m_pkNext;
            }
            return result;
        }
        return BSVisit::Continue;
    }
}
