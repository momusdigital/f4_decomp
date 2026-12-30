// Functions of game/interface/BackgroundScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"

// @f4 0x1409e5c90  game/interface/BackgroundScreenModel.cpp:84
namespace ns_BackgroundScreenModel_InitModels {
extern "C" const char str_Materials_Interface_HUDGlass_BGEM[];  // "Materials\\Interface\\HUDGlass.BGEM"
extern "C" const char str_Materials_Interface_LoadScreenShadow_BGE[];  // "Materials\\Interface\\LoadScreenShadow.BGEM"
extern "C" const char str_LoadScreenShadow[];  // "LoadScreenShadow"
extern "C" float fUIBackgroundModel_TranslateX_uValue_str;
extern "C" float fUIBackgroundModel_TranslateY_uValue_str;
extern "C" float fUIBackgroundModel_TranslateZ_uValue_str;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(char* pInitState, unsigned int* pInitFence);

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
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(stSize, 0x10, true);
    }
    static void operator delete(void*) {}
    char m_kPad[0x140 - 0x3C - sizeof(NiTransform)];
};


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
    kTranslate.y = fUIBackgroundModel_TranslateY_uValue_str;
    kTranslate.z = fUIBackgroundModel_TranslateZ_uValue_str;
    kTranslate.x = fUIBackgroundModel_TranslateX_uValue_str;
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

    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, nullptr, str_Materials_Interface_HUDGlass_BGEM);
    pRenderer->MainScreen_EnableScreenAttached3DMasking(str_LoadScreenShadow, str_Materials_Interface_LoadScreenShadow_BGE);
    pRenderer->Offscreen_SetPostEffect(Interface3D::PE_HUD_GLASS);
    pRenderer->bUseFullPremultAlpha = true;

    ModelEntry* pTranslucentEntry = hModelTranslucent.pEntry;
    NiAVObject* pTranslucent = pTranslucentEntry->Data.m_pObject;

    kTranslate.y = fUIBackgroundModel_TranslateY_uValue_str;
    kTranslate.z = fUIBackgroundModel_TranslateZ_uValue_str;
    kTranslate.x = fUIBackgroundModel_TranslateX_uValue_str;
    pTranslucent->m_kLocal.m_Translate.x = kTranslate.x;
    pTranslucent->m_kLocal.m_Translate.y = kTranslate.y;
    pTranslucent->m_kLocal.m_Translate.z = kTranslate.z;

    pTranslucent->Update(data);

    pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, nullptr, str_Materials_Interface_HUDGlass_BGEM);
    pRenderer->MainScreen_EnableScreenAttached3DMasking(str_LoadScreenShadow, str_Materials_Interface_LoadScreenShadow_BGE);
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
}   // namespace ns_BackgroundScreenModel_InitModels

// @f4 0x142bc6cd0
// src: PC_PDB_2019 0x142a75550: fUIBackgroundModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a75550 and its atexit
// destructor 0x142bc6cd0.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateX("fUIBackgroundModel_TranslateX:Interface", 0.0f);

// @f4 0x142bc6d10
// src: PC_PDB_2019 0x142a755c0: fUIBackgroundModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a755c0 and its atexit
// destructor 0x142bc6d10.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateY("fUIBackgroundModel_TranslateY:Interface", 475.0f);

// @f4 0x142bc6d50
// src: PC_PDB_2019 0x142a75630: fUIBackgroundModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a75630 and its atexit
// destructor 0x142bc6d50.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ("fUIBackgroundModel_TranslateZ:Interface", 0.0f);
