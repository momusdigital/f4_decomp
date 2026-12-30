#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BaseExtraList.h"

class TESObjectCELL;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef NiPointer<TESObjectREFR> RefrPtr;

// Const iterator over a scrap array.  src: PC_PDB_2019
template <class T>
class ItemConstIterator
{
public:
    explicit ItemConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    const T& operator*() const { return *pCurrent; }
    ItemConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const ItemConstIterator& arRHS) const { return pCurrent != arRHS.pCurrent; }

    const T* pCurrent;
};

// BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator> with the game's iteration and destructor
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    const T* QBuffer() const { return !size ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return !size ? 0 : static_cast<const T*>(data) + size; }
};

// A loaded reference.  src: PC_PDB_2019 (shared/tesforms/world/tesobjectrefr.h)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();   // 0x140411410

    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* pSinksA_pBuffer;
    void* unk070;
    void* unk078;
    void* pPendingRegistersA_pBuffer;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;   // 0xb8
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100

    // The shared header stops before the reference-specific slots.
    virtual void unresolved_vfunc_74();   // slot 74 (+0x0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x0x578)
    virtual void Disable();   // slot 176 (+0x580)
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21, 5>::hNull


class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList list;
    BSReadWriteLock lock;
    // src: PC_PDB_2019 0x140227430, 0x140227500: visits the links of the power links extra data
    template <class Functor>
    void ForEachPowerLink(Functor& arFunc);
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace SplineUtils
{
    // src: PC_PDB_2019 (SplineUtils::GatherDirectlyConnectedSplines, operator() 0x14023cac0)
    struct GatherDirectlyConnectedSplines
    {
        BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr, unsigned int auiLinkType);

        BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > results;   // 0x00
    };

    // src: PC_PDB_2019 (SplineUtils::FindOtherEndpointFunc: the link to the connector is skipped, the other end is kept)
    struct FindOtherEndpointFunc
    {
        BSContainer::ForEachResult operator()(RefrHandle ahRefr, unsigned int auiLinkType)
        {
            if (ahRefr.iBits != hConnector.iBits)
            {
                hOtherEnd = ahRefr;
                uiLinkType = auiLinkType;
            }
            return hOtherEnd.iBits == BSUntypedPointerHandle_21_5_hNull.iBits ? BSContainer::Continue : BSContainer::Stop;
        }

        RefrHandle hConnector;
        RefrHandle hOtherEnd;
        unsigned int uiLinkType;
    };

    template <class Func>
    void ForEachAttachedSpline(TESObjectREFR& arConnector, const Func& arFunc);
}

// Closure passed to SplineUtils::ForEachAttachedSpline (not used by this instantiation).
struct lambda_1f28c847799f278ba561271765313b81
{
};
typedef lambda_1f28c847799f278ba561271765313b81 Func;

extern BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> Workshop_MovingStackedWiresA;

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 TESForm::GetFormByNumericID, not yet declared in TESForm.h
extern TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

struct PowerLink
{
    unsigned int formID;
    unsigned int linkType;
};

struct ExtraPowerLinks : BSExtraData
{
    BSTArray<PowerLink, BSTArrayHeapAllocator> links;
};

// src: PC_PDB_2019 0x140227430
// Q14: Keep this traversal and GetSmartPointer visible so the compiler can
// see that neither retains its caller's stack references.
template <>
inline void ExtraDataList::ForEachPowerLink(SplineUtils::FindOtherEndpointFunc& arFunc)
{
    BSReadWriteLock* guard = &lock;
    guard->LockForRead();
    ExtraPowerLinks* extra = static_cast<ExtraPowerLinks*>(list.GetExtraData(0xd0));
    if (guard)
        guard->UnlockRead();
    if (!extra)
        return;

    const PowerLink* first = extra->links.size ? static_cast<PowerLink*>(extra->links.data) : 0;
    const PowerLink* last = extra->links.size ? static_cast<PowerLink*>(extra->links.data) + extra->links.size : 0;
    for (const PowerLink* it = first; it != last; ++it)
    {
        TESObjectREFR* ref = static_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(it->formID));
        RefrHandle handle;
        if (ref)
            handle = ref->GetHandle();
        else
            handle.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        if (arFunc(handle, it->linkType) == BSContainer::Stop)
            break;
    }
}

template <> class NiPointer<TESObjectREFR>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator TESObjectREFR*() const { return m_pObject; }
    void operator=(TESObjectREFR* apRef)
    {
        if (apRef != m_pObject)
        {
            TESObjectREFR* old = m_pObject;
            if (apRef)
                apRef->IncRefCount();
            m_pObject = apRef;
            if (old)
                old->DecRefCount();
        }
    }

    TESObjectREFR* m_pObject;
};

struct RefrHandleEntry
{
    unsigned int bits;
    BSHandleRefObject* object;
};
extern RefrHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ab60
template <> class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
{
public:
    static bool GetSmartPointer(RefrHandle& arHandle, RefrPtr& arPtr)
    {
        const unsigned int indexMask = 0x1fffff;
        const unsigned int ageMask = 0x3e00000;
        const unsigned int inUse = 0x4000000;
        if (arHandle.iBits)
        {
            const unsigned int index = arHandle.iBits & indexMask;
            const unsigned int age = arHandle.iBits & ageMask;
            const RefrHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            arPtr = static_cast<TESObjectREFR*>(entry.object);
            if (!(entry.bits & inUse) || (entry.bits & ageMask) != age || (arPtr->m_uiRefCount >> 11) != index)
            {
                arHandle.iBits = 0;
                arPtr = 0;
            }
        }
        else
            arPtr = 0;
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 0x140223ce0
template <>
void SplineUtils::ForEachAttachedSpline<Func>(TESObjectREFR& arConnector, const Func& arFunc)
{
    using namespace SplineUtils;
    GatherDirectlyConnectedSplines gatherWiresFunc;
    arConnector.spExtraList.pPtr->ForEachPowerLink(gatherWiresFunc);

    ItemConstIterator<RefrHandle> first(gatherWiresFunc.results.QBuffer());
    // Q14: the iterator is a reference to the first position, which keeps the iterator object in memory as in the game's code
    for (ItemConstIterator<RefrHandle>& it = first, last = ItemConstIterator<RefrHandle>(gatherWiresFunc.results.QEnd()); it != last; ++it)
    {
        RefrHandle ahRefr = *it;
        RefrPtr spwire;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefr, spwire);
        if (!spwire)
            continue;

        FindOtherEndpointFunc wireEndFunc;
        wireEndFunc.hConnector = arConnector.GetHandle();
        wireEndFunc.hOtherEnd.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        wireEndFunc.uiLinkType = 0;
        spwire->spExtraList.pPtr->ForEachPowerLink(wireEndFunc);

        RefrPtr spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(wireEndFunc.hOtherEnd, spotherEnd);
        if (spotherEnd)
        {
            AddUnique(Workshop_MovingStackedWiresA, spwire->GetHandle());
            spwire->Disable();
        }
    }
}
