// Functions of game/interface/HUDScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "fields/HUDScreenModel.h"
#include "BSFixedString.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/Interface3D.h"

// @f4 0x140a02f50  game/interface/HUDScreenModel.cpp:66
extern "C" void* HUDScreenModel_vftable;
extern "C" void* BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
extern "C" void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
void HUDScreenModel_dtor(void* self)
{
    *(void**)self = &HUDScreenModel_vftable;

    void* source = BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
    if (source)
        BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink((char*)source + 0x10, self);

    void* name = (char*)self + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void* *)&((fields::HUDScreenModel *)self)->hModel_pEntry;
    if (entry) {
        void* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            BSResource_EntryQueue_Push_NiNode(queue, entry);
        }
    }

    BSFixedString_dtor(name);
    *(void**)self = &BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDScreenModel = 0;
}

// @f4 0x140a03020  game/interface/HUDScreenModel.cpp:76
namespace ns_HUDScreenModel_ProcessEvent {
struct Renderer;

extern BSFixedString* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

Renderer* Interface3D_Renderer_GetByName(BSFixedString* table);
bool UI_CustomRendererHasQuads(BSFixedString* table, BSFixedString* screenData);
void Interface3D_Renderer_Enable(Renderer* item, bool value);
void Interface3D_Renderer_Disable(Renderer* item);

struct Renderer {
    uint8_t padding[0x4c];
    bool bEnabled;
};


struct HUDScreenModel {
    uint8_t padding[0x10];
    BSFixedString data;
};

// HUDScreenModel virtual function slot 1: refresh the highlighted item state.
int HUDScreenModel_ProcessEvent(HUDScreenModel* self)
{
    BSFixedString* data = &self->data;
    Renderer* item = Interface3D_Renderer_GetByName(data);
    if (item == nullptr)
        return Continue;
    bool state = UI_CustomRendererHasQuads(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, data);
    if (state == item->bEnabled)
        return Continue;
    if (state)
        Interface3D_Renderer_Enable(item, false);
    else
        Interface3D_Renderer_Disable(item);
    return Continue;
}
}   // namespace ns_HUDScreenModel_ProcessEvent

// @f4 0x140a030a0  game/interface/HUDScreenModel.cpp:99
namespace ns_HUDScreenModel_InitModel {
struct HUDScreenModel;
struct Object2;
struct NiNode;
struct Object4;
struct Object5;

struct HUDScreenModel
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0x7];
    Object2* hModel_pEntry;
    void InitModel();
};

struct Object2
{
    uint8_t pad0[0x20];
    NiNode* m20;
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual Object4* vf4();
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x54];
    float m60;
    float m64;
    float m68;
};

struct Object5
{
    uint8_t pad0[0x48];
    float m48;
    uint8_t pad4c[0x7];
    unsigned char m53;
};

struct StackObj20
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern "C" float fUIFlatModel_TranslateX_uValue_str;
extern "C" float fUIFlatModel_TranslateY_uValue_str;
extern "C" float fUIFlatModel_TranslateZ_uValue_str;
extern "C" float fHUDOpacity_uValue_str;
extern "C" void* sFlatModelMesh_Shadow_uValue_str;
extern "C" void* sFlatModelMaterial_uValue_str;
extern "C" void* sFlatModelMaterial_Shadow_uValue_str;
extern "C" Object5* Interface3D_Renderer_GetByName(void*);
extern "C" void Interface3D_Renderer_MainScreen_SetBackgroundMode(Object5*, int);
extern "C" void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Object5*, Object4*);
extern "C" void Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(Object5*, void*, void*);
extern "C" void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Object5*, int);
extern "C" void Interface3D_Renderer_Offscreen_SetDisplayMode(Object5*, int, int, void*);
extern "C" void Interface3D_Renderer_Offscreen_SetPostEffect(Object5*, int);
extern "C" void NiAVObject_Update(Object4*, void*);

void HUDScreenModel::InitModel()
{
    StackObj20 data;
    Object4* result = hModel_pEntry->m20->vf4();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m_uiRefCount);
    }
    float value0 = fUIFlatModel_TranslateX_uValue_str;
    float value1 = fUIFlatModel_TranslateY_uValue_str;
    float value2 = fUIFlatModel_TranslateZ_uValue_str;
    result->m60 = value0;
    result->m64 = value1;
    result->m68 = value2;
    data.m8 = 0;
    data.m10 = 0;
    data.m18 = 0;
    data.m0 = 0.0f;
    NiAVObject_Update(result, &data);
    Object5* renderer = Interface3D_Renderer_GetByName(&m10);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, result);
    Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, Interface3D::SM_SCREEN_ATTACHED, 0, sFlatModelMaterial_uValue_str);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(renderer, sFlatModelMesh_Shadow_uValue_str, sFlatModelMaterial_Shadow_uValue_str);
    Interface3D_Renderer_Offscreen_SetPostEffect(renderer, Interface3D::PE_HUD_GLASS);
    renderer->m53 = 1;
    Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, Interface3D::BG_LIVE);
    renderer->m48 = fHUDOpacity_uValue_str;
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, Interface3D::OM_FULL_FRAME);
    long count0 = _InterlockedDecrement((long*)&result->m_uiRefCount);
    if (count0 == 0)
    {
        result->DeleteThis();
    }
}
}   // namespace ns_HUDScreenModel_InitModel

// @f4 0x140a03250
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDScreenModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
