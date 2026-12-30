// Functions of bsshader/shaders/BSBloodSplatterShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "NiPointer.h"
#include "types/BSShaderProperty.h"

// @f4 0x1428325e0  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:53
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern __declspec(thread) unsigned etMemContextS;
struct TagScope{unsigned old;TagScope(unsigned tag):old(etMemContextS){etMemContextS=tag;}~TagScope(){etMemContextS=old;}};
struct Clone;
struct __declspec(novtable) Base_BSShaderProperty_ctor {virtual void slot0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Base_BSShaderProperty_ctor() throw();};
struct BSBloodSplatterShaderProperty:Base_BSShaderProperty_ctor{void* field70;void* field78;void* field80;unsigned field88;void* field90;BSBloodSplatterShaderProperty() throw():field70(0),field78(0),field80(0),field88(0),field90(0){}void CopyMembers(BSBloodSplatterShaderProperty*,Clone*);BSBloodSplatterShaderProperty* CreateClone(Clone*);};
BSBloodSplatterShaderProperty* BSBloodSplatterShaderProperty::CreateClone(Clone* context){TagScope tag(0x1c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(BSBloodSplatterShaderProperty),0,false);BSBloodSplatterShaderProperty* clone=storage?new(storage)BSBloodSplatterShaderProperty:0;CopyMembers(clone,context);return clone;}

// @f4 0x1428327b0  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:93
namespace ns_BSBloodSplatterShaderProperty_dtor {


class NiTexture : public NiRefObject
{
};


class BSBloodSplatterShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSBloodSplatterShaderProperty();

    NiPointer<NiTexture> spTexture[3];
    int eTextureClampMode;
    float* pfFadeAlpha;
};

// src: PC_PDB_2019 0x1428327b0
BSBloodSplatterShaderProperty::~BSBloodSplatterShaderProperty()
{
    for (unsigned int i = 0; i < 3; ++i)
        spTexture[i] = 0;
}
}   // namespace ns_BSBloodSplatterShaderProperty_dtor
