// Functions of shared/tesforms/objects/TESObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "TESObjectREFR.h"

// @f4 0x140324310  shared/tesforms/objects/TESObject.cpp:780
namespace ns_TESBoundObject_ctor {
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    TESFileArray* SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    TESForm();
};
class TESObject : public TESForm {};
class NiNPShortPoint3 {
public:short x,y,z;
    NiNPShortPoint3& operator=(const NiNPShortPoint3& other) { x=other.x;y=other.y;z=other.z;return *this; }
};
extern NiNPShortPoint3 NiNPShortPoint3_GetZERO_ZERO;
extern unsigned int NiNPShortPoint3_GetZERO_local_static_guard;
inline const NiNPShortPoint3& ZeroBoundPoint() {
    if(!(NiNPShortPoint3_GetZERO_local_static_guard&1)) {
        NiNPShortPoint3_GetZERO_local_static_guard|=1;
        NiNPShortPoint3_GetZERO_ZERO.x=0;NiNPShortPoint3_GetZERO_ZERO.y=0;NiNPShortPoint3_GetZERO_ZERO.z=0;
    }
    return NiNPShortPoint3_GetZERO_ZERO;
}
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor : public BSTArrayHeapAllocator {
public:ArrayAllocatorConstructor() { BSTArrayHeapAllocator_ctor(this); }
};
class ArrayBaseConstructor : public BSTArrayBase {
public:ArrayBaseConstructor() { BSTArrayBase_ctor(this); }
};
template<class T> class BSTArray : public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent {
public:
    BSTArray<Item*> ItemA;
    Items() {}
    virtual ~Items();
};
}}
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent {
public:BGSTransform* pTransform; BGSPreviewTransform();
};
class BGSSoundTagComponent : public BaseFormComponent {
public:BGSSoundTagComponent();
};
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA { NiNPShortPoint3 BoundMin,BoundMax; } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
    TESBoundObject();
    virtual ~TESBoundObject();
};

// src: PC_PDB_2019 0x140324310
TESBoundObject::TESBoundObject() {
    BoundData.BoundMin=ZeroBoundPoint();
    BoundData.BoundMax=ZeroBoundPoint();
}


}   // namespace ns_TESBoundObject_ctor

// @f4 0x1403252b0  shared/tesforms/objects/TESObject.cpp:1166
namespace ns_TESBoundObject_Clone3DMarker {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    void* pData;
};


template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;

template<class Traits> class BSTScatterTableBase
{
public:
    BSTScatterTableBase(void* apSentinel) : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(apSentinel), pTable(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad18;
    void* pTable;
};

struct BSTScatterTablePad
{
    uint64_t uiPad;
};

template<class Traits> class BSTHashMap : public BSTScatterTablePad, public BSTScatterTableBase<Traits>
{
public:
    BSTHashMap(void* apSentinel) : BSTScatterTableBase<Traits>(apSentinel) {}
};

class NiObject;

typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject*, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;

extern uint32_t NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess
{
public:
    NiCloningProcess(float afScale)
        : m_kCloneMap(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(&BSTScatterTableKernel_deadbeef_NiObject_bool_256),
          m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) { m_kScale.z = afScale; m_kScale.y = afScale; m_kScale.x = afScale; }
    BSTHashMap<CloneMapTraits> m_kCloneMap;
    BSTHashMap<ProcessMapTraits> m_kProcessMap;
    uint32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
    virtual void IsSwitchNode();
    virtual NiNode* IsNode();
    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiObjectNET : public NiObject
{
public:
    void NiObjectNET_SetName(const BSFixedString& arName);
    void NiObjectNET_SetName_2(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName_2(arName); }
    uint8_t unk10[0xf8];
};

inline bool Bit(uint64_t f, int n) { return (f >> n) & 1; }

class NiAVObject : public NiObjectNET
{
public:
    NiNode* AsNode() { return Bit(m_uFlags, 14) ? IsNode() : 0; }
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
    virtual void UnkN038();
    virtual void UnkN040();
    virtual void UnkN048();
    virtual void UnkN050();
    virtual void UnkN058();
    virtual void UnkN060();
    virtual void UnkN068();
    virtual void UnkN070();
    virtual void UnkN078();
    virtual void UnkN080();
    virtual void UnkN088();
    virtual void UnkN090();
    virtual void UnkN098();
    virtual void UnkN0a0();
    virtual void UnkN0a8();
    virtual void UnkN0b0();
    virtual void UnkN0b8();
    virtual void UnkN0c0();
    virtual void UnkN0c8();
    virtual void UnkN0d0();
    virtual void UnkN0d8();
    virtual void UnkN0e0();
    virtual void UnkN0e8();
    virtual void UnkN0f0();
    virtual void UnkN0f8();
    virtual void UnkN100();
    virtual void UnkN108();
    virtual void UnkN110();
    virtual void UnkN118();
    virtual void UnkN120();
    virtual void UnkN128();
    virtual void UnkN130();
    virtual void UnkN138();
    virtual void UnkN140();
    virtual void UnkN148();
    virtual void UnkN150();
    virtual void UnkN158();
    virtual void UnkN160();
    virtual void UnkN168();
    virtual void UnkN170();
    virtual void UnkN178();
    virtual void UnkN180();
    virtual void UnkN188();
    virtual void UnkN190();
    virtual void UnkN198();
    virtual void UnkN1a0();
    virtual void UnkN1a8();
    virtual void UnkN1b0();
    virtual void UnkN1b8();
    virtual void UnkN1c0();
    virtual void UnkN1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
};

enum ENUM_LOD_MULT { LOD_MULT_0 };

class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    void SetLODMultType(ENUM_LOD_MULT aeType);
    uint8_t unk110[0xb0];
};


class NiNode;

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ArgsType() : pUnk00(0) { bFlag0 = 1; bFlag1 = 0; bFlag2 = 1; bFlag3 = 1; bFlag4 = 0; bFlag5 = 1; }
            void* pUnk00;
            uint8_t bFlag0 : 1;
            uint8_t bFlag1 : 1;
            uint8_t bFlag2 : 1;
            uint8_t bFlag3 : 1;
            uint8_t bFlag4 : 1;
            uint8_t bFlag5 : 1;
            uint8_t bFlag6 : 1;
            uint8_t bFlag7 : 1;
        };
    }
}

namespace BSResource
{
    enum ErrorCode { kNone };
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

extern const char str_Meshes[8];


class TESBoundObject
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();
    void Clone3DMarker(TESObjectREFR*, NiPointer<NiAVObject>& arps3d, const BSFixedString& arMarkerName, const char* apMarkerFileName, float afScale);
};

// src: PC_PDB_2019 0x1403252b0 (Shared/TESForms/Objects/TESObject.cpp)
void TESBoundObject::Clone3DMarker(TESObjectREFR*, NiPointer<NiAVObject>& arps3d, const BSFixedString& arMarkerName, const char* apMarkerFileName, float afScale)
{
    MemoryContextScope scope(0x64);
    arps3d = 0;
    NiPointer<NiNode> spmodel = 0;
    char pmessage[0x104];
    strcpy_s(pmessage, 0x104, str_Meshes);
    strcat_s(pmessage, 0x104, apMarkerFileName);
    BSModelDB::Demand(pmessage, spmodel, BSModelDB::DBTraits::ArgsType());
    if (spmodel)
    {
        NiCloningProcess cloneData(afScale);
        NiObject* pclone = spmodel->Clone(cloneData);
        if (arMarkerName.QString())
            static_cast<NiObjectNET*>(pclone)->NiObjectNET_SetName(arMarkerName);
        arps3d = pclone->IsNode();
        if (!arps3d)
        {
            BSFadeNode* pnode = new BSFadeNode;
            arps3d = pnode;
            pnode->AttachChild(static_cast<NiAVObject*>(pclone), true);
        }
        arps3d->SetName(BSFixedString(GetFormEditorID()));
    }
}
}   // namespace ns_TESBoundObject_Clone3DMarker
