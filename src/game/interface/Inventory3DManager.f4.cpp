// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <float.h>
#include "MemoryManager.h"
#include <functional>
#include <new>
#include "NiRefObject.h"
#include <utility>
#include "Setting.h"
#include "shared/NiQuaternion.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BSInputEventUser.h"
#include "ENUM_FORM_ID.h"
#include "BSExtraData.h"
#include "shared/IOTask.h"
#include "shared/QueuedFile.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/LoadedInventoryModel.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/BGSTransform.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiRTTI.h"
#include "types/BSShaderData.h"
#include "types/ScrapHeap.h"

// @f4 0x141289f80  game/interface/Inventory3DManager.cpp:221
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const NiPoint2 NiPoint2_ZERO;
extern const unsigned BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void BSTScatterTableBase_Rehash_Inventory3DManager(void *self);

class Inventory3DManager;
class BSInputEventUser {
  public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
    BSInputEventUser() : InputEventHandlingEnabled(true) {}
};
struct LoadedModels : BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> {
    explicit LoadedModels(unsigned count) {
        InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), count, 0xa0);
    }
};

struct ManagerEntry {
    Inventory3DManager *key;
    ManagerEntry *next;
};
struct ManagerTable {
    unsigned allocator;
    unsigned capacity;
    unsigned freeCount;
    unsigned freeIndex;
    ManagerEntry *sentinel;
    void *storage;
    ManagerEntry *entries;

    static inline unsigned Hash(Inventory3DManager *key) {
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<uintptr_t>(key), 0);
        return crc;
    }
    __forceinline void Insert(Inventory3DManager *manager) {
        const unsigned hash = Hash(manager);
        for (;;) {
            ManagerEntry *slots = entries;
            if (slots) {
                unsigned mask = capacity - 1;
                ManagerEntry *bucket = slots + (hash & mask);
                if (!bucket->next) {
                    ManagerEntry *end = sentinel;
                    bucket->key = manager;
                    bucket->next = end;
                    --freeCount;
                    return;
                }
                ManagerEntry *p = bucket;
                do {
                    if (p->key == manager)
                        return;
                    p = p->next;
                } while (p != sentinel);
                if (freeCount) {
                    ManagerEntry *available = 0;
                    while (!available) {
                        freeIndex = (freeIndex - 1) & mask;
                        ManagerEntry *candidate = slots + freeIndex;
                        if (!candidate->next)
                            available = candidate;
                    }
                    --freeCount;
                    unsigned residentHash = Hash(bucket->key);
                    ManagerEntry *home = slots + (size_t(residentHash) & (capacity - 1));
                    if (bucket == home) {
                        ManagerEntry *next = bucket->next;
                        available->key = manager;
                        available->next = next;
                        bucket->next = available;
                    } else {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(available, sizeof(*available), bucket, sizeof(*bucket));
                        home->next = available;
                        bucket->next = sentinel;
                        bucket->key = manager;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_Inventory3DManager(this);
        }
    }
};
extern ManagerTable nsInventory3DManager_Active3DManagers_at_8;
class TESBoundObject;
class BGSInventoryItem {
  public:
    class Stack;
    TESBoundObject *pObject;
    Stack *spStackData;
    BGSInventoryItem() : pObject(0), spStackData(0) {}
};
struct RendererUserSet {
    void *policy;
    unsigned allocator;
    unsigned capacity, freeCount, freeIndex;
    const unsigned *sentinel;
    void *storage;
    void *entries;
    RendererUserSet()
        : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy), entries(0) {}
};
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask;
}
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    T *m_pObject;
};

struct ModelRotation : NiMatrix3 {
    explicit ModelRotation(const NiMatrix3 &rotation) {
        _mm_store_ps(m_pEntry[0].m_pt, _mm_load_ps(rotation.m_pEntry[0].m_pt));
        _mm_store_ps(m_pEntry[1].m_pt, _mm_load_ps(rotation.m_pEntry[1].m_pt));
        _mm_store_ps(m_pEntry[2].m_pt, _mm_load_ps(rotation.m_pEntry[2].m_pt));
    }
};
struct OriginalExtra : BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> {
    OriginalExtra() { pPtr = 0; }
};
class Inventory3DManager : public BSInputEventUser {
  public:
    Inventory3DManager();
    virtual ~Inventory3DManager();
    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) LoadedModels LoadedModelsA;
    NiPoint3 InitialPosition, StoredPostion;
    ModelRotation InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR *pTempRef;
    OriginalExtra spOriginalExtra;
    BSFixedString str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    unsigned uiItemExtraIndex;
    TESForm *pItemBase;
    unsigned char DisableInputUserCount;
    RendererUserSet DisableRendererUsers;
    float fStoredXRotation, fZoomDirection, fZoomProgress;
    float MinZoomModifier, MaxZoomModifier;
    unsigned uiHightlightedPart;
    bool bQueueShowItem, bMouseRotation, bPrevUsesCursorFlag, bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// src: PC_PDB_2019 0x141289f80
Inventory3DManager::Inventory3DManager()
    : bUseBoundForScale(false), bStartedZoomThisFrame(false), bUseStoredModelPosition(false),
      bRotating(false), bModelPositionInScreenCoords(false), ModelPosition(NiPoint3::ZERO),
      ModelScale(1.0f), LoadedModelsA(7), InitialPosition(NiPoint3::ZERO),
      StoredPostion(NiPoint3::ZERO), InitialRotation(NiMatrix3_IDENTITY), PreviousInput(NiPoint2_ZERO),
      spLoadTask(), pTempRef(0), spOriginalExtra(), uiItemExtraIndex(0), pItemBase(0),
      DisableInputUserCount(0), fStoredXRotation(0), fZoomDirection(0), fZoomProgress(0),
      uiHightlightedPart(0), bQueueShowItem(false), bMouseRotation(false),
      AddedLightsToScene(false) {
    nsInventory3DManager_Active3DManagers_at_8.Insert(this);
}
}   // namespace ns_Inventory3DManager_ctor
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14128bf60  game/interface/Inventory3DManager.cpp:1040
namespace ns_Inventory3DManager_RotateModel {
extern const __m128 DirectX_g_XMMask3,DirectX_g_XMMaskW;

inline __m128 ComposeMatrixColumn(const __m128& a,const __m128& b,const __m128& c,const __m128& column)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(column,column,0),a),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0x55),b)),
        _mm_mul_ps(_mm_shuffle_ps(column,column,0xaa),c));
}
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float a,float b,float c) : x(a),y(b),z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x;y=p.y;z=p.z;return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator-() const { return NiPoint3(-x,-y,-z); }
    NiPoint3& operator+=(const NiPoint3& p) { x+=p.x;y+=p.y;z+=p.z;return *this; }
    float x,y,z;
};
extern const NiPoint3 NiPoint3_ZERO;
class NiPoint2 { public: NiPoint2(const NiPoint2& p) : x(p.x),y(p.y) {} float x,y; };
// Sixteen-byte ABI alignment is required by the native transform helpers' aligned accesses.
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x,y,z,w; };
    union { NiPoint4Struct v;float m_pt[4]; };
    const __m128& GetSIMD() const { return *reinterpret_cast<const __m128*>(m_pt); }
    void SetSIMD(const __m128& value) { _mm_store_ps(m_pt,value); }
    NiPoint4() {}
    NiPoint4& operator=(const NiPoint4& p)
    { Set(p.v.x,p.v.y,p.v.z,p.v.w);return *this; }
    void Set(float x,float y,float z,float w) { v.x=x;v.y=y;v.z=z;v.w=w; }
};
class NiMatrix3
{
public:
    void FromEulerAnglesZYX(float,float,float);
    __m128 TransformSIMDVector(const __m128& value) const
    {
        return _mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x00),m_pEntry[0].GetSIMD()),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0x55),m_pEntry[1].GetSIMD())),
            _mm_mul_ps(_mm_shuffle_ps(value,value,0xaa),m_pEntry[2].GetSIMD()));
    }
    NiPoint4 m_pEntry[3];
};
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    void MakeIdentity();
    const __m128& GetTranslateScale() const
    { return reinterpret_cast<const NiPoint4*>(&m_Translate)->GetSIMD(); }
    void SetTranslateScale(const __m128& value)
    { reinterpret_cast<NiPoint4*>(&m_Translate)->SetSIMD(value); }
    // Reconstructed genuine transform composition; no forced inlining or register controls.
    NiTransform operator*(const NiTransform& rhs) const
    {
        const __m128 a=m_Rotate.m_pEntry[0].GetSIMD();
        const __m128 b=m_Rotate.m_pEntry[1].GetSIMD();
        const __m128 c=m_Rotate.m_pEntry[2].GetSIMD();
        const __m128 packed=GetTranslateScale();
        const __m128 otherPacked=rhs.GetTranslateScale();
        const __m128 first=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[0].GetSIMD());
        const __m128 second=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[1].GetSIMD());
        const __m128 third=ComposeMatrixColumn(a,b,c,rhs.m_Rotate.m_pEntry[2].GetSIMD());
        __m128 transformed=ComposeMatrixColumn(a,b,c,otherPacked);
        transformed=_mm_or_ps(_mm_and_ps(transformed,DirectX_g_XMMask3),_mm_and_ps(otherPacked,DirectX_g_XMMaskW));
        NiTransform result;
        result.m_Rotate.m_pEntry[0].SetSIMD(first);
        result.m_Rotate.m_pEntry[1].SetSIMD(second);
        result.m_Rotate.m_pEntry[2].SetSIMD(third);
        result.SetTranslateScale(_mm_add_ps(_mm_mul_ps(transformed,_mm_shuffle_ps(packed,packed,0xff)),
            _mm_and_ps(packed,DirectX_g_XMMask3)));
        return result;
    }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiQuaternion { public: float m_fW,m_fX,m_fY,m_fZ; };
// Point and radius storage does not itself require SIMD alignment.
class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3_ZERO),m_iRadiusAsInt(0) {}
    NiPoint3 m_kCenter;
    union { float m_fRadius;int m_iRadiusAsInt; };
};
class NiCamera;class NiNode;class NiTimeController;class NiExtraDataContainer;class NiCollisionObject;
class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
template<class T> class NiPointer
{
public:
    NiPointer(const NiPointer& p) : m_pObject(p.m_pObject) { if(m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if(m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
namespace BSStringPool { class Entry; }
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
template<class T,class Owner> class NiTFlags
{
public:
    bool GetBit(unsigned int bit) const { return (Flags & (T(1)<<bit))!=0; }
    T Flags;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData&);
    NiNode* m_pkParent;
    NiTransform m_kLocal,m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
class TESFileArray;
class TESFileContainer { public: const TESFileArray* pArray; };
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject;
class BGSCreatedObjectManager { public: class BSTCreatedObjectSmartPointerPolicy; };
template<class T,class Policy> class BSTSmartPointer { public: T* pPtr;T* operator->() const { return pPtr; } };
struct BaseLoadedInventoryModel
{
    BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima,PanMaxima;
    float fInitialDistance,fBoundRadius,HorizontalBound,VerticalBound,VerticalBoundOffset;
};
struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    // Unaccessed interpolator and lighting/camera suffix retains its measured extent.
    unsigned char unusedInterpolationAndLighting[96];
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase
{
public:
    T& back() { return static_cast<T*>(this->data)[this->size-1]; }
};
namespace nsInventory3DManager { void CalcWorldBound(NiAVObject*,NiBound&); }
class Inventory3DManager : public BSInputEventUser
{
public:
    void RotateModel(const NiPoint2& arXY);
    bool bUseBoundForScale:1;
    bool bStartedZoomThisFrame:1;
    bool bUseStoredModelPosition:1;
    bool bRotating:1;
    bool bModelPositionInScreenCoords:1;
    bool bCenterOnBoundCenter:1;
    NiPoint3 ModelPosition;
    float ModelScale;
    // Measured unused member gap, not an alignment directive.
    unsigned char unusedBeforeLoadedModels[12];
    BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition,StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    unsigned char unusedAfterPreviousInput[152];
};
inline void ClampModelRotation(float& value)
{
    if(value>0.08f) value=0.08f;
    else if(!(value>=-0.08f)) value=-0.08f;
}
// src: PC_PDB_2019 0x14128bf60
void Inventory3DManager::RotateModel(const NiPoint2& arXY)
{
    if(!LoadedModelsA.size) return;
    if(LoadedModelsA.back().spModel->m_uFlags.GetBit(0) || LoadedModelsA.back().spItemBase->cFormType==0x22) return;
    NiPointer<NiAVObject> model=LoadedModelsA.back().spModel;
    NiBound bound;
    nsInventory3DManager::CalcWorldBound(model,bound);
    const NiPoint3 pivot=bound.m_kCenter-model->m_kLocal.m_Translate;
    NiTransform translationMatrix,reverseTranslate;
    translationMatrix.MakeIdentity();
    reverseTranslate.MakeIdentity();
    translationMatrix.m_Translate=-pivot;
    reverseTranslate.m_Translate=pivot;
    NiTransform rotationTrans;
    rotationTrans.MakeIdentity();
    rotationTrans.m_Translate=NiPoint3_ZERO;
    rotationTrans.m_fScale=1.0f;
    NiPoint2 rotation=arXY;
    ClampModelRotation(rotation.x);
    ClampModelRotation(rotation.y);
    rotationTrans.m_Rotate.FromEulerAnglesZYX(rotation.x,0.0f,-rotation.y);
    NiTransform localTrans;
    localTrans.m_Translate=NiPoint3_ZERO;
    localTrans.m_fScale=1.0f;
    localTrans.m_Rotate=model->m_kLocal.m_Rotate;
    localTrans=reverseTranslate*rotationTrans*translationMatrix*localTrans;
    model->m_kLocal.m_Rotate=localTrans.m_Rotate;
    NiUpdateData updateData;
    model->Update(updateData);
    nsInventory3DManager::CalcWorldBound(model,bound);
    model->m_kLocal.m_Translate=model->m_kLocal.m_Translate+localTrans.m_Translate;
    model->Update(updateData);
}
static_assert(sizeof(NiPoint3)==12 && sizeof(NiPoint2)==8,"points");
static_assert(sizeof(NiPoint4)==16 && __alignof(NiPoint4)==16,"native row ABI");
static_assert(sizeof(NiMatrix3)==48,"matrix");
static_assert(sizeof(NiTransform)==64 && offsetof(NiTransform,m_Translate)==48,"transform");
static_assert(sizeof(NiBound)==16,"bound");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(NiObjectNET)==40 && sizeof(NiAVObject)==288,"scene prefixes");
static_assert(offsetof(NiAVObject,m_kLocal)==48 && offsetof(NiAVObject,m_uFlags)==264,"scene fields");
static_assert(offsetof(TESForm,cFormType)==26,"form type");
static_assert(sizeof(BaseLoadedInventoryModel)==64 && sizeof(LoadedInventoryModel)==160,"model entries");
typedef BSTArray<LoadedInventoryModel,BSTArrayHeapAllocator> ModelArray;
static_assert(sizeof(ModelArray)==24 && offsetof(ModelArray,size)==16,"model array");
static_assert(sizeof(Inventory3DManager)==320 && offsetof(Inventory3DManager,LoadedModelsA)==48,"manager prefix");
}   // namespace ns_Inventory3DManager_RotateModel

// @f4 0x14128d350  game/interface/Inventory3DManager.cpp:820
namespace ns_Inventory3DManager_UnloadModel {

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    void* __vftable;
    uint64_t pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iFormFlags2;
    uint8_t cFormType;
};

class TESBoundObject;
class TESObjectREFR;

class TESBoundObject
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Clone3D();
    virtual void UnClone3D(TESObjectREFR* apRequester);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer();

    T* pObject;
};

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference(TESBoundObject* apObject);

    void SetExtra(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
};





class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& aspObject);
};

class Main
{
public:
    static void ForceUpgradeTextures(NiAVObject* apObject, bool abForce, bool abWait);
};

class VatsEffectControl
{
public:
    static void ClearTargets();
};

struct BaseLoadedInventoryModel
{
    TESForm* pItem;
    uint64_t pModelObj;
    NiPointer<NiAVObject> spModel;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// stand-in for the BSTInterpolator member at +0x40
struct LocationRotationInterpStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct LoadedInventoryModel : public BaseLoadedInventoryModel
{
    LocationRotationInterpStandIn LocationRotationInterp;
    NiNode* pLightOffsetNode;
    uint64_t ItemHash;
    NiCamera* pRenderCamera;
};




class Inventory3DManager : public BSInputEventUser
{
protected:
    void UnloadModel(LoadedInventoryModel& aLoadedModel);
    TESBoundObject* GetBoundObj(TESForm* apForm) const;

public:

    uint8_t ucFlags;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    void* LoadedModelsA_pBuffer;
    uint32_t LoadedModelsA_uiCapacity;
    uint32_t unk3c;
    uint32_t LoadedModelsA_uiSize;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spOriginalExtra;
};

static_assert(offsetof(Inventory3DManager, pTempRef) == 0xb0, "layout");
static_assert(offsetof(Inventory3DManager, spOriginalExtra) == 0xb8, "layout");
static_assert(offsetof(LoadedInventoryModel, pLightOffsetNode) == 0x88, "layout");
static_assert(sizeof(LoadedInventoryModel) == 0xa0, "layout");

// src: PC_PDB_2019 0x14128d350
void Inventory3DManager::UnloadModel(LoadedInventoryModel& aLoadedModel)
{
    TESBoundObject* pObj = GetBoundObj(aLoadedModel.pItem);
    if (pObj) {
        ENUM_FORM_ID eType = aLoadedModel.pItem->GetFormType();
        if (eType == ENUM_FORM_ID(0x19) || eType == ENUM_FORM_ID(0x7b) || eType == ENUM_FORM_ID(0x15)) {
            pObj->UnClone3D(0);
        } else if (eType != ENUM_FORM_ID(0x1e)) {
            pTempRef->SetObjectReference(pObj);
            TESObjectREFR** ppRef = &pTempRef;
            (*ppRef)->SetExtra(spOriginalExtra);
            pObj->UnClone3D(pTempRef);
        }
    }
    if (pTempRef)
        VatsEffectControl::ClearTargets();
    Main::ForceUpgradeTextures(aLoadedModel.spModel, true, false);
    NiObjectGarbage::Add(NiPointer<NiRefObject>(aLoadedModel.spModel));
    aLoadedModel.spModel = 0;
    aLoadedModel.pLightOffsetNode = 0;
}
}   // namespace ns_Inventory3DManager_UnloadModel

// @f4 0x14128d460  game/interface/Inventory3DManager.cpp:593
namespace ns_Inventory3DManager_SetupItemForDisplay {
class NiNode;
class NiUpdateData;
class NiAVObject {
public:
  struct Methods {
    void *other[4];
    NiNode *(*IsNode)(NiAVObject *);
    void *slots[46];
    void *nodeSlots[7];
    void (*AttachChild)(NiNode *, NiAVObject *, bool);
    void *remaining[2];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  Methods *methods;
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {
public:
};

class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class MemoryManager {
  friend MemoryManager &GetMemoryManager();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
extern void BSTScatterTableBase_dtor_NiAVObject_NiNode(void *table);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor_NiAVObject_NiNode(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};

class TESBoundObject;
struct LoadedInventoryModel {
  TESForm *spItemBase;
  TESBoundObject* pModelObj;
  NiAVObject *spModel;
  char renderState[136];
};
struct LoadedModels : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned GetSize() const { return size; }
  LoadedInventoryModel &operator[](unsigned i) const {
    return static_cast<LoadedInventoryModel *>(data)[i];
  }
  LoadedInventoryModel &back() const { return (*this)[GetSize() - 1]; }
};
class Inventory3DManager {
  char displayState[48];
  LoadedModels LoadedModelsA;

protected:
  void SetupItemForDisplay(TESForm *apItemBase);
};
struct BoundsVisitor {
  float &horizontalBoundSqr, &minZ, &maxZ;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(NiAVObject *, Closure &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_cf545824(NiAVObject *, BoundsVisitor &);

// src: PC_PDB_2019 0x14128d460
void Inventory3DManager::SetupItemForDisplay(TESForm *apItemBase) {
  if (LoadedModelsA.size <= 0)
    return;
  NiAVObject *model = LoadedModelsA.back().spModel;
  if (model && apItemBase) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.sentinel = &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    ScatterBase &t = objsToIgnore.table;
    if (model->methods->IsNode(model)) {
      Closure fn = {objsToIgnore};
      BSVisit_TraverseScenegraphAVObjects_lambda_c6c95ac0(model, fn);
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->methods->DetachChild(iter.p->value, iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
    }
    NiUpdateData updateData;
    model->Update(updateData);
    float horizontalBoundSqr = 0, minZ = FLT_MAX, maxZ = -FLT_MAX;
    BoundsVisitor visitor = {horizontalBoundSqr, minZ, maxZ};
    BSVisit_TraverseScenegraphGeometries_lambda_cf545824(model, visitor);
    Entry *first2 = 0, *bound2 = 0;
    if (t.entries) {
      bound2 = t.entries + t.capacity;
      first2 = Seek(t.entries, bound2);
    }
    Cursor iter2;
    iter2.p = first2;
    iter2.limit = bound2;
    Entry *limit2 = iter2.limit;
    Entry *end2 = t.entries ? t.entries + t.capacity : 0;
    for (; iter2.p != end2;) {
      iter2.p->value->methods->AttachChild(iter2.p->value, iter2.p->key, true);
      do {
        ++iter2.p;
      } while (IsEmpty(iter2.p, limit2));
    }
    model->Update(updateData);
  }
}
}   // namespace ns_Inventory3DManager_SetupItemForDisplay

// @f4 0x14128db30  game/interface/Inventory3DManager.cpp:1498
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_DoRequestHandles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESModel;
class BGSMaterialSwap;
class TESObjectREFR;
class QueuedFile;

class BGSPreviewTransform
{
public:
    void* pTransform;
    BGSTransform* pTransformData;
};

class BGSModelMaterialSwap;

class TESModel
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel();
    virtual void SetModel(const char* apModel);
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint64_t uiCounts;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* GetMaterialSwap() const { return pMaterialSwap; }
    static BGSMaterialSwap* GetSwapOf(const BGSModelMaterialSwap* apModel) { if (apModel) return apModel->pMaterialSwap; return 0; }

    BGSMaterialSwap* pMaterialSwap;
    float fColorRemappingIndex;
};

struct BSTScatterTableBase_MaterialSwap
{
    uint64_t unk00;
};

class BGSMaterialSwap
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTScatterTableBase_MaterialSwap materialSwapTable;
};

class TESFileArray;
class TESForm
{
public:
    virtual void unknown000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void unknown028(); virtual void unknown030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void unknown190(); virtual void unknown198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();

    void SetTemporary();
    unsigned int GetFormID() const { return iFormID; }

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BGSTransform* pPreviewTransformData;
    uint64_t SoundTagComponent;
};

class TESObjectSTAT : public TESBoundObject
{
public:
    TESObjectSTAT();

    BGSModelMaterialSwap model;
    uint64_t unkA8;
    uint64_t pProperties;
    uint64_t unkB8;
    uint64_t pForcedType;
    uint64_t spEmbeddedNavmesh_pPtr;
    uint64_t data_pMaterialObj;
    uint64_t unkD8;
    uint64_t unkE0;
};

class TESBoundObjectWithModel : public TESBoundObject
{
public:
    uint64_t unk68;
    uint64_t unk70;
    BGSModelMaterialSwap model;
};

class TESObjectARMO : public TESBoundObject
{
public:
    BGSModelMaterialSwap* GetWorldModel() const { return pWorldModel; }

    uint64_t unk68[0x4d];
    BGSModelMaterialSwap* pWorldModel;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType);
};

class TESObjectREFR : public TESForm
{
public:
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability();
    virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void unknown260(); virtual void unknown268();
    virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene();
    virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void unknown380(); virtual void unknown388();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok();
    virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach(); virtual void unknown458(); virtual void unknown460(); virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel(); virtual void GetVisualsRace();
    virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void unknown508();
    virtual void unknown510(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon();
    virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow();
    virtual void SetObjectReference(TESBoundObject* apObject);

    uint64_t unk20[0x1c];
    ExtraDataList* pExtraList;
};

namespace BSResource
{
class EntryQueue;
struct ModelEntry;
}
void BSResource_EntryQueue_Push_NiNode(BSResource::EntryQueue* apQueue, BSResource::ModelEntry* apEntry); // EntryQueue<...>::Push

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        unsigned int uiLODLevel;
        unsigned int uiTextureCount;
        unsigned char ucFlags;
    };
};

class NameContext
{
public:
    NameContext(const char* apName);
    ~NameContext();

    char cBuffer[0x108];
    const char* pName;
};
}

namespace BSResource
{
struct EntryBase
{
};

struct ModelEntry : public EntryBase
{
};

struct ID
{
    ID(const char* apName);

    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

class IEntryDB
{
public:
    bool ExistsIn(const ID& arID) const;
};

class EntryDBBaseUtil
{
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

class EntryQueue
{
public:
    uint64_t pHead;
    uint64_t pTail;
    uint64_t uiLock;
};

class EntryBucketQueue
{
public:
    // Q14: the release queue's inline push
    void Push(ModelEntry* apEntry, unsigned int auiOffset)
    {
        ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_DoRequestHandles::BSResource_EntryQueue_Push_NiNode(&QBucket(uiStep + auiOffset), apEntry);
    }

    // Q14: the bucket accessor (keeps the index add as written)
    EntryQueue& QBucket(unsigned int auiIndex) { return Buckets[auiIndex % 512]; }

    EntryQueue Buckets[512];
    volatile unsigned int uiStep; // Q14: the step is read once, as a shared counter
};

class ModelEntryDB : public IEntryDB
{
public:
    // Q14: the database's inline release
    void Release(ModelEntry* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            ReleaseQueue.Push(apEntry, 511);
    }

    uint64_t unk00[0x110e0];
    EntryBucketQueue ReleaseQueue;
};

class RHandleType
{
public:
    RHandleType() : pEntry(0) {}
    ~RHandleType() { Release(pEntry); }

    static void Release(ModelEntry* apEntry);

    ModelEntry* pEntry;
};

enum ErrorCode
{
    kErrorCode_None = 0,
    kErrorCode_Pending = 6
};
}

extern BSResource::ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

inline void BSResource::RHandleType::Release(ModelEntry* apEntry)
{
    if (apEntry)
        BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(apEntry);
}

BSResource::ErrorCode TESModelDB_Request(TESModel* apModel, BSResource::RHandleType& arHandle, QueuedFile* apFile, const BSModelDB::DBTraits::ArgsType& arArgs); // TESModelDB::Request

namespace ModelLoader
{
class BoundObjectInfo
{
public:
    BoundObjectInfo(TESBoundObject* apBound, TESObjectREFR* apRef, bool abHighDetail);

    TESModel* pModel;
    unsigned int uiLODMult;
};
}

class QueuedFile
{
public:
    virtual ~QueuedFile();
    void QueueMe();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSQueuedResourceCollection : public QueuedFile
{
public:
};

void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(BSQueuedResourceCollection* apCollection, BSResource::RHandleType&& arHandle, bool abPending, BSFixedString&& arName); // BSQueuedResourceCollection<...>::Add
namespace nsInventory3DManager
{
class NewInventoryMenuItemLoadTask;
class NewInventoryMenuItemMaterialSwapTextureLoadTask
{
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(NewInventoryMenuItemLoadTask* apParent);
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask : public QueuedFile
{
public:
    NewInventoryMenuItemMaterialSwapMaterialLoadTask(NewInventoryMenuItemMaterialSwapTextureLoadTask* apParent);
};

class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection
{
protected:
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void unknown028(); virtual void unknown030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange();
    virtual void DoRequestHandles();

public:
    uint64_t SourceFiles_pArray[0x16];
    unsigned __int64 ItemHash;
    NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialSwapMaterialTask;
    NiPointer<NewInventoryMenuItemMaterialSwapTextureLoadTask> spMaterialSwapTextureTask;
    TESForm* pFormToLoad;
    TESBoundObject* pBound;
    TESObjectREFR* pTempRef;
    float fAlpha;
    unsigned int uiUniqueIndex;
    unsigned int Count;
};
}

struct CollectMaterial;
void BSTScatterTableBase_ForEachImpl_lambda_08ce4627(const BSTScatterTableBase_MaterialSwap* apTable, const CollectMaterial& arFunctor); // BSTScatterTableBase<...>::ForEachImpl<CollectMaterial>

struct CollectMaterial
{
    CollectMaterial() {}
    CollectMaterial(nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* apTask) : pTask(apTask) {}

    nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* pTask;
};

struct ModIndexCaptures
{
    nsInventory3DManager::NewInventoryMenuItemLoadTask* pThis;
    std::hash<unsigned int>* pHashCharFn;
    BSModelDB::DBTraits::ArgsType* pArgs;
    BSResource::RHandleType* pHandle;

    ModIndexCaptures(nsInventory3DManager::NewInventoryMenuItemLoadTask* apThis, std::hash<unsigned int>* apHash, BSModelDB::DBTraits::ArgsType* apArgs, BSResource::RHandleType* apHandle)
        : pThis(apThis), pHashCharFn(apHash), pArgs(apArgs), pHandle(apHandle) {}
    ModIndexCaptures() {}
};

struct ModIndexFunctor
{
    bool* pDone;
    const ModIndexCaptures* pCaptures;
};

int BSsprintf(char* apBuffer, size_t uiSize, const char* apFormat, ...);
char* BSstristr(char* apString, const char* apSubString);
void* operator_new(size_t size);
void NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask(NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask>* apPointer, nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask* apObject);
void NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask(NiPointer<nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask>* apPointer, nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* apObject);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(BSExtraData* apExtra, ModIndexFunctor* const& arFunctor);

extern char str_s[];

// src: PC_PDB_2019 0x14128db30
void nsInventory3DManager::NewInventoryMenuItemLoadTask::DoRequestHandles()
{
    if (pBound)
    {
        ModelLoader::BoundObjectInfo info(pBound, pTempRef, true);
        TESModel* pModel = info.pModel; // Q14: the requested model, read once
        CollectMaterial collector1; // Q14: one collector per branch
        CollectMaterial collector2;
        CollectMaterial collector3;
        BSModelDB::DBTraits::ArgsType args; // Q14: the request locals live for the whole block
        std::hash<unsigned int> hashCharFn;
        unsigned int uiFormID;
        bool bDone;
        ModIndexCaptures captures;
        ModIndexFunctor functor;
        ModIndexFunctor* pFunctor;
        TESBoundObject* pOrigBound = pBound; // Q14: the replaced bound object
        if (pOrigBound->cFormType == 0x2b)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(TESObjectSTAT), 0, false);
            TESObjectSTAT* pStat = pMemory ? new (pMemory) TESObjectSTAT : 0;
            pStat->SetTemporary();
            pStat->SetFormID(0x5c, true);
            pStat->pPreviewTransformData = pOrigBound->GetPreviewTransform()->pTransformData;
            pBound = pStat;
            pTempRef->SetObjectReference(pStat);
            TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pOrigBound);
            if (pArmor->pWorldModel && pArmor->pWorldModel->cModel.QLength())
            {
                pStat->model.SetModel(pArmor->pWorldModel->GetModel());
                BGSMaterialSwap* pSwap = pArmor->pWorldModel->pMaterialSwap;
                if (pSwap)
                {
                    pStat->model.pMaterialSwap = pSwap;
                    void* pTexMem = operator_new(0xd8);
                    NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                    void* pMatMem = operator_new(0xd0);
                    NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                    collector1.pTask = spMaterialSwapMaterialTask.m_pObject;
                    BSTScatterTableBase_ForEachImpl_lambda_08ce4627(&pSwap->materialSwapTable, collector1);
                }
            }
            else if (static_cast<TESBoundObjectWithModel*>(pOrigBound)->model.cModel.QLength())
            {
                TESBoundObjectWithModel* pModelBound = static_cast<TESBoundObjectWithModel*>(pOrigBound);
                char cmodelName[260];
                BSsprintf(cmodelName, sizeof(cmodelName), str_s, pModelBound->model.GetModel());
                char* pFound = BSstristr(cmodelName, ".nif");
                if (pFound)
                {
                    *pFound = 0;
                    strcat_s(cmodelName, sizeof(cmodelName), "_1.nif");
                }
                BSModelDB::NameContext ctx(cmodelName);
                BSResource::ID id(ctx.pName);
                if (BSTSingletonSDMBase_pinstanceS_BSModelDB->ExistsIn(id))
                    pStat->model.SetModel(cmodelName);
                else
                    pStat->model.SetModel(pModelBound->model.GetModel());
                BGSMaterialSwap* pSwap = pModelBound->model.GetAsModelMaterialSwap()->pMaterialSwap;
                if (pSwap)
                {
                    pStat->model.pMaterialSwap = pSwap;
                    void* pTexMem = operator_new(0xd8);
                    NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                    void* pMatMem = operator_new(0xd0);
                    NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                    collector2.pTask = spMaterialSwapMaterialTask.m_pObject;
                    BSTScatterTableBase_ForEachImpl_lambda_08ce4627(&pSwap->materialSwapTable, collector2);
                }
            }
        }
        else if (pModel)
        {
            BGSModelMaterialSwap* pModelSwap = pModel->GetAsModelMaterialSwap();
            BGSMaterialSwap* pSwap = pModelSwap ? pModelSwap->GetMaterialSwap() : 0;
            if (pSwap)
            {
                void* pTexMem = operator_new(0xd8);
                NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapTextureLoadTask(&spMaterialSwapTextureTask, pTexMem ? new (pTexMem) NewInventoryMenuItemMaterialSwapTextureLoadTask(this) : 0);
                void* pMatMem = operator_new(0xd0);
                NiPointer_operator_assign_NewInventoryMenuItemMaterialSwapMaterialLoadTask(&spMaterialSwapMaterialTask, pMatMem ? new (pMatMem) NewInventoryMenuItemMaterialSwapMaterialLoadTask(spMaterialSwapTextureTask.m_pObject) : 0);
                collector3.pTask = spMaterialSwapMaterialTask.m_pObject;
                    BSTScatterTableBase_ForEachImpl_lambda_08ce4627(&pSwap->materialSwapTable, collector3);
            }
        }

        if (pModel)
        {
            if (pBound && pBound->cFormType == 0x24)
                pModel = &static_cast<TESObjectSTAT*>(pBound)->model;
            args.uiLODLevel = info.uiLODMult;
            args.uiTextureCount = 7;
            args.ucFlags = (args.ucFlags & ~2) | 0x3d;
            BSResource::RHandleType hmodelHandle;
            BSResource::ErrorCode eResult = TESModelDB_Request(pModel, hmodelHandle, this, args);
            if (eResult == BSResource::kErrorCode_None || eResult == BSResource::kErrorCode_Pending)
                BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(this, static_cast<BSResource::RHandleType&&>(hmodelHandle), eResult == BSResource::kErrorCode_Pending, BSFixedString());
            uiFormID = pFormToLoad->GetFormID();
            ItemHash += hashCharFn(uiFormID);
            if (pBound->cFormType == 0x2c && Count > 1)
                ItemHash += 0xad2aca77eab29d13ULL;
            if (pTempRef)
            {
                BSExtraData* pExtra = pTempRef->pExtraList->GetByType(0x35);
                if (pExtra)
                {
                    captures.pThis = this;
                    captures.pHashCharFn = &hashCharFn;
                    bDone = false;
                    captures.pArgs = &args;
                    captures.pHandle = &hmodelHandle;
                    functor.pDone = &bDone;
                    functor.pCaptures = &captures;
                    pFunctor = &functor;
                    BGSObjectInstanceExtra_ForEachModIndexData_lambda_1eff7c84(pExtra, pFunctor);
                }
            }
        }
    }
    if (spMaterialSwapMaterialTask.m_pObject)
        spMaterialSwapMaterialTask.m_pObject->QueueMe();
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemLoadTask_DoRequestHandles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14128e190  game/interface/Inventory3DManager.cpp:1699
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_DoRequestHandles {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e190 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

class BSShaderData;
class NiTexture;

// src: PDB 1.10.155 (class BSStringPool: the nested Entry)
class BSStringPool
{
public:
    struct Entry;
};


namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;
}

namespace BSTextureDB
{
    struct DBTraits;
}

// The texture entry database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the
// game reads where the code releases a handle.
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
    struct FileID
    {
        FileID(const char* apName);

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    // src: PDB 1.10.155 (base, member, the constructor and its parameter); a private stand-in until include/ has it
    struct ID : public FileID
    {
        ID(const char* apName);

        unsigned int uiDir;  // 08
    };

    // src: PDB 1.10.155 (members, QName); a private stand-in until include/ has it
    class NameContext
    {
    public:
        const char* QName() const { return pName; }

        char cBuff[260];       // 000
        const char* pName;     // 108
    };

    // src: PDB 1.10.155 (member, the destructor)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x100)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();

        private:
            uint8_t unknown008[0x10];
        };

    private:
        uint8_t unknown000[0x100];
    };

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (member, ReleaseEntryAction); a private stand-in until include/ has it
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (member, Push); a private stand-in until include/ has it
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (members, Push and its parameters)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];  // 000
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (base, ReleaseQueue, Release and QueueRelease with their parameters)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 63); }

        uint8_t unknown010[0x225f0];
        EntryBucketQueue<typename Traits::EntryType, 64> ReleaseQueue;  // 22600
        uint8_t unknown022c08[0x78];
    };

    // src: PDB 1.10.155 (bases, the handle type name is ours); a private stand-in until include/ has it
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };

    // src: PDB 1.10.155 (members, the constructors, the destructor, GetPtr, Release and their parameters)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };
}


namespace BSTextureDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef NiPointer<NiTexture> DataType;
        struct ArgsType;
    };

    // src: PDB 1.10.155 (base, the constructor and its parameter, the destructor); a private stand-in until include/ has it
    class NameContext : public BSResource::NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();
    };

    // src: PC_PDB_2019 0x141c961e0 (Request and its parameters); a private stand-in until include/ has it
    BSResource::ErrorCode Request(const BSResource::ID& arID,
                                  BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                                            BSResource::EntryDBTraits<DBTraits,
                                                                                                    BSResource::EntryDB<DBTraits> >::CArgs>,
                                                          BSResource::EntryDB<DBTraits> >& arHandle,
                                  bool abDefer, unsigned int auiPriority, unsigned int auiFlags, bool abClear, bool abHighlight,
                                  bool abForce);
}


// src: PDB 1.10.155 (class BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    const T* operator->() const { return this->pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (struct template BSTTuple: the members First and Second, from its instance BSTTuple<BSFixedString,bool>)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;    // 00
    TSecond Second;  // 08
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin, end, operator[], Add and AddUninitialized
// with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(amValue));
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};



// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry with its constructors and its members, Add with its parameters, the
// members); the handle type name is ours
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename TEntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName) : Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xFFFFFFFF) {}
        HandleEntry(HandleEntry&& arEntry) : Handle(std::move(arEntry.Handle)), Name(std::move(arEntry.Name)), NextBusy(arEntry.NextBusy) { arEntry.NextBusy = 0xFFFFFFFF; }

        HandleType Handle;      // 00
        BSFixedString Name;     // 08
        unsigned int NextBusy;  // 10
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
    {
        if (amHandle.GetPtr())
        {
            const unsigned int uiIndex = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));
            if (abBusy)
            {
                ++uiBusyCount;
                HandlesA[uiIndex].NextBusy = BusyList;
                BusyList = uiIndex;
            }
        }
    }

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask;

    // src: PDB 1.10.155 (base, members)
    class NewInventoryMenuItemMaterialSwapTextureLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
    {
    public:
        virtual void DoRequestHandles();

    private:
        BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator> TexturesToLoadA;             // b8
        NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;                 // d0
    };

    // src: PC_PDB_2019 0x14128e190
    void NewInventoryMenuItemMaterialSwapTextureLoadTask::DoRequestHandles()
    {
        for (BSTArrayIterator<BSTTuple<BSFixedString, bool> > iter = TexturesToLoadA.begin(), iterEnd = TexturesToLoadA.end(); iter != iterEnd;
             ++iter)
        {
            HandleType textureHandle;
            BSTextureDB::NameContext ctx(iter->First.QString());
            BSResource::ID id(ctx.QName());
            const BSResource::ErrorCode eError = BSTextureDB::Request(id, textureHandle, false, 0, 0, false, iter->Second, false);
            if (eError == BSResource::EC_BUSY || eError == BSResource::EC_NONE)
                Add(std::move(textureHandle), eError == BSResource::EC_BUSY, BSFixedString());
        }
    }
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_DoRequestHandles
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14128e4d0  game/interface/Inventory3DManager.cpp:1656
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_DoRequestHandles {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e4d0 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

class BSShaderData;

// src: PDB 1.10.155 (class BSStringPool: the nested Entry)
class BSStringPool
{
public:
    struct Entry;
};


namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class EntryType, class Database>
    class RHandleType;
}

namespace BSMaterialDB
{
    struct DBTraits;
}

// The material entry database's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised instance pointer of the database's singleton base (src: PDB 1.10.155), which the
// game reads where the code releases a handle.
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
    struct FileID
    {
        FileID(const char* apName);

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    // src: PDB 1.10.155 (base, member, the constructor and its parameter); a private stand-in until include/ has it
    struct ID : public FileID
    {
        ID(const char* apName);

        unsigned int uiDir;  // 08
    };

    // src: PDB 1.10.155 (members, QName); a private stand-in until include/ has it
    class NameContext
    {
    public:
        const char* QName() const { return pName; }

        char cBuff[260];       // 000
        const char* pName;     // 108
    };

    // src: PDB 1.10.155 (member, the destructor)
    struct EntryBase
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x100)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();

        private:
            uint8_t unknown008[0x10];
        };

    private:
        uint8_t unknown000[0x100];
    };

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
        typedef Entry<typename Traits::DataType, CArgs> EntryType;
    };

    // src: PDB 1.10.155 (member, ReleaseEntryAction); a private stand-in until include/ has it
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (member, Push); a private stand-in until include/ has it
    template <class EntryType>
    struct EntryQueue
    {
        void Push(EntryType* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (members, Push and its parameters)
    template <class EntryType, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(EntryType* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<EntryType> Buckets[BucketCount];  // 000
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (base, ReleaseQueue, Release and QueueRelease with their parameters)
    template <class Traits>
    struct EntryDBBase : protected EntryDBBaseUtil
    {
        void Release(typename Traits::EntryType* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                QueueRelease(apEntry);
        }

        void QueueRelease(typename Traits::EntryType* apEntry) { ReleaseQueue.Push(apEntry, 31); }

        uint8_t unknown010[0x1005f0];
        EntryBucketQueue<typename Traits::EntryType, 32> ReleaseQueue;  // 100600
        uint8_t unknown100908[0x78];
    };

    // src: PDB 1.10.155 (bases, the handle type name is ours); a private stand-in until include/ has it
    template <class Traits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };

    // src: PDB 1.10.155 (members, the constructors, the destructor, GetPtr, Release and their parameters)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
        ~RHandleType() { Release(pEntry); }

        static void Release(EntryType* apEntry)
        {
            if (apEntry)
                BSTSingletonSDMBase_pinstanceS_BSMaterialDB->Release(apEntry);
        }

        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };
}

namespace BSMaterialDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef BSShaderData* DataType;
        struct ArgsType;
    };

    // src: PDB 1.10.155 (base, the constructor and its parameter, the destructor); a private stand-in until include/ has it
    class NameContext : public BSResource::NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();
    };

    // src: PC_PDB_2019 0x141c9cdb0 (Request and its parameters); a private stand-in until include/ has it
    BSResource::ErrorCode Request(const BSResource::ID& arID,
                                  BSResource::RHandleType<BSResource::Entry<BSShaderData*,
                                                                            BSResource::EntryDBTraits<DBTraits,
                                                                                                    BSResource::EntryDB<DBTraits> >::CArgs>,
                                                          BSResource::EntryDB<DBTraits> >& arHandle,
                                  bool abBusy, unsigned int auiPriority);
}


// src: PDB 1.10.155 (class BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    const T* operator->() const { return this->pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin, end, operator[], Add and AddUninitialized
// with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(amValue));
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};



// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry with its constructors and its members, Add with its parameters, the
// members); the handle type name is ours
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename TEntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName) : Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xFFFFFFFF) {}
        HandleEntry(HandleEntry&& arEntry) : Handle(std::move(arEntry.Handle)), Name(std::move(arEntry.Name)), NextBusy(arEntry.NextBusy) { arEntry.NextBusy = 0xFFFFFFFF; }

        HandleType Handle;      // 00
        BSFixedString Name;     // 08
        unsigned int NextBusy;  // 10
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
    {
        if (amHandle.GetPtr())
        {
            const unsigned int uiIndex = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));
            if (abBusy)
            {
                ++uiBusyCount;
                HandlesA[uiIndex].NextBusy = BusyList;
                BusyList = uiIndex;
            }
        }
    }

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    // src: PDB 1.10.155 (base, member)
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>
    {
    public:
        virtual void DoRequestHandles();

    private:
        BSTArray<BSFixedString, BSTArrayHeapAllocator> MaterialsToLoadA;  // b8
    };

    // src: PC_PDB_2019 0x14128e4d0
    void NewInventoryMenuItemMaterialSwapMaterialLoadTask::DoRequestHandles()
    {
        for (BSTArrayIterator<BSFixedString> iter = MaterialsToLoadA.begin(), iterEnd = MaterialsToLoadA.end(); iter != iterEnd; ++iter)
        {
            HandleType materialHandle;
            BSMaterialDB::NameContext ctx(iter->QString());
            BSResource::ID id(ctx.QName());
            const BSResource::ErrorCode eError = BSMaterialDB::Request(id, materialHandle, true, 1);
            if (eError == BSResource::EC_BUSY || eError == BSResource::EC_NONE)
                Add(std::move(materialHandle), eError == BSResource::EC_BUSY, BSFixedString());
        }
    }
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_DoRequestHandles
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14128e7d0  game/interface/Inventory3DManager.cpp:1670
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_DoOnCollectionFinished {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14128e7d0 (function name)
// src: PDB 1.10.155 (class, base, member, method, enumerator and template parameter names, layouts; untouched ranges are
// gaps named by their offset)

// src: PDB 1.10.155 (member, Get, the value member)
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiTexture;
class BSShaderData;
class BSShaderProperty;

// src: PDB 1.10.155 (virtual slots 2 to 39)
// src: PDB 1.10.155 (enumerators)
class BSShaderProperty
{
public:
    enum TextureTypeEnum
    {
        TEXTYPE_DIFFUSE = 0,
        TEXTYPE_BASE = 0,
        TEXTYPE_NORMAL = 1,
        TEXTYPE_GLOSS = 1,
        TEXTYPE_GLOW = 2,
        TEXTYPE_HAIR_LAYER = 2,
        TEXTYPE_HEIGHT = 3,
        TEXTYPE_LOOKUP = 3,
        TEXTYPE_ENV = 4,
        TEXTYPE_WRINKLES = 5,
        TEXTYPE_MULTILAYER = 6,
        TEXTYPE_SMOOTHSPEC = 7,
        TEXTYPE_DISPLACEMENT = 8,
        TEXTYPE_NOISE = 9,
        TEXTYPE_COUNT = 10
    };
};

template <class T>
class NiPointer;

namespace BSResource
{
    template <class Traits>
    class EntryDB;

    // src: PDB 1.10.155 (the CArgs member type)
    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (member, QCtrl)
    struct EntryBase
    {
        unsigned int QCtrl() const { return Ctrl.Get(); }

        uint8_t unknown000[0xC];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[8];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry<T, Args>* pNext;  // 18
        T Data;                 // 20
    };

    // src: PDB 1.10.155 (member, operator!, operator->)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        EntryType* GetPtr() const { return pEntry; }
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };

    // src: PDB 1.10.155 (function name and parameter): whether the handle's entry holds its data
    template <class EntryType, class Database>
    bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & RS_MASK;
            bAvailable = uiState == RS_AVAILABLE || uiState == RS_RELEASING;
        }
        return bAvailable;
    }
}

namespace BSTextureDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (virtual slots 40 to 44)
class BSTextureSet : public NiObject
{
public:
    virtual const BSFixedString& GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum aeTextureType) const = 0;
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType) const = 0;
    virtual void GetTexture(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                                            BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                                                                    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                                        BSResource::EntryDB<BSTextureDB::DBTraits> >&,
                            BSShaderProperty::TextureTypeEnum aeTextureType, NiPointer<NiTexture>& arTexture, bool abLoad) const;
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aeTextureType, NiPointer<NiTexture>& arTexture, bool abLoad) const = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType, const char* apName) = 0;
};

// src: PDB 1.10.155 (base, member; the size, 0x60)
class BSShaderTextureSet : public BSTextureSet
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aeTextureType) const;

    BSFixedString pTextureNames[10];  // 10
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};


// src: PDB 1.10.155 (base, the member at 0x1d0; the size, 0x1e0)
class BSShaderData : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x1cc];
    NiPointer<BSShaderTextureSet> spTextureSet;  // 1d0
    uint8_t unknown1d8[8];
};

namespace BSMaterialDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef BSShaderData* DataType;
        struct ArgsType;
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (the data type name is ours)
    struct DBTraits
    {
        typedef NiPointer<NiTexture> DataType;
        struct ArgsType;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (the handle type name is ours)
    template <class Traits>
    class EntryDB
    {
    public:
        typedef RHandleType<Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> >
            HandleType;
    };
}

// src: PDB 1.10.155 (class template, member, the copy constructor, the destructor, the comparison, the dereference
// and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template, base, the copy constructor, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: begin and end)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};


// src: PDB 1.10.155 (base, the virtual destructor, member; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();

    void QueueMe();

protected:
    uint8_t unknown040[0x8];
    NiPointer<QueuedFile> spParent;  // 48
    uint8_t unknown050[0x10];
};

namespace BSResource
{
    // src: PDB 1.10.155 (the nested notification class)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();

        private:
            uint8_t unknown008[0x10];
        };
    };
}

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

protected:
    unsigned int uiBusyCount;  // 78
    uint8_t unknown07c[0xC];
};

// src: PDB 1.10.155 (base, the nested handle entry and its members, the members); a private stand-in until include/ has it
template <class TEntryDB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct HandleEntry
    {
        typename TEntryDB::HandleType Handle;  // 00
        BSFixedString Name;                    // 08
        unsigned int NextBusy;                 // 10
    };

protected:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;  // 88
    unsigned int BusyList;                             // b0
};

namespace nsInventory3DManager
{
    class NewInventoryMenuItemMaterialSwapTextureLoadTask;

    // src: PDB 1.10.155 (base, member)
    class NewInventoryMenuItemMaterialSwapMaterialLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>
    {
    public:
        virtual void DoOnCollectionFinished();

    private:
        BSTArray<BSFixedString, BSTArrayHeapAllocator> MaterialsToLoadA;  // b8
    };

    // src: PDB 1.10.155 (base, AddTexture and its parameters)
    class NewInventoryMenuItemMaterialSwapTextureLoadTask
        : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
    {
    public:
        void AddTexture(const char* apName, bool abIsBase);
    };

    void NewInventoryMenuItemMaterialSwapMaterialLoadTask::DoOnCollectionFinished()
    {
        NewInventoryMenuItemMaterialSwapTextureLoadTask* pParent =
            static_cast<NewInventoryMenuItemMaterialSwapTextureLoadTask*>(spParent.getPtr());
        for (BSTArrayIterator<HandleEntry> iter = HandlesA.begin(), iterEnd = HandlesA.end(); iter != iterEnd; ++iter)
        {
            NiPointer<BSShaderTextureSet> spTextureSet =
                BSResource::QAvailable(iter->Handle) && iter->Handle->QData() ? iter->Handle->QData()->spTextureSet
                                                                              : NiPointer<BSShaderTextureSet>();
            if (spTextureSet)
            {
                for (unsigned int uiTextureType = 0; uiTextureType < BSShaderProperty::TEXTYPE_COUNT; ++uiTextureType)
                {
                    bool abIsBase = false;
                    if (uiTextureType == BSShaderProperty::TEXTYPE_DIFFUSE || uiTextureType == BSShaderProperty::TEXTYPE_HEIGHT)
                        abIsBase = true;
                    const char* apTextureName = spTextureSet->GetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(uiTextureType));
                    if (apTextureName && apTextureName[0])
                        pParent->AddTexture(apTextureName, abIsBase);
                }
            }
        }
        pParent->QueueMe();
    }
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapMaterialLoadTask_DoOnCollectionFinished
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14128e9b0  game/interface/Inventory3DManager.cpp:133
namespace ns_nsInventory3DManager_CalcWorldBound {
class NiNode;
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &o) {
    float r = o.radius;
    center = o.center;
    radius = r;
    return *this;
  }
};
class NiAVObject {
public:
  virtual void a0();
  virtual void a1();
  virtual void a2();
  virtual void a3();
  virtual NiNode *IsNode();
  virtual void a5();
  virtual void a6();
  virtual void a7();
  virtual void a8();
  virtual void a9();
  virtual void a10();
  virtual void a11();
  virtual void a12();
  virtual void a13();
  virtual void a14();
  virtual void a15();
  virtual void a16();
  virtual void a17();
  virtual void a18();
  virtual void a19();
  virtual void a20();
  virtual void a21();
  virtual void a22();
  virtual void a23();
  virtual void a24();
  virtual void a25();
  virtual void a26();
  virtual void a27();
  virtual void a28();
  virtual void a29();
  virtual void a30();
  virtual void a31();
  virtual void a32();
  virtual void a33();
  virtual void a34();
  virtual void a35();
  virtual void a36();
  virtual void a37();
  virtual void a38();
  virtual void a39();
  virtual void a40();
  virtual void a41();
  virtual void a42();
  virtual void a43();
  virtual void a44();
  virtual void a45();
  virtual void a46();
  virtual void a47();
  virtual void a48();
  virtual void a49();
  virtual void a50();
  virtual void UpdateWorldBound();

  char pad08[0xa8];
  NiBound bound;
};
class NiNode : public NiAVObject {
public:
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool first);
  virtual void n59();
  virtual void n60();
  virtual void DetachChild(NiAVObject *child);
};

struct NiUpdateData {
  float time;
  NiCamera* a;
  void *b;
  unsigned flags;
  NiUpdateData() : time(0), a(0), b(0), flags(0) {}
};

class ScrapHeap;
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct Entry {
  NiAVObject *key;
  NiNode *value;
  Entry *next;
};
extern Entry BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
extern void BSTScatterTableBase_dtor_NiAVObject_NiNode(void *table);
void ProcessForwardableRequest(void *, void *);

struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  ~ScatterBase() { BSTScatterTableBase_dtor_NiAVObject_NiNode(this); }
};
struct ScatterTable {
  void *pad00;
  ScatterBase table;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Closure {
  ScatterTable &objsToIgnore;
};
extern void BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(NiAVObject *apObject, Closure &arFunc);

// src: PC_PDB_2019 0x14128e9b0
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound) {
  if (!apObject)
    return;
  if (apObject->IsNode()) {
    ScatterTable objsToIgnore;
    objsToIgnore.table.sentinel = &BSTScatterTableKernel_deadbeef_NiAVObject_NiNode;
    objsToIgnore.table.capacity = 0;
    objsToIgnore.table.freeList = 0;
    objsToIgnore.table.freeCount = 0;
    objsToIgnore.table.allocator = GetMemoryManager().GetThreadScrapHeap();
    objsToIgnore.table.entries = 0;
    Closure fn = {objsToIgnore};
    BSVisit_TraverseScenegraphAVObjects_lambda_e8e2c18f(apObject, fn);
    ScatterBase &t = objsToIgnore.table;
    if (t.capacity != t.freeList) {
      Entry *first = 0, *bound = 0;
      if (t.entries) {
        bound = t.entries + t.capacity;
        first = Seek(t.entries, bound);
      }
      Cursor iter;
      iter.p = first;
      iter.limit = bound;
      Entry *limit = iter.limit;
      Entry *end = t.entries ? t.entries + t.capacity : 0;
      for (; iter.p != end;) {
        iter.p->value->DetachChild(iter.p->key);
        do {
          ++iter.p;
        } while (IsEmpty(iter.p, limit));
      }
      NiUpdateData data;
      ProcessForwardableRequest(apObject, &data);
      apObject->UpdateWorldBound();
      arBound = apObject->bound;
      Entry *first2 = 0, *bound2 = 0;
      if (t.entries) {
        bound2 = t.entries + t.capacity;
        first2 = Seek(t.entries, bound2);
      }
      Cursor iter2;
      iter2.p = first2;
      iter2.limit = bound2;
      Entry *limit2 = iter2.limit;
      Entry *end2 = t.entries ? t.entries + t.capacity : 0;
      for (; iter2.p != end2;) {
        iter2.p->value->AttachChild(iter2.p->key, true);
        do {
          ++iter2.p;
        } while (IsEmpty(iter2.p, limit2));
      }
      ProcessForwardableRequest(apObject, &data);
    } else {
      arBound = apObject->bound;
    }
  } else {
    arBound = apObject->bound;
  }
}
}
}   // namespace ns_nsInventory3DManager_CalcWorldBound

// @f4 0x141291210  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_08ce4627 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T>
static inline void Append(BSTArray<T,BSTArrayHeapAllocator>& array, const T& item) {
    unsigned index;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        index = array.AddUninitialized(functor, array.capacity, sizeof(T));
    }
    T* slot = index == ~0u ? 0 : static_cast<T*>(array.data) + index;
    if (slot)
        new (slot) T(item);
}

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemapIndex;
    };
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapMaterialLoadTask {
public:
    char loadTaskState[0xb8];
    BSTArray<BSFixedString,BSTArrayHeapAllocator> MaterialsToLoadA;
};
}

// The callback reads its captured load task and appends the replacement material.
struct CollectMaterial {
    nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* task;
    void operator()(const BSFixedString&, const BGSMaterialSwap::Entry& entry) const {
        Append(task->MaterialsToLoadA, entry.material);
    }
};

template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K,V,S> Entry;
};

template<class Traits>
class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    unsigned policy, capacity, freeCount, freeOffset;
    Entry* sentinel;
    char allocatorState[8];
    Entry* pTable;

    struct Iterator {
        Entry* current;
        Entry* end;
        Iterator() : current(0), end(0) {}
        static bool AtOccupiedOrEnd(Entry* current, Entry* end) {
            return current >= end || current->pNext;
        }
        void Begin(Entry* first, Entry* last) {
            current = first;
            end = last;
            while (!AtOccupiedOrEnd(current, end))
                ++current;
        }
        void operator++() {
            do {
                ++current;
            } while (current < end && !current->pNext);
        }
    };
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage> MaterialEntry;
typedef BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<MaterialEntry>,8> MaterialTraits;
// The callback takes the captured load task by address and reads each entry's replacement material.
// src: PC_PDB_2019 0x141291210
template<> template<>
void BSTScatterTableBase<MaterialTraits>::ForEachImpl<CollectMaterial>(const CollectMaterial& aFunctor) const {
    Iterator it;
    if (pTable)
        it.Begin(pTable, pTable + capacity);
    Entry* last = pTable ? pTable + capacity : 0;
    for (; it.current != last; ++it)
        aFunctor(it.current->key, it.current->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_08ce4627
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412931d0  game/interface/Inventory3DManager.h:311
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_ctor {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412931d0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)


// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (the priorities)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};



// src: PDB 1.10.155 (the nested notification class, its virtual destructor; the size, 0x18)
namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();

    private:
        uint8_t unknown008[0x10];
    };
};

template <class Traits>
class EntryDB;
}

namespace BSTextureDB
{
struct DBTraits;
}

namespace BSModelDB
{
struct DBTraits;
}

// src: PDB 1.10.155 (bases, the constructor and its parameters; the size, 0x88); a private stand-in until include/
// has it
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

private:
    uint8_t unknown078[0x10];
};

// src: PDB 1.10.155 (base, members, the nested handle entry, the constructor and its parameters); the constructor with
// the body of the game's own copy 0x141292a10; a private stand-in until include/ has it
template <class DB, unsigned int HandleCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct HandleEntry
    {
        uint64_t unknown000[0x3];
    };

    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abPausable),
          BusyList(0xFFFFFFFF)
    {
    }

private:
    BSTSmallArray<HandleEntry, HandleCount> HandlesA;
    unsigned int BusyList;
};

// src: PDB 1.10.155 (member, the default constructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

private:
    T* m_pObject;
};

template <class, class>
struct BSTTuple;

namespace nsInventory3DManager
{
// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class NewInventoryMenuItemLoadTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>
{
};

class NewInventoryMenuItemMaterialSwapMaterialLoadTask;

// src: PDB 1.10.155 (base, members, the constructor and its parameter); a private stand-in until include/ has it
class NewInventoryMenuItemMaterialSwapTextureLoadTask
    : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>
{
public:
    NewInventoryMenuItemMaterialSwapTextureLoadTask(NewInventoryMenuItemLoadTask* apParent);

private:
    BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator> TexturesToLoadA;
    NiPointer<NewInventoryMenuItemMaterialSwapMaterialLoadTask> spMaterialTask;
};

// The material swap's texture load task, queued at the middle priority under the item's load task: no textures to
// load and no material task yet.
NewInventoryMenuItemMaterialSwapTextureLoadTask::NewInventoryMenuItemMaterialSwapTextureLoadTask(
    NewInventoryMenuItemLoadTask* apParent)
    : BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>(IO_TASK_PRIORITY_MID, apParent, true)
{
}
}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141293780  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSMaterialDB_1 {
class BSShaderData;

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x141293780
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSMaterialDB_1

// @f4 0x1412937e0  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSTextureDB_1 {
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x1412937e0
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::~HandleEntry() {}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSTextureDB_1

// @f4 0x1412943a0  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_Add_BSMaterialDB_1 {

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412943a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_Add_BSMaterialDB_1

// @f4 0x1412944a0  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_1_Add {
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<24> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x1412944a0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_1_Add

// @f4 0x1412946e0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSTextureDB_24 {
// src: PDB 1.10.155

extern "C" void BSFixedString_ctor_3(void* dst, void* src);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct MoveHandle {
    void* p;
    __forceinline MoveHandle(MoveHandle&& o) : p(o.p) { o.p = 0; }
};

struct BSFixedStringMove {
    const char* s;
    __forceinline BSFixedStringMove(BSFixedStringMove&& o) { BSFixedString_ctor_3(this, &o); }
};

namespace BSTextureDB { struct DBTraits {}; }
namespace BSResource { template <class T> class EntryDB {}; }

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        MoveHandle pHandle;
        BSFixedStringMove name;
        uint32_t flags;
        __forceinline HandleEntry(HandleEntry&& o)
            : pHandle(static_cast<MoveHandle&&>(o.pHandle)),
              name(static_cast<BSFixedStringMove&&>(o.name)),
              flags(o.flags) {
            o.flags = 0xffffffffu;
        }
    };
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
};

struct LocalFunctor {
    void* vftable;
    BSTSmallArrayHeapAllocator<24>* allocator;
    __forceinline LocalFunctor(BSTSmallArrayHeapAllocator<24>* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
};

template <>
uint32_t BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(
    BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&& amValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), GetCapacity(), sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry));
    }
    ::new (static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry*>(GetData()) + idx)
        BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry(
            static_cast<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry&&>(amValue));
    return idx;
}
}   // namespace ns_BSTArray_Add_BSTextureDB_24

// @f4 0x1412947a0  game/interface/Inventory3DManager.h:315
namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_AddTexture {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A texture name and whether it is sRGB.  src: PC_PDB_2019 (BSTTuple<BSFixedString,bool>)
struct Unknown_Texture {
    Unknown_Texture(const BSFixedString& name, bool sRGB) : first(name), second(sRGB) {}
    Unknown_Texture(Unknown_Texture&& other)
        : first(static_cast<BSFixedString&&>(other.first)), second(other.second)
    {
    }

    BSFixedString first;
    bool second;
};

// A BSTArray<BSTTuple<BSFixedString,bool>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TexturesToLoadA)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(Unknown_Texture&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Texture));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Texture*>(data) + index) Unknown_Texture(static_cast<Unknown_Texture&&>(item));
        return index;
    }
};

// A BSTSmallArray of one resource handle entry.  src: PC_PDB_2019 (HandlesA)
struct Unknown_Handles {
    uint32_t capacityAndFlag;
    void* data;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t size;
};

namespace nsInventory3DManager {

// A queued load of the textures of a material swap.  src: PC_PDB_2019 0x1412947a0 (class layout)
class NewInventoryMenuItemMaterialSwapTextureLoadTask {
public:
    void AddTexture(const char* apTextureName, bool asRGB);

    // BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1> (QueuedFile at 0x00)
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
    // BSResource::IEntryDB::PostFlushNotify at 0x60
    void* postFlushVtable;
    uint32_t State;
    void* pNext;
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    bool bWarnOnError;
    Unknown_Handles HandlesA;
    uint32_t BusyList;
    Unknown_Array TexturesToLoadA;
    void* spMaterialTask;
};

// src: PC_PDB_2019 0x1412947a0
void NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture(const char* apTextureName, bool asRGB)
{
    TexturesToLoadA.Add(Unknown_Texture(BSFixedString(apTextureName), asRGB));
}

}
}   // namespace ns_nsInventory3DManager_NewInventoryMenuItemMaterialSwapTextureLoadTask_AddTexture

// @f4 0x141294ab0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSMaterialDB_1 {
class BSShaderData;

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294ab0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSMaterialDB_1

// @f4 0x141294b80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTextureDB_1 {
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141294b80
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<24> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTextureDB_1

// @f4 0x141294da0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSMaterialDB_1 {
namespace BSMaterialDB { struct DBTraits; }

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_BSShaderData(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x100700];
    struct {
        ReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push_BSShaderData(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry MaterialHandleEntry;

template <>
// src: PC_PDB_2019 0x141294da0
void BSTArray<MaterialHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    MaterialHandleEntry* items = static_cast<MaterialHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    MaterialHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~MaterialHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSMaterialDB_1

// @f4 0x141294e40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTextureDB_1 {
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct TextureReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_NiTexture(TextureReleaseQueue* queue, BSResource::EntryBase* entry);
struct TextureReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        TextureReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            BSResource_EntryQueue_Push_NiTexture(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern TextureReleaseState* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection;

template <unsigned int Count>
class BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, Count> {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    TextureReleaseState* state = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 63);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry TextureHandleEntry;

template <>
// src: PC_PDB_2019 0x141294e40
void BSTArray<TextureHandleEntry, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    TextureHandleEntry* items = static_cast<TextureHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    TextureHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~TextureHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTextureDB_1

// @f4 0x141294ee0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESBoundObject : public TESForm {};
class AlchemyItem : public TESBoundObject {};
class BGSCreatedObjectManager {
public:
    class BSTCreatedObjectSmartPointerPolicy;
};
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern bool TESForm_IsCreated(const TESForm*);
extern void BGSCreatedObjectManager_DecrementRef(BGSCreatedObjectManager*, AlchemyItem*);

template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* form = pPtr;
        if (form && TESForm_IsCreated(form) && form->cFormType == 0x30)
            BGSCreatedObjectManager_DecrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, static_cast<AlchemyItem*>(form));
    }
};


struct BaseLoadedInventoryModel {
    BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy> spItemBase;
    TESBoundObject* pModelObj;
    NiPointer<NiAVObject> spModel;
    float PanMinima[2], PanMaxima[2];
    float fInitialDistance, fBoundRadius, HorizontalBound, VerticalBound, VerticalBoundOffset;
    ~BaseLoadedInventoryModel() {
        if (pModelObj && pModelObj->TestFlag(14))
            delete pModelObj;
    }
};

struct LoadedInventoryModel : BaseLoadedInventoryModel {
    unsigned char LocationRotationInterp[72];
    NiNode* pLightOffsetNode;
    unsigned __int64 ItemHash;
    NiCamera* pRenderCamera;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141294ee0
void BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    LoadedInventoryModel* first = static_cast<LoadedInventoryModel*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++first)
        first->~LoadedInventoryModel();
}
}   // namespace ns_BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_DestructItems

// @f4 0x142ac9f40  game/interface/Inventory3DManager.cpp:61
namespace ns_init_bShowInventory3D {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace ns_init_bShowInventory3D

// @f4 0x142ac9fc0  game/interface/Inventory3DManager.cpp:892
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);

// @f4 0x142aca030  game/interface/Inventory3DManager.cpp:94
namespace ns_init_fInventory3DBoundRadiusScale {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace ns_init_fInventory3DBoundRadiusScale

// @f4 0x142aca0a0  game/interface/Inventory3DManager.cpp:66
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);

// @f4 0x142aca650  game/interface/Inventory3DManager.cpp:83
namespace ns_init_fInventory3DItemScreenPosY {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace ns_init_fInventory3DItemScreenPosY

// @f4 0x142aca6c0  game/interface/Inventory3DManager.cpp:89
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);

// @f4 0x142aca730  game/interface/Inventory3DManager.cpp:85
namespace ns_init_fInventory3DItemZoomSpeed {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace ns_init_fInventory3DItemZoomSpeed

// @f4 0x142bf2650
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);

// @f4 0x142bf2690
namespace ns_atexit_fInventory3DBoundRadiusMult {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace ns_atexit_fInventory3DBoundRadiusMult

// @f4 0x142bf26d0
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);

// @f4 0x142bf2710
namespace ns_atexit_fInventory3DItemPosX {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace ns_atexit_fInventory3DItemPosX

// @f4 0x142bf2750
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);

// @f4 0x142bf2790
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);

// @f4 0x142bf27d0
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);

// @f4 0x142bf2810
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);

// @f4 0x142bf2850
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);

// @f4 0x142bf2890
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);

// @f4 0x142bf28d0
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);

// @f4 0x142bf2910
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);

// @f4 0x142bf2950
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);

// @f4 0x142bf2990
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);

// @f4 0x142bf29d0
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);

// @f4 0x142bf2a10
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);

// @f4 0x142bf2a50
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);

// @f4 0x142bf2a90
namespace ns_atexit_fInventory3DItemZoomScale {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace ns_atexit_fInventory3DItemZoomScale

// @f4 0x142bf2ad0
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);

// @f4 0x142bf2b10
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);

// @f4 0x142bf2b50
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);

// @f4 0x142bf2b90
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);

// @f4 0x142bf2bd0
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);

// @f4 0x142bf2c10
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);

// @f4 0x142bf2c50
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);

// @f4 0x142bf2c90
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);

// @f4 0x142bf2cd0
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);

// @f4 0x142bf2d10
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);

// @f4 0x142bf2d50
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);

// @f4 0x142bf2d90
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);

// @f4 0x142bf2dd0
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);

// @f4 0x142bf2e10
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);

// @f4 0x142bf2e50
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);

// @f4 0x142bf2e90
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);

// @f4 0x142bf2ed0
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);

// @f4 0x142bf2f10
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);

// @f4 0x142bf2f50
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);

// @f4 0x142bf2f90
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);

// @f4 0x142bf2fd0
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);

// @f4 0x142bf3010
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);

// @f4 0x142bf3050
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);

// @f4 0x142bf3090
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);

// @f4 0x142bf30d0
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);

// @f4 0x142bf3110
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);

// @f4 0x142bf3150
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);

// @f4 0x142bf3190
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);

// @f4 0x142bf31d0
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);

// @f4 0x142bf3210
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);

// @f4 0x142bf3250
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);

// @f4 0x142bf3290
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);

// @f4 0x142bf32d0
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
