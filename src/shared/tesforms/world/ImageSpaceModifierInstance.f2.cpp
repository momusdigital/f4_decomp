// Functions of shared/tesforms/world/ImageSpaceModifierInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "NiPoint2.h"

// @f4 0x140396540  shared/tesforms/world/ImageSpaceModifierInstance.cpp:117
struct Object;

struct Object
{
	char pad00[0x10];
	float f10;
	char pad14[0x4];
	unsigned __int64 u18;
	float f20;
	char pad24[0x4];
	unsigned __int64 u28;
	char pad30[0x8];
	float f38;
};

void TESImageSpaceModifier_Apply(unsigned __int64, float, float, unsigned __int64);

void ImageSpaceModifierInstanceForm_Apply(Object* apThis)
{
	if (apThis->f10 > 0.0f || 0.0f < apThis->f38)
	{
	unsigned __int64 u282 = apThis->u28;
	if (u282)
	{
	TESImageSpaceModifier_Apply(u282, apThis->f20, apThis->f10, apThis->u18);
	return;
	}
	}
}

// @f4 0x140397090  shared/tesforms/world/ImageSpaceModifierInstance.cpp:324
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        // The holder at the use site releases the reference itself.
    }

    T* m_pObject;
};

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    enum FLAGS
    {
        MENU_IMOD = 8
    };

    bool QFlagSet(FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }
    virtual void DeleteThis();

    float fStrength;
    char acUnknown14[0x24 - 0x14];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1403986c0 (out of line; declared nothrow because the game's caller has no unwind frame)
template <>
class BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
{
public:
    void Remove(const NiPointer<ImageSpaceModifierInstance>& arItem,
        void (*apDeleteFunc)(BSSimpleList<NiPointer<ImageSpaceModifierInstance> >*, void*) = 0, void* apData = 0) throw(); // Q14: nothrow out-of-line callee

    NiPointer<ImageSpaceModifierInstance> m_item;
    BSSimpleList* m_pkNext;
};

class TES
{
public:
    char unknown000[0xA0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > activeImageSpaceModifiers;
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance
{
public:
    static void UpdateCrossFade();
};

extern BSSpinLock CrossFadeLock;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern float BSShaderManager_St_fTimerValues_1;
extern float appTimer_fRealTimeDelta;
extern TES* tes_2;
extern const float real_3f800000;

// src: PC_PDB_2019 0x140397090
void ImageSpaceModifierInstanceForm::UpdateCrossFade()
{
    CrossFadeLock.Lock();
    ImageSpaceModifierInstanceForm* pPrev = ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
    if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance || pPrev) {
        if ((ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance && ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)) || (pPrev && pPrev->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)))
            ImageSpaceModifierInstanceForm_fCrossFadeAge += appTimer_fRealTimeDelta;
        else
            ImageSpaceModifierInstanceForm_fCrossFadeAge += BSShaderManager_St_fTimerValues_1;
        if (ImageSpaceModifierInstanceForm_fCrossFadeAge > ImageSpaceModifierInstanceForm_fCrossFadeDuration)
            ImageSpaceModifierInstanceForm_fCrossFadeAge = ImageSpaceModifierInstanceForm_fCrossFadeDuration;

        float fFadeIn = ImageSpaceModifierInstanceForm_fCrossFadeDuration > 0.0f ? ImageSpaceModifierInstanceForm_fCrossFadeAge / ImageSpaceModifierInstanceForm_fCrossFadeDuration : real_3f800000;
        float fFadeOut = real_3f800000 - fFadeIn;
        if (pPrev) {
            if (fFadeOut == 0.0f) {
                NiPointer<ImageSpaceModifierInstance> spPrev(pPrev);
                tes_2->activeImageSpaceModifiers.Remove(spPrev);
                if (spPrev.m_pObject) {
                    unsigned int uiRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pPrev->m_uiRefCount));
                    if (uiRefCount == 0)
                        spPrev.m_pObject->DeleteThis();
                }
                ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = 0;
            } else {
                pPrev->fStrength = fFadeOut;
            }
        }
        if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance)
            ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance->fStrength = fFadeIn;
    }
    CrossFadeLock.Unlock();
}

// @f4 0x140397360  shared/tesforms/world/ImageSpaceModifierInstance.cpp:621
// src: RTTI for ImageSpaceModifierInstanceTemp, reasoned duration threshold
// query.
uint32_t HasImageSpaceDurationElapsed(const void *instance) {
  const uint8_t *data = static_cast<const uint8_t *>(instance);
  float duration = *reinterpret_cast<const float *>(data + 0x28);
  uint32_t elapsed = 0;
  if (duration != 0.0f) {
    elapsed = duration < *reinterpret_cast<const float *>(data + 0x20);
  }
  return elapsed;
}

// @f4 0x1403974c0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:461
namespace ns_ImageSpaceModifierInstanceDOF_Apply {

// The updated object.  src: reasoned name
class NiAVObject;
struct ImageSpaceModifierInstanceDOF
{
    uint8_t m_auUnk000[0x10];
    float fStrength;          // 0x10
    uint32_t m_uiPad14;      // 0x14
    NiAVObject* spTarget;           // 0x18
    uint8_t m_auUnk020[0x10];// 0x20
    uint8_t m_kAt30[0x34];   // 0x30
    uint32_t m_ui64;         // 0x64
    float m_f68;             // 0x68
    float m_f6c;             // 0x6c
};

// Computes the distance to the point, writing the first float.  src: reasoned name
extern "C" void ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(void* pPoint, NiPoint2* pOut);

// The two update paths.  src: reasoned name
extern "C" void ImageSpaceManager_ApplyModData(void* pWorld, void* pData);
extern "C" void ImageSpaceManager_ApplyModDataLimited(void* pWorld, void* pData);

// The global world pointer.  src: reasoned name
extern "C" void* ImageSpaceManager_pInstance;

// Updates the target when active, else runs the idle path.  src: reasoned name
void ImageSpaceModifierInstanceDOF_Apply(ImageSpaceModifierInstanceDOF* pThis)
{
    if (0.0f < pThis->fStrength)
    {
        if (pThis->spTarget != NULL)
        {
            NiPoint2 kPoint;
            ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound((char*)pThis->spTarget + 0xb0, &kPoint);
            pThis->m_f68 = kPoint.x;
            pThis->m_f6c = kPoint.y;
        }

        pThis->m_ui64 = *(uint32_t*)&pThis->fStrength;
        ImageSpaceManager_ApplyModData(ImageSpaceManager_pInstance, pThis->m_kAt30);
    }
    else
    {
        ImageSpaceManager_ApplyModDataLimited(ImageSpaceManager_pInstance, pThis->m_kAt30);
    }
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_Apply

// @f4 0x140397a90  shared/tesforms/world/ImageSpaceModifierInstance.cpp:555
namespace ns_ImageSpaceModifierInstanceRB_Apply {
struct PositionSource;
struct UpdateManager;
struct UpdateState;


struct NiAVObject {
    uint8_t objectState[0xb0];
    PositionSource* PositionData() {
        return reinterpret_cast<PositionSource*>(this + 1);
    }
};

extern UpdateManager* ImageSpaceManager_pInstance;
extern void ImageSpaceManager_GetRadialBlurCenterFromWorldBound(PositionSource* source, NiPoint2* position);
extern void ImageSpaceManager_ApplyModData(UpdateManager* manager, UpdateState* state);

struct ImageSpaceModifierInstanceRB {
    uint8_t trackerState[0x10];
    float fStrength;
    NiAVObject* object;
    uint8_t updateContext[0x10];
    uint8_t updateState[0x2c];
    NiPoint2 position;

    void ImageSpaceModifierInstanceRB_Apply();
};

void ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB_Apply() {
    if (0.0f < fStrength) {
        if (object) {
            NiPoint2 kparams;
            ImageSpaceManager_GetRadialBlurCenterFromWorldBound(object->PositionData(), &kparams);
            position.x = kparams.x;
            position.y = kparams.y;
        }
        return ImageSpaceManager_ApplyModData(ImageSpaceManager_pInstance, reinterpret_cast<UpdateState*>(updateState));
    }
}
}   // namespace ns_ImageSpaceModifierInstanceRB_Apply
