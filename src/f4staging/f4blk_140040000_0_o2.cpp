// src/f4staging/f4blk_140040000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <atomic>
#include "BSSpinLock.h"
#include "NiObject.h"

// @f4 0x140040010
namespace f4m_140040010 {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int FUN_140040010(S* self, void** value, uint32_t start)
{
    uint32_t n = self->size;
    int result = -1;
    uint64_t idx = start;
    if (start >= n)
        return result;
    for (; start < n; ++start, ++idx) {
        if (result != -1)
            break;
        if (self->data[idx] == *value)
            result = (int)start;
    }
    return result;
}
}   // namespace f4m_140040010

// @f4 0x140040060
namespace f4m_140040060 {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int FUN_140040060(S* self, void** value)
{
    uint32_t n = self->size;
    int result = -1;
    uint32_t start = 0;
    if (n == 0)
        return result;
    uint64_t idx = 0;
    do {
        if (result != -1)
            break;
        if (self->data[idx] == *value)
            result = (int)start;
        ++start;
        ++idx;
    } while (start < n);
    return result;
}
}   // namespace f4m_140040060

// @f4 0x1400400b0
namespace f4m_1400400b0 {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int FUN_1400400b0(S* self, void** value, uint32_t start)
{
    uint32_t n = self->size;
    int result = -1;
    uint64_t idx = start;
    if (start >= n)
        return result;
    for (; start < n; ++start, ++idx) {
        if (result != -1)
            break;
        if (self->data[idx] == *value)
            result = (int)start;
    }
    return result;
}
}   // namespace f4m_1400400b0

// @f4 0x140040100
namespace f4m_140040100 {
struct S {
    char pad[8];
    void** data;
    char pad2[8];
    uint32_t size;
};

int FUN_140040100(S* self, void** value)
{
    uint32_t n = self->size;
    int result = -1;
    uint32_t start = 0;
    if (n == 0)
        return result;
    uint64_t idx = 0;
    do {
        if (result != -1)
            break;
        if (self->data[idx] == *value)
            result = (int)start;
        ++start;
        ++idx;
    } while (start < n);
    return result;
}
}   // namespace f4m_140040100

// @f4 0x140040150
namespace f4m_140040150 {
struct FlaggedDispatchContext { bool* flag; void* context; };
extern void FUN_1400413d0(void* source, FlaggedDispatchContext** context);

// src: reasoned name; dispatches a context paired with the supplied boolean flag.
void DispatchFlaggedContext(void* source, void* context, bool flag)
{
    FlaggedDispatchContext state = { &flag, context };
    FlaggedDispatchContext* dispatch = &state;
    FUN_1400413d0(source, &dispatch);
}
}   // namespace f4m_140040150

// @f4 0x140040180
namespace f4m_140040180 {
struct FlaggedDispatchContext { bool* flag; void* context; };
extern void FUN_140040c30(void* source, FlaggedDispatchContext** context);

// src: reasoned name; dispatches a context paired with the supplied boolean flag.
void DispatchAlternateFlaggedContext(void* source, void* context, bool flag)
{
    FlaggedDispatchContext state = { &flag, context };
    FlaggedDispatchContext* dispatch = &state;
    FUN_140040c30(source, &dispatch);
}
}   // namespace f4m_140040180

// @f4 0x1400401b0
namespace f4m_1400401b0 {
// NiNode::ForEachChild for the limb attachment collector (0x1400401b0): visits a node's children, collecting the mod
// attachment of every dismembered-limb geometry that has primitives in the body part's segment and hiding it.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray;

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    char cPad00[0x1a];
    unsigned char cFormType;    // 1a
};

class BGSBodyPart
{
public:
    char cPad000[0x120];
    unsigned char ucSegmentIndex;   // 120
};

class NiExtraData
{
};

// The dismembered limb data: the mod attached to a limb.
class BSDismembermentLimbExtraData : public NiExtraData
{
public:
    char cPad00[0x28];
    unsigned int uiModFormID;   // 28
};

class BSGeometrySegmentData
{
public:
    unsigned int GetNumPrimitives(unsigned int auiSegment, unsigned int auiSubSegment) const;
};

class BSGeometry;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void V8();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual BSGeometry* IsGeometry();   // 40
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual void V90();
    virtual void V98();
    virtual void VA0();
    virtual void VA8();
    virtual void VB0();
    virtual void VB8();
    virtual void VC0();
    virtual void VC8();
    virtual void VD0();
    virtual void VD8();
    virtual void VE0();
    virtual void VE8();
    virtual void VF0();
    virtual void VF8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void SetAppCulled(bool abCulled);   // 168
};

class BSGeometry : public NiAVObject
{
public:
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1A0();
    virtual void V1A8();
    virtual void V1B0();
    virtual void V1B8();
    virtual void V1C0();
    virtual void V1C8();
    virtual void V1D0();
    virtual BSGeometrySegmentData* GetSegmentData() const;  // 1d8
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    void* pVtbl;            // 00
    T* m_pBase;             // 08
    unsigned short m_usMaxSize;     // 10
    unsigned short m_usSize;        // 12
};

// the extra data naming a dismembered limb
extern BSFixedString DAT_146542bd8;

// Collects the mod attachments of a body part's limbs (a lambda in the game).
struct CollectLimbModsFunctor
{
    __forceinline BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegments = pGeometry->GetSegmentData();
            const BSDismembermentLimbExtraData* pLimb = static_cast<const BSDismembermentLimbExtraData*>(apChild->GetExtraData(DAT_146542bd8));
            if (pLimb && pSegments && pSegments->GetNumPrimitives(rpBodyPart->ucSegmentIndex, 0xFF))
            {
                BGSMod::Attachment::Mod* pMod = 0;
                TESForm* pForm = TESForm::GetFormByNumericID(pLimb->uiModFormID);
                if (pForm && pForm->cFormType == 0x90)
                    pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pForm);
                const BGSMod::Attachment::Mod* pAttachment = pMod;
                if (pAttachment)
                    AddUnique(rMods, pAttachment);
                apChild->SetAppCulled(true);
            }
        }
        return BSContainer::kContinue;
    }

    BGSBodyPart*& rpBodyPart;                                           // 00
    BSTArray<const BGSMod::Attachment::Mod*, BSScrapArrayAllocator>& rMods; // 08
};

class NiNode : public NiAVObject
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& arFunctor) const;

    // The child at an index; false past the end.
    bool GetChildAt(unsigned int auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= m_kChildren.m_usSize)
            return false;
        arpChild = m_kChildren.m_pBase[auiIndex].m_pObject;
        return true;
    }

    char cPad008[0x120 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;    // 120
};

// src: PC_PDB_2019 0x1400401b0 (as a free function over the node)
BSContainer::ForEachResult FUN_1400401b0(const NiNode& arNode, const CollectLimbModsFunctor& arFunctor)
{
    const NiNode* const& rpNode = &arNode;
    const CollectLimbModsFunctor* const& rpFunctor = &arFunctor;
    NiAVObject* pChild;
    for (unsigned int i = 0; rpNode->GetChildAt(i, pChild); ++i)
    {
        if (pChild && (*rpFunctor)(pChild) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1400401b0

// @f4 0x1400402d0
namespace f4m_1400402d0 {
// A scene-graph object: only the identity used by the callback matters here.
// One record of BSFadeNode::kGeomArray (0x20 bytes); the geometry pointer sits at 0x10.
struct FlattenedGeometryData
{
    uint64_t unk00;
    uint64_t unk08;
    NiObject* spGeometry;  // 0x10
    uint64_t unk18;
};

// BSFadeNode::kGeomArray's element array: the heap allocator followed by the count.
class FlattenedGeometryDataArray
{
public:
    bool empty() const { return size == 0; }
    FlattenedGeometryData* GetData() const { return (FlattenedGeometryData*)allocator.data; }
    uint32_t GetSize() const { return size; }

    BSTArrayHeapAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10
};

// The NiNode part of the faded node; the shared headers do not model it yet.
class NiNode
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

extern "C" int FUN_14003eb90(void* aFunc, NiObject* aGeometry);

class BSFadeNode : public NiNode
{
public:
    void ForEachGeometry(void* aFunc) const;

    FlattenedGeometryDataArray kGeomArray;  // 0x168
};

// src: PC_PDB_2019 0x1400402d0
void BSFadeNode::ForEachGeometry(void* aFunc) const
{
    FlattenedGeometryData* pGeom = kGeomArray.empty() ? nullptr : kGeomArray.GetData();
    FlattenedGeometryData* pEnd = kGeomArray.empty() ? nullptr : kGeomArray.GetData() + kGeomArray.GetSize();

    for (; pGeom != pEnd; ++pGeom)
    {
        if (!FUN_14003eb90(aFunc, pGeom->spGeometry))
            break;
    }
}
}   // namespace f4m_1400402d0

// @f4 0x140040340
namespace f4m_140040340 {
struct Entry_140040340
{
    char pad00[0x10];
    void* object;               // 0x10
    char pad18[8];
};

struct Holder_140040340
{
    char pad00[0x168];
    Entry_140040340* data;      // 0x168
    uint32_t capacity;          // 0x170
    uint32_t pad174;
    uint32_t size;              // 0x178

    Entry_140040340* begin() { return size == 0 ? 0 : data; }
    Entry_140040340* end() { return size == 0 ? 0 : data + size; }
};

struct Info_140040340
{
    char pad00[0x28];
    uint32_t id;                // 0x28
    uint8_t kind;               // 0x2c
};

struct Captures_140040340
{
    bool* found;
    uint32_t* id;
    uint32_t* kind;
};

extern char DAT_146542bd8;

Info_140040340* FUN_141b97a10(void* object, void* type);

void FUN_140040340(Holder_140040340* self, Captures_140040340* c)
{
    Entry_140040340* it = self->begin();
    Entry_140040340* last = self->end();
    for (; it != last; ++it)
    {
        void* obj = it->object;
        Info_140040340* info;
        *c->found = obj && (info = FUN_141b97a10(obj, &DAT_146542bd8)) && info->id == *c->id && *c->kind == info->kind;
        if (*c->found)
            break;
    }
}
}   // namespace f4m_140040340

// @f4 0x1400403f0
namespace f4m_1400403f0 {
struct SceneObject;

struct SceneDispatch {
    void (*sceneOperations[45])();
    void (*SetHidden)(SceneObject* object, bool hidden);
};

struct SceneObject {
    const SceneDispatch* dispatch;
};

struct Form {
    void* dispatch;
    void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

struct SceneFormLink {
    void* dispatch;
    void* name;
    uint32_t flags;
    uint32_t referenceCount;
    void* parent;
    void* children;
    uint32_t formId;
};

struct FormSelection {
    Form* const* form;
};

struct SceneEntry {
    void* parent;
    void* nodeName;
    SceneObject* object;
    void* attachment;
};

struct SceneEntryArray {
    SceneEntry* entries;
    uint32_t capacity;
    uint32_t allocationSize;
    uint32_t count;

    SceneEntry* Begin() const {
        return count == 0 ? nullptr : entries;
    }

    SceneEntry* End() const {
        return count == 0 ? nullptr : entries + count;
    }
};

struct SceneOwner {
    uint8_t sceneState[0x168];
    SceneEntryArray objects;

    void FUN_1400403f0(const FormSelection& selected);
};

struct FixedString;
extern FixedString DAT_146542bd8;
extern SceneFormLink* FUN_141b97a10(SceneObject* object, const FixedString* name);
extern Form* FUN_140152c90(uint32_t formId);

void SceneOwner::FUN_1400403f0(const FormSelection& selected) {
    SceneEntry* current = objects.Begin();
    SceneEntry* end = objects.End();
    for (; current != end; ++current) {
        SceneObject* object = current->object;
        if (!object)
            continue;
        const SceneFormLink* link = FUN_141b97a10(object, &DAT_146542bd8);
        if (!link || !link->formId)
            continue;
        Form* form = 0;
        Form* resolved = FUN_140152c90(link->formId);
        if (resolved && resolved->type == 0x90)
            form = resolved;
        if (form == *selected.form)
            object->dispatch->SetHidden(object, true);
    }
}
}   // namespace f4m_1400403f0

// @f4 0x1400404c0
namespace f4m_1400404c0 {
extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
__int64 FUN_140041ac0(__int64, __int64, int, __int64, __int64, __int64);
void FUN_140043dc0(__int64);
unsigned int FUN_140046ed0(__int64, __int64);
__int64 FUN_140569070(int, int);
void FUN_141b10830(__int64, __int64, int);
int FUN_141b10d80(__int64, __int64, int, int);

void FUN_1400404c0(__int64 a0, __int64 a1)
{
    __int64 lframe[2];
    unsigned int v1010;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    unsigned int v1017;
    __int64 v1022;
    __int64 v1031;
    __int64 v_lh3;
    __int64 v1032;
    __int64 v1033;
    unsigned int v1034;
    unsigned int v1035;
    __int64 v1036;
    unsigned int v1041;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    unsigned int v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    int v_lh2;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1098;
    __int64 v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    unsigned int v1124;
    __int64 v1125;
    unsigned char v1130;
    unsigned char v_lh0;
    __int64 t10;
    v1010 = (unsigned int)((unsigned int)0);
    ;
    ;
    if ((unsigned int)*(int*)((char*)((__int64)(a0)) + 8) > (unsigned int)(v1010)) {
        v1013 = (__int64)((__int64)DAT_142c496c8);
        v1014 = (__int64)((__int64)DAT_142c49db8);
        do {
            v1015 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(a0)))))));
            v1016 = (unsigned int)((int)2);
            v1017 = (unsigned int)(*(unsigned short*)((char*)(v1015) + (unsigned __int64)(v1010)*2));
            v1022 = (__int64)FUN_140569070((int)((int)(v1016)), (int)((int)(v1017)));
            v1031 = (__int64)(v1022);
            v_lh3 = (__int64)(v1022);
            if (v1022 != (__int64)0) {
                v1032 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(a1)))))));
                v1033 = (__int64)((__int64)&lframe);
                v1034 = (unsigned int)((int)8);
                v1035 = (unsigned int)(((int*)(v1032))[4]);
                v1036 = (__int64)(v1032 + (__int64)24);
                lframe[0] = (__int64)(v1014);
                lframe[1] = (__int64)(v1032);
                v1041 = (int)FUN_141b10d80((__int64)(v1036), (__int64)(v1033), (int)((int)(v1035)), (int)((int)(v1034)));
                lframe[0] = (__int64)(v1013);
                if (v1041 != (unsigned int)(-1)) {
                    v1050 = (unsigned int)(v1041);
                    v1051 = (__int64)(((__int64*)(v1032))[1]);
                    t10 = (__int64)(v1050 << (int)3);
                    v1052 = (__int64)(v1051 + t10);
                    if (v1052 != (__int64)0) {
                        *(__int64*)((char*)(v1052)) = (__int64)(v1031);
                    }
                }
                v1053 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(a1))))) + 8));
                v1054 = (__int64)(*(__int64*)((char*)(v1053)));
                if (v1054 != (__int64)0) {
                    v1055 = (__int64)(v1031);
                    v1060 = (int)FUN_140046ed0((__int64)(v1054), (__int64)(v1055));
                    if (v1060 != (unsigned int)0) {
                        v1069 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(a1))))) + 16));
                        v1070 = (__int64)(*(__int64*)((char*)(((__int64)((__int64)((__int64)(a1))))) + 8));
                        v1071 = (__int64)((__int64)&v_lh2);
                        v1072 = (unsigned int)((unsigned int)0);
                        v1073 = (__int64)(v1031);
                        v1074 = (__int64)(v1069 + (__int64)8);
                        FUN_141b10830((__int64)(v1071), (__int64)(v1073), (int)((int)(v1072)));
                        v1088 = (unsigned int)(v_lh2);
                        v1089 = (__int64)(((__int64*)(v1074))[4]);
                        v1090 = (__int64)((__int64)&v_lh0);
                        v1091 = (__int64)((__int64)&v_lh3);
                        v1092 = (unsigned int)(v1088);
                        v1093 = (__int64)(v1074);
                        v1098 = (__int64)FUN_140041ac0((__int64)(v1093), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1070), (__int64)(v1090));
                        if ((unsigned char)(v1098) == (unsigned char)0) {
                            do {
                                v1107 = (__int64)(v1074);
                                FUN_140043dc0((__int64)(v1107));
                                v1121 = (__int64)(((__int64*)(v1074))[4]);
                                v1122 = (__int64)((__int64)&v_lh0);
                                v1123 = (__int64)((__int64)&v_lh3);
                                v1124 = (unsigned int)(v1088);
                                v1125 = (__int64)(v1074);
                                v1130 = (unsigned char)FUN_140041ac0((__int64)(v1125), (__int64)(v1121), (int)((int)(v1124)), (__int64)(v1123), (__int64)(v1070), (__int64)(v1122));
                            } while (v1130 == (unsigned char)0);
                        }
                    }
                }
            }
            v1010++;
        } while ((unsigned int)(v1010) < (unsigned int)*(int*)((char*)(((__int64)((__int64)((__int64)(a0))))) + 8));
    }
    return;
}
}   // namespace f4m_1400404c0

// @f4 0x140040650
namespace f4m_140040650 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1400409a0(void* owner, void* value);

void FUN_140040650(void* owner, void* value)
{
    void* saved = value;
    FUN_1400409a0(owner, &saved);
}
}   // namespace f4m_140040650

// @f4 0x140040670
namespace f4m_140040670 {
// Stores a 64-bit value through the object's setter path.
// src: reasoned name (thin forwarder)

struct Holder;

void FUN_140041080(Holder* holder, uint64_t* value);

void FUN_140040670(Holder* holder, uint64_t value)
{
    uint64_t stored = value;
    FUN_140041080(holder, &stored);
}
}   // namespace f4m_140040670

// @f4 0x140040690
namespace f4m_140040690 {
void FUN_1400409a0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_140040d50(void* owner, void* value);

void FUN_140040690(void* owner, void* value)
{
    void* saved = value;
    FUN_140040d50(owner, &saved);
}
}   // namespace f4m_140040690

// @f4 0x1400406b0
namespace f4m_1400406b0 {
void FUN_1400409a0(void*, void*);
void FUN_140040d50(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_1400407d0(void* owner, void* value);

void FUN_1400406b0(void* owner, void* value)
{
    void* saved = value;
    FUN_1400407d0(owner, &saved);
}
}   // namespace f4m_1400406b0

// @f4 0x1400406d0
namespace f4m_1400406d0 {
void FUN_1400409a0(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_1400407d0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_1400412b0(void* owner, void* value);

void FUN_1400406d0(void* owner, void* value)
{
    void* saved = value;
    FUN_1400412b0(owner, &saved);
}
}   // namespace f4m_1400406d0

// @f4 0x1400406f0
namespace f4m_1400406f0 {
void FUN_1400409a0(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_1400407d0(void*, void*);
void FUN_1400412b0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_140040c30(void* owner, void* value);

void FUN_1400406f0(void* owner, void* value)
{
    void* saved = value;
    FUN_140040c30(owner, &saved);
}
}   // namespace f4m_1400406f0

// @f4 0x140040710
namespace f4m_140040710 {
void FUN_1400407d0(void*, void*);
void FUN_1400409a0(void*, void*);
void FUN_140040c30(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_1400412b0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_140041150(void* owner, void* value);

void FUN_140040710(void* owner, void* value)
{
    void* saved = value;
    FUN_140041150(owner, &saved);
}
}   // namespace f4m_140040710

// @f4 0x140040730
namespace f4m_140040730 {
void FUN_1400407d0(void*, void*);
void FUN_1400409a0(void*, void*);
void FUN_140040c30(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_140041150(void*, void*);
void FUN_1400412b0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_1400413d0(void* owner, void* value);

void FUN_140040730(void* owner, void* value)
{
    void* saved = value;
    FUN_1400413d0(owner, &saved);
}
}   // namespace f4m_140040730

// @f4 0x140040750
namespace f4m_140040750 {
void FUN_1400407d0(void*, void*);
void FUN_1400409a0(void*, void*);
void FUN_140040c30(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_140041150(void*, void*);
void FUN_1400412b0(void*, void*);
void FUN_1400413d0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_140040b60(void* owner, void* value);

void FUN_140040750(void* owner, void* value)
{
    void* saved = value;
    FUN_140040b60(owner, &saved);
}
}   // namespace f4m_140040750

// @f4 0x140040770
namespace f4m_140040770 {
// FUN_140040770: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140040770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void FUN_140040f00(void* object, void** valuePtr);

void FUN_140040770(void* object, void* value)
{
    void* local = value;
    FUN_140040f00(object, &local);
}
}   // namespace f4m_140040770

// @f4 0x140040790
namespace f4m_140040790 {
void FUN_1400407d0(void*, void*);
void FUN_1400409a0(void*, void*);
void FUN_140040b60(void*, void*);
void FUN_140040c30(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_140041150(void*, void*);
void FUN_1400412b0(void*, void*);
void FUN_1400413d0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_1400408a0(void* owner, void* value);

void FUN_140040790(void* owner, void* value)
{
    void* saved = value;
    FUN_1400408a0(owner, &saved);
}
}   // namespace f4m_140040790

// @f4 0x1400407b0
namespace f4m_1400407b0 {
void FUN_1400407d0(void*, void*);
void FUN_1400408a0(void*, void*);
void FUN_1400409a0(void*, void*);
void FUN_140040b60(void*, void*);
void FUN_140040c30(void*, void*);
void FUN_140040d50(void*, void*);
void FUN_140041150(void*, void*);
void FUN_1400412b0(void*, void*);
void FUN_1400413d0(void*, void*);

// Second argument points at an 8-byte value the callee reads.
void FUN_140040e30(void* owner, void* value);

void FUN_1400407b0(void* owner, void* value)
{
    void* saved = value;
    FUN_140040e30(owner, &saved);
}
}   // namespace f4m_1400407b0

// @f4 0x1400407d0
namespace f4m_1400407d0 {
void* FUN_140152c90(uint32_t formId);

// Packed record list held by the owner: a payload pointer and a byte length, with
// a trailer past the payload that carries the record count in its low bits.
struct RecordTable_1400407d0 {
    uint8_t* payload;   // 0x00
    uint32_t length;    // 0x08
    uint32_t unk0c;     // 0x0c
};

// One 8-byte record of the list.
struct TableEntry_1400407d0 {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct Accum_1400407d0 {
    int* total;         // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    uint8_t* unk18;     // 0x18
};

struct FormRecord_1400407d0 {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner_1400407d0 {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable_1400407d0* table;   // 0x18
};

int FUN_1402f2df0(FormRecord_1400407d0* record, void* a, void* b, uint32_t c);

void FUN_1400407d0(void* object, void* contextPtr)
{
    TableOwner_1400407d0* owner = (TableOwner_1400407d0*)object;
    Accum_1400407d0** context = (Accum_1400407d0**)contextPtr;
    RecordTable_1400407d0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1400407d0* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1400407d0*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1400407d0* entry = &entries[index];
        FormRecord_1400407d0* record = (FormRecord_1400407d0*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum_1400407d0* acc = *context;
            *acc->total += FUN_1402f2df0(record, acc->unk08, acc->unk10, *acc->unk18);
        }
    }
}
}   // namespace f4m_1400407d0

// @f4 0x1400408a0
namespace f4m_1400408a0 {
struct TableEntry_1400408a0 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct RecordTable_1400408a0 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct ExtObject_1400408a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual uint8_t* unk38();
};

struct FormRecord_1400408a0 {
    void* unk00;                       
    void* unk08;                       
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint16_t unk18;                    
    uint8_t formType;                  
    uint8_t unk1b;                     
    uint32_t unk1c;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
    ExtObject_1400408a0 ext;           
};

struct TableOwner_1400408a0 {
    void* unk00;                       
    void* unk08;                       
    void* unk10;                       
    RecordTable_1400408a0* table;      
};

struct Context_1400408a0 {
    void* unk00;       
    uint8_t* unk08;    
    uint8_t* unk10;    
};

void* FUN_140152c90(uint32_t formId);
void FUN_1402f2f80(FormRecord_1400408a0* record, void* arg, uint8_t first, uint8_t second);

void FUN_1400408a0(TableOwner_1400408a0* object, Context_1400408a0** contextPtr)
{
    RecordTable_1400408a0* table = object->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1400408a0* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1400408a0*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1400408a0* entry = &entries[index];
        FormRecord_1400408a0* record = (FormRecord_1400408a0*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Context_1400408a0* acc = *contextPtr;
            uint8_t* result = record->ext.unk38();
            if (result != 0 && *result != 0)
                FUN_1402f2f80(record, acc->unk00, *acc->unk08, *acc->unk10);
        }
    }
}
}   // namespace f4m_1400408a0

// @f4 0x1400409a0
namespace f4m_1400409a0 {
void* FUN_140152c90(uint32_t formId);
void* FUN_140154b60(void* record, uint32_t type);
void FUN_1400404c0(void* dest, void* src);

struct RecordTable_1400409a0 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1400409a0 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct FormRecord_1400409a0 {
    void* unk00;        
    void* unk08;        
    uint32_t unk10;     
    uint32_t unk14;     
    uint16_t unk18;     
    uint8_t formType;   
};

struct TableOwner_1400409a0 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1400409a0* table;   
};

struct Accum_1400409a0 {
    void** slot;        
    void* unk08;        
};

void FUN_1400409a0(void* object, void* contextPtr)
{
    TableOwner_1400409a0* owner = (TableOwner_1400409a0*)object;
    Accum_1400409a0** context = (Accum_1400409a0**)contextPtr;
    RecordTable_1400409a0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1400409a0* entries = 0;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1400409a0*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1400409a0* entry = &entries[index];
        FormRecord_1400409a0* record = (FormRecord_1400409a0*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum_1400409a0* acc = *context;
            void* found = FUN_140154b60(record, 0x41505041);
            if (found != 0)
            {
                *acc->slot = found;
                FUN_1400404c0((uint8_t*)found + 8, acc->unk08);
                *acc->slot = 0;
            }
        }
    }
}
}   // namespace f4m_1400409a0

// @f4 0x140040aa0
namespace f4m_140040aa0 {
// addr: 0x140040aa0
// src: public symbol name, PC_PDB_2019 0x140040aa0

class BSDataBufferHeapAllocator_140040aa0;
class TESForm_140040aa0;
TESForm_140040aa0* FUN_140152c90(unsigned int aiSearchID);

class TESForm_140040aa0
{
public:

    char unk00[0x10];
    unsigned int formFlags;                 // 0x10
    char unk14[0x06];
    unsigned char formType;                 // 0x1a
};

struct ModIndexEntry_140040aa0
{
    unsigned int formID;                    // 0x00
    unsigned int unk04;                     // 0x04
};

template <int N, class Allocator>
class BSTDataBuffer_140040aa0
{
public:
    unsigned int GetEntries(unsigned int auiType, ModIndexEntry_140040aa0** appEntries) const
    {
        if (data)
        {
            char* pEnd = reinterpret_cast<char*>(data) + capacity;
            if (pEnd)
            {
                unsigned int offset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    unsigned char type = pEnd[3];
                    if (type == auiType)
                    {
                        *appEntries = reinterpret_cast<ModIndexEntry_140040aa0*>(reinterpret_cast<char*>(data) + offset);
                        return (*reinterpret_cast<unsigned int*>(pEnd) >> 3) & 0x1fffff;
                    }
                    if (type == 0xff)
                        break;
                    offset += *reinterpret_cast<unsigned int*>(pEnd) & 0xffffff;
                    pEnd += 4;
                }
            }
        }
        return 0;
    }

    void* data;                             // 0x00
    unsigned int capacity;                  // 0x08
    unsigned int unk0c;                     // 0x0c
};

class BSExtraData_140040aa0
{
public:
    char unk00[0x18];
};

struct ModIndexFunctor_140040aa0
{
    const bool* pFilter;                    // 0x00
    unsigned int* pCounter;                 // 0x08

    void operator()(TESForm_140040aa0* apForm, const ModIndexEntry_140040aa0& arEntry) const
    {
        if (*pFilter && ((unsigned char)(apForm->formFlags >> 7) & 1) != 0)
            return;
        ++*pCounter;
    }
};

class BGSObjectInstanceExtra_140040aa0 : public BSExtraData_140040aa0
{
public:
    const BSTDataBuffer_140040aa0<1, BSDataBufferHeapAllocator_140040aa0>* pValues;  // 0x18
    unsigned short usItemIndex;                                  // 0x20

    void FUN_140040aa0(ModIndexFunctor_140040aa0 const& arFunctor) const;
};

void BGSObjectInstanceExtra_140040aa0::FUN_140040aa0(ModIndexFunctor_140040aa0 const& arFunctor) const
{
    if (!pValues)
        return;

    ModIndexEntry_140040aa0* pEntries = 0;
    unsigned int uimodcount = pValues->GetEntries(0, &pEntries);

    for (unsigned int i = 0; i < uimodcount; ++i)
    {
        TESForm_140040aa0* pForm = FUN_140152c90(pEntries[i].formID);
        if (pForm && pForm->formType == 0x90)
            arFunctor(pForm, pEntries[i]);
    }
}
}   // namespace f4m_140040aa0

// @f4 0x140040b60
namespace f4m_140040b60 {
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t unk00[0x1a];
    uint8_t formType;       // 0x1a
};

struct ModFlagData {
    bool bEnabled;
};

class ModDataComponent {
public:
    virtual ~ModDataComponent();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const ModFlagData* GetFlagData() const;
};

class BGSModAttachmentMod : public TESForm {
public:
    uint8_t unk1B[0x2d];
    ModDataComponent Data;  // 0x48
};

struct ModIndexRecord {
    uint32_t uiFormID;      // 0x00
    uint8_t ucAttachIndex;  // 0x04
    uint8_t ucRank;         // 0x05
    uint16_t usFlags;       // 0x06
};

// A section header: 24-bit size, 8-bit type.
struct SectionHeader {
    uint32_t uiValue;

    uint8_t GetType() const { return reinterpret_cast<const uint8_t*>(this)[3]; }
    uint32_t GetSize() const { return uiValue & 0xffffff; }
    uint32_t GetRecordCount() const { return (uiValue >> 3) & 0x1fffff; }
};

struct ModIndexRange {
    ModIndexRange(ModIndexRecord* apRecords, uint32_t auiCount) : pRecords(apRecords), uiCount(auiCount) {}

    ModIndexRecord* pRecords;
    uint32_t uiCount;
};

static const uint32_t kSectionCount = 1;

struct BSTDataBuffer {
    uint8_t* pData;             // 0x00
    uint32_t uiHeaderOffset;    // 0x08

    ModIndexRange GetModIndexData() const
    {
        const uint8_t* base = pData;
        if (base) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + uiHeaderOffset);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < kSectionCount; ++i) {
                    uint8_t type = header->GetType();
                    if (type == 0)
                        return ModIndexRange(reinterpret_cast<ModIndexRecord*>(pData + offset), header->GetRecordCount());
                    if (type == 0xff)
                        break;
                    offset += header->GetSize();
                    ++header;
                }
            }
        }
        return ModIndexRange(0, 0);
    }
};

// Closure of the counting lambda: counts enabled mods.
struct CountEnabledModsFunctor {
    uint32_t** ppCount;

    void operator()(const ModIndexRecord& arRecord) const
    {
        TESForm* form = TESForm::GetFormByNumericID(arRecord.uiFormID);
        if (form && form->formType == 0x90) {
            uint32_t*& count = *ppCount;
            const ModFlagData* data = static_cast<BGSModAttachmentMod*>(form)->Data.GetFlagData();
            if (data && data->bEnabled)
                ++*count;
        }
    }
};

class BGSObjectInstanceExtra {
public:
    void FUN_140040b60(const CountEnabledModsFunctor& arFunctor) const;

    uint8_t unk00[0x18];
    const BSTDataBuffer* pValues;   // 0x18
    uint16_t usItemIndex;           // 0x20
};

void BGSObjectInstanceExtra::FUN_140040b60(const CountEnabledModsFunctor& arFunctor) const
{
    if (pValues) {
        ModIndexRange range = pValues->GetModIndexData();
        ModIndexRecord* record = range.pRecords;
        for (uint32_t i = 0; i < range.uiCount; ++i) {
            arFunctor(*record);
            ++record;
        }
    }
}
}   // namespace f4m_140040b60

// @f4 0x140040c30
namespace f4m_140040c30 {
class TESFileArray;
class BSDataBufferHeapAllocator;

template<int V0, class T1>
class BSTDataBuffer
{
public:
    uint8_t* pBuffer;
    uint32_t uiSize;
};

class BSDataBufferHeapAllocator
{
public:
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer
{
public:
    const TESFileArray* pArray;
};

class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

struct DataBufferHeader
{
    uint32_t uiSize : 24;
    uint32_t cType : 8;
};

struct ModIndexData
{
    uint32_t iModFormID;
    uint8_t cIndex;
    uint8_t cRank;
    uint8_t bDisabled;
    uint8_t pad_0007;
};

struct ModMatchFunctor
{
    bool* pbFound;
    const TESForm* pMod;
    const uint32_t* puiIndex;
    const uint8_t* pcRank;
};

struct ModFilterContext
{
    const bool* pbSkipDeleted;
    const ModMatchFunctor* pMatchFunctor;
};

struct ModIndexFunctor
{
    const ModFilterContext* pContext;
};

// src: PC_PDB_2019 0x140040c30
void FUN_140040c30(const BGSObjectInstanceExtra* self, const ModIndexFunctor& arFunctor)
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues = self->pValues;
    if (!pValues)
        return;

    uint8_t* pBuffer = pValues->pBuffer;
    ModIndexData* pItems;
    uint32_t uiCount;
    bool bFound = false;
    if (pBuffer) {
        DataBufferHeader* pHeader = static_cast<DataBufferHeader*>(static_cast<void*>(pBuffer + pValues->uiSize));
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (pHeader->cType == 0) {
                    pItems = static_cast<ModIndexData*>(static_cast<void*>(pBuffer + uiOffset));
                    uiCount = pHeader->uiSize >> 3;
                    bFound = true;
                    break;
                }
                if (pHeader->cType == 0xff)
                    break;
                uiOffset += pHeader->uiSize;
                pHeader++;
            }
        }
    }
    if (!bFound) {
        pItems = 0;
        uiCount = 0;
    }

    for (uint32_t uiIndex = 0; uiIndex < uiCount; uiIndex++) {
        ModIndexData* pItem = &pItems[uiIndex];
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        TESForm* pForm = TESForm::GetFormByNumericID(pItem->iModFormID);
        if (pForm && pForm->cFormType == 0x90) {
            const ModFilterContext* pContext = arFunctor.pContext;
            if (!pItem->bDisabled && (!*pContext->pbSkipDeleted || !(static_cast<bool>((pForm->iFormFlags >> 7) & 1)))) {
                const ModMatchFunctor* pMatch = pContext->pMatchFunctor;
                *pMatch->pbFound = (pMatch->pMod == pForm && *pMatch->puiIndex == static_cast<uint32_t>(pItem->cIndex) && *pMatch->pcRank == pItem->cRank);
                eResult = (*pMatch->pbFound) ? BSContainer::kAbort : BSContainer::kContinue;
            }
        }
        if (eResult == BSContainer::kAbort)
            break;
    }
}
}   // namespace f4m_140040c30

// @f4 0x140040d50
namespace f4m_140040d50 {
// src: reasoned
struct ChunkHeader {
    uint32_t byteSize : 24;
    uint32_t id : 8;
};

// src: reasoned
struct ChunkStorage {
    uint8_t* buffer;
    uint32_t headerOffset;
};

// src: reasoned
struct FormRefEntry {
    uint32_t formID;
    uint32_t data;
};

// src: reasoned
struct ChunkOwner {
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    ChunkStorage* storage;
};

// src: reasoned
struct SearchForm {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// src: reasoned
struct MatchContext {
    bool* matched;
    SearchForm* targetForm;
};

// src: reasoned
extern "C" SearchForm* FUN_140152c90(uint32_t formID);

// src: reasoned
static void FindChunk(ChunkStorage* storage,
                      uint32_t chunkId,
                      FormRefEntry** outEntries,
                      uint32_t* outCount) {
    uint8_t* base = storage->buffer;
    if (base) {
        ChunkHeader* header = reinterpret_cast<ChunkHeader*>(base + storage->headerOffset);
        if (header) {
            uint32_t byteOffset = 0;
            for (uint32_t i = 0; i < 1; ++i) {
                uint8_t id = header->id;
                if (id == chunkId) {
                    *outEntries = reinterpret_cast<FormRefEntry*>(base + byteOffset);
                    *outCount = header->byteSize / sizeof(FormRefEntry);
                    return;
                }
                if (id == 0xFF) {
                    break;
                }
                byteOffset += header->byteSize;
                ++header;
            }
        }
    }
    *outEntries = 0;
    *outCount = 0;
}

// src: reasoned
void FUN_140040d50(ChunkOwner* owner, MatchContext** contextPtr) {
    ChunkStorage* storage = owner->storage;
    if (!storage) {
        return;
    }

    FormRefEntry* entries;
    uint32_t count;
    FindChunk(storage, 0, &entries, &count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t keep = 1;
        SearchForm* form = FUN_140152c90(entries[i].formID);
        if (form && form->formType == 0x90) {
            MatchContext* ctx = *contextPtr;
            *ctx->matched = (form->formID == ctx->targetForm->formID);
            keep = (*ctx->matched == false);
        }
        if (!keep) {
            break;
        }
    }
}
}   // namespace f4m_140040d50

// @f4 0x140040e30
namespace f4m_140040e30 {
void* FUN_140152c90(uint32_t formId);

// Packed record list held by the owner: a payload pointer and a byte length, with
// a trailer past the payload that carries the record count in its low bits.
struct RecordTable_140040e30 {
    uint8_t* payload;   // 0x00
    uint32_t length;    // 0x08
    uint32_t unk0c;     // 0x0c
};

// One 8-byte record of the list.
struct TableEntry_140040e30 {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct FormRecord_140040e30 {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner_140040e30 {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable_140040e30* table;   // 0x18
};

int FUN_14003de60(void* context, FormRecord_140040e30* record, TableEntry_140040e30* entry);

void FUN_140040e30(void* object, void* contextPtr)
{
    TableOwner_140040e30* owner = (TableOwner_140040e30*)object;
    void** context = (void**)contextPtr;
    RecordTable_140040e30* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140040e30* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140040e30*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140040e30* entry = &entries[index];
        FormRecord_140040e30* record = (FormRecord_140040e30*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            if (FUN_14003de60(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140040e30

// @f4 0x140040f00
namespace f4m_140040f00 {
void* FUN_140152c90(uint32_t formId);

// Packed record list held by the owner: a payload pointer and a byte length, with
// a trailer past the payload that carries the record count in its low bits.
struct RecordTable_140040f00 {
    uint8_t* payload;   // 0x00
    uint32_t length;    // 0x08
    uint32_t unk0c;     // 0x0c
};

// One 8-byte record of the list.
struct TableEntry_140040f00 {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct FormRecord_140040f00 {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner_140040f00 {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable_140040f00* table;   // 0x18
};

int FUN_14003df90(void* context, FormRecord_140040f00* record, TableEntry_140040f00* entry);

void FUN_140040f00(void* object, void* contextPtr)
{
    TableOwner_140040f00* owner = (TableOwner_140040f00*)object;
    void** context = (void**)contextPtr;
    RecordTable_140040f00* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140040f00* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140040f00*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140040f00* entry = &entries[index];
        FormRecord_140040f00* record = (FormRecord_140040f00*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            if (FUN_14003df90(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140040f00

// @f4 0x140040fd0
namespace f4m_140040fd0 {
struct Blob {
    uint8_t* data;
    uint32_t offset;
};

struct Owner {
    uint8_t pad0[0x18];
    Blob* blob;
};

extern "C" int FUN_14003e510(void* a, void* b);

void FUN_140040fd0(Owner* self, void* context)
{
    Blob* b = self->blob;
    if (b) {
        uint8_t* base = b->data;
        uint32_t count;
        uint8_t* items;
        if (base) {
            uint8_t* p = base + b->offset;
            if (p) {
                uint32_t acc = 0;
                uint32_t n = 0;
                do {
                    uint8_t t = p[3];
                    if (t == 0) {
                        items = base + acc;
                        count = (*(uint32_t*)p >> 3) & 0x1fffff;
                        goto run;
                    }
                    if (t == 0xff)
                        break;
                    acc += *(uint32_t*)p & 0xffffff;
                    n++;
                    p += 4;
                } while (n < 1);
            }
        }
        items = 0;
        count = 0;
    run:
        for (uint32_t i = 0; i < count; i++) {
            if (!FUN_14003e510(context, items + (uint64_t)i * 8))
                break;
        }
    }
}
}   // namespace f4m_140040fd0
