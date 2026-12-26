// src/f4staging/f4blk_1409e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409e5100
namespace f4m_1409e5100 {
// src: PC_PDB_2019 0x1409e5100
// static void hknpShapeQueryInterface::castRay(const hknpRayCastQuery&, const hknpShape&, const hkTransformf&,
// hknpCollisionQueryCollector*) (Game/AI/ViewCaster.cpp): casts a ray against a single shape.


class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerBegin(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: PC_PDB_2019 (hkcdRay)
struct hkcdRay
{
    const hkSimdFloat32 getFraction() const { return m_direction.getW(); }

    hkVector4f m_origin;        // 00
    hkVector4f m_direction;     // 10: the fraction is kept in w
};

struct hknpCollisionQuery
{
    char m_filterAndLevel[0x20];
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;              // 20
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                            // 08
    hkSimdFloat32 m_earlyOutThreshold;      // 10
};

class hknpTriangleShape;

// src: Havok (hknpCollisionQueryContext)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(true)
    {
    }

    ~hknpCollisionQueryContext();

    const void* m_dispatcher;                   // 00
    const void* m_shapeTagCodec;                // 08
    hknpTriangleShape* m_queryTriangle;         // 10
    hknpTriangleShape* m_targetTriangle;        // 18
    hkBool32 m_externallyAllocatedTriangles;    // 20
};

// src: Havok (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;              // 00
    hkUint32 m_collisionFilterInfo;     // 04
    hkUint64 m_userData;                // 08
};

class hknpShape;
class hknpBody;

// src: Havok (hknpShapeKeyPath)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;     // 00
    int m_size;         // 04
};

// src: Havok (hknpShapeQueryInfo)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0)
    {
        m_parentShape = 0;
        m_shapeAabb = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleIsNonUniform = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    const hknpBody* m_body;                 // 00
    const hknpShape* m_rootShape;           // 08
    const hknpShape* m_parentShape;         // 10
    hknpShapeKeyPath m_shapeKeyPath;        // 18
    const hkTransformf* m_shapeToWorld;     // 20
    const void* m_shapeAabb;                // 28
    float m_shapeConvexRadius;              // 30
    hkUint32 m_shapeIsScaled;               // 34
    hkUint32 m_shapeScaleIsNonUniform;      // 38
    hkVector4f m_shapeScale;                // 40
    hkVector4f m_shapeScaleOffset;          // 50
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes; virtual slots from its vtable)
class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;                                // 20
    virtual int calcSize() const;                               // 28
    virtual void calcAabb() const;                              // 30
    virtual void* getMutationSignals();                         // 38
    virtual int getNumberOfSupportVertices() const;             // 40
    virtual void getSupportVertices() const;                    // 48
    virtual void getSupportingVertex() const;                   // 50
    virtual void convertVertexIdsToVertices() const;            // 58
    virtual int getNumberOfFaces() const;                       // 60
    virtual void getFaceInfo() const;                           // 68
    virtual int getFaceVertices() const;                        // 70
    virtual int getSupportingFace() const;                      // 78
    virtual float calcMinAngleBetweenFaces() const;             // 80
    virtual void getSignedDistances() const;                    // 88
    virtual int getSignedDistanceContacts() const;              // 90
    virtual void* createShapeKeyMask() const;                   // 98
    virtual int getShapeKeys() const;                           // a0
    virtual int getLeafShapes() const;                          // a8
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData,
                             const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // b0

    hkUint16 m_flags;                   // 10
    hkUint8 m_numShapeKeyBits;          // 12
    hkUint8 m_dispatchType;             // 13
    float m_convexRadius;               // 14
    hkUint64 m_userData;                // 18
    void* m_properties;                 // 20
};

// src: PC_PDB_2019 (hknpInplaceTriangleShape: a triangle shape built in a local buffer)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) char m_buffer[0xf0];
};

inline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        reinterpret_cast<hkReferencedObject*>(m_queryTriangle)->removeReference();
        reinterpret_cast<hkReferencedObject*>(m_targetTriangle)->removeReference();
    }
}

class hknpShapeQueryInterface
{
public:
    static void castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                        const hkTransformf& targetShapeTransform, hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                                      const hkTransformf& targetShapeTransform,
                                      hknpCollisionQueryCollector* collector)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timerBegin("TtCastRay");

    {
        hknpInplaceTriangleShape targetTriangle(0.0f);
        hknpCollisionQueryContext queryContext(0, targetTriangle.getTriangleShape());

        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &targetShapeTransform;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.getFraction());

        targetShape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }

    stream.timerBegin("Et");
}
}   // namespace f4m_1409e5100

// @f4 0x1409e5c90
namespace f4m_1409e5c90 {
extern "C" const char DAT_142d11a10[];  // "Materials\\Interface\\HUDGlass.BGEM"
extern "C" const char DAT_142d11a38[];  // "Materials\\Interface\\LoadScreenShadow.BGEM"
extern "C" const char DAT_142d11a68[];  // "LoadScreenShadow"
extern "C" float DAT_1437596e0;
extern "C" float DAT_1437596f8;
extern "C" float DAT_143759710;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

extern "C" void FUN_141b0f450(char* pInitState, unsigned int* pInitFence);

struct NiMatrix3
{
    float m_pEntry[3][3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiCamera;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject
{
public:
    void** vtable;           // 0x00
    volatile long refCount;  // 0x08
    char m_kObjectNet[0x30]; // 0x10: name, controller list, extra data, parent
    NiTransform m_kLocal;    // 0x3C

    void Update(NiUpdateData& aData);  // 0x141ba3be0
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiFlags);  // 0x141b98920
    static void* operator new(size_t stSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(stSize, 0x10, true);
    }
    static void operator delete(void*) {}
    char m_kPad[0x140 - 0x3C - sizeof(NiTransform)];
};

extern "C" NiNode* FUN_141b98920(void* pMemory, unsigned int auiFlags);

namespace Interface3D
{
    enum ScreenMode
    {
        SM_SCREEN_ATTACHED = 2
    };

    enum PostEffect
    {
        PE_HUD_GLASS = 2
    };

    class Renderer
    {
    public:

        static Renderer* GetByName(const BSFixedString& aName);                                           // 0x140ae5ca0
        void Offscreen_SetDisplayMode(ScreenMode eMode, const char* pszRootName, const char* pszMaterial); // 0x140ae6420
        void MainScreen_EnableScreenAttached3DMasking(const char* pszMaskName, const char* pszMaterial);   // 0x140ae6350
        void Offscreen_SetPostEffect(PostEffect eEffect);                                                 // 0x140ae6470
        void MainScreen_SetScreenAttached3D(NiAVObject* apNode);                                          // 0x140ae5ec0

        char m_kUnk00[0x54];
        bool bUseFullPremultAlpha;  // 0x54
    };
}

namespace InterfaceStrings
{
    const BSFixedString& QBackgroundScreenModel();  // 0x14204cab0
}

typedef void (*DeleteThisFn2)(void* apObject);
class NiPointer
{
public:
    NiNode* m_pObject;
    NiPointer& operator=(NiNode* const& apObject)
    {
        NiNode* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->refCount);
            m_pObject = apObject;
            if (pOld) {
                const long lCount = _InterlockedDecrement(&pOld->refCount);
                if (lCount == 0)
                    reinterpret_cast<DeleteThisFn2>(pOld->vtable[1])(pOld);
            }
        }
        return *this;
    }
    operator NiNode*() const { return m_pObject; }
    NiNode* operator->() const { return m_pObject; }
};

// src: PDB 1.10.155
struct ModelEntryData
{
    NiNode* m_pObject;  // 0x00
};

struct ModelEntry
{
    char m_kUnk00[0x20];
    ModelEntryData Data;  // 0x20
};

struct ModelHandle
{
    ModelEntry* pEntry;  // 0x00
};

// src: PC_PDB_2019 0x1409e5c90
class BackgroundScreenModel
{
protected:
    void InitModels();

private:
    char m_kSingleton[8];          // 0x00
    ModelHandle hModel;            // 0x08
    ModelHandle hModelTranslucent; // 0x10
    NiPointer spNode;              // 0x18
    bool bShowing;                 // 0x20
};

typedef void (*AttachChildFn)(NiNode* apNode, NiAVObject* apChild, bool aFirstAvailable);
typedef void (*SetAppCulledFn)(NiAVObject* apObject, bool aAppCulled);
typedef void (*DeleteThisFn)(void* apObject);

// src: RTTI
void BackgroundScreenModel::InitModels()
{
    ModelEntry* pEntry = hModel.pEntry;
    NiAVObject* pModel = pEntry->Data.m_pObject;

    NiPoint3 kTranslate;
    kTranslate.y = DAT_1437596f8;
    kTranslate.z = DAT_143759710;
    kTranslate.x = DAT_1437596e0;
    pModel->m_kLocal.m_Translate.x = kTranslate.x;
    pModel->m_kLocal.m_Translate.y = kTranslate.y;
    pModel->m_kLocal.m_Translate.z = kTranslate.z;

    NiUpdateData data;
    data.fTime = 0.0f;
    data.pCamera = nullptr;
    data.Flags = 0;
    data.RenderObjects = 0;
    data.FadeNodeDepth = 0;

    pEntry->Data.m_pObject->Update(data);

    Interface3D::Renderer* pRenderer =
        Interface3D::Renderer::GetByName(InterfaceStrings::QBackgroundScreenModel());

    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, nullptr, DAT_142d11a10);
    pRenderer->MainScreen_EnableScreenAttached3DMasking(DAT_142d11a68, DAT_142d11a38);
    pRenderer->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);
    pRenderer->bUseFullPremultAlpha = true;

    ModelEntry* pTranslucentEntry = hModelTranslucent.pEntry;
    NiAVObject* pTranslucent = pTranslucentEntry->Data.m_pObject;

    kTranslate.y = DAT_1437596f8;
    kTranslate.z = DAT_143759710;
    kTranslate.x = DAT_1437596e0;
    pTranslucent->m_kLocal.m_Translate.x = kTranslate.x;
    pTranslucent->m_kLocal.m_Translate.y = kTranslate.y;
    pTranslucent->m_kLocal.m_Translate.z = kTranslate.z;

    pTranslucent->Update(data);

    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, nullptr, DAT_142d11a10);
    pRenderer->MainScreen_EnableScreenAttached3DMasking(DAT_142d11a68, DAT_142d11a38);
    pRenderer->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);

    spNode = new NiNode(0);
    reinterpret_cast<AttachChildFn>(spNode->vtable[0x1D0 / 8])(spNode, hModel.pEntry->Data.m_pObject, true);
    reinterpret_cast<SetAppCulledFn>(hModel.pEntry->Data.m_pObject->vtable[0x168 / 8])(
        hModel.pEntry->Data.m_pObject, true);
    reinterpret_cast<AttachChildFn>(spNode->vtable[0x1D0 / 8])(
        spNode, hModelTranslucent.pEntry->Data.m_pObject, true);

    NiUpdateData updateData;
    updateData.fTime = 0.0f;
    updateData.pCamera = nullptr;
    updateData.Flags = 0;
    updateData.RenderObjects = 0;
    updateData.FadeNodeDepth = 0;

    spNode->Update(updateData);

    pRenderer->MainScreen_SetScreenAttached3D(spNode);
}
}   // namespace f4m_1409e5c90

// @f4 0x1409e5f40
namespace f4m_1409e5f40 {
class BSIdleInputWatcher;
extern BSIdleInputWatcher* DAT_145a59238;
struct IdleSingleton
{
    unsigned char storage;
    IdleSingleton();
};
class BSInputEventReceiver
{
    unsigned int uiCurrInputTimeCount;
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual ~BSInputEventReceiver();
};
class MenuOpenCloseEvent;
class IdleInputEvent;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink();};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator {ConstructedHeapAllocator() {FUN_141b10fd0(this);}};
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {FUN_141b10d00(this);}};
struct EventSinkArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock {ConstructedSpinLock() {owningThread=0;lockCount=0;}};
template<class T> class BSTEventSource
{
    ConstructedSpinLock mLock;
    EventSinkArray pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
public:
    BSTEventSource() : mLock(ConstructedSpinLock()), cNotifying(0) {}
};
class BSIdleInputWatcher : public IdleSingleton, public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSource<IdleInputEvent>
{
    unsigned __int64 uiLastInputTime;
    unsigned char byDisableCount;
    bool bIsInputIdle;
public:
    BSIdleInputWatcher();
    virtual ~BSIdleInputWatcher();
};
inline IdleSingleton::IdleSingleton() {DAT_145a59238=static_cast<BSIdleInputWatcher*>(this);}
// src: PC_PDB_2019 0x1409e5f40
BSIdleInputWatcher::BSIdleInputWatcher() : uiLastInputTime(~static_cast<unsigned __int64>(0)), byDisableCount(0), bIsInputIdle(false) {}
}   // namespace f4m_1409e5f40
