// TESObjectREFR::Revert(BGSLoadFormBuffer*): puts a reference back to its unchanged state before a save is loaded.
// Names and layouts: PC_PDB_2019 (callee names, parameter name; BGSLoadFormBuffer and its bases, BGSChangeFlags,
// LOADED_REF_DATA, TESFurniture and its bases). TESObjectREFR virtual slots 136, 140, 158 and 177 carry the names of
// their entries. The TESForm virtual list and fields follow TESForm.h, the TESObjectREFR base list and fields
// TESObjectREFR.h (private copies, because the member functions used here are not in the shared classes yet).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "OBJ_REFR.h"
#include "TESFileContainer.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "shared/BGSTypedKeywordValue.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSForcedLocRefType.h"

namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BSModelDB {
    // src: PC_PDB_2019 BSModelDB::HandleListHead (size 0x8)
    class HandleListHead
    {
    public:
        class HandleList;
        HandleList* pHead;   // 0x0
    };
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BGSInventoryList;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
struct FORM;
struct FORM_GROUP;
class HandleManager;
class NiAVObject;
class RagDollData;
class ScrapHeap;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class TESWaterForm;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

enum OBJECT_ACTION   // src: PC_PDB_2019 (decorated names of ExtraDataList::ToggleAction / GetAction)
{
    OBJECT_ACTION_8 = 8   // src: reasoned (the open/close action; its enumerator name is not known)
};

// shared/formcomponents/tesform.h:263 (flag-only copy of TESForm.h plus the non-virtual members called here)
class TESForm : public BaseFormComponent
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~TESForm();   // slot 0 (+0x0)
    virtual void InitializeDataComponent();   // slot 2 (+0x10)
    virtual void ClearDataComponent();   // slot 3 (+0x18)
    virtual void CopyComponent(BaseFormComponent * apCopyFC);   // slot 6 (+0x30)
    virtual void InitializeData();   // slot 7 (+0x38), named from 44 derived overrides
    virtual void ClearData();   // slot 8 (+0x40)
    virtual bool Load(TESFile * __formal);   // slot 9 (+0x48)
    virtual bool LoadPartial(TESFile * __formal);   // slot 10 (+0x50)
    virtual bool LoadEdit(TESFile * apFile);   // slot 11 (+0x58)
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);   // slot 12 (+0x60)
    virtual bool AddChange(int aiChangeFlags);   // slot 13 (+0x68)
    virtual void RemoveChange(int aiChangeFlags);   // slot 14 (+0x70)
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // unresolved: slot 16 (+0x80) holds the same folded code as slot 15 in every derived class, so no override names it
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);   // slot 17 (+0x88)
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);   // slot 18 (+0x90)
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);   // slot 19 (+0x98), named from 4 derived overrides (the rest fold it with Revert)
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);   // slot 20 (+0xa0)
    virtual void Revert(BGSLoadFormBuffer * __formal);   // slot 21 (+0xa8), named from 70 derived overrides
    virtual void InitItemImpl();   // slot 22 (+0xb0)
    virtual TESFile * GetRevertFile() const;   // slot 23 (+0xb8)
    virtual TESFile * GetDescriptionOwnerFile() const;   // slot 24 (+0xc0)
    virtual ENUM_FORM_ID GetSavedFormType() const;   // slot 25 (+0xc8)
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;   // slot 26 (+0xd0)
    virtual bool GetKnown() const;   // slot 27 (+0xd8)
    virtual bool GetRandomAnim() const;   // slot 28 (+0xe0)
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;   // slot 29 (+0xe8)
    virtual bool IsHeadingMarker() const;   // slot 30 (+0xf0)
    virtual bool IsHeadtrackMarker() const;   // slot 31 (+0xf8)
    virtual bool GetDangerous() const;   // slot 32 (+0x100)
    virtual bool QHasCurrents() const;   // slot 33 (+0x108)
    virtual bool GetObstacle() const;   // slot 34 (+0x110)
    virtual bool QIsLODLandObject() const;   // slot 35 (+0x118)
    virtual bool GetOnLocalMap() const;   // slot 36 (+0x120)
    virtual bool GetMustUpdate() const;   // slot 37 (+0x128)
    virtual void SetOnLocalMap(bool abVal);   // slot 38 (+0x130)
    virtual bool GetIgnoredBySandbox() const;   // slot 39 (+0x138)
    virtual void SetDelete(bool abDeleted);   // slot 40 (+0x140)
    virtual void SetAltered(bool abAltered);   // slot 41 (+0x148)
    virtual void SaveObjectBound();   // slot 42 (+0x150)
    virtual void LoadObjectBound(TESFile * __formal);   // slot 43 (+0x158)
    virtual void SavePreviewTransform(CHUNK_ID __formal);   // slot 44 (+0x160)
    virtual void LoadPreviewTransform(TESFile * __formal);   // slot 45 (+0x168)
    virtual bool IsBoundObject() const;   // slot 46 (+0x170)
    virtual bool IsObject() const;   // slot 47 (+0x178)
    virtual bool IsMagicItem() const;   // slot 48 (+0x180)
    virtual bool IsWater() const;   // slot 49 (+0x188)
    virtual TESObjectREFR const * IsReference() const;   // slot 50 (+0x190)
    virtual TESObjectREFR * IsReference();   // slot 51 (+0x198)
    virtual unsigned int GetRefCount() const;   // slot 52 (+0x1a0)
    virtual char const * GetTextForParsedSubTag(BSFixedString const & aSubTag) const;   // slot 53 (+0x1a8)
    virtual void Copy(TESForm * apCopy);   // slot 54 (+0x1b0)
    virtual bool BelongsInGroup(FORM *, bool, bool);   // slot 55 (+0x1b8)
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);   // slot 56 (+0x1c0)
    virtual unsigned int GetFormEditorIDLength() const;   // slot 57 (+0x1c8)
    virtual char const * GetFormEditorID() const;   // slot 58 (+0x1d0)
    virtual bool SetFormEditorID(char const * __formal);   // slot 59 (+0x1d8)
    virtual bool IsParentFormTree();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // unresolved: slot 61 (+0x1e8) holds TESForm::IsParentFormTree (folded code or pure; name and signature are not in the facts)
    virtual bool IsFormTypeChild(unsigned char __formal);   // slot 62 (+0x1f0)
    virtual bool LoopingActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);   // slot 63 (+0x1f8)
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);   // slot 64 (+0x200)
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);   // slot 65 (+0x208)
    virtual char const * GetObjectTypeName() const;   // slot 66 (+0x210)
    virtual bool QAvailableInGame() const;   // slot 67 (+0x218)
    virtual BGSMod::Template::Items * GetObjectTemplate();   // slot 68 (+0x220)
    virtual BGSPreviewTransform * GetPreviewTransform();   // slot 69 (+0x228)
    virtual BGSSoundTagComponent * GetSoundTagComponent();   // slot 70 (+0x230)
    virtual unsigned int GetFilledSlots() const;   // slot 71 (+0x238)
    virtual float GetDesirability(TBO_InstanceData *, TESForm const *) const;   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // unresolved: slot 73 (+0x248) holds TESForm::GetDesirability (folded code or pure; name and signature are not in the facts)
    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a

    bool IsCreated() const;   // src: PC_PDB_2019 (map)
    bool GetFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }   // src: reasoned (form flag bit test)
    bool GetInGameFormFlag(unsigned int auiBit) const { return ((sInGameFormFlags >> auiBit) & 1) != 0; }   // src: reasoned (in-game flag bit test)
    void ForceChange(int aiChangeFlags);   // src: PC_PDB_2019 0x140152980
};

// src: PC_PDB_2019 NiPointer<NiAVObject> (size 0x8)
template<class T> class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 LOADED_REF_DATA (shared/tesforms/world/tesobjectrefr.h:326, size 0x28)
struct LOADED_REF_DATA
{
    BSModelDB::HandleListHead HandleList;   // 0x0
    NiPointer<NiAVObject> m_spData3D;   // 0x8
    TESWaterForm* pCurrentWaterType;   // 0x10
    float fRelevantWaterHeight;   // 0x18
    float fCachedRadius;   // 0x1c
    unsigned short iFlags;   // 0x20
    short iUnderwaterCount;   // 0x22
};

// src: PC_PDB_2019 BGSChangeFlags (game/savegame/bgschangeflags.h:23, size 0x4)
struct BGSChangeFlags
{
    int iFlags;   // 0x0
};


// src: PC_PDB_2019 BGSLoadGameBuffer (game/savegame/buffers/bgsloadgamebuffer.h:36, size 0x28)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();   // the vptr at 0 (declared only)
    BGSSaveLoadScrapBuffer Buffer;   // 0x8
    unsigned int iBufferSize;   // 0x20
    unsigned int iBufferPosition;   // 0x24
};

// src: PC_PDB_2019 BGSLoadFormData (game/savegame/buffers/bgsloadformbuffer.h:33, size 0x28; fields up to usFlags)
class BGSLoadFormData
{
public:
    unsigned int iFormID;   // 0x0
    unsigned int uiDataSize;   // 0x4
    unsigned int uiUncompressedSize;   // 0x8
    TESForm* pForm;   // 0x10
    BGSChangeFlags iChangeFlags;   // 0x18
    BGSChangeFlags iOldChangeFlags;   // 0x1c
    unsigned short usFlags;   // 0x20
};

// src: PC_PDB_2019 BGSLoadFormBuffer (game/savegame/buffers/bgsloadformbuffer.h:107, size 0x50)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
public:
    bool GetChange(unsigned int auiBit) const { return ((static_cast<unsigned int>(iChangeFlags.iFlags) >> auiBit) & 1) != 0; }   // src: reasoned (change bit test)
    bool GetOldChange(unsigned int auiBit) const { return ((static_cast<unsigned int>(iOldChangeFlags.iFlags) >> auiBit) & 1) != 0; }   // src: reasoned (old change bit test)
    bool GetFlag(unsigned int auiBit) const { return ((usFlags >> auiBit) & 1) != 0; }   // src: reasoned (buffer flag bit test)
};

class ExtraDataList   // src: PC_PDB_2019 (map names of its members)
{
public:
    float GetObjectHealth();
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);   // src: reasoned (parameter name)
    void RevertUnsavedExtra(BGSLoadFormBuffer* apLoadGameBuffer);   // src: reasoned (parameter name)
    void ToggleAction(OBJECT_ACTION aeAction);   // src: reasoned (parameter name)
    bool GetAction(OBJECT_ACTION aeAction) const;   // src: reasoned (parameter name)
};

class TESProduceForm   // src: PC_PDB_2019 (map)
{
public:
    static void UpdateProduce3D(TESObjectREFR& arRef, NiAVObject* ap3D, bool abValue);   // src: reasoned (parameter names)
};

class ExtraObjectBreakable   // src: PC_PDB_2019 (map)
{
public:
    static bool ContainsBreakableData(NiAVObject& ar3D);   // src: reasoned (parameter name)
};

namespace Workshop {
    bool IsWorkshopItem(const TESObjectREFR& arRef);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
}
namespace PowerArmor {
    void SyncFurnitureVisualsToInventory(TESObjectREFR& arRef, bool abValue, BGSInventoryItem* apItem, bool abOtherValue);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter names)
}
namespace TESHavokUtilities {
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter names)
}

// bsmain/bspointerhandle.h (flag-only copies of BSUntypedPointerHandle_21_5.h and BSPointerHandle.h; the game passes the
// handle by address, so it has a copy constructor)
template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21,5>
{
public:
    unsigned int iBits;   // 0x0
};
template<class T0, class T1> class BSPointerHandle : public T1
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; }   // src: reasoned (copies the bits)
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;   // src: reasoned (short name)

template<class T0, class T1> class BSPointerHandleManagerInterface   // src: PC_PDB_2019 (map)
{
public:
    static BSPointerHandle<T0, BSUntypedPointerHandle<21,5> > CreateHandle(T0* apObject);   // src: reasoned (parameter name)
};

class TESObjectCELL   // src: PC_PDB_2019 (map)
{
public:
    void RemoveActivatingRef(ObjectRefHandle aRef);   // src: reasoned (parameter name)
};

// shared/animation/ianimationgraphmanagerholder.h:40 (flag-only copy of IAnimationGraphManagerHolder.h, size 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();   // slot 0 (+0x0)
    bool HasAnimationGraphManager() const;   // src: PC_PDB_2019 (map)
    bool RevertAnimationGraphManager(bool abValue);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
};

// shared/formcomponents/ikeywordformbase.h:20 (flag-only copy of IKeywordFormBase.h, size 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)   // src: reasoned (keyword test with instance data)
};

// The furniture class chain below is from the PDB class layouts (shared/tesforms/objects/tesobject.h, tesfurniture.h and the
// form component headers); only the fields up to TESFurniture::iFurnFlags are written out.
class BGSLocationRefType;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSTerminal;
class BGSTransform;
class DestructibleObjectData;
class NavMesh;
namespace BSResource {
    struct ID;
}
namespace BGSTypedFormValuePair {
    union SharedVal;
}
template<class T0, class T1> struct BSTTuple;

// src: PC_PDB_2019 TESObject (shared/tesforms/objects/tesobject.h:81, size 0x20)
class TESObject : public TESForm
{
};

// src: PC_PDB_2019 NiNPShortPoint3 (bsmain/nishortpoint3.h:191, size 0x6)
class NiNPShortPoint3
{
public:
    short x;   // 0x0
    short y;   // 0x2
    short z;   // 0x4
};

namespace BGSMod { namespace Template {
    class Item;
    // src: PC_PDB_2019 BGSMod::Template::Items (shared/formcomponents/bgsmod_template.h:334, size 0x20)
    class Items : public BaseFormComponent
    {
    public:
        BSTArray<Item*, BSTArrayHeapAllocator> ItemA;   // 0x8
    };
}}

// src: PC_PDB_2019 BGSPreviewTransform (shared/formcomponents/bgspreviewtransform.h:26, size 0x10)
class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;   // 0x8
};

// src: PC_PDB_2019 BGSSoundTagComponent (shared/formcomponents/bgssoundtagcomponent.h:25, size 0x8)
class BGSSoundTagComponent : public BaseFormComponent
{
};

// src: PC_PDB_2019 TESBoundObject (shared/tesforms/objects/tesobject.h:196, size 0x68)
class TESBoundObject : public TESObject
{
public:
    // src: PC_PDB_2019 TESBoundObject::BOUND_DATA (shared/tesforms/objects/tesobject.h:327, size 0xc)
    struct BOUND_DATA
    {
        NiNPShortPoint3 BoundMin;   // 0x0
        NiNPShortPoint3 BoundMax;   // 0x6
    };
    BOUND_DATA BoundData;   // 0x20
    BGSMod::Template::Items ObjectTemplate;   // 0x30
    BGSPreviewTransform PreviewTransform;   // 0x50
    BGSSoundTagComponent SoundTagComponent;   // 0x60
};

// src: PC_PDB_2019 TESBoundAnimObject (shared/tesforms/objects/tesobject.h:406, size 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};

// src: PC_PDB_2019 BSFixedStringCS (bssystem/bsfixedstring.h:221, size 0x8)
class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;   // 0x0
};


// src: PC_PDB_2019 TESFullName (shared/formcomponents/tesfullname.h:41, size 0x10)
class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString strFullName;   // 0x8
};

// src: PC_PDB_2019 TESModel (shared/formcomponents/tesmodel.h:60, size 0x30)
class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;   // 0x8
    BSResource::ID* pTexturesA;   // 0x10
    BSResource::ID* pMaterialsA;   // 0x18
    unsigned int* pAddonsA;   // 0x20
    unsigned char uiNumTextures;   // 0x28
    unsigned char uiNumTexturesSRGB;   // 0x29
    unsigned char uiNumAddons;   // 0x2a
    unsigned char NumMaterials;   // 0x2b
    unsigned char cFlags;   // 0x2c
};

// src: PC_PDB_2019 BGSModelMaterialSwap (shared/formcomponents/bgsmodelmaterialswap.h:35, size 0x40)
class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;   // 0x30
    float fColorRemappingIndex;   // 0x38
};

// src: PC_PDB_2019 TESMagicTargetForm (shared/magic/tesmagictargetform.h:40, size 0x1, no fields)
class TESMagicTargetForm
{
};

// src: PC_PDB_2019 BGSDestructibleObjectForm (shared/formcomponents/bgsdestructibleobjectform.h:194, size 0x10)
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
    bool UpdateCurrentDamageStage(TESObjectREFR* apRef, bool abValue);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter names)
    DestructibleObjectData* pData;   // 0x8
};

// src: PC_PDB_2019 BGSOpenCloseForm (shared/formcomponents/bgsopencloseform.h:28, size 0x8)
class BGSOpenCloseForm
{
public:
    virtual ~BGSOpenCloseForm();   // the vptr at 0 (declared only)
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter names)
};

// src: PC_PDB_2019 BGSKeywordForm (shared/formcomponents/bgskeywordform.h:31, size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywordsA;   // 0x10
    unsigned int uiNumKeywords;   // 0x18
};

// src: PC_PDB_2019 BGSPropertySheet (shared/formcomponents/bgspropertysheet.h:35, size 0x10)
class BGSPropertySheet : public BaseFormComponent
{
public:
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pProperties;   // 0x8
};


// src: PC_PDB_2019 BGSNativeTerminalForm (shared/formcomponents/bgsnativeterminalform.h:25, size 0x10)
class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    BGSTerminal* pTerminal;   // 0x8
};

// src: PC_PDB_2019 BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> (bssystem/bstsmartpointer.h:66, size 0x8)
template<> class BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    NavMesh* pPtr;   // 0x0
};


// src: PC_PDB_2019 TESObjectACTI (size 0x148; base list in the PDB order)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject
{
public:
    BGSSoundDescriptorForm* pSoundLoop;   // 0x128
    BGSSoundDescriptorForm* pSoundActivate;   // 0x130
    TESWaterForm* pWaterForm;   // 0x138
    unsigned short uiFlags;   // 0x140
};

// src: PC_PDB_2019 BGSTypedKeywordValueArray<2> (shared/tesforms/character/bgskeyword.h:366, size 0x10)
template<int V0> class BGSTypedKeywordValueArray
{
public:
    BGSTypedKeywordValue<V0>* pArray;   // 0x0
    unsigned int uiSize;   // 0x8
};

// src: PC_PDB_2019 BGSAttachParentArray (shared/formcomponents/bgsattachparentarray.h:29, size 0x18)
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
};

// src: PC_PDB_2019 WorkbenchData (shared/tesforms/objects/tesfurniture.h:53, size 0x1)
struct WorkbenchData
{
    char cType;   // 0x0
};

// src: PC_PDB_2019 TESFurniture (shared/tesforms/objects/tesfurniture.h:88, size 0x1a0; fields up to iFurnFlags)
class TESFurniture : public TESObjectACTI
{
public:
    struct EntryPointData;
    void HandleMultiActorFurnitureFullRevert(TESObjectREFR& arRef) const;   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
    bool GetFurnFlag(unsigned int auiBit) const { return ((iFurnFlags >> auiBit) & 1) != 0; }   // src: reasoned (furniture flag bit test)
    BSTArray<EntryPointData, BSTArrayHeapAllocator> EntryPointDataArray;   // 0x148
    BGSAttachParentArray AttachParents;   // 0x160
    WorkbenchData WBData;   // 0x178
    unsigned int iFurnFlags;   // 0x17c
};

// The shared map has no name for these three, so they are called by address (PDB function facts give the real names).
void TESForm_Revert(TESForm* apForm, BGSLoadFormBuffer* apLoadGameBuffer);   // TESForm::Revert   // src: reasoned (parameter names)
void TESForm_SetEmpty(TESForm* apForm, bool abVal);   // TESForm::SetResetDestruct   // src: reasoned (first parameter name)
BGSKeyword* PowerArmor_GetFurnitureKeyword();   // PowerArmor::GetPipboyLightOverrideKeyword

extern "C" ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // src: reasoned (the empty handle, copied when the ref has no handle count)

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h: base list, fields, and the virtual slots up to 177)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual ~TESObjectREFR();   // slot 0
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250), not used here
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258), not used here
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260), not used here
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268), not used here
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270), not used here
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278), not used here
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280), not used here
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288), not used here
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290), not used here
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298), not used here
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0), not used here
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8), not used here
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0), not used here
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8), not used here
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0), not used here
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8), not used here
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0), not used here
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8), not used here
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0), not used here
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8), not used here
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0), not used here
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8), not used here
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300), not used here
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308), not used here
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310), not used here
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318), not used here
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320), not used here
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328), not used here
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330), not used here
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338), not used here
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340), not used here
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348), not used here
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350), not used here
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358), not used here
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360), not used here
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368), not used here
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370), not used here
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378), not used here
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380), not used here
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388), not used here
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390), not used here
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398), not used here
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0), not used here
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8), not used here
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0), not used here
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8), not used here
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0), not used here
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8), not used here
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0), not used here
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8), not used here
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0), not used here
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8), not used here
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0), not used here
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8), not used here
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400), not used here
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408), not used here
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410), not used here
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418), not used here
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420), not used here
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428), not used here
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430), not used here
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438), not used here
    virtual void Set3D(NiAVObject* apObject, bool abQueue);   // slot 136 (+0x440)   // src: reasoned (parameter names)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448), not used here
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450), not used here
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458), not used here
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468), not used here
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470), not used here
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478), not used here
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480), not used here
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488), not used here
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490), not used here
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498), not used here
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0), not used here
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8), not used here
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0), not used here
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8), not used here
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0), not used here
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8), not used here
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0), not used here
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8), not used here
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0), not used here
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8), not used here
    virtual bool ShouldPerformRevert() const;   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8), not used here
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500), not used here
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508), not used here
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510), not used here
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518), not used here
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520), not used here
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528), not used here
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530), not used here
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538), not used here
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540), not used here
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548), not used here
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550), not used here
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558), not used here
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560), not used here
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568), not used here
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570), not used here
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578), not used here
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580), not used here
    virtual void ResetInventory(bool abLeveledOnly);   // slot 177 (+0x588)   // src: reasoned (parameter name)

    bool IsFurniture() const;   // src: PC_PDB_2019 (map)
    bool AllMarkerUsersInteracting();   // src: PC_PDB_2019 (map)
    void UpdateAddonNodeSounds(bool abValue);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
    void ResetAnimation();   // src: PC_PDB_2019 (map)
    void RestoreRagDollData(RagDollData* apData);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
    bool MoveToEditorLocation(TESForm* apForm, bool abValue);   // src: PC_PDB_2019 (map)   // src: reasoned (parameter names)

    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }   // src: reasoned (base object accessor)
    bool IsActor() const { return (cFormType == 0x41 ? this : 0) != 0; }   // src: reasoned (actor form type test)
    // Whether the base object exists and has the given form type.   // src: reasoned (helper name)
    bool IsBaseFormType(unsigned char acType) const
    {
        const TESBoundObject* pBase = data.pObjectReference;
        return pBase ? pBase->cFormType == acType : false;
    }
    ObjectRefHandle GetHandle()   // src: reasoned (handle of this ref)
    {
        if ((m_uiRefCount & 0x3ff) == 0)
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// src: PC_PDB_2019 0x1403eff60
void TESObjectREFR::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    bool bCreatedTemp = IsCreated() && GetInGameFormFlag(2);   // src: reasoned (local name)
    TESForm_Revert(this, apLoadGameBuffer);
    if (pLoadedData) {
        pLoadedData->fCachedRadius = -1.0f;
        pLoadedData->iFlags &= ~0x10;
    }
    bool bActor = IsActor();   // src: reasoned (local name)
    if (!bActor && apLoadGameBuffer->GetOldChange(21)) {
        TESForm_SetEmpty(this, false);
        if (Get3D() && !apLoadGameBuffer->GetChange(21))
            TESProduceForm::UpdateProduce3D(*this, Get3D(), true);
    }
    TESFurniture* pFurniture = IsFurniture() ? static_cast<TESFurniture*>(GetObjectReference()) : 0;   // src: reasoned (local name)
    if (pFurniture) {
        if (pFurniture->GetFurnFlag(24) && AllMarkerUsersInteracting())
            pFurniture->HandleMultiActorFurnitureFullRevert(*this);
    }
    bool bHealthChanged = spExtraList.pPtr->GetObjectHealth() != -1.0f;   // src: reasoned (local name)
    bool bWorkshopA = data.pObjectReference && data.pObjectReference->cFormType == 0x35 && Workshop::IsWorkshopItem(*this);   // src: reasoned (local name)
    // Q14: this test goes through the helper while the one above is written out; the two differ that way in the game.
    bool bWorkshopB = IsBaseFormType(0x22) && Workshop::IsWorkshopItem(*this);   // src: reasoned (local name)
    if (apLoadGameBuffer->iOldChangeFlags.iFlags & (bActor ? 0xa6061b40 : 0xa6021f40))
        spExtraList.pPtr->Revert(apLoadGameBuffer);
    if (bHealthChanged && GetFormFlag(24) && (pLoadedData ? pLoadedData->m_spData3D.m_pObject : 0) != 0) {
        BGSDestructibleObjectForm* pDestructible = BGSDestructibleObjectForm::GetDestructionForm(data.pObjectReference);   // src: reasoned (local name)
        if (pDestructible && pDestructible->UpdateCurrentDamageStage(this, true))
            UpdateAddonNodeSounds(false);
    }
    if (apLoadGameBuffer->GetOldChange(28) && !IsActor())
        ResetAnimation();
    spExtraList.pPtr->RevertUnsavedExtra(apLoadGameBuffer);
    NiAVObject* p3D = Get3D();   // src: reasoned (local name)
    if (apLoadGameBuffer->iOldChangeFlags.iFlags & 0x8000020) {
        if (!apLoadGameBuffer->GetFlag(2)) {
            if (apLoadGameBuffer->GetOldChange(5))
                TESObjectREFR::ResetInventory(false);
            else
                TESObjectREFR::ResetInventory(true);
        } else {
            ResetInventory(false);
        }
        if (p3D && this->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
            PowerArmor::SyncFurnitureVisualsToInventory(*this, false, 0, false);
    }
    if (!IsActor()) {
        if (apLoadGameBuffer->GetOldChange(22))
            spExtraList.pPtr->ToggleAction(OBJECT_ACTION_8);
        BGSOpenCloseForm::SetOpenState(this, spExtraList.pPtr->GetAction(OBJECT_ACTION_8), true);
    }
    if (p3D && TESHavokUtilities::Should3DRagDoll(this, p3D) && !IsActor() && !ExtraObjectBreakable::ContainsBreakableData(*p3D))
        RestoreRagDollData(0);
    if (pParentCell && apLoadGameBuffer->GetOldChange(26))
        pParentCell->RemoveActivatingRef(GetHandle());
    if (apLoadGameBuffer->GetFlag(2) && HasAnimationGraphManager()) {
        ForceChange(0x10000000);
        if (ShouldPerformRevert())
            RevertAnimationGraphManager(true);
    }
    bool bMoved = apLoadGameBuffer->GetChange(13) || apLoadGameBuffer->GetOldChange(13);   // src: reasoned (local name)
    if (p3D && (bMoved || bWorkshopA || bWorkshopB || bCreatedTemp)) {
        Set3D(0, true);
        if (bMoved)
            MoveToEditorLocation(0, false);
    }
}
