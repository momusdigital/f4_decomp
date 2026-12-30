// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray.h"
#include "shared/HandleManager.h"

// @f4 0x1403e0090  shared/tesforms/world/TESObjectCELL_Reference.cpp:1225
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// MATCH (0 rows) under /O2 /GS- /MD /GR /fp:fast
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct NonReentrantSpinWait
{
    NonReentrantSpinWait() : uiCount(0) {}
    void operator()()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    unsigned int uiCount;
};

template<>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    static void Lock(BSNonReentrantSpinLock& arLock)
    {
        NonReentrantSpinWait kWait;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
        {
            kWait();
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

extern __declspec(thread) unsigned int etMemContextS;

struct AutoMemoryContext
{
    explicit AutoMemoryContext(unsigned int auiContext) : uiOldContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }
    ~AutoMemoryContext()
    {
        etMemContextS = uiOldContext;
    }
    unsigned int uiOldContext;
};

template<int IndexBitCount, int AgeBitCount> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21, 5>
{
public:
    static const BSUntypedPointerHandle<21, 5> hNull;
    unsigned int iBits;
};

template<class ReferencedObject, class HandleType> class BSPointerHandle : public HandleType
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleType(arOther) {}
    BSPointerHandle(const HandleType& arOther) : HandleType(arOther) {}
};

class TESObjectREFR;
class TESObjectCELL;
class Actor;
class PlayerCharacter;
class TESBoundObject;
class TESObjectLIGH;
class TES;
class ExtraDataList;
class BSExtraData;
class BGSPrimitive;
class BGSPrimitivePlane;
class BGSPrimitiveBox;
class BSMultiBound;
class BSMultiBoundShape;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSOcclusionPlane;
class BSOcclusionBox;
class BSPortal;
class BSPortalGraph;
class BSPortalSharedNode;
class NiObjectNET;
class NiAVObject;
class NiNode;
class BSFadeNode;
class BSXFlags;
class BSAnimationGraphManager;
class PortalLinkedRefData;
struct LOADED_REF_DATA;
struct LOADED_CELL_DATA;

template<class ReferencedObject, class ManagerType> class BSPointerHandleManagerInterface
{
public:
    typedef ReferencedObject ObjectType;
    static BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> > CreateHandle(ReferencedObject* apObject);
    // proven body, kept copy 0x14000aac0
    static BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> > GetHandle(ReferencedObject* apPtr)
    {
        if (apPtr && !(apPtr->m_uiRefCount & 0x3ff))
            return BSUntypedPointerHandle<21, 5>::hNull;
        return CreateHandle(apPtr);
    }
    static bool GetSmartPointer(const BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<ReferencedObject>& arspRef);
    static bool GetSmartPointer(BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<ReferencedObject>& arspRef);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template<class TManagerInterface> class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    // proven body, kept copy 0x14000a0b0
    BSPointerHandleSmartPointer(const BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
    // proven body, kept copy 0x1400ac920
    BSPointerHandleSmartPointer& operator=(ObjectType* apObject)
    {
        NiPointer<ObjectType>::operator=(apObject);
        return *this;
    }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiVal, unsigned int auiSeed);
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<class T> class BSAnimationGraphManagerPtr
{
public:
    BSAnimationGraphManagerPtr() : pObject(nullptr) {}
    ~BSAnimationGraphManagerPtr()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->m_uiRefCount)) == 0)
            delete p;
    }
    T* pObject;
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    unsigned int m_uiRefCount;
};

template<class T, class Allocator> class BSTArray
{
public:
    unsigned int Add(T&& arItem);
    Allocator kAllocator;
    BSTArrayBase kBase;
};

class NiObject : public NiRefObject
{
public:
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    uint64_t pad010[4];
};

class NiAVObject : public NiObjectNET
{
public:
    static void* operator new(size_t auiSize);
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot0a();
    virtual void vslot0b();
    virtual void vslot0c();
    virtual void vslot0d();
    virtual void vslot0e();
    virtual void vslot0f();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot1a();
    virtual void vslot1b();
    virtual void vslot1c();
    virtual void vslot1d();
    virtual void vslot1e();
    virtual void vslot1f();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot2a();
    virtual void vslot2b();
    virtual void vslot2c();
    virtual void SetAppCulled(bool abCulled);
    virtual void vslot2e();
    virtual void vslot2f();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    struct FlagsWrap { uint64_t uiFlags; void Set(uint64_t m) { uiFlags |= m; } bool Get14() const { return ((uiFlags >> 14) & 1) != 0; } };
    bool GetFlag14() const { return kFlags.Get14(); }

    uint8_t pad030[0x8c];
    float fRadius;
    uint8_t pad0c0[0x48];
    FlagsWrap kFlags;
    uint8_t pad110[0x0c];
    uint8_t cLodLevel;
    uint8_t pad11d[0x03];
};

class NiNode : public NiAVObject
{
public:
    uint8_t pad120[0x08];
    NiNode** pChildren;
    uint16_t usChildrenAlloc;
    uint16_t usChildrenSize;
    uint32_t pad134;
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t pad120[0x80];
    float fCurrentFade;
    float fCurrentFade2;
    uint8_t pad1a8[0x0c];
    float fCurrentFade3;
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot0a();
    virtual void vslot0b();
    virtual void vslot0c();
    virtual void vslot0d();
    virtual void vslot0e();
    virtual void vslot0f();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot1a();
    virtual void vslot1b();
    virtual void vslot1c();
    virtual void vslot1d();
    virtual void vslot1e();
    virtual void vslot1f();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot2a();
    virtual void vslot2b();
    virtual void vslot2c();
    virtual void vslot2d();
    virtual void vslot2e();
    virtual void vslot2f();
    virtual void SetCenter(const NiPoint3& arCenter);
};

class BSMultiBound
{
public:
    BSMultiBound();
    void SetShape(BSMultiBoundShape* apShape) { spShape = apShape; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiNode
{
public:
    void SetMultiBound(BSMultiBound* apMultiBound);
    uint8_t pad138[0x08];
    BSMultiBound* pMultiBound;
};

class BSPointerAllocator
{
public:
    void* Allocate();
    unsigned int uiCount;
};

struct PortalListNode
{
    PortalListNode* pNext;
    PortalListNode* pPrev;
    BSPortal* pItem;
};

class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    BSMultiBoundRoom();
    uint8_t pad148[0x08];
    PortalListNode* pPortalHead;
    PortalListNode* pPortalTail;
    BSPointerAllocator kPortalAlloc;
    uint8_t pad164[0x4c];
};

class BSOcclusionShape : public NiObject
{
public:
    void SetRotation(const NiMatrix3& arRot);
    void SetCenter(const NiPoint3& arCenter)
    {
        kCenter = arCenter;
        bDirty = true;
    }
    NiPoint3 kCenter;
    uint8_t pad01c[0x38];
    bool bDirty;
    uint8_t pad055[0x0b];
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    void SetHalfExtents(const NiPoint2& arDim)
    {
        bDirty = true;
        kHalfExtents = arDim;
    }
    NiPoint2 kHalfExtents;
    uint8_t pad068[0xc8];
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    void SetHalfExtents(const NiPoint3& arRadii)
    {
        kHalfExtents = NiPoint3(arRadii);
        bDirty = true;
    }
    NiPoint3 kHalfExtents;
    uint8_t pad06c[0xc4];
};

class BSPortalSharedNode;
class BSPortal : public BSOcclusionPlane
{
public:
    BSMultiBoundRoom* pRoom0;
    BSMultiBoundRoom* pRoom1;
};

class BSPortalSharedNode : public NiNode
{
public:
    BSPortalSharedNode(BSPortal* apPortal);
    uint8_t pad138[0x28];
};

class BSPortalGraph
{
public:
    void AddRoom(BSMultiBoundRoom* apRoom);
    void AddPortal(BSPortal* apPortal);
    uint8_t pad00[0x70];
    NiNode* pPortalSharedNode;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual BSMultiBoundShape* CreateMultiBoundShape(const NiPoint3& arAngle);
    unsigned int eType;
    NiPoint3 kRadii;
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual BSOcclusionPlane* MakeOcclusionPlane(); // +0x28
    virtual BSPortal* MakePortal();                 // +0x30
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual BSOcclusionBox* MakeOcclusionBox(const NiPoint3& arAngle); // +0x28
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    bool GetFlag10() const { return ((uiFlags >> 10) & 1) != 0; }
    uint8_t pad00[0x18];
    unsigned int uiFlags;
};

class BSExtraData
{
public:
    uint8_t pad00[0x20];
    float fValue;
};

class PortalLinkedRefData
{
public:
    ObjectRefHandle hRoom[2];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    TESObjectREFR* GetMultiBoundRef() const;
    BSOcclusionShape* GetOcclusionShape();
    void SetOcclusionShape(BSOcclusionShape* apShape);
    BSPortal* GetPortal();
    void SetPortal(BSPortal* apPortal);
    BSMultiBoundRoom* GetRoom();
    void SetRoom(BSMultiBoundRoom* apRoom);
    bool GetRoomIsMaster();
    ObjectRefHandle GetMasterRoom();
    PortalLinkedRefData* GetPortalLinkedRefData();
    BGSPrimitive* GetPrimitive() const;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManagerPtr<BSAnimationGraphManager>& aspAnimGraphMgr) const;
    // proven body, kept copy 0x1400d9800
    bool GetAnimationGraphManager(BSAnimationGraphManagerPtr<BSAnimationGraphManager>& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }
    bool HasAnimationGraphManager() const;
};

class TESForm
{
public:
    virtual ~TESForm();
    bool IsCreated() const;
    bool GetFormFlag13() const { return ((iFormFlags >> 13) & 1) != 0; }
    bool GetFormFlag14() const { return ((iFormFlags >> 14) & 1) != 0; }
    uint64_t SourceFiles_pArray;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk01b;
    unsigned int unk01c;
};

class TESBoundObject : public TESForm
{
public:
};

class TESObjectLIGH : public TESBoundObject
{
public:
    bool GetNoFlicker() const;
};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint16_t usFlags;
};

struct LOADED_CELL_DATA
{
    uint8_t pad00[0x168];
    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> FlightAvoidanceRefsA;
    uint8_t pad180[0x94];
    bool bDecalsDirty;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot0a();
    virtual void vslot0b();
    virtual void vslot0c();
    virtual void vslot0d();
    virtual void vslot0e();
    virtual void vslot0f();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot1a();
    virtual void vslot1b();
    virtual void vslot1c();
    virtual void vslot1d();
    virtual void vslot1e();
    virtual void vslot1f();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot2a();
    virtual void vslot2b();
    virtual void vslot2c();
    virtual void vslot2d();
    virtual void vslot2e();
    virtual void vslot2f();
    virtual void vslot30();
    virtual bool IsWater() const; // +0x188 (slot 0x31)
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot3a();
    virtual void vslot3b();
    virtual void vslot3c();
    virtual void vslot3d();
    virtual void vslot3e();
    virtual void vslot3f();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot4a();
    virtual void vslot4b();
    virtual void vslot4c();
    virtual void vslot4d();
    virtual void vslot4e();
    virtual void vslot4f();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual bool VSlot55() const; // +0x2a8 (slot 0x55)
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot5a();
    virtual void vslot5b();
    virtual void vslot5c();
    virtual void vslot5d();
    virtual void vslot5e();
    virtual void vslot5f();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void vslot65();
    virtual void vslot66();
    virtual void vslot67();
    virtual void vslot68();
    virtual void vslot69();
    virtual void vslot6a();
    virtual void vslot6b();
    virtual void vslot6c();
    virtual void vslot6d();
    virtual void vslot6e();
    virtual void vslot6f();
    virtual void vslot70();
    virtual void vslot71();
    virtual void vslot72();
    virtual void vslot73();
    virtual void vslot74();
    virtual void vslot75();
    virtual void vslot76();
    virtual void vslot77();
    virtual void vslot78();
    virtual void vslot79();
    virtual void vslot7a();
    virtual void vslot7b();
    virtual void vslot7c();
    virtual void vslot7d();
    virtual void vslot7e();
    virtual void vslot7f();
    virtual void vslot80();
    virtual void vslot81();
    virtual void vslot82();
    virtual void vslot83();
    virtual void vslot84();
    virtual void vslot85();
    virtual void vslot86();
    virtual void vslot87();
    virtual void vslot88();
    virtual void vslot89();
    virtual void vslot8a();
    virtual NiAVObject* Get3D() const;                  // +0x460 (overloads sit in reverse order in the vtable)
    virtual NiAVObject* Get3D(bool abFirstPerson) const; // +0x458
    virtual void vslot8d();
    virtual void vslot8e();
    virtual void vslot8f();
    virtual void vslot90();
    virtual void vslot91();
    virtual void vslot92();
    virtual void vslot93();
    virtual void vslot94();
    virtual void vslot95();
    virtual void vslot96();
    virtual void vslot97();
    virtual void vslot98();
    virtual void vslot99();
    virtual void vslot9a();
    virtual void vslot9b();
    virtual void vslot9c();
    virtual void vslot9d();
    virtual void vslot9e();
    virtual void vslot9f();
    virtual void vslota0();
    virtual void vslota1();
    virtual void vslota2();
    virtual void vslota3();
    virtual void vslota4();
    virtual void vslota5();
    virtual void vslota6();
    virtual void vslota7();
    virtual void vslota8();
    virtual void vslota9();
    virtual void vslotaa();
    virtual void vslotab();
    virtual void vslotac();
    virtual void vslotad();
    virtual void vslotae();
    virtual void vslotaf();
    virtual void vslotb0();
    virtual void vslotb1();
    virtual void vslotb2();
    virtual void vslotb3();
    virtual void vslotb4();
    virtual void vslotb5();
    virtual void* VSlotB6(); // +0x5b0 (slot 0xb6)

    bool IsDecalRef() const;
    bool GetVisibleDistant() const;
    static bool HasTimeControllers(NiAVObject* apObject, bool abCheckChildren);
    bool IsFlightAvoidanceArea() const;
    void RegisterWithPrecomputedVisibility() const;
    NiMatrix3& GetOrientation(NiMatrix3& arOut) const;
    bool IsMarker() const;
    void AttachSound(bool abAttach);
    void AddWaterRefToWaterSystem();
    ObjectRefHandle GetHandle();
    static BSMultiBoundRoom* GetMultiBoundRoom(ObjectRefHandle ahRef);
    bool CheckUsesExternalEmittance();

    uint8_t pad030[0x18];
    IAnimationGraphManagerHolder animGraphHolder; // +0x48
    uint8_t pad050[0x68];
    TESObjectCELL* pParentCell; // +0xb8
    NiPoint3 Angle; // +0xc0
    uint32_t pad0cc;
    NiPoint3 Location; // +0xd0
    uint32_t pad0dc;
    TESBoundObject* pObjectReference; // +0xe0
    uint64_t pad0e8;
    LOADED_REF_DATA* pLoadedData; // +0xf0
    uint64_t pad0f8;
    ExtraDataList* pExtraList; // +0x100
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
}

class TES
{
public:
    bool IsCoordInLoadedArea(const NiPoint3& arPos);
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnorebuffered);
};

class BGSLargeRefData
{
public:
    static bool IsLargeRef(TESObjectREFR* apRef);
    static bool ShouldAttachLargeRef(TESObjectREFR* apRef);
};

class BGSOpenCloseForm
{
public:
    static bool HasOnlyOpenCloseAnims(TESObjectREFR* apRef);
};

void ConfigureFadeNodeRange(BSFadeNode& arFadeNode, float afRange, bool abUnk);

class TESObjectCELL : public TESForm
{
public:
    enum CELLNODE
    {
        kCellNode_1 = 1,
        kCellNode_3 = 3,
        kCellNode_4 = 4,
        kCellNode_5 = 5,
        kCellNode_6 = 6,
        kCellNode_8 = 8,
        kCellNode_9 = 9
    };

    NiNode* Get3D() const;
    NiNode* GetChildNode(CELLNODE aeIndex) const;
    NiNode* LightMarkerNode() const;
    NiNode* SoundMarkerNode() const;
    BSPortalGraph* GetPortalGraph() const;
    static void QueueAttachChild(TESObjectREFR* apRef, NiNode* apNode, bool abUnk);
    static void UnqueueAttachChild(TESObjectREFR* apRef);
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
    void AddAnimatedRef(TESObjectREFR* apRef);
    void AddFlickeringLight(ObjectRefHandle ahRef);
    void AddEmittanceRef(ObjectRefHandle ahRef);
    void AddWaterRef(ObjectRefHandle ahRef);
    bool AddDecalRef(ObjectRefHandle ahRef);
    BSMultiBoundNode* GetMultiBoundNode(ObjectRefHandle ahRef);
private:
    void PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apNode, bool abUnk);
public:
    void AttachReference3D(TESObjectREFR* apRef, bool abOnTop, bool abQueueAttach);

    uint8_t pad020[0x20];
    unsigned short sCellFlags; // +0x40
    uint8_t pad042[0x8e];
    LOADED_CELL_DATA* pLoadedData; // +0xd0
};

struct BSHandleEntry
{
    unsigned int uiFlags;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<TESObjectREFR>& arspRef)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
        unsigned int uiFlags = rEntry.uiFlags;
        if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arspRef = nullptr;
        }
    }
    else
    {
        arspRef = nullptr;
    }
    return arspRef != nullptr;
}

// @f4-second-body 0x14000ac90
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<TESObjectREFR>& arspRef)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
        unsigned int uiFlags = rEntry.uiFlags;
        if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
        {
            arspRef = nullptr;
        }
    }
    else
    {
        arspRef = nullptr;
    }
    return arspRef != nullptr;
}

namespace
{
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);
        NiPointer<NiNode> spNode;
    };

    struct QueuedAttachEntry
    {
        ObjectRefHandle kKey;
        unsigned int uiValue;
        QueuedAttachEntry* pNext;
    };

    struct QueuedAttachMap
    {
        uint8_t pad00[0x0c];
        uint32_t uiCapacity;          // +0x0c (0x2c)
        uint32_t uiFreeCount;         // +0x10 (0x30)
        uint32_t uiLastFree;          // +0x14 (0x34)
        QueuedAttachEntry* pSentinel; // +0x18 (0x38)
        uint64_t pad20;               // +0x20 (0x40)
        QueuedAttachEntry* pEntries;  // +0x28 (0x48)

        const QueuedAttachEntry* GetAtEntry(const QueuedAttachEntry* apTable, unsigned int auiHash, const ObjectRefHandle& arKey) const
        {
            const QueuedAttachEntry* pFound = nullptr;
            if (apTable)
            {
                const QueuedAttachEntry* pBucket = &apTable[auiHash & (uiCapacity - 1)];
                if (pBucket && pBucket->pNext)
                {
                    do
                    {
                        if (pBucket->kKey.iBits == arKey.iBits)
                        {
                            pFound = pBucket;
                            break;
                        }
                        pBucket = pBucket->pNext;
                    } while (pBucket && pBucket != pSentinel);
                }
            }
            return pFound;
        }

        bool GetAt(const ObjectRefHandle& arKey, unsigned int& aruiOut) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arKey.iBits, 0);
            const QueuedAttachEntry* pEntry = GetAtEntry(pEntries, uiHash, arKey);
            bool bFound = (pEntry != nullptr);
            if (bFound)
            {
                aruiOut = pEntry->uiValue;
            }
            return bFound;
        }

        void RemoveAtKernel(QueuedAttachEntry* apTable, unsigned int auiHash, const ObjectRefHandle& arKey)
        {
            if (apTable)
            {
                QueuedAttachEntry* pBucket = &apTable[auiHash & (uiCapacity - 1)];
                if (pBucket->pNext)
                {
                    QueuedAttachEntry* pPrev = nullptr;
                    do
                    {
                        if (pBucket->kKey.iBits == arKey.iBits)
                        {
                            QueuedAttachEntry* pNext = pBucket->pNext;
                            if (pNext == pSentinel)
                            {
                                if (pPrev)
                                    pPrev->pNext = pSentinel;
                                pBucket->pNext = nullptr;
                            }
                            else
                            {
                                pBucket->pNext = nullptr;
                                memcpy_s(pBucket, sizeof(QueuedAttachEntry), pNext, sizeof(QueuedAttachEntry));
                                pNext->pNext = nullptr;
                            }
                            ++uiFreeCount;
                            return;
                        }
                        pPrev = pBucket;
                        pBucket = pBucket->pNext;
                    } while (pBucket != pSentinel);
                }
            }
        }

        void RemoveAt(const ObjectRefHandle& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arKey.iBits, 0);
            RemoveAtKernel(pEntries, uiHash, arKey);
        }
    };

    class QueuedCellAttachManager
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef, NiPointer<NiNode>& arspOut);
    private:
        void UnqueueAttachImpl(TESObjectREFR& arRef, NiPointer<NiNode>& arspOut);

        uint64_t pad00;
        QueuedNodeAttaches** pQueues; // +0x08
        uint32_t uiQueueAlloc;        // +0x10
        uint32_t pad14;               // +0x14
        uint32_t uiQueueSize;         // +0x18
        uint32_t pad1c;               // +0x1c
        QueuedAttachMap kMap;         // +0x20
        BSNonReentrantSpinLock kLock; // +0x50
    };

    // @f4-second-body 0x1403e4140
    void QueuedCellAttachManager::UnqueueAttach(TESObjectREFR& arRef, NiPointer<NiNode>& arspOut)
    {
        BSAutoLock<BSNonReentrantSpinLock> kAutoLock(kLock);
        UnqueueAttachImpl(arRef, arspOut);
    }

    // @f4-second-body 0x1403e4940
    void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR& arRef, NiPointer<NiNode>& arspOut)
    {
        arspOut = nullptr;
        ObjectRefHandle hRef = arRef.GetHandle();
        unsigned int uiIdx;
        if (kMap.GetAt(hRef, uiIdx))
        {
            if (uiIdx <= uiQueueSize)
            {
                QueuedNodeAttaches*& rpAttach = pQueues[uiIdx];
                arspOut = rpAttach->spNode;
                rpAttach->UnqueueAttach(arRef);
                kMap.RemoveAt(hRef);
            }
        }
    }
}

// Real names (PDB): TES::QPlaceableWaterCount, NiObjectNET::SetName, BSPortal::SetSharedGeometryNode.
extern "C" void TES_IncrementPlaceableWaterCount(TES* apTES);
extern "C" void NiObjectNET_SetName_2(NiObjectNET* apObj, const BSFixedString& arName);
extern "C" void BSPortal_SetSharedGeometryNode(BSPortal* apPortal, BSPortalSharedNode* apNode);
struct GraphVisitorStub { bool* pbFound; };
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_FindUserControlledClipGenerator(BSAnimationGraphManager* apMgr, GraphVisitorStub& arVisitor);

extern bool bShowMarkersGame_uValue_str;
extern TES* tes;
extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pRoomMarker;
extern TESBoundObject* pPortalMarker;
extern TESBoundObject* pPlaneMarker;
extern TESBoundObject* pCollisionMarker;
extern bool bUseMultibounds_uValue_str;
extern QueuedCellAttachManager* BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager;
extern float fSmallObjectSize_uValue_str;
extern NiPointer<PlayerCharacter> pPlayer;
extern float TESObjectCELL_fSkyCellRefProcessDistanceMult_uValue_str;
extern unsigned int uGridsToLoad_uValue_str;

// src: PC_PDB_2019 0x1403e0090
void TESObjectCELL::AttachReference3D(TESObjectREFR* apRef, bool /*abOnTop*/, bool abQueueAttach)
{
    AutoMemoryContext kMemContext(0x67);
    if (!apRef || !apRef->TESObjectREFR::Get3D())
        return;

    if (GetFormFlag13())
    {
        bool bVisible = true;
        if (apRef->IsFlightAvoidanceArea())
            pLoadedData->FlightAvoidanceRefsA.Add(apRef->GetHandle());

        if (!bShowMarkersGame_uValue_str && apRef->IsMarker() && apRef->pObjectReference && apRef->pObjectReference->cFormType != 0x22)
        {
            bVisible = false;
        }
        else
        {
            if (apRef->GetVisibleDistant())
                bVisible = tes->IsCoordInLoadedArea(apRef->Location);
            if (BGSLargeRefData::IsLargeRef(apRef) && !apRef->VSlot55())
                bVisible = bVisible && BGSLargeRefData::ShouldAttachLargeRef(apRef);
        }

        NiAVObject* p3D = apRef->Get3D();
        p3D->SetAppCulled(!bVisible);
        BSFadeNode* pFade = p3D->IsFadeNode();
        if (pFade)
            pFade->kFlags.Set(0x8000000000000ULL);
    }

    if (apRef->IsWater())
        TES_IncrementPlaceableWaterCount(tes);

    NiPointer<NiNode> spattach;
    if (AsActor(apRef))
    {
        NiNode* pCell3D = Get3D();
        if (pCell3D && 0 < pCell3D->usChildrenSize)
            spattach = pCell3D->pChildren[0];
    }
    else if (apRef->pObjectReference == pBoundMarker)
    {
        NiNode* pCell3D = Get3D();
        if (pCell3D && 1 < pCell3D->usChildrenSize)
            spattach = pCell3D->pChildren[1];
    }
    else if (apRef->pObjectReference == pRoomMarker)
    {
        if (apRef->pExtraList->GetRoomIsMaster())
        {
            if (!apRef->pExtraList->GetRoom())
            {
                ObjectRefHandle hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
                if (!TESObjectREFR::GetMultiBoundRoom(hRef))
                {
                    NiPoint3 kangle(apRef->Angle);
                    BGSPrimitive* pPrim = apRef->pExtraList->GetPrimitive();
                    BSMultiBoundShape* pShape = pPrim->CreateMultiBoundShape(kangle);
                    BSMultiBoundRoom* pRoom = new BSMultiBoundRoom();
                    BSMultiBound* pBound = new BSMultiBound();
                    pRoom->SetMultiBound(pBound);
                    pBound->SetShape(pShape);
                    apRef->pExtraList->SetRoom(pRoom);
                }
            }
            if (!apRef->GetFormFlag14())
            {
                BSMultiBoundRoom* pRoom = apRef->pExtraList->GetRoom();
                pRoom->pMultiBound->spShape->SetCenter(apRef->Location);
                GetPortalGraph()->AddRoom(pRoom);
            }
        }
        spattach = GetChildNode(kCellNode_1);
    }
    else if (apRef->pObjectReference == pPortalMarker && !apRef->GetFormFlag14())
    {
        if (!apRef->pExtraList->GetPortal())
        {
            BGSPrimitive* pPrim = apRef->pExtraList->GetPrimitive();
            if (pPrim && pPrim->eType == 3)
            {
                BSPortal* pPortal = static_cast<BGSPrimitivePlane*>(pPrim)->MakePortal();
                if (pPortal)
                {
                    pPortal->SetCenter(apRef->Location);
                    NiMatrix3 rot;
                    pPortal->SetRotation(apRef->GetOrientation(rot));
                    apRef->pExtraList->SetPortal(pPortal);
                    BSPortalSharedNode* pSharedNode = new BSPortalSharedNode(pPortal);
                    NiObjectNET_SetName_2(pSharedNode, BSFixedString("Portal Shared Geometry"));
                    BSPortal_SetSharedGeometryNode(pPortal, pSharedNode);
                    GetPortalGraph()->pPortalSharedNode->AttachChild(pSharedNode, true);
                    PortalLinkedRefData* pLinked = apRef->pExtraList->GetPortalLinkedRefData();
                    if (pLinked)
                    {
                        for (int i = 0; i < 2; ++i)
                        {
                            const ObjectRefHandle hbad(BSUntypedPointerHandle<21, 5>::hNull);
                            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > splinkedRef(hbad);
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pLinked->hRoom[i], splinkedRef);
                            if (splinkedRef)
                            {
                                BSMultiBoundRoom* pRoom = TESObjectREFR::GetMultiBoundRoom(pLinked->hRoom[i]);
                                if (!pRoom)
                                    pRoom = TESObjectREFR::GetMultiBoundRoom(splinkedRef->pExtraList->GetMasterRoom());
                                if (pRoom)
                                {
                                    PortalListNode* pNode = static_cast<PortalListNode*>(pRoom->kPortalAlloc.Allocate());
                                    pNode->pItem = pPortal;
                                    pNode->pNext = nullptr;
                                    pNode->pPrev = pRoom->pPortalTail;
                                    if (pRoom->pPortalTail)
                                        pRoom->pPortalTail->pNext = pNode;
                                    else
                                        pRoom->pPortalHead = pNode;
                                    ++pRoom->kPortalAlloc.uiCount;
                                    pRoom->pPortalTail = pNode;
                                    if (i == 0)
                                        pPortal->pRoom0 = pRoom;
                                    else
                                        pPortal->pRoom1 = pRoom;
                                }
                            }
                            else
                            {
                                GetPortalGraph()->AddPortal(pPortal);
                            }
                        }
                    }
                }
            }
        }
        spattach = GetChildNode(kCellNode_6);
    }
    else if (apRef->pObjectReference == pPlaneMarker)
    {
        spattach = GetChildNode(kCellNode_5);
        if (!apRef->pExtraList->GetOcclusionShape())
        {
            if (apRef->pExtraList->GetPrimitive()->eType == 3)
            {
                BGSPrimitivePlane* pPrim = static_cast<BGSPrimitivePlane*>(apRef->pExtraList->GetPrimitive());
                BSOcclusionPlane* pShape = pPrim->MakeOcclusionPlane();
                apRef->pExtraList->SetOcclusionShape(pShape);
                NiMatrix3 rot;
                pShape->SetRotation(apRef->GetOrientation(rot));
                pShape->SetCenter(apRef->Location);
                NiPoint3 kradii2;
                // the PDB lists kradii2 as a stack local; only the pointer form keeps its two stores
                float* pfRadii = &kradii2.x;
                pfRadii[0] = pPrim->kRadii.x;
                pfRadii[2] = pPrim->kRadii.z;
                pShape->SetHalfExtents(NiPoint2(pfRadii[0], pfRadii[2]));
            }
            else if (apRef->pExtraList->GetPrimitive()->eType == 1)
            {
                BGSPrimitiveBox* pPrim = static_cast<BGSPrimitiveBox*>(apRef->pExtraList->GetPrimitive());
                NiPoint3 akangle(apRef->Angle);
                BSOcclusionBox* pShape = pPrim->MakeOcclusionBox(akangle);
                apRef->pExtraList->SetOcclusionShape(pShape);
                NiMatrix3 rot;
                pShape->SetRotation(apRef->GetOrientation(rot));
                pShape->SetCenter(apRef->Location);
                pShape->SetHalfExtents(pPrim->kRadii);
            }
            apRef->RegisterWithPrecomputedVisibility();
        }
    }
    else if (apRef->pObjectReference == pCollisionMarker)
    {
        spattach = GetChildNode(kCellNode_8);
    }
    else if (apRef->IsMarker() && apRef->pObjectReference->cFormType == 0x22)
    {
        spattach = LightMarkerNode();
        if (!static_cast<TESObjectLIGH*>(apRef->pObjectReference)->GetNoFlicker())
            AddFlickeringLight(apRef->GetHandle());
    }
    else if (apRef->IsMarker() || apRef->pExtraList->GetPrimitive())
    {
        if (apRef->pObjectReference->cFormType != 0x13)
            spattach = GetChildNode(kCellNode_1);
        else
            spattach = SoundMarkerNode();
    }
    else if (apRef->pObjectReference->cFormType == 0x12)
    {
        spattach = SoundMarkerNode();
    }
    else
    {
        if (apRef->VSlotB6())
        {
            spattach = GetChildNode(kCellNode_4);
        }
        else
        {
            TESBoundObject* pBase = apRef->pObjectReference;
            if (pBase && pBase->cFormType == 0x22 && !static_cast<TESObjectLIGH*>(pBase)->GetNoFlicker())
            {
                if (abQueueAttach)
                    QueueAnimatedRefOperation(apRef, true);
                else
                    AddAnimatedRef(apRef);
                if (apRef->pLoadedData)
                    apRef->pLoadedData->usFlags |= 0x20;
            }
            else
            {
                bool bSkip = false;
                if (!apRef->animGraphHolder.HasAnimationGraphManager())
                {
                    BSXFlags* pBSX = BSXFlags::Find(apRef->Get3D());
                    if (!pBSX || (((pBSX->uiFlags & 1) == 0 || !TESObjectREFR::HasTimeControllers(apRef->Get3D(), false)) && !pBSX->GetFlag10()))
                    {
                        QueueAnimatedRefOperation(apRef, false);
                        bSkip = true;
                    }
                    else
                    {
                        if (BGSOpenCloseForm::HasOnlyOpenCloseAnims(apRef) && apRef->pLoadedData)
                            apRef->pLoadedData->usFlags |= 0x40;
                        if (apRef->pLoadedData)
                            apRef->pLoadedData->usFlags |= 0x20;
                    }
                }
                else
                {
                    if (apRef->pLoadedData)
                        apRef->pLoadedData->usFlags |= 0x20;
                }
                if (!bSkip)
                {
                    if (abQueueAttach)
                    {
                        QueueAnimatedRefOperation(apRef, true);
                    }
                    else
                    {
                        AddAnimatedRef(apRef);
                        BSAnimationGraphManagerPtr<BSAnimationGraphManager> spgraphManager;
                        if (apRef->animGraphHolder.GetAnimationGraphManager(spgraphManager))
                        {
                            bool boolFinder = false;
                            GraphVisitorStub hkbgraphVisitor = { &boolFinder };
                            BSAnimationGraphManager_ForEachAnimationGraph_FindUserControlledClipGenerator(spgraphManager.pObject, hkbgraphVisitor);
                            if (boolFinder)
                            {
                                if (apRef->pLoadedData)
                                    apRef->pLoadedData->usFlags |= 0x400;
                                BSExtraData* pExtra = apRef->pExtraList->GetExtraData(0x10);
                                if (pExtra)
                                    pExtra->fValue = 1.0f;
                            }
                        }
                    }
                }
            }
        }

        if (!spattach)
        {
            if (bUseMultibounds_uValue_str)
            {
                TESObjectREFR* pMultiBoundRef = apRef->pExtraList->GetMultiBoundRef();
                if (pMultiBoundRef)
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmasterRoomRef(pMultiBoundRef->pExtraList->GetMasterRoom());
                    if (!spmasterRoomRef)
                        spmasterRoomRef = pMultiBoundRef;
                    NiNode* pRoomNode = spmasterRoomRef->pExtraList->GetRoom();
                    if (!pRoomNode)
                    {
                        TESObjectCELL* pParent = apRef->pParentCell;
                        pRoomNode = pParent->GetMultiBoundNode(pMultiBoundRef->GetHandle());
                    }
                    spattach = pRoomNode;
                }
            }
            if (!spattach)
            {
                if (!abQueueAttach)
                    BSTSingletonSDMBase_pinstanceS_QueuedCellAttachManager->UnqueueAttach(*apRef, spattach);
                if (!spattach)
                {
                    if ((sCellFlags & 1) == 0 && apRef->Get3D()->fRadius < fSmallObjectSize_uValue_str)
                        spattach = GetChildNode(kCellNode_9);
                    else
                        spattach = GetChildNode(kCellNode_3);
                }
            }
        }
    }

    if (apRef->CheckUsesExternalEmittance())
        AddEmittanceRef(apRef->GetHandle());

    if (apRef->IsWater())
    {
        AddWaterRef(BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef));
        if (tes->IsCellLoaded(this, true))
            apRef->AddWaterRefToWaterSystem();
    }

    if (spattach)
    {
        if (apRef == (pPlayer))
        {
            spattach->AttachChild(pPlayer->Get3D(false), true);
            NiAVObject* pThird = pPlayer->Get3D(false);
            if (pThird->GetFlag14())
            {
                BSFadeNode* pFade = pThird->IsFadeNode();
                if (pFade)
                {
                    pFade->fCurrentFade3 = 1.0f;
                    pFade->fCurrentFade2 = 1.0f;
                    pFade->fCurrentFade = 1.0f;
                    pFade->kFlags.Set(0x2000000000ULL);
                }
            }
            spattach->AttachChild(pPlayer->Get3D(true), true);
        }
        else
        {
            if (abQueueAttach)
            {
                QueueAttachChild(apRef, spattach, true);
            }
            else
            {
                UnqueueAttachChild(apRef);
                PerformCellNodeAttach(apRef, spattach, true);
            }
            NiAVObject* pRef3D = apRef->TESObjectREFR::Get3D();
            if (pRef3D->GetFlag14())
            {
                BSFadeNode* pFade = pRef3D->IsFadeNode();
                if (pFade)
                {
                    if (apRef->VSlot55())
                        pFade->cLodLevel = 10;
                    bool bFlag = GetFormFlag13();
                    ConfigureFadeNodeRange(*pFade, bFlag ? TESObjectCELL_fSkyCellRefProcessDistanceMult_uValue_str : static_cast<float>(uGridsToLoad_uValue_str), bFlag);
                    if (!AsActor(apRef))
                    {
                        if (2048.0f < pFade->fRadius || apRef->GetVisibleDistant())
                            pFade->cLodLevel = 6;
                        else if (pFade->cLodLevel == 6 && (sCellFlags & 1) != 0)
                            pFade->cLodLevel = 1;
                    }
                }
            }
        }
    }

    if (apRef->IsDecalRef() && !apRef->IsCreated())
    {
        AddDecalRef(apRef->GetHandle());
        pLoadedData->bDecalsDirty = true;
    }

    if (tes->IsCellLoaded(this, true))
        apRef->AttachSound(true);
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
