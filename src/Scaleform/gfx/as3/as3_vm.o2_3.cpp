// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include "shared/HandleManager.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x14208a9f0  Scaleform/gfx/as3/as3_vm.h:2381
namespace ns_Scaleform_GFx_AS3_VM_CreateObject {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_VM_Construct(void*, void*, void*, void*, int, void*, unsigned char);
void* Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void* Scaleform_GFx_AS3_VM_CreateObject(Object* apArg1, Object2* apArg2, void* gname, void* appDomain, void* apArg5, int argc, void* argv)
{
    unsigned char result = Scaleform_GFx_AS3_VM_Construct(apArg1, gname, appDomain, apArg5, argc, argv, 0);
    if (apArg1->ma8 != 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    if (result != 0)
    {
        Scaleform_GFx_AS3_VM_ExecuteCode(apArg1, 1);
    }
    apArg2->m0 = (apArg1->ma8 == 0);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_CreateObject

// @f4 0x14208aa80  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1943
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateObjectInterface {
struct MemoryHeap {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50(uint32_t size, uint32_t align);
};

struct MovieRoot {
    uint8_t unk00[0x10];
    struct MovieImpl* inner;
};

struct MovieImpl {
    uint8_t unk00[0x40];
    MemoryHeap* allocator;
};

struct Target {
    uint8_t unk00[0x38];
    void* unk38;
};

extern const char Scaleform_GFx_Value_ObjectInterface_vftable;

void Scaleform_GFx_AS3_MovieRoot_CreateObjectInterface(MovieRoot* owner, Target* movie)
{
    MemoryHeap* allocator = owner->inner->allocator;
    void* block = allocator->unk50(0x10, 0);
    if (block != 0) {
        *(void**)((uint8_t*)block + 8) = movie;
        *(const char**)block = &Scaleform_GFx_Value_ObjectInterface_vftable;
        movie->unk38 = block;
    } else {
        movie->unk38 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateObjectInterface

// @f4 0x14208aad0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1665
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateObjectValue {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class MovieRoot;
        }
    }

    // src: PC_PDB_2019 (class and member names)
    class RefCountVImpl {
    public:
        void AddRef();
    };

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            uint8_t pad00[0x18];
            unsigned int RefCount;  // 18
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class Value {
        public:
            enum ValueType {
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10,
                VT_Closure = 11,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8F
            };

            class ObjectInterface;

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

            ObjectInterface* pObjectInterface;  // 00
            unsigned int Type;                  // 08
            void* pData;                        // 10
            unsigned __int64 DataAux;           // 18

        protected:
            void ReleaseManagedValue();

            friend class AS3::MovieRoot;
        };

        class Value::ObjectInterface {
        public:
            void* pVtableOrPad;
            void* pMovieRoot;
        };

        namespace AS3 {
            // src: PC_PDB_2019 (class name).  Reasoned layout: the traits kind at +0x78, flags at +0x70.
            class Traits {
            public:
                enum { Traits_Array = 7, Traits_DisplayObjectFirst = 0x11, Traits_DisplayObjectCount = 0xC };
                enum { kFlagBit_Interface = 5 };

                bool IsDisplayObjectTraits() const
                {
                    return static_cast<unsigned int>(TraitsType - Traits_DisplayObjectFirst) < Traits_DisplayObjectCount &&
                           (static_cast<uint8_t>(~(Flags >> kFlagBit_Interface)) & 1);
                }

                uint8_t pad00[0x70];
                uint8_t Flags;          // 70
                uint8_t pad71[0x78 - 0x71];
                int TraitsType;         // 78
            };

            // src: PC_PDB_2019 (class name).  Reasoned layout: the traits at +0x28, the GC reference count at +0x20.
            class Object {
            public:
                void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

                uint8_t pad00[0x20];
                unsigned int RefCount;  // 20
                uint8_t pad24[0x28 - 0x24];
                Traits* pTraits;        // 28
            };

            // Adds the reference a GFx::Value of the given type holds on its data.
            inline void AddValueRef(unsigned int auiType, void* apData)
            {
                switch (static_cast<int>(auiType & Value::VTC_TypeMask)) {
                case Value::VT_String:
                    ++reinterpret_cast<ASStringNode*>(apData)->RefCount;
                    break;
                case Value::VT_StringW:
                    reinterpret_cast<RefCountVImpl*>(reinterpret_cast<char*>(apData) - 0x18)->AddRef();
                    break;
                case Value::VT_Object:
                case Value::VT_Array:
                case Value::VT_DisplayObject:
                    reinterpret_cast<Object*>(apData)->AddRef();
                    break;
                case Value::VT_Closure:
                    reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(apData) & ~static_cast<unsigned __int64>(2))->AddRef();
                    break;
                }
            }

            // src: PC_PDB_2019 (class and member names)
            class MovieRoot {
            public:
                bool CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj);
            };

            // src: PC_PDB_2019 0x14208aad0
            bool MovieRoot::CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj)
            {
                Object* pobj = reinterpret_cast<Object*>(pdata);
                const Traits& tr = *pobj->pTraits;
                unsigned int type = Value::VT_Object;
                if (tr.IsDisplayObjectTraits())
                    type = Value::VT_DisplayObject;
                else if (tr.TraitsType == Traits::Traits_Array)
                    type = Value::VT_Array;

                if (pval->IsManagedValue())
                    pval->ReleaseManagedValue();
                type |= Value::VTC_ManagedBit;
                pval->pData = pdata;
                pval->pObjectInterface = pobjifc;
                pval->Type = type;
                AddValueRef(type, pdata);
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateObjectValue

// @f4 0x14208aba0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1649
namespace ns_Scaleform_GFx_Value_ObjectInterface_CreateObjectValue {
namespace Scaleform
{
namespace GFx
{

class Value;

class ObjectInterfaceBase
{
public:
	virtual ~ObjectInterfaceBase();
};

namespace AS3
{
class MovieRoot;
}

class Value
{
public:
	class ObjectInterface : public ObjectInterfaceBase
	{
	public:
		bool CreateObjectValue(Value* pval, void* pdata, bool isdobj);

	private:
		void* m_pMovieRootHolder;
	};
};

bool Scaleform_GFx_AS3_MovieRoot_CreateObjectValue(void* self, Value* pval, Value::ObjectInterface* piface, void* pdata, bool isdobj);

namespace AS3
{
class MovieRoot
{
public:
	bool CreateObjectValue(Value* pval, Value::ObjectInterface* piface, void* pdata, bool isdobj);
};
}

// src: PC_PDB_2019 0x14208aba0
bool Value::ObjectInterface::CreateObjectValue(Value* pval, void* pdata, bool isdobj)
{
	AS3::MovieRoot* pmovieRoot = *reinterpret_cast<AS3::MovieRoot* const*>(reinterpret_cast<const char*>(m_pMovieRootHolder) + 0x18);
	return Scaleform_GFx_AS3_MovieRoot_CreateObjectValue(pmovieRoot, pval, this, pdata, isdobj);
}

}
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_CreateObjectValue

// @f4 0x14208abd0  Scaleform/gfx/as3/as3_avmbitmap.cpp:281
namespace ns_Scaleform_GFx_AS3_AvmBitmap_CreateRenderNode {
struct Object;
struct MemoryHeap;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    MemoryHeap* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual Object3* vf10(int, int);
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    int m98; // +0x98
};

struct Object4
{
    uint8_t pad0[0x48];
    Object5* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_TreeShape_NodeData_vftable[];
void* Scaleform_Render_TreeNode_NodeData_ctor_EntryData(Object3*, int);
unsigned char Scaleform_GFx_AS3_AvmBitmap_CreateBitmapShape(void*);
void* Scaleform_Render_ContextImpl_Context_createEntryHelper(Object*, Object3*);
void* Scaleform_Render_ContextImpl_Entry_destroyHelper(void*);

void* Scaleform_GFx_AS3_AvmBitmap_CreateRenderNode(Object4* apArg1, Object6* apArg2, Object* context)
{
    Object3* result = (Object3*)(context->m0->vf10(0xa0, 0));
    if (result != 0)
    {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(result, 0 + 3);
        result->m0 = Scaleform_Render_TreeShape_NodeData_vftable;
        (&result->m90)[0] = 0;
        result->m98 = 0;
    }
    void* result3 = Scaleform_Render_ContextImpl_Context_createEntryHelper(context, result);
    if (apArg1->m48 != 0)
    {
        void* value4 = apArg1->m48;
        if (--apArg1->m48->m8 == 0)
        {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(value4);
        }
    }
    apArg1->m48 = (Object5*)result3;
    unsigned char result5 = Scaleform_GFx_AS3_AvmBitmap_CreateBitmapShape(apArg1);
    if (result5 == 0)
    {
        if (apArg1->m48 != 0)
        {
            void* value7 = apArg1->m48;
            if (--apArg1->m48->m8 == 0)
            {
                Scaleform_Render_ContextImpl_Entry_destroyHelper(value7);
            }
        }
        apArg1->m48 = 0;
        apArg2->m0 = 0;
    }
    else
    {
        if (apArg1->m48 != 0)
        {
            ++apArg1->m48->m8;
        }
        apArg2->m0 = apArg1->m48;
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_CreateRenderNode

// @f4 0x14208acc0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:891
namespace ns_Scaleform_GFx_AS3_ShapeObject_CreateRenderNode {
typedef uint64_t (*Callback0R)(void);
extern void Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_ShapeObject_CreateRenderNode(int64_t *argument1,uint64_t argument2,uint64_t context)
{
  int64_t value1;
  uint64_t value2;

  value1 = argument1[0x19];
  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x210)))();
  Scaleform_GFx_ShapeBaseCharacterDef_CreateTreeShape((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(context), (uint64_t)(value2));
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_CreateRenderNode

// @f4 0x14208ad10  Scaleform/gfx/as3/as3_movieroot.cpp:1331
namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateSprite {
namespace Scaleform {
namespace GFx {

class TimelineDef;
class MovieDefImpl;
class InteractiveObject;
class DisplayObjectBase;
class Resource;
class MovieImpl;

class CharacterDef {
public:
    enum CharacterDefType {
        CharacterDefType_9 = 9
    };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;

    CharacterCreateInfo(CharacterDef* pdef, MovieDefImpl* pdefImpl, Resource* pres = 0)
        : pCharDef(pdef), pBindDefImpl(pdefImpl), pResource(pres) {}
};

class ResourceId {
public:
    unsigned int Id;

    ResourceId() : Id(0) {}
    ResourceId(unsigned int id) : Id(id) {}
    ResourceId(const ResourceId& o) : Id(o.Id) {}
};

class Sprite {
public:
    void SetLoadedSeparately(bool loadedSeparately);
};

class AS3Support {
public:
    virtual ~AS3Support();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual DisplayObjectBase* CreateCharacterInstance(
        MovieImpl* pMovie,
        CharacterCreateInfo const& ccinfo,
        InteractiveObject* parent,
        ResourceId id,
        CharacterDef::CharacterDefType type);
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();
    int RefCount;
    int pad0C;
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    AS3Support* pASSupport;
    AS3Support* GetAS3Support() const { return pASSupport; }
};

namespace AS3 {

class MovieRoot : public ASMovieRootBase {
public:
    // src: PC_PDB_2019 0x14208ad10
    Sprite* CreateSprite(
        TimelineDef* pdef,
        MovieDefImpl* pdefImpl,
        InteractiveObject* parent,
        ResourceId id,
        bool loadedSeparately);
};

Sprite* MovieRoot::CreateSprite(
    TimelineDef* pdef,
    MovieDefImpl* pdefImpl,
    InteractiveObject* parent,
    ResourceId id,
    bool loadedSeparately)
{
    CharacterCreateInfo ccinfo((CharacterDef*)pdef, pdefImpl, 0);
    Sprite* psprite = (Sprite*)GetAS3Support()->CreateCharacterInstance(
        GetMovieImpl(),
        ccinfo,
        parent,
        id,
        CharacterDef::CharacterDefType_9);
    psprite->SetLoadedSeparately(loadedSeparately);
    return psprite;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_CreateSprite

// @f4 0x14208afd0  Scaleform/gfx/GFx_ASString.h:925
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringBuiltinManagerT_CreateString_String(int64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t uint;

  uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  *argument2 = uint;
  *(int *)(uint + 0x18) = *(int *)(uint + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b010  Scaleform/gfx/GFx_ASString.h:922
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char(uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringBuiltinManagerT_CreateString_char(int64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASStringManager_CreateStringNode_char((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b040  Scaleform/gfx/GFx_ASString.h:924
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringBuiltinManagerT_CreateString_uint64(int64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t uint;

  uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = uint;
  *(int *)(uint + 0x18) = *(int *)(uint + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b070  Scaleform/gfx/GFx_ASString.h:923
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringBuiltinManagerT_CreateString_wchar_t(int64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b0a0  Scaleform/gfx/GFx_ASString.h:804
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringManager_CreateString_String(uint64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t uint;

  uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint64_t)(argument1), (uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  *argument2 = uint;
  *(int *)(uint + 0x18) = *(int *)(uint + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b0e0  Scaleform/gfx/GFx_ASString.h:796
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char(uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringManager_CreateString_char(uint64_t argument1,int64_t *argument2,uint64_t argument3)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASStringManager_CreateStringNode_char((uint64_t)(argument1), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b100  Scaleform/gfx/GFx_ASString.h:800
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringManager_CreateString_uint64(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t uint;

  uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = uint;
  *(int *)(uint + 0x18) = *(int *)(uint + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b130  Scaleform/gfx/GFx_ASString.h:817
extern uint64_t Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringManager_CreateString_wchar_t(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4)
{
  int64_t value1;

  value1 = Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}

// @f4 0x14208b320  Scaleform/render/Render_Image.h:1501
namespace ns_Scaleform_Render_ImageDelegate_CreateSubImage {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
    virtual void GetAsImage();
    virtual void IsDelegate();
    virtual void CreateSubImage();
};


void Scaleform_Render_ImageDelegate_CreateSubImage(ImageDelegate* apArg1)
{
    apArg1->pImage->CreateSubImage();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_CreateSubImage

// @f4 0x14208b500  Scaleform/render/Render_Image.h:1388
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Image_Decode()
{
    return false;
}

// @f4 0x14208b510  Scaleform/render/Render_Image.h:1262
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ImageBase_Decode()
{
    return false;
}

// @f4 0x14208b520  Scaleform/render/Render_Image.h:1496
namespace ns_Scaleform_Render_ImageDelegate_Decode {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
};


void Scaleform_Render_ImageDelegate_Decode(ImageDelegate* apArg1)
{
    apArg1->pImage->Decode();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_Decode

// @f4 0x14208b530  Scaleform/gfx/as3/as3_gc.h:179
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Decrement {
// src: PC_PDB_2019 0x14208b530
//
// Drops one reference and returns the remaining count.

struct RefCountBaseGC {
    unsigned char pad_0000[0x20];
    volatile unsigned int m_uiRefCount;   // +0x20
};

unsigned int Scaleform_GFx_AS3_RefCountBaseGC_328_Decrement(RefCountBaseGC* apThis)
{
    --apThis->m_uiRefCount;
    return apThis->m_uiRefCount & 0x3FFFFF;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Decrement

// @f4 0x14208b540  Scaleform/gfx/as3/as3_avminteractiveobj.h:156
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_DecrementMouseOverCnt {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

struct AvmInteractiveObj
{
    uint8_t unknown000[0x40];
    uint8_t mouseOverCnt;
};

}}}

unsigned int Scaleform_GFx_AS3_AvmInteractiveObj_DecrementMouseOverCnt(Scaleform::GFx::AS3::AvmInteractiveObj* object)
{
    uint8_t count = object->mouseOverCnt;
    if (count != 0)
    {
        unsigned int next = --count;
        object->mouseOverCnt = next;
        return next;
    }
    return 0xffffffff;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_DecrementMouseOverCnt

// @f4 0x14208b560  Scaleform/gfx/GFx_InteractiveObject.h:409
namespace ns_Scaleform_GFx_InteractiveObject_DecrementRollOverCnt {
namespace Scaleform
{
namespace GFx
{

class InteractiveObject
{
public:
    unsigned int DecrementRollOverCnt();
};

// src: PC_PDB_2019 0x14208b560
unsigned int InteractiveObject::DecrementRollOverCnt()
{
    unsigned char& count = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0xc0);
    if (count)
    {
        --count;
        return count;
    }
    return 0xFFFFFFFFu;
}

}
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_DecrementRollOverCnt

// @f4 0x14208b990  Scaleform/gfx/as3/as3_vm.cpp:6239
namespace ns_Scaleform_GFx_AS3_Object_DeleteProperty {
struct SubObject
{
    char unk00[0x70];
    uint8_t flags;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    SubObject* subObject;
};

void Scaleform_GFx_AS3_Object_DeleteDynamicSlotValuePair(Object* object, uint8_t* out, void* context, uint8_t flag);

uint8_t* Scaleform_GFx_AS3_Object_DeleteProperty(Object* object, uint8_t* out, void* prop_name)
{
    SubObject* sub = object->subObject;
    uint8_t flag = (uint8_t)(sub->flags >> 1);
    if (flag & 1)
        Scaleform_GFx_AS3_Object_DeleteDynamicSlotValuePair(object, out, prop_name, flag);
    else
        *out = 0;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_DeleteProperty

// @f4 0x14208e300  Scaleform/gfx/as3/as3_vm.cpp:1185
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_XMLSupport_DescribeType() {
}

// @f4 0x14208e820  Scaleform/render/Render_Context.h:976
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t Scaleform_Render_ContextImpl_DestroyCalls;

class ContextData_ImplMixin
{
public:
    virtual void unknown000(uint32_t);
};

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeShape(ContextData_ImplMixin* object)
{
    ++Scaleform_Render_ContextImpl_DestroyCalls;
    object->unknown000(0);
}

// @f4 0x14208e830  Scaleform/gfx/as3/as3_slot.cpp:706
namespace ns_Scaleform_GFx_AS3_SlotInfo_DestroyPrimitiveMember {
struct RefCounted;
struct RefTarget;

struct LocalRefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count18;
    uint32_t unk1c;
    uint32_t flags20;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);
void Scaleform_GFx_AS3_Destruct_Scaleform_GFx_AS3_Value(void* ptr);

void Scaleform_GFx_AS3_SlotInfo_DestroyPrimitiveMember(int* header, uint8_t* obj)
{
    int32_t tag = header[0];
    int64_t offset = (int64_t)tag >> 15;
    int32_t kind = ((int32_t)((uint32_t)tag << 17) >> 27) - 2;
    uint8_t* slot = offset + obj;

    switch (kind)
    {
    case 0:
        Scaleform_GFx_AS3_Destruct_Scaleform_GFx_AS3_Value(slot);
        break;

    case 1:
    {
        uint64_t* value = (uint64_t*)slot;
        uint64_t raw = *value;
        if (raw != 0)
        {
            uint64_t masked = raw & 0xfffffffffffffff9ULL;
            if (masked & 1)
            {
                uint32_t low = *(uint32_t*)slot;
                *value = (uint64_t)(low & 6) - 1 + masked;
            }
            else
            {
                uint32_t flags = ((LocalRefCounted*)masked)->flags20;
                if ((flags & 0x3fffff) != 0)
                {
                    ((LocalRefCounted*)masked)->flags20 = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)(masked));
                }
            }
        }
        break;
    }

    case 7:
    {
        LocalRefCounted* object = *(LocalRefCounted**)slot;
        if (object != 0 && --object->count18 == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)object);
        break;
    }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_DestroyPrimitiveMember

// @f4 0x14208e8b0  Scaleform/kernel/sf_allocator.h:432
struct FlagObject
{
    uint64_t unk00;
    uint32_t flags;
};

void Scaleform_GFx_Value_ReleaseManagedValue();

void Scaleform_ConstructorCPP_Scaleform_GFx_Value_Destruct(FlagObject* object)
{
    uint32_t flags = object->flags;
    if ((uint8_t)(flags >> 6) & 1) {
        Scaleform_GFx_Value_ReleaseManagedValue();
        object->flags = 0;
    } else {
        object->flags = 0;
    }
}

// @f4 0x14208e980  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_Destruct {
struct MemoryHeap;
struct MethodInfo;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct MethodInfo
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_Destruct(MethodInfo* p)
{
    Scaleform_Memory_pGlobalHeap->vf12(p->m20);
    Scaleform_Memory_pGlobalHeap->vf12(p->m8);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_Destruct

// @f4 0x14208e9c0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_AS3 {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Pair
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_ConstructorMov_Destruct_AS3(Pair* p)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(&p->unknown010);
    RefCounted* refCounted = p->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_AS3

// @f4 0x14208e9f0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Slots_Pair_Destruct {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Pair
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void Scaleform_GFx_AS3_SlotInfo_dtor(void* object);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Slots_Pair_Destruct(Pair* p)
{
    Scaleform_GFx_AS3_SlotInfo_dtor(&p->unknown010);
    RefCounted* refCounted = p->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(refCounted);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Slots_Pair_Destruct

// @f4 0x14208ec10  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Destruct {
struct SharedHandle;

struct RefCounted
{
    int32_t refCount;
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    RefCounted* item;
    void* unk10;
    void* unk18;
};

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* owner) = 0;
};

extern HandleManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(SharedHandle*);

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Destruct(Value* p)
{
    uint32_t flags = p->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low <= 9)
        return;

    if (((uint8_t)(flags >> 9) & 1) != 0)
    {
        RefCounted* item = p->item;
        if (--item->refCount == 0)
            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(item);

        p->item = 0;
        p->flags &= 0xfffffde0;
        p->unk10 = 0;
        p->unk18 = 0;
    }
    else
    {
        return Scaleform_GFx_AS3_Value_ReleaseInternal(reinterpret_cast<SharedHandle*>(p));
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Destruct

// @f4 0x14208ecc0  Scaleform/kernel/sf_allocator.h:438
namespace ns_Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray {
namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount; // +0x20

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

struct SlotInfo {
    void* f00; // +0x00
    union {
        unsigned int Bits;
        struct {
            unsigned int b0 : 6;
            unsigned int IsRef : 1;
        };
    }; // +0x08
    unsigned int pad0c;
    unsigned __int64 PtrVal; // +0x10
    void* f18; // +0x18

    bool IsRefFlag() const { return ((Bits >> 6) & 1) != 0; }

    __forceinline ~SlotInfo() {
        unsigned int b = Bits;
        if (IsRefFlag()) {
            unsigned __int64 ptr = PtrVal;
            switch (static_cast<int>(b & 0x8F)) {
            case 6: {
                ASStringNode* p = reinterpret_cast<ASStringNode*>(ptr);
                if (--p->RefCount == 0)
                    p->ReleaseNode();
                break;
            }
            case 7: {
                RefCountVImpl* p = reinterpret_cast<RefCountVImpl*>(ptr - 0x18);
                p->Release();
                break;
            }
            case 8:
            case 9:
            case 10: {
                const RefCountBaseGC<328>* p = reinterpret_cast<const RefCountBaseGC<328>*>(ptr);
                p->Release();
                break;
            }
            case 11: {
                const RefCountBaseGC<328>* p = reinterpret_cast<const RefCountBaseGC<328>*>(ptr & ~static_cast<unsigned __int64>(2));
                p->Release();
                break;
            }
            default:
                break;
            }
            f00 = 0;
        }
        Bits = 0;
    }
};

void DestructArray(SlotInfo* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~SlotInfo();
    }
}

}
}
}
}   // namespace ns_Scaleform_ConstructorCPP_Scaleform_GFx_Value_DestructArray

// @f4 0x14208edd0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_Button_CharToRec_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208edd0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };


    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        class ButtonRecord;

        namespace Button
        {
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord*    Record;
            };
        }
    }

    template void ConstructorMov<GFx::Button::CharToRec >::DestructArray(GFx::Button::CharToRec* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_Button_CharToRec_DestructArray

// @f4 0x14208ee20  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_DocView {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208ee20
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace Render { namespace Text
    {
        class ImageDesc : public RefCountNTSImpl
        {
        };

        namespace DocView { namespace ImageSubstitutor
        {
            struct Element
            {
                wchar_t         SubString[20];
                Ptr<ImageDesc>  pImageDesc;
                uint8_t         SubStringLen;
            };
        } }
    } }

    template void ConstructorMov<Render::Text::DocView::ImageSubstitutor::Element>::DestructArray(Render::Text::DocView::ImageSubstitutor::Element* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_DocView

// @f4 0x14208ee70  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208ee70
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    void Scaleform_RefCountImpl_Release(void* object);

    namespace Render
    {
        class ComplexFill
        {
        public:
            // RefCountImpl::Release, not yet named in the shared symbol map.
            void Release() { Scaleform_RefCountImpl_Release(this); }
        };

        struct FillStyleType
        {
            unsigned long     Color;
            Ptr<ComplexFill>  pFill;
        };
    }

    template void ConstructorMov<Render::FillStyleType>::DestructArray(Render::FillStyleType* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_DestructArray

// @f4 0x14208eec0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieImpl_LevelInfo_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208eec0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace GFx
    {
        class InteractiveObject : public RefCountNTSImpl
        {
        };

        namespace MovieImpl
        {
            struct LevelInfo
            {
                int                     Level;
                Ptr<InteractiveObject>  pSprite;
            };
        }
    }

    template void ConstructorMov<GFx::MovieImpl::LevelInfo>::DestructArray(GFx::MovieImpl::LevelInfo* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieImpl_LevelInfo_DestructArray

// @f4 0x14208ef10  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_DestructArray {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_DestructArray(int64_t p,int64_t count)
{
  uint64_t *value1;

  if (count != 0) {
    value1 = (uint64_t *)(p + -0x30 + count * 0x38);
    do {
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1[3]));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      value1 = value1 + -7;
      count = count + -1;
    } while (count != 0);
  }
  return;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_DestructArray

// @f4 0x14208f060  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_AmpMovieObjectDesc {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f060
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    void Scaleform_RefCountImpl_Release(void* object);


    class AmpMovieObjectDesc
    {
    public:
        // RefCountImpl::Release, not yet named in the shared symbol map.
        void Release() { Scaleform_RefCountImpl_Release(this); }
    };


    template void ConstructorMov<Ptr<AmpMovieObjectDesc> >::DestructArray(Ptr<AmpMovieObjectDesc>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_AmpMovieObjectDesc

// @f4 0x14208f0b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayObjectBase {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f0b0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace GFx {
    class DisplayObjectBase : public RefCountNTSImpl
    {
    };
    }

    template void ConstructorMov<Ptr<GFx::DisplayObjectBase> >::DestructArray(Ptr<GFx::DisplayObjectBase>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayObjectBase

// @f4 0x14208f100  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Ptr_InteractiveObject {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f100
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };

    namespace GFx {
    class InteractiveObject : public RefCountNTSImpl
    {
    };
    }

    template void ConstructorMov<Ptr<GFx::InteractiveObject> >::DestructArray(Ptr<GFx::InteractiveObject>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Ptr_InteractiveObject

// @f4 0x14208f150  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All

// @f4 0x14208f1b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_SPtr_ASStringNode {
struct ScrapItemRefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ScrapItemRefCounted* item);

void Scaleform_ConstructorMov_DestructArray_ASStringNode(ScrapItemRefCounted** p, uint64_t count)
{
    ScrapItemRefCounted** cursor = p - 1 + count;
    while (count != 0)
    {
        ScrapItemRefCounted* item = *cursor;
        if (item != 0)
        {
            if ((uintptr_t)item & 1)
                *cursor = (ScrapItemRefCounted*)((uintptr_t)item - 1);
            else if (--item->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(item);
        }
        --cursor;
        --count;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_SPtr_ASStringNode

// @f4 0x14208f210  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_InstanceTraits {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_InstanceTraits(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_InstanceTraits

// @f4 0x14208f270  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All_2 {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All_2(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_GFx_AS3_SPtr_AS3_All_2

// @f4 0x14208f2d0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_NamespaceSet {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_NamespaceSet(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_NamespaceSet

// @f4 0x14208f330  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_ClassTraits {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_ClassTraits(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_ClassTraits

// @f4 0x14208f390  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_VMAbcFile {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_VMAbcFile(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_VMAbcFile

// @f4 0x14208f3f0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_VMAppDomain {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_ConstructorMov_DestructArray_VMAppDomain(uint64_t* p, uint64_t count)
{
    uint64_t* slot = p + count - 1;

    if (count == 0)
        return;

    do
    {
        uint64_t value = *slot;
        if (value != 0)
        {
            if ((value & 1) != 0)
            {
                *slot = value - 1;
            }
            else
            {
                LocalRefCounted* object = (LocalRefCounted*)value;
                uint32_t refs = object->refCount;
                if ((refs & 0x3fffff) != 0)
                {
                    object->refCount = refs - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
                }
            }
        }
        --slot;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_VMAppDomain

// @f4 0x14208f450  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_XML {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl { class XML : public RefCountBaseGC<328> {}; } }

template <class T> struct SPtr
{
    ~SPtr()
    {
        if (pObject) {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

} } }

namespace Scaleform {
template <class T> struct ConstructorMov { static void DestructArray(T* p, size_t count); };

// src: PC_PDB_2019 0x14208f450
template <>
void ConstructorMov<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML> >::DestructArray(GFx::AS3::SPtr<GFx::AS3::Instances::fl::XML>* p, size_t count)
{
    for (p += count - 1; count != 0; --count, --p)
        p->~SPtr();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_XML

// @f4 0x14208f4b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayObject {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void DestroyArena();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_DestructArray_DisplayObject(void* p, unsigned __int64 count)
{
    Object* cur = (Object*)((uint8_t*)((uint8_t*)p - 8) + count * 8);
    unsigned __int64 cur2 = count;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value3 = cur->m0;
            if (--cur->m0->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value3);
            }
        }
        cur = (Object*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_DisplayObject

// @f4 0x14208f500  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ASString_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f500
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        class ASStringNode
        {
        public:
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            void ReleaseNode();

            const char*      pData;
            ASStringManager* pManager;
            ASStringNode*    pNextAlloc;
            uint32_t         RefCount;
            uint32_t         HashFlags;
            uint32_t         Size;
        };

        class ASConstString
        {
        public:
            ~ASConstString() { pNode->Release(); }

        protected:
            mutable ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };
    }

    template void ConstructorMov<GFx::ASString >::DestructArray(GFx::ASString* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ASString_DestructArray

// @f4 0x14208f550  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_CallFrame_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f550
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    namespace GFx { namespace AS3
    {
        class Value
        {
        public:
            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class CallFrame
        {
        public:
            ~CallFrame();

            bool         DiscardResult;
            bool         ACopy;
            UPInt        ScopeStackBaseInd;
            const UPInt* CP;
            void*        pRegisterFile;
            void*        pHeap;
            void*        pFile;
            UPInt        MBIIndex;
            const void*  pSavedScope;
            const void*  OriginationTraits;
            void*        pScopeStack;
            Value*       PrevInitialStackPos;
            void*        DefXMLNamespace;
            Value*       PrevFirstStackPos;
            Value        Invoker;
        };
    } }

    template void ConstructorMov<GFx::AS3::CallFrame>::DestructArray(GFx::AS3::CallFrame* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_CallFrame_DestructArray

// @f4 0x14208f5b0  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Multiname_DestructArray {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208f5b0
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    namespace GFx { namespace AS3
    {
        class GASRefCountBase;

        template<class T>
        class SPtr
        {
        public:
            T* pObject;
        };

        namespace Abc
        {
            enum MultinameKind
            {
                MN_QName = 0x07
            };
        }

        class Value
        {
        public:
            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

        class Multiname
        {
        public:
            ~Multiname();

            Abc::MultinameKind    Kind;
            SPtr<GASRefCountBase> Obj;
            Value                 Name;
        };
    } }

    template void ConstructorMov<GFx::AS3::Multiname>::DestructArray(GFx::AS3::Multiname* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Multiname_DestructArray

// @f4 0x14208f620  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray {
// src: PC_PDB_2019 0x14208f620
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Array.h / SF_Memory.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class WeakProxy
            {
            public:
                void Release()
                {
                    if (--RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(this);
                }

                int RefCount;
            };
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef()
                {
                    Bonus->Release();
                    Flags &= ~(kKindMask | kWeakRef);
                    Bonus = 0;
                    value.VPtr[0] = 0;
                    value.VPtr[1] = 0;
                }

            public:
                unsigned int Flags;
                WeakProxy* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}


namespace Scaleform
{
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* p, UPInt count);
    };
}

template <>
void Scaleform::ConstructorMov<Scaleform::GFx::AS3::Value>::DestructArray(Scaleform::GFx::AS3::Value* p, Scaleform::UPInt count)
{
    p += count - 1;
    for (UPInt i = 0; i < count; ++i, --p)
        p->~Value();
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray

// @f4 0x14208f7d0  Scaleform/gfx/as3/as3_traits.cpp:1283
namespace ns_Scaleform_GFx_AS3_Traits_DestructTail {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                mutable unsigned RefCount;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                ~Value() { ReleaseIfRefCounted(); }

                int GetKind() const { return (int)(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.p1 = 0;
                        value.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();

            public:
                unsigned Flags;
                union
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                struct
                {
                    void* p1;
                    void* p2;
                } value;
            };

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value,
                    BT_ValueArray,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                SInt32 GetValueInd() const { return ValueInd; }
                bool IsCppBinding() const { return CppBinding != 0; }

                __forceinline void DestroyPrimitiveMember(Object& obj) const
                {
                    char* p = (char*)&obj + GetValueInd();
                    switch (GetBindingType())
                    {
                    case BT_ValueArray:
                        ((Value*)p)->~Value();
                        break;
                    case BT_ObjectAS:
                        {
                            UPInt& v = *(UPInt*)p;
                            if (v)
                            {
                                UPInt ptr = v & ~(UPInt)6;
                                if (ptr & 1)
                                    v = (UPInt)((int)v & 6) + (ptr - 1);
                                else
                                    ((const RefCountBaseGC<328>*)ptr)->Release();
                            }
                        }
                        break;
                    case BT_String:
                        {
                            ASStringNode* node = *(ASStringNode**)p;
                            if (node)
                                node->Release();
                        }
                        break;
                    default:
                        break;
                    }
                }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                void* pNs;
                void* CTraits;
                void* File;
                const void* TI;
            };

            class Slots
            {
            public:
                struct Entry
                {
                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                UPInt GetSlotInfoNum() const { return VArraySize + FirstOwnSlotNum; }
                struct EntryView
                {
                    const Entry* pItems;
                    EntryView(const Entry* apItems) : pItems(apItems) {}
                    const Entry& operator[](UPInt i) const { return pItems[i]; }
                };

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind.Get() < 0 || (UPInt)ind.Get() < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);
                    const EntryView& kEntries = EntryView(VArray);
                    return kEntries[(UInt32)ind.Get() - FirstOwnSlotNum].Second;
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                Entry* VArray;
                UPInt VArraySize;
                UPInt VArrayPolicy;
                void* Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            public:
                void DestructTail(Object& obj) const;
            };

            // src: PC_PDB_2019 0x14208f7d0
            void Traits::DestructTail(Object& obj) const
            {
                UPInt i = GetSlotInfoNum();
                while (i > 0)
                {
                    --i;
                    const SlotInfo& si = GetSlotInfo(AbsoluteIndex(i));
                    if (si.IsCppBinding())
                        continue;
                    si.DestroyPrimitiveMember(obj);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_DestructTail

// @f4 0x14208f920  Scaleform/gfx/as3/as3_avmbutton.cpp:389
namespace ns_Scaleform_GFx_AS3_AvmButton_DetachChild {
namespace Scaleform {

typedef size_t UPInt;

// A counted pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr<C>& other) : pObject(other.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }

    C* pObject;
};

// A growable array of plain items.
template <class T>
class ArrayLH {
public:
    const UPInt& GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Render {

namespace ContextImpl {

struct EntryData;
struct EntryPage;

// The current data of every entry of one page.
struct SnapshotPage {
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryPage* pEntryPage;
    EntryData* pData[72];
};

// A node handle of the render context; its data lives in the page's snapshot.
class Entry {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0) {
            destroyHelper();
        }
    }

protected:
    void destroyHelper();

    inline EntryPage* getEntryPage() const;
    inline ptrdiff_t getIndex() const;

    EntryData* pNative;
    UPInt RefCount;
    void* pChange;
    void* pPropagateNext;
    Entry* pParent;
    Entry* pPrev;
    Entry* pNext;
};

// A page of entries; pages are 4 KB aligned so an entry finds its page from its own address.
struct EntryPage {
    EntryPage* pPrev;
    EntryPage* pNext;
    UPInt UseCount;
    void* pContext;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[72];
};

inline EntryPage* Entry::getEntryPage() const
{
    return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~static_cast<UPInt>(0xfff));
}

inline ptrdiff_t Entry::getIndex() const
{
    const Entry* first = getEntryPage()->Entries;
    const intptr_t distance = reinterpret_cast<intptr_t>(this) - reinterpret_cast<intptr_t>(first);
    return distance / static_cast<ptrdiff_t>(sizeof(Entry));
}

// The data common to every entry.
struct EntryData {
    void* pVTable;
    UPInt Type;
};

} // namespace ContextImpl

class TreeNode;

// The children of a container: up to two nodes in place, or a counted block of more.
class TreeNodeArray {
public:
    struct ArrayData {
        UPInt RefCount;
        UPInt Size;
        TreeNode* pNodes[1];
    };

    UPInt GetSize() const
    {
        if (!pNodes[0]) {
            return 0;
        }
        if (hasArrayData()) {
            return getArrayData()->Size;
        }
        return pNodes[1] ? 2 : 1;
    }

    TreeNode* GetAt(UPInt index) const
    {
        return (hasArrayData() ? getArrayData()->pNodes : pNodes)[index];
    }

private:
    bool hasArrayData() const { return (reinterpret_cast<UPInt>(pNodes[0]) & 1) != 0; }
    ArrayData* getArrayData() const
    {
        return reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pNodes[0]) & ~static_cast<UPInt>(1));
    }

    TreeNode* pNodes[2];
};

class TreeNode : public ContextImpl::Entry {
public:
    // The display state of a node (matrices, bounds, states).
    struct NodeData : ContextImpl::EntryData {
        // src: reasoned layout for state preceding the child list
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
    };

    TreeNode* GetParent() const { return static_cast<TreeNode*>(pParent); }
};

class TreeContainer : public TreeNode {
public:
    struct NodeData : TreeNode::NodeData {
        TreeNodeArray Children;
    };

    UPInt GetSize() const
    {
        const UPInt slot = static_cast<UPInt>(getIndex()) & UINT32_MAX;
        const ContextImpl::SnapshotPage* snapshot = getEntryPage()->pSnapshotPage;
        return static_cast<const NodeData*>(snapshot->pData[slot])->Children.GetSize();
    }

    TreeNode* GetAt(UPInt index) const
    {
        const ContextImpl::SnapshotPage& snapshot = *getEntryPage()->pSnapshotPage;
        const unsigned slot = static_cast<unsigned>(getIndex());
        return static_cast<const NodeData&>(*snapshot.pData[slot]).Children.GetAt(index);
    }
    void Remove(UPInt index, UPInt count);
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;

class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
    void SetParent(InteractiveObject* parent) { pParent = parent; }

    void* pVTable;
    UPInt RefCount;
    void* pWeakProxy;
    void* pLogVTable;
    ASMovieRootBase* pASRoot;
    uint32_t Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
};

struct ButtonRecord;

class Button {
public:
    // One character of a button state and the record that placed it.
    struct CharToRec {
        DisplayObjectBase* Char;
        const ButtonRecord* Record;
    };

    // The characters shown in one button state and the render container that holds them.
    // src: PC_PDB_2019 0x1420a2df0
    struct StateCharacters {
        Ptr<Render::TreeContainer> pRenContainer;
        ArrayLH<CharToRec> Characters;
    };

    // src: reasoned layout for object state preceding the state arrays
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    StateCharacters States[4];
};

namespace AS3 {

class AvmButton {
public:
    virtual bool DetachChild(DisplayObjectBase* child);

    Button* GetButton() const { return pDispObj; }

    void* pAvmBaseVTable;
    void* pAS3Obj;
    Button* pDispObj;
};

// Removes the child from the up, over and down states: clears its parent and takes its render node out of
// the container that shows it. Returns whether the child was found in any state.
// src: PC_PDB_2019 0x14208f920
bool AvmButton::DetachChild(DisplayObjectBase* child)
{
    Button* button = GetButton();
    bool detached = false;
    for (int stateIndex = 0; stateIndex < 3; ++stateIndex) {
        // Q14: Bind the size before retaining the container and read it when scanning the characters.
        const UPInt& count = button->States[stateIndex].Characters.GetSize();
        const Button::StateCharacters& state = button->States[stateIndex];
        // Q14: Keep the state container retained for the duration of the scan.
        Render::TreeContainer* container = state.pRenContainer.pObject;
        if (container)
            container->AddRef();
        for (UPInt index = 0, remaining = count; remaining; ++index, --remaining) {
            if (state.Characters[index].Char == child) {
                child->SetParent(0);
                if (child->GetRenderNode()) {
                    Render::TreeContainer* parent =
                        static_cast<Render::TreeContainer*>(child->GetRenderNode()->GetParent());
                    if (parent) {
                        // Q14: Initialize the index before inspecting the child list.
                        UPInt childIndex = 0;
                        const UPInt childCount = parent->GetSize();
                        if (childCount) {
                            do {
                                Render::TreeNode* sibling = parent->GetAt(childIndex);
                                Render::TreeNode* renderNode = child->GetRenderNode();
                                if (sibling != renderNode) {
                                    ++childIndex;
                                } else {
                                    parent->Remove(childIndex, 1);
                                    break;
                                }
                            } while (childIndex < childCount);
                        }
                    }
                }
                detached = true;
            }
        }
        if (container)
            container->Release();
    }
    return detached;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_DetachChild

// @f4 0x14208fb10  Scaleform/gfx/as3/as3_avmdisplayobj.h:216
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObj_DetachChild()
{
    return false;
}

// @f4 0x14208fb20  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:67
void* Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChild();

bool Scaleform_GFx_AS3_AvmDisplayObjContainer_DetachChild()
{
    return (Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChild() != 0);
}

// @f4 0x14208fb40  Scaleform/gfx/as3/as3_gc.h:239
// Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall: increments a 64-bit counter through the second parameter.
void Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall(int unused, uint64_t* value)
{
    (void)unused;
    ++*value;
}

// @f4 0x14208fb50  Scaleform/gfx/as3/as3_socketbuffer.cpp:140
namespace ns_Scaleform_GFx_AS3_SocketBuffer_DiscardReadBytes {
// src: PC_PDB_2019 0x14208fb50
// Scaleform::GFx::AS3::SocketBuffer::DiscardReadBytes

typedef unsigned __int64 UPInt;

class ArrayLHByte
{
public:
    void Scaleform_ArrayDataBase_Reserve_327_4(void* pSource, UPInt auiCount);

    void Resize(UPInt auiNewSize)
    {
        if (auiNewSize < uiSize)
        {
            if (auiNewSize < uiCapacity / 2)
                Scaleform_ArrayDataBase_Reserve_327_4(this, auiNewSize);
        }
        else
        {
            if (auiNewSize > uiCapacity)
                Scaleform_ArrayDataBase_Reserve_327_4(this, auiNewSize + auiNewSize / 4);
        }
        uiSize = auiNewSize;
    }

    unsigned char* pData;        // +0x00
    UPInt uiSize;                // +0x08
    UPInt uiCapacity;            // +0x10
};

class SocketBuffer
{
public:
    void DiscardReadBytes();

    unsigned char m_pad[0x10];   // +0x00
    ArrayLHByte m_kBuffer;       // +0x10
    int m_iBytesRead;            // +0x28
};

void SocketBuffer::DiscardReadBytes()
{
    const int iReadPos = m_iBytesRead;
    if (iReadPos <= 0)
        return;

    for (UPInt i = (UPInt)m_iBytesRead; i < m_kBuffer.uiSize; ++i)
        m_kBuffer.pData[i - (UPInt)m_iBytesRead] = m_kBuffer.pData[i];

    m_kBuffer.Resize(m_kBuffer.uiSize - (UPInt)m_iBytesRead);
    m_iBytesRead = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_DiscardReadBytes

// @f4 0x14208fe20  Scaleform/gfx/as3/as3_movieroot.cpp:1120
namespace ns_Scaleform_GFx_AS3_MovieRoot_DoActions {
struct MovieRoot;
struct Object2;

struct MovieRoot
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x328];
    int m378; // +0x378
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueues(MovieRoot*);
void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void Scaleform_GFx_AS3_MovieRoot_DoActions(MovieRoot* apArg1)
{
    if (apArg1->m378 != 0)
    {
        Scaleform_GFx_AS3_VM_ExecuteCode(apArg1->m48, apArg1->m378);
        if (apArg1->m48->ma8 != 0)
        {
            apArg1->m48->ma8 = 0;
        }
        apArg1->m378 = 0;
    }
    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueues(apArg1);
    if (apArg1->m48->ma8 != 0)
    {
        apArg1->m48->ma8 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_DoActions

// @f4 0x14208fe80  Scaleform/gfx/GFx_DisplayObject.h:932
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObject_DoDisplayCallback() {
}

// @f4 0x14208fe90  Scaleform/gfx/GFx_InteractiveObject.h:313
namespace ns_Scaleform_GFx_InteractiveObject_DoDisplayCallback {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    uint8_t unknown000[0xc8];
    void (*pDisplayCallback)(void *);
    void *DisplayCallbackUserPtr;

    void DoDisplayCallback();
};

void InteractiveObject::DoDisplayCallback()
{
    if (pDisplayCallback != NULL)
        pDisplayCallback(DisplayCallbackUserPtr);
}

} }
}   // namespace ns_Scaleform_GFx_InteractiveObject_DoDisplayCallback

// @f4 0x14208feb0  Scaleform/gfx/as3/as3_value.h:134
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_CheckResult_DoNotCheck() {
}

// @f4 0x14208fec0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:765
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_DoesAbcBelongTo {
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
namespace AS3 {
class AvmDisplayObj;
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj {
public:
    bool DoesAbcBelongTo(Scaleform::GFx::MovieDefImpl * defImpl);
};
}
}
}

// src: PC_PDB_2019 0x14208fec0
bool Scaleform::GFx::AS3::AvmDisplayObj::DoesAbcBelongTo(Scaleform::GFx::MovieDefImpl * defImpl)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)defImpl;
    struct { uint64_t v; } w_v1;
    int64_t v2;

    w_v1.v = *(uint64_t *)(self + 0x10);
    if (w_v1.v == 0) {
        w_v1.v = *(uint64_t *)(self + 8);
    }
    if ((w_v1.v & 1) != 0) {
        w_v1.v = w_v1.v - 1;
    }
    if (w_v1.v != 0) {
        v2 = (*(int64_t (**)(int64_t *))(**(int64_t **)(w_v1.v + 0x28) + 0x38))(*(int64_t **)(w_v1.v + 0x28));
        if ((v2 != 0) && (*(uint8_t **)(*(int64_t *)(v2 + 0x98) + 0x170) == a1)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_DoesAbcBelongTo

// @f4 0x14208ff40  Scaleform/gfx/as3/as3_codeexecute.cpp:2188
namespace ns_Scaleform_GFx_AS3_VM_DropCallFrame {
// src: PC_PDB_2019 0x14208ff40
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class ValueStack {
public:
    void PopReserved(Value* v, bool b);
};
class CtxHolder2 { public: char pad[0xa8]; char flag; };
class CtxHolder1 { public: char pad[0x28]; CtxHolder2* p; };
class CallFrame {
public:
    char b0;
    char pad[0x27];
    CtxHolder1* ctx;
    char pad2[0x20];
    Value* pValue;
    char pad3[0x30];
    ~CallFrame();
};
class VM {
public:
    char pad[0xe8];
    char pad2[8];
    unsigned __int64 CallStackSize;
    char pad3[0x10];
    CallFrame** CallStackPages;
    char pad4[0x1c0];
private:
    void DropCallFrame();
};
void VM::DropCallFrame()
{
    CallFrame** pages = CallStackPages;
    unsigned __int64 i = CallStackSize - 1;
    CallFrame* cf = &pages[i >> 6][i & 0x3f];
    CtxHolder2* h = cf->ctx->p;
    ((ValueStack*)((char*)h + 0x40))->PopReserved(cf->pValue, (cf->b0 == 0 && h->flag == 0) ? true : false);
    if (CallStackSize != 0) {
        unsigned __int64 j = CallStackSize - 1;
        CallFrame* c2 = &CallStackPages[j >> 6][j & 0x3f];
        c2->~CallFrame();
        --CallStackSize;
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_DropCallFrame

// @f4 0x142091df0  Scaleform/gfx/as3/as3_tracer.cpp:8798
namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2 {
// Scaleform::GFx::AS3::Tracer::EmitGetAbsObject2   // src: PC_PDB_2019 0x142091df0

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

namespace TR { class State; }

// src: PDB 1.10.155 (SPtr<Instances::fl::GlobalObjectCPP>)
struct GlobalObjectRef
{
    Object* pObject;
};

// src: PDB 1.10.155 (HashSetLH<SPtr<GASRefCountBase>, ...>)
class AbsObjectSet
{
public:
    void* pTable;                       // 0x00
};

class VMAbcFile;

// src: PDB 1.10.155 (Scaleform::GFx::AS3::VM), only the read fields
class VM
{
public:
    unsigned char   Base[0x290];        // 0x000
    GlobalObjectRef GlobalObject;       // 0x290
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::VMAbcFile)
class VMAbcFile
{
public:
    unsigned char Base[0x28];           // 0x000  VMFile (ref-counted) part
    VM*           VMRef;                // 0x028  owning VM
    unsigned char FileData[0x70];       // 0x030
    AbsObjectSet  AbsObjects;           // 0x0a0  objects referenced by this file
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::CallFrame)
class CallFrame
{
public:
    unsigned char Base[0x28];           // 0x000
    VMAbcFile*    pFile;                // 0x028  ABC file being executed
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::Value)
class Value
{
public:
    unsigned long    Flags;             // 0x00  type / flags
    unsigned long    Reserved;          // 0x04
    unsigned __int64 Bonus;             // 0x08
    void*            VStr;              // 0x10  VS union value
};

class Tracer
{
public:
    unsigned char    Base[0x20];        // 0x00
    const CallFrame* CF;                // 0x20  const CallFrame& current frame

    void Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2(TR::State& st, const Value& value);
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(Tracer* tracer, int opcode, unsigned __int64 operand);
void Scaleform_HashSetBase_Set_GASRefCountBase(AbsObjectSet& set, AbsObjectSet& hash, Object* const& object);

void Tracer::Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2(TR::State& st, const Value& value)
{
    int kind = (int)(value.Flags & 0x1F);   // type of the value being resolved
    int offset;

    switch (kind)
    {
    case 11:
        offset = 6;
        break;
    case 12:
        offset = 0;
        break;
    case 13:
        offset = 2;
        break;
    case 14:
        offset = 4;
        break;
    default:
        offset = -1;
        break;
    }
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(this, 0xB5, (unsigned __int64)value.VStr + offset);

    VMAbcFile* pFile = CF->pFile;
    if (value.VStr != pFile->VMRef->GlobalObject.pObject)
        Scaleform_HashSetBase_Set_GASRefCountBase(pFile->AbsObjects, pFile->AbsObjects, (Object*)value.VStr);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2

// @f4 0x142091e90  Scaleform/gfx/as3/as3_tracer.cpp:8773
namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetAbsObject {
struct Tracer;
struct Object2;
struct Object3;
struct Value;
struct Traits;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* CF; // +0x20
    bool EmitGetAbsObject(void* apArg2, Value* apArg3, bool apArg4);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Value
{
    int m0; // +0x0
};

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2(Tracer*, void*, void*);
void Scaleform_GFx_AS3_Tracer_EmitPopPrevResult(Tracer*, void*);
Traits* Scaleform_GFx_AS3_VM_GetValueTraits(void*, void*, void*, unsigned char);

bool Tracer::EmitGetAbsObject(void* st, Value* value, bool objOnStack)
{
    Traits* result = (Traits*)(Scaleform_GFx_AS3_VM_GetValueTraits(CF->m28->m28, value, value, objOnStack));
    if ((value->m0 & 0x1f) != 0xd)
    {
        unsigned char result2 = result->vf3();
        if (result2 == 0)
        {
            return 0;
        }
    }
    if (objOnStack != 0)
    {
        Scaleform_GFx_AS3_Tracer_EmitPopPrevResult(this, st);
    }
    Scaleform_GFx_AS3_Tracer_EmitGetAbsObject2(this, st, value);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetAbsObject

// @f4 0x142092ba0  Scaleform/gfx/as3/as3_tracer.cpp:7657
namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetSlot {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc { namespace Code { enum OpCode { OP_pushundefined = 0x21 }; } }

class Value {
public:
    union VU {
        bool VBool;
        double Number;
    };
    unsigned long Flags;
    unsigned __int64 Bonus;
    VU value;
};

union DoubleBits { double d; unsigned __int64 u; };

namespace TR { class State; }

class Tracer {
private:
    void PushNewOpCode(Abc::Code::OpCode op);
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg);
    void EmitPopPrevResult(TR::State& st);
    bool EmitGetAbsObject(TR::State& st, const Value& value, bool objOnStack);
    bool EmitGetSlot(TR::State& st, const Value& value, unsigned __int64 index, bool objOnStack);
};

// src: PC_PDB_2019 0x142092ba0
bool Tracer::EmitGetSlot(TR::State& st, const Value& value, unsigned __int64 index, bool objOnStack)
{
    Abc::Code::OpCode op;

    int kind = value.Flags & 0x1f;
    switch (kind) {
    case 8:
    case 9:
        PushNewOpCode((Abc::Code::OpCode)0xb6, (unsigned int)(index + 1));
        return true;
    default:
        break;
    }
    switch (kind) {
    case 0:
        if (objOnStack)
            EmitPopPrevResult(st);
        op = Abc::Code::OP_pushundefined;
        break;
    case 1:
        if (objOnStack)
            EmitPopPrevResult(st);
        op = (Abc::Code::OpCode)(value.value.VBool ? 0x26 : 0x27);
        break;
    case 4: {
        DoubleBits bits;
        bits.d = value.value.Number;
        bool isNaN = (bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL
                  && (bits.u & 0xfffffffffffffULL) != 0;
        if (!isNaN)
            return false;
        if (objOnStack)
            EmitPopPrevResult(st);
        op = (Abc::Code::OpCode)0x28;
        break;
    }
    case 12:
        return EmitGetAbsObject(st, value, objOnStack);
    case 13:
        return EmitGetAbsObject(st, value, objOnStack);
    default:
        return false;
    }
    PushNewOpCode(op);
    return true;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_EmitGetSlot

// @f4 0x142092cc0  Scaleform/gfx/as3/as3_tracer.cpp:7128
namespace ns_Scaleform_GFx_AS3_Tracer_EmitPopPrevResult {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace TR { class State; }

// src: PDB 1.10.155 (Scaleform array data)
struct OpcodeArrayData {
    unsigned long long* Data;
    unsigned long long Size;
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::MethodInfo)
struct MethodInfo {
    char prefix[8];
    OpcodeArrayData OpCode;
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::Tracer)
class Tracer
{
public:
    char prefix[0x28];
    MethodInfo* MI;
    char gap[0x88 - 0x30];
    OpcodeArrayData NewOpcodePos;

private:
    void EmitPopPrevResult(TR::State& st);
};

void Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328(OpcodeArrayData* array, unsigned long long newSize);
void Scaleform_ArrayData_Resize_AllocatorLH_POD_338(OpcodeArrayData* array, unsigned long long newSize);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(Tracer* tracer, int opCode);

// Recalculate the previous opcode range when the last pushed opcode needs its operands rolled back.
// src: PC_PDB_2019 0x142092cc0
void Tracer::EmitPopPrevResult(TR::State& st)
{
    int code;

    if (NewOpcodePos.Size != 0) {
        code = (int)MI->OpCode.Data[NewOpcodePos.Data[NewOpcodePos.Size - 1]];
    } else {
        code = 2;
    }

    switch (code) {
    case 32:
    case 33:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 42:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
    case 96:
    case 98:
    case 100:
    case 101:
    case 103:
    case 110:
    case 181:
    case 208:
    case 209:
    case 210:
    case 211: {
        OpcodeArrayData* pos = &NewOpcodePos;
        unsigned long long count = pos->Size;
        unsigned long long last = pos->Data[count - 1];
        Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328(pos, count - 1);
        Scaleform_ArrayData_Resize_AllocatorLH_POD_338(&MI->OpCode, last);
        break;
    }
    default:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(this, 41);
        break;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_EmitPopPrevResult

// @f4 0x142092e50  Scaleform/gfx/as3/as3_tracer.cpp:8007
namespace ns_Scaleform_GFx_AS3_Tracer_EmitSetProperty {

// Scaleform::GFx::AS3::Tracer::EmitSetProperty
// src: PC_PDB_2019 0x142092e50
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:8050 (function body)

namespace Scaleform {

typedef unsigned int UInt32;
typedef int SInt32;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {
namespace AS3 {

class VM;
class Object;
class VMAbcFile;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h (SPtr)
template <typename T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

class GASRefCountBase;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h (layout: Flags, Bonus, value)
class Value
{
    UInt32 Flags;
    void* Bonus;
    void* value[2];
};

namespace Abc {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h (MultinameKindBits)
enum MultinameKindBits
{
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
    MN_NS_Multi = 0x02,
    MN_NameLate = 0x04,
    MN_Attr = 0x08
};

enum MultinameKind
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Code.h (opcodes used here)
namespace Code {
enum OpCode
{
    op_swap = 0x2b,
    op_pop = 0x29,
    op_callmethod = 0x43,
    op_setsuper = 0x05,
    op_initproperty = 0x68,
    op_setabsslot = 0xb7,
    op_initabsslot = 0xb8,
    op_callsupermethod = 0xb9
};
}

} // namespace Abc

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Index.h (AbsoluteIndex, GlobalSlotIndex)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
        : Index(ind)
    {
    }

    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(ind.Get() + 1)
    {
    }

    UInt32 Get() const
    {
        return Index;
    }

protected:
    UInt32 Index;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Slot.h (SlotInfo)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray,
        BT_Value,
        BT_ObjectAS,
        BT_ObjectCpp,
        BT_Boolean,
        BT_Int,
        BT_UInt,
        BT_Number,
        BT_String,
        BT_ConstChar,
        BT_Code,
        BT_Get,
        BT_Set,
        BT_GetSet
    };

    bool IsCode() const
    {
        return GetBindingType() > BT_ConstChar;
    }
    bool IsSetter() const
    {
        const BindingType bt = GetBindingType();
        return bt > BT_Get;
    }
    BindingType GetBindingType() const
    {
        return static_cast<BindingType>(BindType);
    }
    SInt32 GetValueInd() const
    {
        return static_cast<SInt32>(ValueInd);
    }
    AbsoluteIndex GetAValueInd() const
    {
        return AbsoluteIndex(ValueInd);
    }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Multiname.h (Multiname)
class Multiname
{
public:
    Abc::MultinameKind GetKind() const
    {
        return Kind;
    }
    Abc::MultinameKindBits getNamespaceBits() const
    {
        return (Abc::MultinameKindBits)(Kind & Abc::MN_NS_Mask);
    }
    bool IsNameLate() const
    {
        return (GetKind() & Abc::MN_NameLate) != 0;
    }
    bool IsAttr() const
    {
        return (GetKind() & Abc::MN_Attr) != 0;
    }
    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
    bool IsRunTime() const
    {
        return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate();
    }
    bool IsAnyNamespace() const
    {
        return IsQName() && Obj.GetPtr() == 0;
    }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h (Traits, layout from the PDB)
class Traits
{
public:
    bool IsInterface() const { return (Flags & IsInterfaceMask) != 0; }

private:
    enum
    {
        IsInterfaceMask = 1 << 2
    };

    char pad_00[0x70];
    SPInt Flags;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VMRead.h (ReadValueMnObject and its bases)
namespace TR {

class State;

class StackReader
{
public:
    State& GetState() const
    {
        return StateRef;
    }

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
private:
    VMAbcFile& File;
};

struct ReadValue : public StackReader
{
    const Value ArgValue;
};

struct ReadValueMn : public ReadValue, public MnReader
{
    Multiname ArgMN;
};

struct ReadValueMnObject : public ReadValueMn
{
    const Value ArgObject;
};

} // namespace TR

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h (VMFile::GetVM)
class VMAbcFile
{
public:
    VM& GetVM() const
    {
        return VMRef;
    }

private:
    char pad_00[0x28];
    VM& VMRef;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h (CallFrame::GetFile)
class CallFrame
{
public:
    VMAbcFile& GetFile() const
    {
        return *pFile;
    }

private:
    char pad_00[0x28];
    VMAbcFile* pFile;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_FlashUI.h
class FlashUI
{
public:
    virtual ~FlashUI();

protected:
    int State;
    bool NeedToCheck;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.h (Tracer, layout from the PDB)
class Tracer : public FlashUI
{
public:
    VMAbcFile& GetFile() const
    {
        return CF.GetFile();
    }
    VM& GetVM() const
    {
        return GetFile().GetVM();
    }
    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

private:
    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:7592 (the game inlines it; built without
    // ENABLE_STRICT_SETSLOT, where the slot and the value traits are unused)
    // Q14: the unused SlotInfo and value-traits parameters are left out (see EmitSetProperty)
    void EmitSetAbsSlot(TR::State& st, const UPInt index)
    {
        using namespace Abc;

        const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
        PushNewOpCode(Code::op_setabsslot, gsind.Get());
    }

    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:7653 (the game inlines it)
    void EmitInitAbsSlot(TR::State& st, const UPInt index)
    {
        using namespace Abc;

        const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
        PushNewOpCode(Code::op_initabsslot, gsind.Get());
    }

    bool EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index);

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1, UPInt arg2);

    bool Done;
    void* Heap;
    const CallFrame& CF;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:8050
bool Tracer::EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index)
{
    using namespace Abc;

    TR::State& st = args.GetState();
    const Value& obj = args.ArgObject;
    const AS3::Multiname& mn = args.ArgMN;

    const bool super_tr = (opcode == Code::op_setsuper);
    const Traits* obj_tr = GetValueTraits(obj, super_tr);
    // Q14: the library also computes GetValueTraits(args.ArgValue) for EmitSetAbsSlot, which ignores it
    // in this build; the game makes no such call.

    // Ignore run-time multinames for the time being.
    if (!mn.IsRunTime() && !mn.IsAttr() && !(mn.IsQName() && mn.IsAnyNamespace()))
    {
        if (obj_tr)
        {
            VM& vm = GetVM();
            UPInt slot_ind = 0;
            const SlotInfo* si = FindFixedSlot(vm, *obj_tr, mn, slot_ind, 0);

            if (si)
            {
                if (si->IsCode())
                {
                    if (si->GetAValueInd().IsValid() && !obj_tr->IsInterface())
                    {
                        if (si->IsSetter())
                        {
                            // Get rid of Multiname on stack.
                            if (mn.IsNameLate())
                            {
                                PushNewOpCode(Code::op_swap);
                                PushNewOpCode(Code::op_pop);
                            }

                            // One argument. It is supposed to be on stack.
                            PushNewOpCode(
                                super_tr ? Code::op_callsupermethod : Code::op_callmethod,
                                si->GetValueInd() + 1,
                                1
                                );
                            PushNewOpCode(Code::op_pop);
                            goto end;
                        }
                    }
                }
                else
                {
                    // Get rid of Multiname on stack.
                    if (mn.IsNameLate())
                    {
                        PushNewOpCode(Code::op_swap);
                        PushNewOpCode(Code::op_pop);
                    }

                    if (opcode == Code::op_initproperty)
                        EmitInitAbsSlot(st, slot_ind);
                    else
                        EmitSetAbsSlot(st, slot_ind);

                    goto end;
                }
            }
        }
    }

    // Restore back old opcode.
    PushNewOpCode(opcode, mn_index);

end:
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_EmitSetProperty

// @f4 0x142093000  Scaleform/gfx/as3/as3_vm.cpp:6088
namespace ns_Scaleform_GFx_AS3_ThunkInfo_EmptyFunc {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int, unsigned __int64);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object4*);
};


extern Object5* Scaleform_Memory_pGlobalHeap;
void* Scaleform_String_ctor_char_SF_String_2(void*, const char*);
void* Scaleform_String_AppendString_char(void*, void*, __int64);

class ThunkInfo
{
public:
    static void EmptyFunc(Object* ti, Object2* vm);
};

// src: PC_PDB_2019 0x142093000
void ThunkInfo::EmptyFunc(Object* ti, Object2* vm)
{
    void* str;
    Scaleform_String_ctor_char_SF_String_2(&str, "The method ");
    if (ti->m18 != 0)
    {
        Scaleform_String_AppendString_char(&str, ti->m18, -1);
        Scaleform_String_AppendString_char(&str, "::", -1);
    }
    if (ti->m10 != 0)
    {
        Scaleform_String_AppendString_char(&str, ti->m10, -1);
        Scaleform_String_AppendString_char(&str, "()", -1);
    }
    Scaleform_String_AppendString_char(&str, " is not implemented\012", -1);
    vm->m20->vf1(2, (((unsigned __int64)str) & 0xfffffffffffffffc) + 0xc);
    Object4* sub = (Object4*)(((unsigned __int64)str) & 0xfffffffffffffffc);
    long result8 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
    if ((result8 - 1) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkInfo_EmptyFunc

// @f4 0x1420930e0  Scaleform/gfx/as3/as3_xmlsupport.cpp:850
namespace ns_Scaleform_GFx_AS3_VM_EnableXMLSupport {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class XMLSupportImpl;

struct XMLProvider
{
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vf10(uint32_t a, uint32_t b);
};

struct XMLRefObject
{
    uint8_t pad0[0x20];
    uint32_t RefCount;
};

class VM
{
public:
    uint8_t pad0[0x30];
    XMLProvider* UI;
    XMLRefObject* XMLSupport_;

    void EnableXMLSupport();
};

extern "C" XMLRefObject* Scaleform_GFx_AS3_XMLSupportImpl_ctor(void* obj, VM* vm);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(XMLRefObject* obj);

// src: PC_PDB_2019 0x1420930e0
void VM::EnableXMLSupport()
{
    VM* vm = this;
    XMLProvider* provider = UI;
    void* exported = provider->vf10(0x48, 0);

    XMLRefObject* newSupport;
    if (exported != 0)
        newSupport = Scaleform_GFx_AS3_XMLSupportImpl_ctor(exported, vm);
    else
        newSupport = 0;

    XMLRefObject* oldSupport = XMLSupport_;
    if (newSupport != oldSupport)
    {
        if (oldSupport != 0)
        {
            if ((((uintptr_t)oldSupport) & 1) != 0)
            {
                XMLSupport_ = (XMLRefObject*)((uintptr_t)oldSupport - 1);
            }
            else
            {
                uint32_t count = oldSupport->RefCount;
                if ((count & 0x3fffff) != 0)
                {
                    oldSupport->RefCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldSupport);
                }
            }
        }
        XMLSupport_ = newSupport;
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_EnableXMLSupport

// @f4 0x142093170  Scaleform/render/Render_Matrix2x4.h:568
void Scaleform_Render_Matrix2x4_float_EncloseTransform(void*, void*);

void* Scaleform_Render_Matrix2x4_float_EncloseTransform_AS3_All(void* apArg1, void* apArg2)
{
    Scaleform_Render_Matrix2x4_float_EncloseTransform(apArg1, apArg2);
    return apArg2;
}

// @f4 0x142093200  Scaleform/render/render_shapedatafloat.h:177
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_Array {
struct GrowBuffer {
    char* data;
    uint64_t count;
    uint64_t capacity;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t state;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    GrowBuffer* buffer;
};

void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(GrowBuffer* buffer, GrowBuffer* self, uint64_t newCount);

void Scaleform_Render_ShapeDataFloatTempl_EndPath_Array(Owner* owner)
{
    GrowBuffer* buffer = owner->buffer;
    uint64_t newCount = owner->buffer->count;
    ++newCount;

    if (newCount < buffer->count) {
        if (newCount < (buffer->capacity >> 1)) {
            uint64_t grow = newCount;
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(buffer, buffer, grow);
        }
    } else if (newCount > buffer->capacity) {
        uint64_t grow = newCount + (newCount >> 2);
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(buffer, buffer, grow);
    }

    char* slot = buffer->data + newCount - 1;
    buffer->count = newCount;
    if (slot != 0)
        *slot = 6;

    owner->state = 5;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndPath_Array

// @f4 0x142093280  Scaleform/render/render_shapedatafloat.h:185
namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_Array {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T>
struct AllocatorBaseGH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int Stat> struct AllocatorGH : AllocatorBaseGH<T> {};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;

    if (newSize < oldSize)
    {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
        {
            Reserve(pheapAddr, newSize);
        }
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};

template <class T, int Stat, class P>
struct ArrayLH : ArrayDataBase<T, AllocatorGH<T, Stat>, P> {};

namespace Render {

struct FillStyleType { UPInt Type; void* pFill; };
struct StrokeStyleType { UPInt a; UPInt b; };

class ShapeDataInterface
{
public:
    virtual void v00();
    virtual void v01();
    UPInt RefCount;
};

template <class Container>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
    enum DataStatus { Status_Empty = 0, Status_InPath = 5, Status_Done = 6 };
    void EndPath();
    void EndShape();

    DataStatus Status;                                          // 0x10
    ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;        // 0x18
    ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes;    // 0x30
    Container* Data;                                            // 0x48
    unsigned int StartingPos;                                   // 0x50
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

// src: PC_PDB_2019 0x142093280
template <>
void ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> >::EndShape()
{
    if (Status != Status_Done && Status != Status_Empty)
    {
        if (Status != Status_InPath)
            EndPath();
        Data->PushBack(7);
        Status = Status_Done;
    }
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_EndShape_Array

// @f4 0x142093320  Scaleform/gfx/as3/obj/as3_obj_xml.h:183
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_Equals {
struct XML;

struct XML
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual int vf27();
    bool Equals();
};


bool XML::Equals()
{
    return (vf27() == 1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_Equals

// @f4 0x142093340  Scaleform/gfx/as3/as3_vm.cpp:1165
namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsQName {
struct Object;
struct Object2;

struct Object
{
    bool m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* Scaleform_GFx_AS3_XMLSupport_EqualsQName(void* __restrict apArg1, Object2* apArg2, Object* __restrict result)
{
    result->m0 = 0;
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsQName

// @f4 0x142093350  Scaleform/gfx/as3/as3_xmlsupport.cpp:148
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_EqualsQName {
namespace Scaleform {
namespace GFx {
struct ASStringNode;

class ASString {
public:
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

private:
    ASStringNode* pNode;
};

namespace AS3 {
class CheckResult {
public:
    explicit CheckResult(bool success) : Success(success) {}

private:
    bool Success;
};

namespace Instances {
namespace fl {
class Namespace {
public:
    bool operator==(const Namespace& other) const
    {
        return Uri == other.Uri && (Flags & KindMask) == (other.Flags & KindMask);
    }

private:
    enum { KindMask = 0x0f };

    unsigned char objectHeader[0x28];
    size_t Flags;
    void* pVM;
    ASString Uri;
};

class QName {
public:
    const ASString& GetLocalName() const { return LocalName; }
    const Namespace* GetNamespace() const { return pNamespace; }

private:
    unsigned char objectHeader[0x40];
    ASString LocalName;
    Namespace* pNamespace;
};
}
}

class XMLSupportImpl {
public:
    virtual CheckResult EqualsQName(bool& result, Instances::fl::QName& left,
                                    Instances::fl::QName& right) const;
};

// src: PC_PDB_2019 0x142093350
CheckResult XMLSupportImpl::EqualsQName(bool& result, Instances::fl::QName& l,
                                       Instances::fl::QName& r) const
{
    result = l.GetNamespace() && r.GetNamespace() &&
             *l.GetNamespace() == *r.GetNamespace() &&
             l.GetLocalName() == r.GetLocalName();
    return CheckResult(true);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_EqualsQName

// @f4 0x1420933b0  Scaleform/gfx/as3/as3_vm.cpp:1152
namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXML_Value {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object2* Scaleform_GFx_AS3_XMLSupport_EqualsXML_Value(void* apArg1, Object2* apArg2, Object* stop, Object3* result)
{
    stop->m0 = 1;
    apArg2->m0 = 0;
    result->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXML_Value

// @f4 0x1420933c0  Scaleform/gfx/as3/as3_vm.cpp:1146
namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXML_AS3_All {
struct Object;
struct Object2;

struct Object
{
    bool m0; // +0x0
};

struct Object2
{
    char m0; // +0x0
};


Object2* Scaleform_GFx_AS3_XMLSupport_EqualsXML_AS3_All(void* apArg1, Object2* __restrict apArg2, Object* result)
{
    result->m0 = 0;
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXML_AS3_All

// @f4 0x142093500  Scaleform/gfx/as3/as3_xmlsupport.cpp:101
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_EqualsXML_AS3_All {
struct StringBuffer
{
    const char* pData;
    size_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    uint64_t unk20;
    uint64_t pHeap;
};

struct XML
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0(StringBuffer* name, int flags) = 0;
    virtual void unkc8();
    virtual int unkd0() = 0;
    virtual int unkd8(XML* other) = 0;
    virtual bool unke0() = 0;
};

struct ResultFlag
{
    uint8_t changed;
};

extern void* Scaleform_Memory_pGlobalHeap;
extern char str_empty[];

void Scaleform_StringBuffer_ctor_SF_String_2(StringBuffer* name, void* source);
void Scaleform_StringBuffer_dtor(StringBuffer* name);
extern "C" int strncmp_2(const char* first, const char* second, size_t count);

ResultFlag* Scaleform_GFx_AS3_XMLSupportImpl_EqualsXML(void* unused, ResultFlag* flag,
                                     uint8_t* result, XML* l,
                                     XML* r)
{
    int kindA = l->unkd0();
    int kindB = r->unkd0();

    if (((kindA == 2 || kindA == 5) && r->unke0()) ||
        ((kindB == 2 || kindB == 5) && l->unke0()))
    {
        StringBuffer lbuf;
        StringBuffer rbuf;
        Scaleform_StringBuffer_ctor_SF_String_2(&lbuf, Scaleform_Memory_pGlobalHeap);
        Scaleform_StringBuffer_ctor_SF_String_2(&rbuf, Scaleform_Memory_pGlobalHeap);
        l->unkc0(&lbuf, 0);
        r->unkc0(&rbuf, 0);

        uint32_t equal;
        if (lbuf.Size == rbuf.Size &&
            strncmp_2(lbuf.pData ? lbuf.pData : str_empty,
                          rbuf.pData ? rbuf.pData : str_empty,
                          lbuf.Size) == 0)
        {
            equal = 1;
        }
        else
        {
            equal = 0;
        }
        *result = (uint8_t)equal;
        Scaleform_StringBuffer_dtor(&rbuf);
        Scaleform_StringBuffer_dtor(&lbuf);
    }
    else
    {
        *result = l->unkd8(r) == 1;
    }

    flag->changed = 1;
    return flag;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_EqualsXML_AS3_All

// @f4 0x142093670  Scaleform/gfx/as3/as3_vm.cpp:1159
namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXMLList {
struct Object;
struct Object2;

struct Object
{
    bool m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* Scaleform_GFx_AS3_XMLSupport_EqualsXMLList(void* __restrict apArg1, Object2* apArg2, Object* __restrict result)
{
    result->m0 = 0;
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_EqualsXMLList

// @f4 0x142093680  Scaleform/gfx/as3/as3_xmlsupport.cpp:143
extern void Scaleform_GFx_AS3_Instances_fl_XMLList_Equals(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_XMLSupportImpl_EqualsXMLList(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  Scaleform_GFx_AS3_Instances_fl_XMLList_Equals((uint64_t)(argument4), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument5));
  return argument2;
}

// @f4 0x142093870  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:72
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_Execute {
struct Object;
struct MemoryHeap;

struct Object
{
    unsigned int m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Value
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object* m8;
    void* m10;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_UserDefinedFunction_ExecuteImpl(void*, void*, Value*, int, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);
void Scaleform_GFx_AS3_Instances_FunctionBase_PushResult(void*, Value&);

void Scaleform_GFx_AS3_UserDefinedFunction_Execute(void* apArg1, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    Value result;
    result.m0 = 0;
    result.m8 = 0;
    Scaleform_GFx_AS3_UserDefinedFunction_ExecuteImpl(apArg1, _this, &result, argc, argv);
    if (!discard_result)
    {
        Scaleform_GFx_AS3_Instances_FunctionBase_PushResult(apArg1, result);
    }
    if ((int)(result.m0 & 0x1f) > 9)
    {
        if (((uint8_t)(result.m0 >> 9) & 1) != 0)
        {
            Object* ref = result.m8;
            if (--ref->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(ref);
            }
            return;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_Execute

// @f4 0x142093e80  Scaleform/gfx/as3/as3_movieroot.cpp:1235
namespace ns_Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueues {
struct MovieRoot;
struct ActionEntry;
struct ActionQueueType;
struct ActionQueueIterator;

__declspec(noalias) const ActionEntry* Scaleform_GFx_AS3_MovieRoot_ActionQueueIterator_getNext(ActionQueueIterator* it) throw();
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionEntry_Execute(const ActionEntry* entry, MovieRoot* root);
void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_AddToFreeList(ActionQueueType* queue, ActionEntry* entry);

struct ActionQueueEntry
{
    ActionEntry* pArray;
    void* pInsertEntry;
    void* pLastEntry;

};

struct ActionQueueType
{
    ActionQueueEntry Queue[6];
};

struct ActionQueueIterator
{
    uint32_t State;
    uint8_t pad4[0x4];
    ActionQueueType* pQueue;
    ActionEntry* pArray;
    ActionEntry* pPending;
    ActionEntry* pFree;
    int Index;

    ActionQueueIterator(ActionQueueType* pqueue, int index)
    {
        pQueue = pqueue;
        Index = index;
        State = 0;
        pFree = 0;
        pPending = 0;
        pArray = pqueue->Queue[Index].pArray;

    }

    ~ActionQueueIterator()
    {
        if (pFree != 0)
            Scaleform_GFx_AS3_MovieRoot_ActionQueueType_AddToFreeList(pQueue, pFree);
    }
};

struct MovieRoot
{
    uint8_t pad00[0x88];
    ActionQueueType ActionQueue;
    void ExecuteActionQueues();
};
template<class T> inline bool QTest(const T& v) { return !!v; }

void MovieRoot::ExecuteActionQueues()
{
    for (unsigned i = 0; i < 6; i++)
    {
        ActionQueueIterator it(&ActionQueue, (int)i);

        const ActionEntry* entry = Scaleform_GFx_AS3_MovieRoot_ActionQueueIterator_getNext(&it);
        while (entry != 0)
        {
            Scaleform_GFx_AS3_MovieRoot_ActionEntry_Execute(entry, this);
            entry = Scaleform_GFx_AS3_MovieRoot_ActionQueueIterator_getNext(&it);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueues

// @f4 0x142093f40  Scaleform/gfx/as3/as3_vm.h:2500
namespace ns_Scaleform_GFx_AS3_VM_ExecuteAndRetrieveResult {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kNamespace = 10,
        kObject = 13
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    __forceinline void ReleaseWeakRef() {
        VWeak->Release();
        VWeak = 0;
        Flags &= ~0x21Fu;
        VObj1 = 0;
        VObj2 = 0;
    }

    __forceinline void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    __forceinline void PickUnsafe(Value& other) {
        Flags = other.Flags;
        VWeak = other.VWeak;
        VObj1 = other.VObj1;
        VObj2 = other.VObj2;
    }

private:
    void ReleaseInternal();
};

struct ValueStack {
    Value* pCurrent;
    __forceinline void Pop(Value& v) {
        v.Release();
        v.PickUnsafe(*pCurrent);
        --pCurrent;
    }
};

class VM {
public:
    char pad00[0x40];
    ValueStack OpStack;    // +0x40
    char pad48[0x60];
    bool HandleException;  // +0xA8

    void ExecuteAndPop(Value& result);

private:
    int ExecuteCode(unsigned int max_stack_depth);
};

void VM::ExecuteAndPop(Value& result) {
    if (!HandleException) {
        ExecuteCode(1);
        if (!HandleException) {
            OpStack.Pop(result);
        }
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ExecuteAndRetrieveResult

// @f4 0x142097490  Scaleform/gfx/as3/as3_movieroot.cpp:1132
namespace ns_Scaleform_GFx_AS3_MovieRoot_ExecuteCtors {
struct MovieRoot;
struct Object2;

struct MovieRoot
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x328];
    int m378; // +0x378
    void ExecuteCtors();
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void Scaleform_GFx_AS3_VM_ExecuteCode(void*, int);

void MovieRoot::ExecuteCtors()
{
    if (m378 != 0)
    {
        Scaleform_GFx_AS3_VM_ExecuteCode(m48, m378);
        if (m48->ma8 != 0)
        {
            m48->ma8 = 0;
        }
        m378 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ExecuteCtors

// @f4 0x142097560  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:86
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_ExecuteFrame0Events() {
}

// @f4 0x142097570  Scaleform/gfx/as3/as3_avmsprite.cpp:617
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmSprite_ExecuteFrame0Events() {
}

// @f4 0x142097580  Scaleform/gfx/GFx_InteractiveObject.h:395
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_ExecuteFrame0Events() {
}

// @f4 0x142097ab0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:87
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_ExecuteFrameTags() {
}

// @f4 0x142097ac0  Scaleform/gfx/as3/as3_avmsprite.cpp:438
extern void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(uint64_t);
extern uint64_t Scaleform_GFx_InteractiveObject_IsInPlayList(uint64_t);

void Scaleform_GFx_AS3_AvmSprite_ExecuteFrameTags(int64_t self)
{
  uint16_t *value1;
  char inPlayList;

  *(uint8_t *)(self + 0x68) = *(uint8_t *)(self + 0x68) | 2;
  inPlayList = (char)Scaleform_GFx_InteractiveObject_IsInPlayList((uint64_t)(*(uint64_t *)(self + 0x18)));
  if (inPlayList != '\0') {
    Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList((uint64_t)(*(uint64_t *)(self + 0x18)));
  }
  value1 = (uint16_t *)(*(int64_t *)(self + 0x18) + 0x6a);
  *value1 = *value1 & 0xffdf;
  return;
}

// @f4 0x142097b10  Scaleform/gfx/as3/as3_avmstage.cpp:319
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Stage_ExecuteFrameTags() {
}

// @f4 0x142097ed0  Scaleform/gfx/GFx_DisplayObjContainer.h:98
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjContainer_ExecuteImportedInitActions() {
}

// @f4 0x142097ee0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:84
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_ExecuteInitActionFrameTags() {
}

// @f4 0x142097fe0  Scaleform/gfx/GFx_Sprite.h:278
namespace ns_Scaleform_GFx_Sprite_ExecuteInitActionFrameTags {
struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void *unk10();
};

struct AvmSpriteBase
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual void ToAvmDispContainerBase();
    virtual void GetAbsolutePath();
    virtual void HasEventHandler();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual void OnUnloading();
    virtual void ActsAsButton();
    virtual void GetCursorType();
    virtual void CloneInternalData();
    virtual void CopyPhysicalProperties();
    virtual void OnFocus();
    virtual void OnGettingKeyboardFocus();
    virtual void OnKeyEvent();
    virtual void OnLosingKeyboardFocus();
    virtual void IsFocusEnabled();
    virtual void IsTabable();
    virtual void FillTabableArray();
    virtual void AddDisplayObject();
    virtual void AdvanceFrame();
    virtual void ExecuteFrame0Events();
    virtual void ExecuteFrameTags();
    virtual void ExecuteInitActionFrameTags(int value);
};

struct Sprite
{
    uint8_t unk00[0x6d];
    uint8_t AvmObjOffset;
    void ExecuteInitActionFrameTags(unsigned int value);
};

void Sprite::ExecuteInitActionFrameTags(unsigned int frame)
{
    uint8_t index = AvmObjOffset;
    if (index)
    {
        AvmDisplayObjBase *handler = (AvmDisplayObjBase *)((uint32_t *)this + (uint32_t)index);
        AvmSpriteBase *result = (AvmSpriteBase *)handler->unk10();
        result->ExecuteInitActionFrameTags(frame);
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_ExecuteInitActionFrameTags

// @f4 0x142099590  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:68
void Scaleform_GFx_AS3_UserDefinedFunction_ExecuteImpl();

void Scaleform_GFx_AS3_UserDefinedFunction_ExecuteUnsafe(void)
{
    Scaleform_GFx_AS3_UserDefinedFunction_ExecuteImpl();
    return;
}

// @f4 0x1420995a0  Scaleform/gfx/as3/as3_vm.h:2537
void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void* a, void* b, void* c, void* d, uint32_t e, void* f, uint8_t g);

void Scaleform_GFx_AS3_VM_ExecuteUnsafe(void* a, void* b, void* c, void* d, uint32_t e, void* f)
{
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(a, b, c, d, e, f, 0);
}

// @f4 0x142099990  Scaleform/gfx/as3/as3_vm.cpp:4513
namespace ns_Scaleform_GFx_AS3_VM_Execute_IgnoreExceptionUnsafe {
struct VM;

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    void Execute_IgnoreExceptionUnsafe(void* apArg2, void* apArg3, void* apArg4, unsigned int apArg5, void* apArg6);
};

void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void*, void*, void*, void*, int, void*, unsigned char);
void Scaleform_GFx_AS3_VM_OutputAndIgnoreException(void*);

void VM::Execute_IgnoreExceptionUnsafe(void* func, void* _this, void* result, unsigned int argc, void* argv)
{
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(this, func, _this, result, argc, argv, 0);
    if (ma8 != 0)
    {
        Scaleform_GFx_AS3_VM_OutputAndIgnoreException(this);
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_Execute_IgnoreExceptionUnsafe

// @f4 0x142099c50  Scaleform/gfx/as3/as3_avmsprite.h:196
void Scaleform_GFx_AS3_AvmDisplayObjContainer_FillTabableArray();

void Scaleform_GFx_AS3_AvmSprite_FillTabableArray(void)
{
    Scaleform_GFx_AS3_AvmDisplayObjContainer_FillTabableArray();
    return;
}

// @f4 0x142099c70  Scaleform/gfx/as3/as3_gc.h:377
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_RefCountBaseGC_328_Finalize_GC() {
}

// @f4 0x142099c80  Scaleform/gfx/as3/as3_vm.cpp:630
void Scaleform_GFx_AS3_VMAbcFile_UnRegister();

void Scaleform_GFx_AS3_VMAbcFile_Finalize_GC(void)
{
    Scaleform_GFx_AS3_VMAbcFile_UnRegister();
    return;
}

// @f4 0x142099c90  Scaleform/kernel/sf_hash.h:1386
namespace ns_Scaleform_Hash_Find_int64 {
// src: PC_PDB_2019 0x142099c90
// Scaleform Hash<ASStringNode*, SInt64, AS3::ASStringNodeHashFunc>::Find: looks the string node up by its cached
// hash and returns an iterator to its entry, or an empty iterator when the table is empty or the node is absent.

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

namespace AS3
{
class ASStringNodeHashFunc
{
public:
    unsigned __int64 operator()(ASStringNode* const& node) const { return node->HashFlags; }
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    struct Iterator
    {
        Iterator(HashSetBase* phash, __int64 index) : pHash(phash), Index(index) {}

        HashSetBase* pHash;
        __int64 Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    typedef typename Container::Iterator Iterator;

    Iterator Find(const C& key);

    Container mHash;
};

typedef GFx::ASStringNode* NodeKey;
typedef HashNode<NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc> NodeNode;
typedef HashsetNodeEntry<NodeNode, NodeNode::NodeHashF> NodeEntry;
typedef AllocatorLH<NodeKey, 333> NodeAllocator;
typedef HashSet<NodeNode, NodeNode::NodeHashF, NodeNode::NodeAltHashF, NodeAllocator, NodeEntry> NodeSet;

template <>
Hash<NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc, NodeAllocator, NodeNode, NodeEntry, NodeSet>::Iterator Hash<
    NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc, NodeAllocator, NodeNode, NodeEntry, NodeSet>::Find(const NodeKey& key)
{
    return mHash.FindAlt(key);
}
}
}   // namespace ns_Scaleform_Hash_Find_int64

// @f4 0x142099d00  Scaleform/kernel/sf_hash.h:1386
namespace ns_Scaleform_Hash_Find_ulong {
// src: PC_PDB_2019 0x142099d00 (Scaleform::Hash<Ptr<GFx::ASStringNode>, unsigned long, AS3::ASStringNodePtrHashFunc, ...>::Find,
// Scaleform/GFx/AS3/AS3_All.cpp); body follows the Scaleform SF_Hash.h templates.

namespace Scaleform
{
	typedef __int64 SPInt;
	typedef unsigned __int64 UPInt;

	// src: Scaleform (Kernel/SF_RefCount.h)
	template <class C>
	class Ptr
	{
	public:
		C* operator->() const { return pObject; }

		C* pObject;
	};

	// src: Scaleform (Kernel/SF_Allocator.h)
	template <class T, int SID>
	struct AllocatorLH
	{
	};

	namespace GFx
	{
		// src: Scaleform (GFx/GFx_ASString.h)
		struct ASStringNode
		{
			const char* pData;          // 00
			void* pManager;             // 08
			ASStringNode* pNextAlloc;   // 10
			unsigned RefCount;          // 18
			unsigned HashFlags;         // 1c
		};

		namespace AS3
		{
			// src: Scaleform (GFx/AS3)
			class ASStringNodePtrHashFunc
			{
			public:
				UPInt operator()(const Ptr<ASStringNode>& key) const { return key->HashFlags; }
			};
		}
	}

	// src: Scaleform (Kernel/SF_Hash.h)
	template <class C, class U, class HashF>
	struct HashNode
	{
		struct NodeHashF
		{
			UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
		};

		struct NodeAltHashF
		{
			template <class K>
			UPInt operator()(const K& data) const { return HashF()(data); }
		};

		C First;
		U Second;
	};

	template <class C, class HashF>
	class HashsetNodeEntry
	{
	public:
		SPInt NextInChain;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		struct Iterator
		{
			Iterator(const HashSetBase* h, SPInt i) : pHash(h), Index(i) {}

			const HashSetBase* pHash;
			SPInt Index;
		};

		template <class K>
		SPInt findIndex(const K& key) const
		{
			if (pTable == 0)
				return -1;
			UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
			return findIndexCore(key, hashValue);
		}

	private:
		template <class K>
		SPInt findIndexCore(const K& key, UPInt hashValue) const;

		TableType* pTable;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
	{
	};

	template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
	class Hash
	{
	public:
		typedef typename Container::Iterator Iterator;

		Iterator Find(const C& key)
		{
			SPInt index = mHash.findIndex(key);
			if (index >= 0)
				return Iterator(&mHash, index);
			return Iterator(0, 0);
		}

		Container mHash;
	};

	typedef Ptr<GFx::ASStringNode> ASStringNodePtr;
	typedef HashNode<ASStringNodePtr, unsigned long, GFx::AS3::ASStringNodePtrHashFunc> ASStringNodeHashNode;
	typedef HashsetNodeEntry<ASStringNodeHashNode, ASStringNodeHashNode::NodeHashF> ASStringNodeHashEntry;
	typedef AllocatorLH<ASStringNodePtr, 333> ASStringNodeAllocator;

	typedef Hash<ASStringNodePtr, unsigned long, GFx::AS3::ASStringNodePtrHashFunc, ASStringNodeAllocator, ASStringNodeHashNode, ASStringNodeHashEntry,
		HashSet<ASStringNodeHashNode, ASStringNodeHashNode::NodeHashF, ASStringNodeHashNode::NodeAltHashF, ASStringNodeAllocator, ASStringNodeHashEntry> > ASStringNodeHash;

	template ASStringNodeHash::Iterator ASStringNodeHash::Find(const ASStringNodePtr& key);
}
}   // namespace ns_Scaleform_Hash_Find_ulong

// @f4 0x142099db0  Scaleform/gfx/as3/as3_slot.cpp:1100
namespace ns_Scaleform_GFx_AS3_SlotContainerType_FindAdd {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x1c];
    unsigned int HashFlags; // +0x1c
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

class AbsoluteIndex {
public:
    __int64 Index;
    AbsoluteIndex(__int64 i) : Index(i) {}
};

class SlotInfo;

class SlotContainerType {
public:
    struct Entry {
        __int64 NextInChain; // +0x00
        ASStringNode* Key;   // +0x08
        __int64 Value;       // +0x10
    }; // size 0x18

    struct Table {
        unsigned __int64 EntryCount; // +0x00
        unsigned __int64 SizeMask;   // +0x08
        Entry Entries[1];            // +0x10
    };

    struct HashSet {
        Table* pTable;

        __int64 FindIndex(ASStringNode* key) const {
            if (!pTable) {
                return -1;
            }
            unsigned __int64 mask = pTable->SizeMask;
            unsigned __int64 idx = key->HashFlags & mask;
            __int64 cur = static_cast<__int64>(idx);
            Entry* e = &pTable->Entries[idx];
            if (e->NextInChain == -2) {
                return -1;
            }
            if ((e->Key->HashFlags & mask) != idx) {
                return -1;
            }
            for (;;) {
                if ((e->Key->HashFlags & mask) == idx && e->Key == key) {
                    return cur;
                }
                cur = e->NextInChain;
                if (cur == -1) {
                    return -1;
                }
                e = &pTable->Entries[cur];
            }
        }
    };

    struct ConstIterator {
        const HashSet* pHash;
        __int64 Index;

        bool IsEnd() const {
            return Index < 0 || !pHash || !pHash->pTable || Index > static_cast<__int64>(pHash->pTable->SizeMask);
        }
    };

    char pad00[0x20];
    HashSet Set; // +0x20

    AbsoluteIndex Add(const ASString& name, const SlotInfo& val);

    AbsoluteIndex FindOrAdd(const ASString& name, const SlotInfo& val);
};

AbsoluteIndex SlotContainerType::FindOrAdd(const ASString& k, const SlotInfo& v) {
    AbsoluteIndex res(-1);
    ConstIterator it;
    it.pHash = 0;
    it.Index = -1;
    Table* tbl = Set.pTable;
    ASStringNode* key = k.pNode;
    if (tbl) {
        unsigned __int64 mask = tbl->SizeMask;
        unsigned __int64 bucket = key->HashFlags & mask;
        __int64 cur = static_cast<__int64>(bucket);
        Entry* e = &tbl->Entries[bucket];
        if (e->NextInChain != -2 && (e->Key->HashFlags & mask) == bucket) {
            for (;;) {
                if ((e->Key->HashFlags & mask) == bucket && e->Key == key) {
                    it.pHash = &Set;
                    it.Index = cur;
                    break;
                }
                cur = e->NextInChain;
                if (cur == -1) {
                    break;
                }
                e = &tbl->Entries[cur];
            }
        }
    }
    if (!it.IsEnd()) {
        res = AbsoluteIndex(it.pHash->pTable->Entries[it.Index].Value);
    } else {
        res = Add(k, v);
    }
    return res;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_FindAdd

// @f4 0x142099ea0  Scaleform/gfx/as3/as3_traits.cpp:157
extern uint64_t Scaleform_GFx_AS3_Slots_Add(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_AS3_Slots_FindSlotInfoIndex(uint64_t, uint64_t, uint64_t, uint64_t);

int64_t Scaleform_GFx_AS3_Slots_FindAddOwnSlotInfo(int64_t *self,uint64_t name,int64_t v,uint32_t *ind)
{
  int64_t value1;
  int64_t *slotInfoIndex;
  uint64_t *add;
  uint8_t buffer8 [8];

  slotInfoIndex = (int64_t *)Scaleform_GFx_AS3_Slots_FindSlotInfoIndex((uint64_t)(self), (uint64_t)(buffer8), (uint64_t)(name), (uint64_t)(*(uint64_t *)(v + 8)));
  value1 = *slotInfoIndex;
  *(int64_t *)ind = value1;
  if (value1 < 0) {
    add = (uint64_t *)Scaleform_GFx_AS3_Slots_Add((uint64_t)(self), (uint64_t)(buffer8), (uint64_t)(name), (uint64_t)(v));
    *(uint64_t *)ind = *add;
  }
  return self[2] + 0x10 + ((uint64_t)*ind - *self) * 0x38;
}

// @f4 0x142099f20  Scaleform/gfx/as3/as3_object.cpp:825
namespace ns_Scaleform_GFx_AS3_FindClassTraits_VMAppDomain {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    char nodeState[24];
    unsigned RefCount, HashFlags;
    void ReleaseNode() throw();
};
class ASString {
  public:
    ASStringNode *pNode;
    ASString(ASStringNode *node) : pNode(node) { ++node->RefCount; }
    ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() throw() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class VM;
namespace ClassTraits {
class Traits;
}
namespace Instances {
namespace fl {
class Namespace {
  public:
    char objectState[32];
    unsigned RefCount;
    __int64 Kind : 4;
    void *owner;
    ASString Uri;
};
class GlobalObjectCPP {
  public:
    ClassTraits::Traits *GetClassTraits(const ASString &, const Namespace &) throw();
};
}
}
using Instances::fl::Namespace;
struct NamespaceArray {
    Namespace **Data;
    unsigned __int64 Size;
};
struct NamespaceSet {
    char objectState[40];
    NamespaceArray Namespaces;
};
class Multiname {
  public:
    enum MultinameKind { QName = 0, QNameA = 1, MultinameSet = 2, MultinameSetA = 3 };
    MultinameKind Kind;
    union {
        Namespace *Ns;
        NamespaceSet *Set;
    } Obj;
    struct {
        unsigned Flags;
        unsigned BonusFlags;
        void *Extra;
        ASStringNode *String;
    } Name;
    bool IsQName() const {
        switch (Kind & 3) {
        case QName:
        case QNameA:
            return true;
        default:
            return false;
        }
    }
};
struct MultinameKey;
struct NodeRef;
struct HashTable {
    void *table;
    void *heap;
    void AddKey(const MultinameKey &, ClassTraits::Traits *const &);
    void AddNode(const MultinameKey *, ClassTraits::Traits *const *, unsigned __int64);
};
struct MultinameCache {
    HashTable Map;
    void Add(const ASString &, const Namespace &, ClassTraits::Traits *const &);
};
class VMAppDomain {
  public:
    char gcBase[40];
    VMAppDomain *ParentDomain;
    MultinameCache ClassTraitsSet;
    ClassTraits::Traits **GetClassTrait(const ASString &, const Namespace &) throw();
};
class VM {
  public:
    char executionState[408];
    VMAppDomain *SystemDomain;
    char builtins[240];
    Instances::fl::GlobalObjectCPP *GlobalObject;
    __forceinline const ClassTraits::Traits *Resolve2ClassTraits(const ASString &, const Namespace &,
                                                                 VMAppDomain &);
    const ClassTraits::Traits *Resolve2ClassTraits(const Multiname &, VMAppDomain &);
    __forceinline void RegisterClassTraits(const ASString &, const Namespace &, ClassTraits::Traits &,
                                           VMAppDomain &);
    __forceinline ClassTraits::Traits *GetClassTraits(const ASString &, const Namespace &,
                                                      VMAppDomain &);
};
// Lookup receives the cache subobject and returns the address of its stored traits pointer.
extern ClassTraits::Traits **Scaleform_GFx_AS3_MultinameHash_Get_ASString(MultinameCache *, const ASString &,
                                           const Namespace &) throw();
// Insertion receives the embedded hash table, key/value pointers, and a precomputed hash.
extern void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(HashTable *, void *, const NodeRef &, unsigned __int64) throw();
// Release receives the namespace whose reference count just dropped.
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace *) throw();
struct MultinameKey {
    ASString name;
    Namespace *ns;
    MultinameKey(const ASString &n, Namespace *space) : name(n), ns(space) {
        if (ns)
            ns->RefCount = (ns->RefCount + 1) & 0x8fbfffff;
    }
    ~MultinameKey() throw() {
        if (ns) {
            if ((unsigned __int64)ns & 1)
                ns = (Namespace *)((unsigned __int64)ns - 1);
            else {
                Namespace *space = ns;
                if (space->RefCount & 0x3fffff) {
                    --space->RefCount;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(space);
                }
            }
        }
    }
};
struct NodeRef {
    const MultinameKey *key;
    ClassTraits::Traits *const *value;
};
__forceinline ClassTraits::Traits *VM::GetClassTraits(const ASString &name, const Namespace &ns,
                                                      VMAppDomain &domain) {
    ClassTraits::Traits **entry = domain.ParentDomain ? domain.ParentDomain->GetClassTrait(name, ns) : 0;
    if (!entry)
        entry = Scaleform_GFx_AS3_MultinameHash_Get_ASString(&domain.ClassTraitsSet, name, ns);
    return entry ? *entry : 0;
}
__forceinline void VM::RegisterClassTraits(const ASString &name, const Namespace &ns,
                                           ClassTraits::Traits &traits, VMAppDomain &domain) {
    ClassTraits::Traits *value = &traits;
    domain.ClassTraitsSet.Add(name, ns, value);
}
__forceinline void MultinameCache::Add(const ASString &name, const Namespace &ns,
                                       ClassTraits::Traits *const &value) {
    Map.AddKey(MultinameKey(name, const_cast<Namespace *>(&ns)), value);
}
__forceinline void HashTable::AddKey(const MultinameKey &key, ClassTraits::Traits *const &value) {
    unsigned __int64 hash = (unsigned)key.ns->Kind ^ ((key.ns->Uri.pNode->HashFlags & 0xffffffu) << 2) ^
                            (key.name.pNode->HashFlags & 0xffffffu);
    AddNode(&key, &value, hash);
}
__forceinline void HashTable::AddNode(const MultinameKey *key, ClassTraits::Traits *const *value,
                                      unsigned __int64 hash) {
    NodeRef ref = {key, value};
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(this, heap, ref, hash);
}
__forceinline const ClassTraits::Traits *
VM::Resolve2ClassTraits(const ASString &name, const Namespace &ns, VMAppDomain &appDomain) {
    ClassTraits::Traits *result = GetClassTraits(name, ns, appDomain);
    if (!result) {
        result = GlobalObject->GetClassTraits(name, ns);
        if (result)
            RegisterClassTraits(name, ns, *result, *SystemDomain);
    }
    return result;
}
// src: PC_PDB_2019 0x142099f20
const ClassTraits::Traits *FindClassTraits(VM &vm, const Multiname &mn, VMAppDomain &appDomain) {
    const ClassTraits::Traits *result = 0;
    if (mn.IsQName()) {
        result = vm.Resolve2ClassTraits(mn, appDomain);
    } else {
        const NamespaceArray &namespaces = mn.Obj.Set->Namespaces;
        unsigned __int64 count = namespaces.Size;
        unsigned __int64 i = 0;
        for (;;) {
            if (i >= count)
                break;
            result = vm.Resolve2ClassTraits(ASString(mn.Name.String), *namespaces.Data[i], appDomain);
            if (result)
                break;
            ++i;
        }
    }
    return result;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_FindClassTraits_VMAppDomain

// @f4 0x14209a120  Scaleform/gfx/as3/as3_object.cpp:849
namespace ns_Scaleform_GFx_AS3_FindClassTraits_VMAbcFile {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {
class Traits;
}

namespace Abc {

// src: reasoned names for the qualified-name kinds and kind mask.
enum MultinameKind
{
    QName = 0,
    QNameA = 1,
    NamespaceKindMask = 3
};

// src: PC_PDB_2019 0x14209a120
class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: reasoned partial layout. Namespace sets are streams of encoded indices.
class File
{
    uintptr_t Unknown00, Unknown08, Unknown10, Unknown18, Unknown20;
    uintptr_t Unknown28, Unknown30, Unknown38, Unknown40, Unknown48;
    uintptr_t Unknown50, Unknown58, Unknown60, Unknown68, Unknown70;
    uintptr_t Unknown78, Unknown80, Unknown88, Unknown90;

public:
    const unsigned char* const* NamespaceSets;
};

// src: PC_PDB_2019 0x1421a8890
template <class T>
int ReadU30(const T*& ptr);

}

class VMFile;

class VM
{
public:
    // src: PC_PDB_2019 0x1420cc3a0
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
};

// src: reasoned partial layout from the owning VM and derived file.
class VMFile
{
    uintptr_t Unknown00, Unknown08, Unknown10, Unknown18, Unknown20;

public:
    VM* OwnerVM;

private:
    uintptr_t Unknown30, Unknown38, Unknown40, Unknown48, Unknown50;
    uintptr_t Unknown58, Unknown60, Unknown68, Unknown70, Unknown78;
    uintptr_t Unknown80, Unknown88, Unknown90;
};

// src: PC_PDB_2019 0x14209a120
class VMAbcFile : public VMFile
{
public:
    Abc::File* File;
};

// src: PC_PDB_2019 0x14209a120
const ClassTraits::Traits* FindClassTraits(VMAbcFile& file, const Abc::Multiname& mn)
{
    VM& vm = *file.OwnerVM;
    const Abc::File& abc = *file.File;
    unsigned int index = 0;

    switch (mn.Kind & Abc::NamespaceKindMask) {
    case Abc::QName:
    case Abc::QNameA:
        break;
    default: {
        const unsigned char* ptr = abc.NamespaceSets[mn.Ind];
        unsigned int count = Abc::ReadU30(ptr);
        const ClassTraits::Traits* traits;
        if (index < count) {
            Abc::Multiname qmn;
            qmn.NextIndex = -1;
            qmn.Kind = Abc::QName;
            do {
                long namespaceIndex = Abc::ReadU30(ptr);
                qmn.NameIndex = mn.NameIndex;
                qmn.Ind = namespaceIndex;
                traits = vm.Resolve2ClassTraits(file, qmn);
                if (traits)
                    break;
            } while (++index < count);
        } else {
            traits = 0;
        }
        return traits;
    }
    }
    return vm.Resolve2ClassTraits(file, mn);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_FindClassTraits_VMAbcFile

// @f4 0x14209a4d0  Scaleform/gfx/as3/as3_object.cpp:739
namespace ns_Scaleform_GFx_AS3_FindDynamicSlot_ASString {
namespace Scaleform { namespace GFx {
class ASString { public: void* pNode; };
namespace AS3 {
namespace Instances { namespace fl {
class Namespace {
public:
    char base[0x28];
    long long Kind : 4;
    unsigned long long IsInterface : 1;
    void* VMRef;
    ASString Uri;
};
} }
class SlotInfo {
public:
    long Bits;
    long Padding01;
    const Instances::fl::Namespace* pNs;
    void* CTraits;
    void* File;
    const void* TI;
};
class SlotContainerType {
public:
    struct Pair {
        void* key;
        long long next;
        SlotInfo info;
    };
    unsigned long long Size;
    Pair* VArray;
    char pad[24];
    const long long* FindValues(const ASString& name) const;
};
const long long* Scaleform_GFx_AS3_SlotContainerType_FindValues(const SlotContainerType* sc, const ASString& name);

// src: PC_PDB_2019 0x14209a4d0
const SlotInfo* FindDynamicSlot(const SlotContainerType& sc, const ASString& name, const Instances::fl::Namespace& ns)
{
    const long long* p = sc.FindValues(name);
    if (p) {
        long long idx = *p;
        while (idx >= 0) {
            const SlotInfo& si = sc.VArray[(unsigned)idx].info;
            if (si.pNs->Uri.pNode == ns.Uri.pNode && si.pNs->Kind == ns.Kind)
                return &si;
            idx = sc.VArray[idx].next;
        }
    }
    return 0;
}
} } }
}   // namespace ns_Scaleform_GFx_AS3_FindDynamicSlot_ASString

// @f4 0x14209a9f0  Scaleform/gfx/as3/as3_object.cpp:763
namespace ns_Scaleform_GFx_AS3_FindFixedSlot_ASString {
// src: PC_PDB_2019 0x14209a9f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const Element& operator[](unsigned __int64 position) const { return Data[position]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (member)
    template <class Pointee>
    class Ptr
    {
    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member, the comparison of two strings)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enumerators)
                enum NamespaceKind
                {
                    NS_Protected = 1,
                    NS_Private = 3
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (members, GetKind, GetUri); the base class's range and the one this function
                    // does not touch are gaps
                    class Namespace
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        uint8_t unknown000[0x28];
                        __int64 Kind : 4;
                        uint8_t unknown030[0x8];
                        ASString Uri;
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (members, GetNamespace); the flags' range is a gap here
            class SlotInfo
            {
            public:
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

            private:
                uint8_t unknown000[0x8];
                SPtr<const Instances::fl::Namespace> pNs;
                uint8_t unknown010[0x18];
            };

            // src: PDB 1.10.155 (member, constructor, the assignment, the comparison with a count)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 position) : Index(position) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& source)
                {
                    Index = source.Index;
                    return *this;
                }

                // a negative index lies before every count
                bool operator<(unsigned __int64 count) { return Index < 0 ? true : (unsigned __int64)Index < count; }

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members, the nested Pair, GetSlotInfo, FindSlotValues, GetPrevSlotIndex and their
            // parameters); the hash set's range is a gap here
            class Slots
            {
            public:
                struct Pair;

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
                const unsigned long* FindSlotValues(const ASString& name) const;
                __int64 GetPrevSlotIndex(__int64 ind) const;

            private:
                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                uint8_t unknown028[0x8];
            };

            // defined out of the class: the shared headers' own Pair takes the bare name (board L0660)
            struct Slots::Pair
            {
                Ptr<ASStringNode> Key;
                __int64 Prev;
                SlotInfo Value;
            };

            inline const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
            {
                if (ind < FirstOwnSlotNum)
                    return Parent->GetSlotInfo(ind);

                return VArray[ind.Get() - FirstOwnSlotNum].Value;
            }

            inline __int64 Slots::GetPrevSlotIndex(__int64 ind) const
            {
                if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                    return Parent->GetPrevSlotIndex(ind);

                return VArray[ind - FirstOwnSlotNum].Prev;
            }

            // src: PDB 1.10.155 (slots, member); the slots are named by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (bases, GetSlotInfo)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
            };

            // src: PDB 1.10.155 (base, virtual slot 19 InitializeOnDemand); the slots this function does not call are
            // named by their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name,
                                                           const Instances::fl::Namespace& ns, unsigned __int64& index);
            };

            // The fixed slot of t called name in ns (index set to its index), or none; then obj, when given, may
            // provide it on demand. Slots of the same name are chained from the newest back; the namespaces must be of
            // the same kind, and also the same object (private) or of the same URI (all but protected).
            const SlotInfo* FindFixedSlot(const Traits& t, const ASString& name, const Instances::fl::Namespace& ns,
                                          unsigned __int64& index, Object* obj)
            {
                const SlotInfo* result = 0;

                const unsigned long* newest = t.FindSlotValues(name);

                if (newest != 0)
                {
                    for (__int64 position = *newest; position >= 0; position = t.GetPrevSlotIndex(position))
                    {
                        index = static_cast<unsigned __int64>(position);
                        const SlotInfo& info = t.GetSlotInfo(AbsoluteIndex(position));
                        const Instances::fl::Namespace& current = info.GetNamespace();

                        if (current.GetKind() == ns.GetKind())
                        {
                            bool matches = false;

                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                matches = true;
                                break;
                            case Abc::NS_Private:
                                matches = (&ns == &current);
                                break;
                            default:
                                matches = (current.GetUri() == ns.GetUri());
                                break;
                            }

                            if (matches)
                            {
                                result = &info;
                                break;
                            }
                        }
                    }
                }

                if (obj)
                    result = obj->InitializeOnDemand(result, name, ns, index);

                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_FindFixedSlot_ASString

// @f4 0x14209af50  Scaleform/gfx/as3/as3_object.cpp:813
namespace ns_Scaleform_GFx_AS3_FindFixedTraits_ASString {
struct Traits;

struct Traits
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

void* Scaleform_GFx_AS3_FindFixedSlot_ASString(void*, void*, void*, void*, __int64);
void* Scaleform_GFx_AS3_SlotInfo_GetDataType(void*, void*);

void* Scaleform_GFx_AS3_FindFixedTraits(Traits* t, void* name, void* ns, void* index)
{
    void* result = Scaleform_GFx_AS3_FindFixedSlot_ASString(t, name, ns, index, 0);
    if (result != 0)
    {
        return Scaleform_GFx_AS3_SlotInfo_GetDataType(result, t->m80);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_FindFixedTraits_ASString

// @f4 0x14209af90  Scaleform/gfx/as3/as3_object.cpp:715
namespace ns_Scaleform_GFx_AS3_FindGOProperty {
struct Traits {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07();
};
typedef __int64 (*Callback)(__int64);

unsigned char Scaleform_GFx_AS3_PropRef_operator_cast_bool(__int64);
void Scaleform_GFx_AS3_FindPropertyWith(__int64, __int64, __int64, __int64, int);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);

void Scaleform_GFx_AS3_FindGOProperty(__int64 result, __int64 vm, __int64 go, __int64 mn, __int64 ctr)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
        __int64 fourth;
    } locals;
    __int64 value4;
    __int64 value5;
    __int64 index;
    __int64 ptr;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    value4 = 0;
    if (ctr != 0) {
        value4 = ((Callback)*(__int64*)((char*)*(__int64*)ctr + 0x38))(ctr);
    }
    value5 = *(__int64*)(go + 8);
    index = 0;
    if (value5 != 0) {
        do {
            ptr = *(__int64*)((char*)*(__int64*)go + index * 8);
            if (ctr != 0) {
                if (value4 != ((Traits*)*(__int64*)(ptr + 0x28))->Unk_07()) goto done;
            }
            locals.first = 12;
            locals.third = 0;
            locals.fourth = ptr;
            if (ptr != 0) {
                *(int*)(ptr + 0x20) = ((unsigned int)*(int*)(ptr + 0x20) + 1) & -1883242497;
            }
            Scaleform_GFx_AS3_FindPropertyWith(result, vm, (__int64)&locals, mn, Scaleform::GFx::AS3::FindGet);
            if (((unsigned char)ptr & 1) == 0) {
                if (ptr != 0) {
                    value6 = *(int*)(ptr + 0x20);
                    if ((value6 & 4194303) != 0) {
                        value7 = value6 - 1;
                        value8 = ptr;
                        *(int*)(ptr + 0x20) = value7;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
                    }
                }
            }
            if (Scaleform_GFx_AS3_PropRef_operator_cast_bool(result) != 0) goto done2;
            done:
            ++index;
        } while ((unsigned __int64)index < (unsigned __int64)value5);
        done2:;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_FindGOProperty

// @f4 0x14209b0b0  Scaleform/gfx/as3/as3_object.cpp:61
namespace ns_Scaleform_GFx_AS3_FindGOTraits {
// src: PC_PDB_2019 0x14209b0b0 (Scaleform/GFx/AS3/AS3_All.cpp)
// AS3::FindGOTraits: looks a class name up in the global objects, newest first. When the VM already has the class
// registered, only global objects from the same ABC file are searched.

namespace Scaleform {

// src: Scaleform SDK (ArrayLH, reduced: the data and size of its ArrayData)
template <class T>
class ArrayLH
{
public:
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 index) const { return Data[index]; }

    T* Data;                  // 00
    unsigned __int64 Size;    // 08
};

namespace GFx {
namespace AS3 {

class VM;
class VMAbcFile;
class VMAppDomain;
class Multiname;

// src: Scaleform SDK (AS3::Traits, reduced)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual VMAbcFile* GetFilePtr() const;   // 07
};

namespace ClassTraits {
// src: Scaleform SDK
class Traits : public AS3::Traits
{
};
}

namespace Instances {
namespace fl {
// src: Scaleform SDK (Instances::fl::GlobalObject, reduced)
class GlobalObject
{
public:
    const AS3::Traits& GetTraits() const { return *pTraits; }

    char unk00[0x28];
    AS3::Traits* pTraits;   // 28
};
}
}

// src: PC_PDB_2019 (AS3::VM, reduced)
class VM
{
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
};

const ClassTraits::Traits* FindFixedTraits(VM& vm, const Traits& tr, const Multiname& mn, VMAppDomain& appDomain);

const ClassTraits::Traits* FindGOTraits(VM& vm, const ArrayLH<Instances::fl::GlobalObject*>& go, const Multiname& mn,
                                        VMAppDomain& appDomain)
{
    const ClassTraits::Traits* result = 0;
    const ClassTraits::Traits* ctr = vm.GetRegisteredClassTraits(mn, appDomain);
    VMAbcFile* file = 0;
    if (ctr)
        file = ctr->GetFilePtr();

    for (unsigned __int64 i = go.GetSize(); i > 0; --i) {
        const Traits& tr = go[i - 1]->GetTraits();
        if (ctr == 0 || file == tr.GetFilePtr()) {
            result = FindFixedTraits(vm, tr, mn, appDomain);
            if (result)
                break;
        }
    }

    return result;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_FindGOTraits

// @f4 0x14209b1c0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:339
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_FindInsertToPlayList {
// src: PC_PDB_2019 0x14209b1c0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        virtual ~RefCountWeakSupportImpl();

        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
    {
    public:
        virtual ~RefCountBaseWeakSupport();
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class ElemT, int Tag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data: the size and the subscript)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }

        const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class, the base of classes that only overload operator new)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;

        // src: PDB 1.10.155 (class template, base of the display object)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;
        };

        // src: PDB 1.10.155 (class, bases, members Depth, pParent and Flags, the flag tests)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            // the flag masks are literals (0x10 unloaded, 0x80 interactive object, 0x1000 unloading): the PDB lacks the
            // library's enumerators
            bool IsUnloaded() const { return (Flags & 0x10) != 0; }
            bool IsUnloadQueuedUp() const { return Depth < -1; }
            bool IsUnloading() const { return (Flags & 0x1000) != 0 || IsUnloadQueuedUp(); }
            bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
            InteractiveObject* GetParent() const { return pParent; }

            ASMovieRootBase* pASRoot;
            unsigned int Id;
            int Depth;
            unsigned char unknown030[0x8];
            InteractiveObject* pParent;
            unsigned char unknown040[0x28];
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char unknown06c[0x4];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            unsigned char unknown070[0x20];
        };

        // src: PDB 1.10.155 (class, base, members pPlayNext and pPlayPrev, IsInPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            bool IsInPlayList() const;

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            unsigned char unknown0a0[0x18];
            unsigned long Flags;
            unsigned char unknown0bc[0x1c];
        };

        // src: PDB 1.10.155 (class, the display list of a container: the entry array)
        class DisplayList : public NewOverrideBase<322>
        {
        public:
            struct DepthToIndexContainer;

            // src: PDB 1.10.155 (struct, one display list entry: 16 bytes)
            struct DisplayEntry
            {
                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            size_t GetCount() const { return DisplayObjectArray.GetSize(); }

            DisplayObjectBase* GetDisplayObject(size_t pos) const { return DisplayObjectArray[pos].pCharacter; }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            DepthToIndexContainer* DepthToIndexMap;
            DisplayObject* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (class, base, member mDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList mDisplayList;
            void* pRootNode;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, base, members pDispObj, pClassName, AppDomain and Flags; the members before
            // pDispObj are one gap)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                unsigned char unknown008[0x10];
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases, the virtual FindInsertToPlayList)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                virtual GFx::InteractiveObject* FindInsertToPlayList(GFx::InteractiveObject* ch);
            };

            // src: PC_PDB_2019 0x14209b1c0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            GFx::InteractiveObject* AvmDisplayObjContainer::FindInsertToPlayList(GFx::InteractiveObject* ch)
            {
                GFx::DisplayObjContainer* container = static_cast<GFx::DisplayObjContainer*>(pDispObj);

                if (pDispObj->IsUnloaded() || container->IsUnloading())
                    return 0;

                GFx::InteractiveObject* insertAfter = 0;

                unsigned childCount = (unsigned)container->mDisplayList.GetCount();
                if (childCount == 0)
                {
                    insertAfter = container->pPlayPrev;
                }
                else
                {
                    GFx::InteractiveObject* lastLive = 0;
                    unsigned childIdx = 0;

                    for (; childIdx < childCount; childIdx++)
                    {
                        GFx::DisplayObjectBase* entry = container->mDisplayList.GetDisplayObject(childIdx);
                        if (entry == ch)
                            break;
                        if (entry->IsInteractiveObject() && static_cast<GFx::InteractiveObject*>(entry)->IsInPlayList())
                            lastLive = static_cast<GFx::InteractiveObject*>(entry);
                    }

                    if (!lastLive)
                    {
                        insertAfter = container->pPlayPrev;
                    }
                    else
                    {
                        bool foundNext = false;
                        for (childIdx++; childIdx < childCount; childIdx++)
                        {
                            GFx::DisplayObjectBase* entry = container->mDisplayList.GetDisplayObject(childIdx);
                            if (entry->IsInteractiveObject() && static_cast<GFx::InteractiveObject*>(entry)->IsInPlayList())
                            {
                                insertAfter = static_cast<GFx::InteractiveObject*>(entry);
                                foundNext = true;
                                break;
                            }
                        }

                        if (!foundNext)
                        {
                            GFx::DisplayObjContainer* top = static_cast<GFx::DisplayObjContainer*>(pDispObj);
                            GFx::InteractiveObject* topParent = top->GetParent();
                            GFx::InteractiveObject* cursor = lastLive;
                            do
                            {
                                bool inside = false;
                                GFx::DisplayObjectBase* climb = cursor;
                                do
                                {
                                    if (climb == top)
                                    {
                                        inside = true;
                                        break;
                                    }
                                    if (climb == topParent)
                                        break;
                                    climb = climb->GetParent();
                                } while (climb);

                                if (!inside)
                                {
                                    insertAfter = cursor;
                                    break;
                                }
                                cursor = cursor->pPlayPrev;
                            } while (cursor);
                        }
                    }
                }

                return insertAfter;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_FindInsertToPlayList

// @f4 0x14209b360  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:183
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_FindInsertToPlayList {
namespace Scaleform {
namespace GFx {
class InteractiveObject;

class DisplayObjectBase {
    struct ClipState {
        unsigned ClipDepth : 16;
        unsigned Flags : 16;
    };

    enum { UnloadedBit = 4, Unloading = 0x1000 };

    const ClipState& GetClipState() const
    {
        return *reinterpret_cast<const ClipState*>(reinterpret_cast<const char*>(this) + 0x68);
    }

public:
    bool IsUnloaded() const
    {
        return (static_cast<unsigned char>(GetClipState().Flags >> UnloadedBit) & 1) != 0;
    }

    unsigned short GetUnloadingFlag() const { return GetClipState().Flags & Unloading; }

    int GetDepth() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x2c);
    }

    InteractiveObject* GetParent() const
    {
        return *reinterpret_cast<InteractiveObject* const*>(this +
                                                             0x38);
    }
};

class DisplayObject : public DisplayObjectBase {};

class InteractiveObject : public DisplayObject {
public:

    InteractiveObject* GetPlayPrev() const
    {
        return *reinterpret_cast<InteractiveObject* const*>(this +
                                                             0x98);
    }
};

namespace AS3 {
class AvmInteractiveObj {
    const DisplayObject* GetDisplayObject() const
    {
        return *reinterpret_cast<DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }

public:
    virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* child);
};

// src: PC_PDB_2019 0x14209b360
InteractiveObject* AvmInteractiveObj::FindInsertToPlayList(InteractiveObject* ch)
{
    const DisplayObject* display = GetDisplayObject();
    if (display->IsUnloaded() || display->GetUnloadingFlag() || display->GetDepth() < -1)
        return 0;

    if (InteractiveObject* parent = ch->GetParent()) {
        if (InteractiveObject* previous = parent->GetPlayPrev())
            return previous;
    }
    return 0;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_FindInsertToPlayList

// @f4 0x14209b3a0  Scaleform/gfx/as3/as3_movieroot.cpp:4332
namespace ns_Scaleform_GFx_AS3_MovieRoot_FindLibrarySymbolInAllABCs {
struct Node {
    uint8_t unk00[0x10];
    Node* parent;
    uint8_t unk18[0x8];
    void* unk20;
};

struct MovieRoot {
    uint8_t unk00[0x10];
    uint8_t* unk10;
    bool FindLibrarySymbolInAllABCs(void* dobj, void* pccinfo);
};

bool Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_FindLibarySymbol(void* a, void* b, void* c);

bool MovieRoot::FindLibrarySymbolInAllABCs(void* dobj, void* pccinfo)
{
    Node* node = *(Node**)(unk10 + 0x78);
    while (true) {
        uint8_t* base = unk10 + 0x70;
        uint8_t* end = base ? base - 8 : 0;
        if (node == (Node*)end)
            return false;
        if (Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_FindLibarySymbol(dobj, pccinfo, node->unk20))
            return true;
        node = node->parent;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_FindLibrarySymbolInAllABCs

// @f4 0x14209b6e0  Scaleform/gfx/as3/as3_movieroot.cpp:3049
namespace ns_Scaleform_GFx_AS3_EventChains_FindObjectIndexInChain {
// src: PC_PDB_2019 0x14209b6e0
namespace Scaleform {
template <class T> class WeakPtr { public: int ref; T* pObject; };
template <class T, int N, class P> class ArrayLH { public: T** data; size_t size; size_t capacity; };
struct ArrayDefaultPolicy {};
namespace GFx {
class DisplayObject { public: char pad0[8]; unsigned int key; };
namespace AS3 {
extern "C" { extern void* Scaleform_Memory_pGlobalHeap; }
class EventChains {
private:
    unsigned __int64 FindObjectIndexInChain(ArrayLH<WeakPtr<DisplayObject>,2,ArrayDefaultPolicy>* chain, DisplayObject* obj);
};
unsigned __int64 EventChains::FindObjectIndexInChain(ArrayLH<WeakPtr<DisplayObject>,2,ArrayDefaultPolicy>* chain, DisplayObject* obj)
{
    size_t n = chain->size;
    size_t i = 0;
    struct FP { DisplayObject* p; };
    FP found;
    if (n)
    {
        do {
            WeakPtr<DisplayObject>** data = chain->data;
            found.p = 0;
            WeakPtr<DisplayObject>* p = data[i];
            WeakPtr<DisplayObject>** slot = &data[i];
            if (p)
            {
                DisplayObject* o = p->pObject;
                if (o)
                {
                    found.p = o;
                    if (o->key == 0) found.p = 0;
                }
                else
                {
                        if (--p->ref == 0)
                        {
                            void** mgr = (void**)Scaleform_Memory_pGlobalHeap;
                            void*** vt = (void***)*mgr;
                            ((void (*)(void*, WeakPtr<DisplayObject>*))vt[0xC])(mgr, p);
                        }
                        *slot = 0;
                }
            }
            if (found.p == obj) return i;
        } while (++i < n);
    }
    return (unsigned __int64)-1;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_EventChains_FindObjectIndexInChain

// @f4 0x14209bdd0  Scaleform/gfx/as3/as3_vm.cpp:3306
namespace ns_Scaleform_GFx_AS3_VM_FindProperty {
// src: PC_PDB_2019 0x14209bdd0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (members, GetSize, IsEmpty)
    template <class T, int Id, class Policy>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        bool IsEmpty() const { return GetSize() == 0; }

        T* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x10];
    };

    // src: PDB 1.10.155 (members)
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, GetSize, At, Back)
    template <class T, int PageBits, int Growth, int Id>
    class ArrayPagedCC
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& At(unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1 << PageBits) - 1)]; }
        const T& Back() const { return At(Size - 1); }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
        uint8_t unknown028[0x88];
    };

    namespace GFx
    {
        namespace AS3
        {
            class Multiname;
            class Object;
            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject;
                }
            }

            // src: PDB 1.10.155 (members, GetKind, IsUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                bool IsUndefined() const { return GetKind() == kUndefined; }

                unsigned long Flags;
                uint8_t unknown008[0x18];
            };

            // src: PDB 1.10.155 (members, operator bool, IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject)
            class PropRef
            {
            public:
                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    // nothing found: no owner, or a tagged pointer without its target
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == nullptr) ||
                             (IsAsObject() && GetAsObject() == nullptr));
                }

                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & 2) != 0; }
                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pValue) & ~2ull); }

                union { Value* pValue; uint8_t unknown000[0x8]; };
                unsigned __int64 SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (member)
            class CallFrame
            {
            public:
                unsigned __int64 GetScopeStackBaseInd() const { return ScopeStackBaseInd; }

                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                uint8_t unknown010[0x78];
            };

            class VM;

            void FindScopeProperty(PropRef& result, VM& vm, unsigned __int64 baseIndex,
                                   const ArrayDH<Value, 2, ArrayDefaultPolicy>& stack, const Multiname& mn);
            void FindGOProperty(PropRef& result, VM& vm,
                                const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& objects,
                                const Multiname& mn, const ClassTraits::Traits* ctr);

            // src: PDB 1.10.155 (members, FindProperty, GetRegisteredClassTraits, helpers)
            class VM
            {
            public:
                void FindProperty(PropRef& result, const Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss, VMAppDomain& appDomain);
                const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);

                unsigned __int64 GetScopeStackBaseInd() const
                {
                    if (CallStack.GetSize() == 0)
                        return 0;
                    return GetCurrCallFrame().GetScopeStackBaseInd();
                }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }
                const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetScopeStack() const { return ScopeStack; }
                const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& GetGlobalObjects() const
                {
                    return GlobalObjects;
                }

                uint8_t unknown000[0x88];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                uint8_t unknown0a8[0x28];
                ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
            };

            void VM::FindProperty(PropRef& result, const Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss, VMAppDomain& appDomain)
            {
                // the current scope stack first
                FindScopeProperty(result, *this, GetScopeStackBaseInd(), GetScopeStack(), mn);

                // then the saved scope
                if (!result && !ss.IsEmpty())
                    FindScopeProperty(result, *this, 0, ss, mn);

                // then the global objects
                if (!result)
                {
                    const ClassTraits::Traits* ctr = GetRegisteredClassTraits(mn, appDomain);
                    FindGOProperty(result, *this, GetGlobalObjects(), mn, ctr);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_FindProperty

// @f4 0x14209c340  Scaleform/gfx/as3/as3_object.cpp:683
namespace ns_Scaleform_GFx_AS3_FindScopeProperty {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned __int64 UInt64;
    typedef unsigned int UInt32;

    struct ArrayDefaultPolicy;

    // src: PC_PDB_2019 (Scaleform::ArrayDH, data pointer and size first)
    template <class T, int SID, class SizePolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;      // +00
        UPInt Size;   // +08
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Multiname;
            class Object;
            class SlotInfo;

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                UInt32 Flags;      // +00
                void* Bonus;       // +08
                UInt64 value[2];   // +10
            };

            // src: PC_PDB_2019
            enum FindPropAttr
            {
                FindGet,
                FindSet,
                FindCall
            };

            // src: PC_PDB_2019 (Scaleform::GFx::AS3::PropRef, 48 bytes)
            class PropRef
            {
            public:
                operator bool() const;

                const SlotInfo* pSI;   // +00
                UPInt SlotIndex;       // +08
                Value This;            // +10
            };

            void FindPropertyWith(PropRef& result, VM& vm, const Value& value, const Multiname& mn,
                                  FindPropAttr attr);

            typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

            // src: PC_PDB_2019 0x14209c340
            void FindScopeProperty(PropRef& result, VM& vm, UInt64 baseSSInd, const ScopeStackType& scope_stack,
                                   const Multiname& mn)
            {
                for (UPInt i = scope_stack.GetSize(); i > baseSSInd; --i) {
                    FindPropertyWith(result, vm, scope_stack[i - 1], mn, FindGet);
                    if (result) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_FindScopeProperty

// @f4 0x14209c3e0  Scaleform/gfx/as3/as3_traits.h:189
namespace ns_Scaleform_GFx_AS3_Slots_FindSlotInfo {
// src: PC_PDB_2019 0x14209c3e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;

                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetNamespace, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotValues, GetPrevSlotIndex, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 ind = *found; ind >= 0; ind = GetPrevSlotIndex(ind))
                    {
                        const AbsoluteIndex slot(ind);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PC_PDB_2019 0x14209c3e0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const SlotInfo* Slots::FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_FindSlotInfo

// @f4 0x14209c510  Scaleform/gfx/as3/as3_traits.h:494
namespace ns_Scaleform_GFx_AS3_Traits_FindSlotInfo_ASString {
// src: PC_PDB_2019 0x14209c510 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;

                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetNamespace, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotValues, GetPrevSlotIndex, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 ind = *found; ind >= 0; ind = GetPrevSlotIndex(ind))
                    {
                        const AbsoluteIndex slot(ind);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PC_PDB_2019 0x14209c510 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const SlotInfo* Traits::FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                return Slots::FindSlotInfo(name, ns);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_FindSlotInfo_ASString

// @f4 0x14209c580  Scaleform/gfx/as3/as3_traits.cpp:122
namespace ns_Scaleform_GFx_AS3_Slots_FindSlotInfoIndex {
// src: PC_PDB_2019 0x14209c580 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const Element& operator[](unsigned __int64 position) const { return Data[position]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (member)
    template <class Pointee>
    class Ptr
    {
    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member, the comparison of two strings)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enumerators)
                enum NamespaceKind
                {
                    NS_Protected = 1,
                    NS_Private = 3
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (members, GetKind, GetUri); the base class's range and the one this function
                    // does not touch are gaps
                    class Namespace
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        uint8_t unknown000[0x28];
                        __int64 Kind : 4;
                        uint8_t unknown030[0x8];
                        ASString Uri;
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (members, GetNamespace); the flags' range is a gap here
            class SlotInfo
            {
            public:
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

            private:
                uint8_t unknown000[0x8];
                SPtr<const Instances::fl::Namespace> pNs;
                uint8_t unknown010[0x18];
            };

            // src: PDB 1.10.155 (member, constructor, the assignment, the comparison with a count)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 position) : Index(position) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& source)
                {
                    Index = source.Index;
                    return *this;
                }

                // a negative index lies before every count
                bool operator<(unsigned __int64 count) { return Index < 0 ? true : (unsigned __int64)Index < count; }

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members, the nested Pair, GetSlotInfo, FindSlotValues, GetPrevSlotIndex,
            // FindSlotInfoIndex and its parameters); the hash set's range is a gap here
            class Slots
            {
            public:
                struct Pair;

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
                const unsigned long* FindSlotValues(const ASString& name) const;
                __int64 GetPrevSlotIndex(__int64 ind) const;

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                uint8_t unknown028[0x8];
            };

            // defined out of the class: the shared headers' own Pair takes the bare name (board L0660)
            struct Slots::Pair
            {
                Ptr<ASStringNode> Key;
                __int64 Prev;
                SlotInfo Value;
            };

            inline const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
            {
                if (ind < FirstOwnSlotNum)
                    return Parent->GetSlotInfo(ind);

                return VArray[ind.Get() - FirstOwnSlotNum].Value;
            }

            inline __int64 Slots::GetPrevSlotIndex(__int64 ind) const
            {
                if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                    return Parent->GetPrevSlotIndex(ind);

                return VArray[ind - FirstOwnSlotNum].Prev;
            }

            // The index of the slot called name in ns, or -1. Slots of the same name are chained from the newest
            // back; the namespaces must be of the same kind, and also the same object (private) or of the same URI
            // (all but protected).
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                const unsigned long* newest = FindSlotValues(name);
                if (newest)
                {
                    for (__int64 position = *newest; position >= 0; position = GetPrevSlotIndex(position))
                    {
                        const AbsoluteIndex candidate(position);
                        const SlotInfo& info = GetSlotInfo(candidate);
                        const Instances::fl::Namespace& current = info.GetNamespace();

                        if (current.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return candidate;
                            case Abc::NS_Private:
                                if (&ns == &current)
                                    return candidate;
                                break;
                            default:
                                if (current.GetUri() == ns.GetUri())
                                    return candidate;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_FindSlotInfoIndex

// @f4 0x14209c690  Scaleform/gfx/as3/as3_traits.h:196
namespace ns_Scaleform_GFx_AS3_Slots_FindSlotValues {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;

    Ptr(T* p = 0)
    {
        if (p)
        {
            p->AddRef();
        }
        pObject = p;
    }

    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    T* GetPtr() const
    {
        return pObject;
    }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef()
    {
        ++RefCount;
    }

    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3
{
class ASStringNodePtrHashFunc
{
public:
    static unsigned int Hash(const Ptr<ASStringNode>& key)
    {
        return key.GetPtr()->HashFlags;
    }
};
}  // namespace AS3
}  // namespace GFx

template <typename C, typename HashF>
class HashSetBase
{
public:
    struct Entry
    {
        intptr_t NextInChain;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }
    };

    struct TableType
    {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <typename K>
    __forceinline intptr_t findIndexCore(const K& key, uintptr_t hashValue) const
    {
        const TableType* table = pTable;
        if (table == 0)
        {
            return -1;
        }

        uintptr_t sizeMask = table->SizeMask;
        uintptr_t index = hashValue & sizeMask;
        intptr_t idx = static_cast<intptr_t>(index);
        const Entry* pEntry = &table->Entries[index];
        if (pEntry->IsEmpty() || (HashF::Hash(pEntry->Value.First) & sizeMask) != index)
        {
            return -1;
        }

        for (;;)
        {
            if ((HashF::Hash(pEntry->Value.First) & sizeMask) == index &&
                pEntry->Value.First.GetPtr() == key.GetPtr())
            {
                return idx;
            }
            idx = pEntry->NextInChain;
            if (idx == -1)
            {
                break;
            }
            pEntry = &table->Entries[idx];
        }
        return -1;
    }

    template <typename K>
    __forceinline const C* Get(const K& key) const
    {
        intptr_t index = findIndexCore(key, HashF::Hash(key));
        return (index >= 0) ? &pTable->Entries[index].Value : 0;
    }
};

template <typename C, typename U, typename HashF, int SID>
class HashUncachedLH
{
public:
    struct Node
    {
        C First;
        U Second;
    };

    HashSetBase<Node, HashF> mHash;

    template <typename K>
    __forceinline const U* Get(const K& key) const
    {
        const Node* p = mHash.Get(key);
        return p ? &p->Second : 0;
    }
};

template <typename T, int SID, typename P>
class ArrayLH
{
public:
    T* Data;
    uintptr_t Size;
    uintptr_t PolicyCapacity;
};

class ArrayDefaultPolicy
{
};

namespace GFx
{
namespace AS3
{
class Slots
{
public:
    struct SlotPair
    {
        unsigned long Value;
        Ptr<ASStringNode> Key;
    };

    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair, 332, ArrayDefaultPolicy> VArray;
    HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> Set;

    unsigned long const* FindSlotValues(GFx::ASString const& name) const;
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14209c690
unsigned long const* Scaleform::GFx::AS3::Slots::FindSlotValues(Scaleform::GFx::ASString const& name) const
{
    const unsigned long* pResult = Set.Get(Ptr<GFx::ASStringNode>(name.pNode));
    return pResult;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_FindSlotValues

// @f4 0x14209c750  Scaleform/gfx/as3/as3_movieroot.h:787
namespace ns_Scaleform_GFx_AS3_MovieRoot_FindTarget {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_MovieRoot_FindTarget();
};

int BGSActionData::Scaleform_GFx_AS3_MovieRoot_FindTarget() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_FindTarget

// @f4 0x14209c760  Scaleform/gfx/as3/as3_vm.cpp:2069
namespace ns_Scaleform_GFx_AS3_VM_FindVMAbcFileWeak {
// src: PC_PDB_2019 0x14209c760
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

extern "C" int strcmp(const char*, const char*);

struct BSFixedStringData
{
	char _pad0[0x18];
	UInt64 uiPtr;
};

struct FindItem
{
	char _pad0[0x20];
	UInt32 uiFlags;
	char _pad1[0xc];
	void* pOwner;
	char _pad2[0x60];
	BSFixedStringData* pName;
};

struct FindOwner
{
	char _pad0[0x2b8];
	FindItem** pArray;
	UInt64 uiCount;
};

extern "C" FindItem** Scaleform_GFx_AS3_VM_FindVMAbcFileWeak(FindOwner* pObj, FindItem** ppOut, const char* name, void* appDomain)
{
	UInt64 uiCount = pObj->uiCount;

	for (UInt64 i = 0; i < uiCount; ++i)
	{
		FindItem* pItem = pObj->pArray[i];
		const char* pText = (const char*)((pItem->pName->uiPtr & 0xfffffffffffffffcULL) + 0xc);

		if (strcmp(pText, name) == 0 && pItem->pOwner == appDomain)
		{
			FindItem* pFound = pObj->pArray[i];
			*ppOut = pFound;

			if (pFound)
				pFound->uiFlags = (pFound->uiFlags + 1) & 0x8fbfffff;

			return ppOut;
		}
	}

	*ppOut = 0;
	return ppOut;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_FindVMAbcFileWeak

// @f4 0x14209c830  Scaleform/gfx/as3/as3_slot.h:389
namespace ns_Scaleform_GFx_AS3_SlotContainerType_FindValues {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    unsigned __int64 unk10;
    unsigned int RefCount;
    unsigned int HashFlags;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

struct ASStringNodeHashFunc
{
    unsigned __int64 operator()(ASStringNode* node) const { return node->HashFlags; }
};

struct SlotPair
{
    ASStringNode* First;
    __int64 Second;
};

struct SlotEntry
{
    __int64 NextInChain;
    SlotPair Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return ASStringNodeHashFunc()(Value.First) & mask; }
};

struct SlotTableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct SlotHashSet
{
    SlotTableType* pTable;

    SlotEntry& E(unsigned __int64 index) const { return ((SlotEntry*)(pTable + 1))[index]; }
};

class SlotContainerType
{
public:
    const __int64* FindValues(const ASString& k) const;

    unsigned __int64 Size;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    SlotHashSet KVHashSet;
};

// src: PC_PDB_2019 0x14209c830
const __int64* SlotContainerType::FindValues(const ASString& k) const
{
    SlotTableType* table = KVHashSet.pTable;
    ASStringNode* key = k.pNode;
    if (!table)
        return 0;
    unsigned __int64 hashValue = ASStringNodeHashFunc()(key) & table->SizeMask;
    unsigned __int64 index = hashValue;
    const SlotEntry* e = &KVHashSet.E(index);
    if (e->IsEmpty() || e->GetCachedHash(table->SizeMask) != index)
        return 0;
    for (;;)
    {
        if (e->GetCachedHash(table->SizeMask) == hashValue && e->Value.First == key)
        {
            if ((__int64)index < 0)
                return 0;
            const SlotPair* r = &KVHashSet.E(index).Value;
            return r ? &r->Second : 0;
        }
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            return 0;
        e = &KVHashSet.E(index);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_FindValues

// @f4 0x14209d0a0  Scaleform/gfx/as3/as3_vm.h:337
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_ForEachChild_GC {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // stand-in: Scaleform's cached-entry hash, only what iteration needs
            template <class V>
            class MultinameHashSet
            {
            public:
                struct Entry
                {
                    bool IsEmpty() const { return NextInChain == -2; }

                    SPInt NextInChain;
                    UPInt HashValue;
                    void* Key[2];
                    V Value;
                };

                struct TableType
                {
                    UPInt EntryCount;
                    UPInt SizeMask;
                    Entry Entries[1];
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}
                    ConstIterator(const MultinameHashSet* phash, SPInt index) : pHash(phash), Index(index) {}

                    bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                    const Entry& operator*() const { return pHash->E(Index); }
                    void operator++()
                    {
                        if (Index <= (SPInt)pHash->pTable->SizeMask)
                        {
                            Index++;
                            while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                                Index++;
                        }
                    }

                    const MultinameHashSet* pHash;
                    SPInt Index;
                };

                const Entry& E(UPInt index) const { return pTable->Entries[index]; }

                ConstIterator Begin() const
                {
                    if (pTable == 0)
                        return ConstIterator(0, 0);
                    UPInt i = 0;
                    while (i <= pTable->SizeMask && E(i).IsEmpty())
                        ++i;
                    return ConstIterator(this, i);
                }

                TableType* pTable;
            };

            template <class T, int SID>
            class AbcMultinameHash
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                MultinameHashSet<T> Cont;
            };

            // src: PC_PDB_2019 0x14209d0a0
            template <>
            void AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                MultinameHashSet<SPtr<Instances::fl::Namespace> >::ConstIterator it;
                it = Cont.Begin();
                for (; !it.IsEnd(); ++it)
                {
                    const SPtr<Instances::fl::Namespace>& v = (*it).Value;
                    if (v.GetPtr())
                        (*op)(prcc, (const RefCountBaseGC<328>**)&v);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_ForEachChild_GC

// @f4 0x14209d190  Scaleform/gfx/as3/as3_gc.cpp:312
namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH {
// src: PC_PDB_2019 0x14209d190
namespace Scaleform {

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayDH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    void* pHeap;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayLH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 12, kClass = 13, kFunction = 14, kThunk = 15, kThunkFunction = 16, kVTableInd = 17 };
    typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

    unsigned int Flags;
    void* Bonus;
    struct VStruct
    {
        RefCountBaseGC<328>* _1;
        RefCountBaseGC<328>* _2;
    } VS;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kString; }
    const RefCountBaseGC<328>** GetObjectPtr() const
    {
        return (GetKind() - kNamespace <= (unsigned)(kThunk - kNamespace)) ? (const RefCountBaseGC<328>**)&VS._1 : 0;
    }
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
    {
        if (IsGarbageCollectable() && !IsWeakRef())
        {
            int kind = GetKind();
            if (kind >= kNamespace)
            {
                if (kind > kThunk)
                {
                    if (kind <= kVTableInd && VS._2)
                        op(prcc, (const RefCountBaseGC<328>**)&VS._2);
                }
                else if (VS._1)
                {
                    op(prcc, GetObjectPtr());
                }
            }
        }
    }
};

void ForEachChild_GC(RefCountCollector<328>* prcc, const ArrayDH<Value, 2, ArrayDefaultPolicy>& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**))
{
    for (unsigned __int64 i = 0; i < v.GetSize(); ++i)
        v[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_ArrayDH

// @f4 0x14209d240  Scaleform/gfx/as3/as3_gc.cpp:304
namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_ArrayLH {
// src: PC_PDB_2019 0x14209d240
namespace Scaleform {

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayDH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    void* pHeap;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayLH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 12, kClass = 13, kFunction = 14, kThunk = 15, kThunkFunction = 16, kVTableInd = 17 };
    typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

    unsigned int Flags;
    void* Bonus;
    struct VStruct
    {
        RefCountBaseGC<328>* _1;
        RefCountBaseGC<328>* _2;
    } VS;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kString; }
    const RefCountBaseGC<328>** GetObjectPtr() const
    {
        return (GetKind() - kNamespace <= (unsigned)(kThunk - kNamespace)) ? (const RefCountBaseGC<328>**)&VS._1 : 0;
    }
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
    {
        if (IsGarbageCollectable() && !IsWeakRef())
        {
            int kind = GetKind();
            if (kind >= kNamespace)
            {
                if (kind > kThunk)
                {
                    if (kind <= kVTableInd && VS._2)
                        op(prcc, (const RefCountBaseGC<328>**)&VS._2);
                }
                else if (VS._1)
                {
                    op(prcc, GetObjectPtr());
                }
            }
        }
    }
};

void ForEachChild_GC(RefCountCollector<328>* prcc, const ArrayLH<Value, 2, ArrayDefaultPolicy>& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**))
{
    for (unsigned __int64 i = 0; i < v.GetSize(); ++i)
        v[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_ArrayLH

// @f4 0x14209d2f0  Scaleform/gfx/as3/as3_gc.h:1458
namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_Value {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N> class RefCountBaseGC;
template <int N> class RefCountCollector;

typedef void (*GCOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Value
{
public:
    enum KindType { kNamespace = 10, kClass0 = 11, kEnd0 = 15, kEnd1 = 17 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    union VU
    {
        bool BValue;
        double NValue;
        const RefCountBaseGC<328>* VObj[2];
    };

    uint32_t Flags;
    void* Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14209d2f0
void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GCOp op)
{
    if (v.IsRefCounted() && !v.IsWeakRef())
    {
        switch (v.GetKind())
        {
        case 11: case 12: case 13: case 14: case 15:
            if (v.value.VObj[0])
            {
                const RefCountBaseGC<328>** p = 0;
                if ((unsigned)(v.GetKind() - 11) <= 4)
                    p = (const RefCountBaseGC<328>**)&v.value.VObj[0];
                op(prcc, p);
            }
            break;
        case 16: case 17:
            if (v.value.VObj[1])
                op(prcc, (const RefCountBaseGC<328>**)&v.value.VObj[1]);
            break;
        default:
            break;
        }
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_Value

// @f4 0x14209d350  Scaleform/gfx/as3/as3_instance.cpp:244
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <uint32_t N> class RefCountBaseGC;
template <uint32_t N> class RefCountCollector;

typedef void (*RefCountCollectorOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

inline void ForEachChild_GC_Helper(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** ptr, RefCountCollectorOp op)
{
    if (*ptr)
        op(prcc, ptr);
}

struct Value
{
    uint32_t Flags;
    uint32_t Pad04;
    uint64_t Bonus;
    const RefCountBaseGC<328>* Obj1;
    const RefCountBaseGC<328>* Obj2;

    int32_t GetKind() const { return static_cast<int32_t>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const
    {
        int32_t kind = GetKind();
        if (kind > 0xA && !IsWeakRef())
        {
            if (kind >= 0xB)
            {
                if (kind > 0xF)
                {
                    if (kind <= 0x11)
                    {
                        if (Obj2)
                            op(prcc, const_cast<const RefCountBaseGC<328>**>(&Obj2));
                    }
                }
                else
                {
                    if (Obj1)
                    {
                        const RefCountBaseGC<328>** p = (static_cast<uint32_t>(kind - 0xB) <= 4)
                            ? const_cast<const RefCountBaseGC<328>**>(&Obj1)
                            : 0;
                        op(prcc, p);
                    }
                }
            }
        }
    }
};

struct Multiname
{
    uint32_t Kind;
    uint32_t Pad04;
    const RefCountBaseGC<328>* Obj;
    Value Name;

    void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const
    {
        if (Obj)
            op(prcc, const_cast<const RefCountBaseGC<328>**>(&Obj));
        Name.ForEachChild_GC(prcc, op);
    }
};

struct MultinameArray
{
    Multiname* Data;
    uint64_t Size;
    uint64_t Capacity;
};

class Traits
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
public:
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    uint64_t f60;
    uint64_t f68;
    uint64_t f70;
    uint64_t f78;
    uint64_t f80;
    uint64_t f88;
    uint64_t f90;
    uint64_t f98;
    uint64_t fA0;
    uint64_t fA8;
    uint64_t fB0;
    uint64_t fB8;
    uint64_t fC0;
    const RefCountBaseGC<328>* Ns;
};

class CTraits : public Traits
{
public:
    const void* CI;
    MultinameArray ImplementsInterfaces;

    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const;
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14209d350
void Scaleform::GFx::AS3::InstanceTraits::CTraits::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*, Scaleform::GFx::AS3::RefCountBaseGC<328> const**)) const
{
    AS3::Traits::ForEachChild_GC(prcc, op);

    if (Ns)
        op(prcc, const_cast<const RefCountBaseGC<328>**>(&Ns));

    uint64_t size = ImplementsInterfaces.Size;
    for (uint64_t i = 0; i < size; ++i)
    {
        ImplementsInterfaces.Data[i].ForEachChild_GC(prcc, op);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_ForEachChild_GC

// @f4 0x14209d430  Scaleform/gfx/as3/as3_object.cpp:2002
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Object_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Class_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Object_ForEachChild_GC();
  if (*(int64_t *)(self + 0x40) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x40));
  }
  if (*(int64_t *)(self + 0x48) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x48));
  }
  return;
}

// @f4 0x14209d480  Scaleform/gfx/as3/as3_gc.h:458
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ForEachChild_GC() {
}

// @f4 0x14209d490  Scaleform/gfx/as3/as3_object.cpp:670
namespace ns_Scaleform_GFx_AS3_Multiname_ForEachChild_GC {
struct Value {
    uint32_t unk00;
    uint8_t unk04[0xc];
    void* unk10;
    void* unk18;
};

struct Multiname {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
    Value unk10;
    void ForEachChild_GC(void* prcc, void (*op)(void*, void**));
};

// src: PC_PDB_2019 0x14209d490
void Multiname::ForEachChild_GC(void* prcc, void (*op)(void*, void**))
{
    if (unk08)
        op(prcc, &unk08);

    int kind = (int)unk10.unk00;
    int low = kind & 0x1f;
    uint32_t flagWord = (uint32_t)kind;

    if (low <= 0xa || (((uint8_t)(flagWord >> 9)) & 1) != 0)
        return;
    if (low < 0xb)
        return;

    void** child;
    if (low > 0xf) {
        if (low > 0x11)
            return;
        child = &unk10.unk18;
        if (!*child)
            return;
    } else {
        void** candidate = &unk10.unk10;
        if (!*candidate)
            return;
        child = 0;
        uint32_t index = (uint32_t)(low - 0xb);
        if (index <= 4)
            child = candidate;
    }

    op(prcc, child);
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ForEachChild_GC

// @f4 0x14209d520  Scaleform/gfx/as3/as3_object.cpp:395
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_GFx_AS3_NamespaceSet_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  uint64_t value1;
  uint64_t index;

  value1 = *(uint64_t *)(self + 0x30);
  index = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(self + 0x28) + index * 8) != 0) {
        (*op)((uint64_t)(prcc), (uint64_t)(*(int64_t *)(self + 0x28) + index * 8));
      }
      index = index + 1;
    } while (index < value1);
  }
  return;
}

// @f4 0x14209d590  Scaleform/gfx/as3/as3_object.cpp:1377
namespace ns_Scaleform_GFx_AS3_Object_ForEachChild_GC {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// Reduced form of the Scaleform SDK hash set (Kernel/SF_Hash.h):
// only the const iteration this function uses.
template<class C>
struct HashsetCachedNodeEntry
{
    bool IsEmpty() const { return NextInChain == -2; }

    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows.
    };

    const Entry& E(UPInt index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

    struct ConstIterator
    {
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* h, SPInt i) : pHash(h), Index(i) {}

        const C& operator*() const { return pHash->E(Index).Value; }
        const C* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }

        const HashSetBase* pHash;
        SPInt              Index;
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }

    TableType* pTable;
};

template<class K, class V>
struct HashNode
{
    K First;
    V Second;
};

namespace GFx {
namespace AS3 {

template<int Stat> class RefCountBaseGC;
template<int Stat> class RefCountCollector;
class Traits;
class Object;
class ASStringNode;

typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class GASRefCountBase
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

    UPInt uiUnknown08;   // meaning unknown (ref-count base data)
    UPInt uiUnknown10;   // meaning unknown
    UPInt uiUnknown18;   // meaning unknown
    UPInt uiUnknown20;   // meaning unknown
};

template<class T>
class SPtr
{
public:
    T* pObject;
};

// Reduced AS3 value: a 5-bit kind plus flags, then the value payload.
class Value
{
public:
    // Kind numbers 11..17 hold collectable pointers; names past kObject are guesses.
    enum KindType
    {
        kNamespace = 10,
        kObject = 11,
        kClass = 12,
        kFunction = 13,
        kThunkFunction = 14,
        kVTableIndFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    enum { kWeakRef = 9 };   // flag bit: the value holds a weak reference

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
    bool IsObject() const { return GetKind() >= kObject && GetKind() <= kVTableIndFunction; }

    // Address of the object pointer as a collector reference (null if not an object kind).
    const RefCountBaseGC<328>** GetObjectGCRef() const
    {
        return IsObject() ? (const RefCountBaseGC<328>**)&VS1 : 0;
    }

    unsigned int Flags;
    void*        Bonus;    // weak proxy
    Object*      VS1;      // value.VS._1
    Object*      VS2;      // value.VS._2
};

// Free AS3 helpers; the game also keeps out-of-line copies of both
// under these names. Here they are inlined into the caller.
inline void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, GcOp op)
{
    switch (v.GetKind())
    {
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
    case Value::kVTableIndFunction:
        if (v.VS1)
            (*op)(prcc, v.GetObjectGCRef());
        break;
    case Value::kThunkClosure:
    case Value::kVTableIndClosure:
        if (v.VS2)
            (*op)(prcc, (const RefCountBaseGC<328>**)&v.VS2);
        break;
    default:
        break;
    }
}

inline void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op)
{
    if (v.IsGarbageCollectable())
        ForEachChild_GC_Internal(prcc, v, op);
}

class Traits
{
public:
    void ForEachChild_GC_Slot(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const;
};

class Object : public GASRefCountBase
{
public:
    struct UserDataHolder;

    struct DynAttrsKey
    {
        unsigned int  Flags;
        ASStringNode* pName;
    };

    typedef HashNode<DynAttrsKey, Value> DynAttrsNode;
    typedef HashSetBase<DynAttrsNode, HashsetCachedNodeEntry<DynAttrsNode> > DynAttrsType;

    virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                                 void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    SPtr<Traits>  pTraits;
    DynAttrsType  DynAttrs;
    UserDataHolder* pUserDataHolder;
};

// src: PC_PDB_2019 0x14209d590
void Object::ForEachChild_GC(RefCountCollector<328>* prcc,
                             void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    DynAttrsType::ConstIterator it;
    for (it = DynAttrs.Begin(); !it.IsEnd(); ++it)
        AS3::ForEachChild_GC(prcc, it->Second, op);

    if (pTraits.pObject)
        pTraits.pObject->ForEachChild_GC_Slot(prcc, *this, op);

    if (pTraits.pObject)
        (*op)(prcc, (const RefCountBaseGC<328>**)&pTraits.pObject);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Object_ForEachChild_GC

// @f4 0x14209d710  Scaleform/gfx/as3/as3_slot.cpp:998
typedef uint64_t vfunc_t(...);

void Scaleform_GFx_AS3_SlotContainerType_ForEachChild_GC(uint8_t *self,uint8_t *prcc, vfunc_t *op)
{
    int64_t v1;
    uint8_t **v2;
    int64_t v3;
    int64_t index;

    v3 = *(int64_t *)(self + 0x10);
    if (v3 != 0) {
        index = 0;
        do {
            v1 = *(int64_t *)(self + 8);
            v2 = (uint8_t **)(v1 + 0x28 + index);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(op))(prcc,v2);
            }
            v2 = (uint8_t **)(v1 + 0x18 + index);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(op))(prcc,v2);
            }
            v2 = (uint8_t **)(v1 + 0x20 + index);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(op))(prcc,v2);
            }
            index = index + 0x38;
            v3 = v3 + -1;
        } while (v3 != 0);
    }
    return;
}

// @f4 0x14209d7a0  Scaleform/gfx/as3/as3_slot.cpp:760
namespace ns_Scaleform_GFx_AS3_SlotInfo_ForEachChild_GC_Object {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            class Value;

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op);

            // stand-in: only the fixed values are reached here
            class Object
            {
            public:
                const Value& GetFixedValue(UInt32 ind) const;

                char unk00[0xb0];
                Value* FixedValues;
            };

            class Value
            {
            public:
                unsigned Flags;
                void* Bonus;
                void* VPtr[2];
            };

            inline const Value& Object::GetFixedValue(UInt32 ind) const { return FixedValues[ind]; }

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value,
                    BT_ValueArray,
                    BT_ObjectAS,
                    BT_ObjectCpp
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                SInt32 GetValueInd() const { return ValueInd; }

                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const;

                unsigned Attrs : 10;
                int BindType : 5;
                int ValueInd : 17;
            };

            // src: PC_PDB_2019 0x14209d7a0
            void SlotInfo::ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const
            {
                switch (GetBindingType())
                {
                case BT_ObjectCpp:
                    {
                        const RefCountBaseGC<328>** pchild = (const RefCountBaseGC<328>**)((const char*)&obj + GetValueInd());
                        if (*pchild)
                            (*op)(prcc, pchild);
                    }
                    break;
                case BT_ObjectAS:
                    {
                        UPInt* pslot = (UPInt*)((const char*)&obj + GetValueInd());
                        if (*pslot)
                        {
                            const int tags = (int)*pslot & 6;
                            const RefCountBaseGC<328>* pchild = (const RefCountBaseGC<328>*)(*pslot & ~(UPInt)6);
                            (*op)(prcc, &pchild);
                            *pslot = (UPInt)pchild | tags;
                        }
                    }
                    break;
                case BT_ValueArray:
                    AS3::ForEachChild_GC(prcc, *(const Value*)((const char*)&obj + GetValueInd()), op);
                    break;
                case BT_Value:
                    AS3::ForEachChild_GC(prcc, obj.GetFixedValue((UInt32)GetValueInd()), op);
                    break;
                default:
                    break;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ForEachChild_GC_Object

// @f4 0x14209d870  Scaleform/gfx/as3/as3_slot.cpp:979
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_GFx_AS3_SlotInfo_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  if (*(int64_t *)(self + 0x18) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x18));
  }
  if (*(int64_t *)(self + 8) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 8));
  }
  if (*(int64_t *)(self + 0x10) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x10));
  }
  return;
}

// @f4 0x14209d8d0  Scaleform/gfx/as3/as3_traits.h:216
namespace ns_Scaleform_GFx_AS3_Slots_ForEachChild_GC {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class RefCountBaseGC328;
typedef const RefCountBaseGC328 RefObj;
class RefCountCollector328;

typedef void (*GCOp)(RefCountCollector328*, RefObj**);

struct SlotValue
{
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
    {
        if (pObject)
            op(prcc, (RefObj**)&pObject);
    }
    RefCountBaseGC328* pObject;
};

struct SlotInfo
{
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
    {
        value.ForEachChild_GC(prcc, op);
        name.ForEachChild_GC(prcc, op);
        type.ForEachChild_GC(prcc, op);
    }
    char pad00[0x18];
    SlotValue name;     // 0x18
    SlotValue type;     // 0x20
    SlotValue value;    // 0x28
    char pad30[8];
};

class Slots
{
public:
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const;

    uint64_t FirstOwnSlotNum;       // 0x00
    const Slots* Parent;            // 0x08
    SlotInfo* VArrayData;           // 0x10
    uint64_t VArraySize;            // 0x18
};

// src: PC_PDB_2019 0x14209d8d0
void Slots::ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
{
    uint64_t n = VArraySize;
    for (uint64_t i = 0; i < n; ++i)
        VArrayData[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Slots_ForEachChild_GC

// @f4 0x14209d960  Scaleform/gfx/as3/as3_traits.cpp:369
namespace ns_Scaleform_GFx_AS3_Traits_ForEachChild_GC_Object {
// src: PC_PDB_2019 0x14209d960 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;

            // src: PDB 1.10.155 (class templates, the collector and the base with the operation type)
            template <int Id>
            class RefCountCollector;

            template <int Id>
            class RefCountBaseGC
            {
            public:
                typedef void (*GcOp)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**);
            };
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructors, operator<, operator++, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(const AbsoluteIndex& other) { return Index < other.Index; }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                AbsoluteIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& owner, RefCountBaseGC<328>::GcOp op) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& owner, RefCountBaseGC<328>::GcOp op) const;

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value);


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209d960 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Traits::ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, RefCountBaseGC<328>::GcOp op) const
            {
                AbsoluteIndex slotCount(GetSlotInfoNum());

                for (AbsoluteIndex slot(0); slot < slotCount; ++slot)
                    GetSlotInfo(slot).ForEachChild_GC(prcc, obj, op);
            }

        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_ForEachChild_GC_Object

// @f4 0x14209da80  Scaleform/gfx/as3/as3_traits.cpp:1456
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC {
void Scaleform_GFx_AS3_Traits_ForEachChild_GC(void* object);

struct FunctionContext {
    char unk00[0xc8];
    void* unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(FunctionContext* object, void* prcc, void (*op)(void*, void**))
{
    Scaleform_GFx_AS3_Traits_ForEachChild_GC(object);
    void** slot = &object->unkC8;
    if (*slot != 0) {
        op(prcc, slot);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC

// @f4 0x14209dac0  Scaleform/gfx/as3/as3_instance.cpp:120
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC {
void Scaleform_GFx_AS3_Traits_ForEachChild_GC(void* object);

struct FunctionContext {
    char unk00[0xc8];
    void* unkC8;
};

void Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC(FunctionContext* object, void* prcc, void (*op)(void*, void**))
{
    Scaleform_GFx_AS3_Traits_ForEachChild_GC(object);
    void** slot = &object->unkC8;
    if (*slot != 0) {
        op(prcc, slot);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_ForEachChild_GC

// @f4 0x14209db00  Scaleform/gfx/as3/as3_vm.cpp:698
namespace ns_Scaleform_GFx_AS3_VMAbcFile_ForEachChild_GC {
// src: PC_PDB_2019 0x14209db00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, base classes,
// template arguments)
namespace Scaleform
{
    template <class Element> class FixedSizeHash;
    template <class Element, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members, IsEmpty): an entry that keeps its hash; -2 marks it unused
    template <class Element, class HashFunction>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Element Value;
    };

    // src: PDB 1.10.155 (members, IsEmpty): the same for a key and its value
    template <class KeyedNode, class HashFunction>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (member, TableType with its members, ConstIterator and Iterator with their members, Begin,
    // E): an open hash table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        typedef HashSetBase SelfType;

        // a position in the table; past its end once the index passes the last bucket
        struct ConstIterator
        {
        public:
            ConstIterator(const SelfType* owner, __int64 position) : pHash(owner), Index(position) {}

            const Element& operator*() const { return pHash->E(Index).Value; }
            const Element* operator->() const { return &pHash->E(Index).Value; }

            // on to the next entry in use
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask);
            }

        protected:
            const SelfType* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const SelfType* owner, __int64 position) : ConstIterator(owner, position) {}
        };

        // the first entry in use
        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }

            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }

    private:
        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((const EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction = FixedSizeHash<Element>, class AltHashFunction = HashFunction, int Id = 2,
              class EntryType = HashsetCachedEntry<Element, HashFunction> >
    class HashSetLH : public HashSet<Element, HashFunction, AltHashFunction, AllocatorLH<Element, Id>, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        typedef typename ContainerType::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction = FixedSizeHash<KeyType>, int Id = 2,
              class KeyedNode = HashNode<KeyType, MappedType, HashFunction>,
              class EntryType = HashsetCachedNodeEntry<KeyedNode, typename KeyedNode::NodeHashF> >
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    struct ArrayDefaultPolicy;

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Growth>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id> class RefCountCollector;
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slot 0 with its name and the visitor type, slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** child);

                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const = 0;
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer, GetRawPtr)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }
                T** GetRawPtr() const { return const_cast<T**>(&pObject); }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (function name and parameters): visits the object a counted pointer holds, if any
            template <class Element, int Id>
            inline void ForEachChild_GC(RefCountCollector<Id>* prcc, const SPtr<Element>& pointer,
                                        typename RefCountBaseGC<Id>::GcOp op)
            {
                if (pointer)
                {
                    (*op)(prcc, const_cast<const RefCountBaseGC<Id>**>(
                                    reinterpret_cast<RefCountBaseGC<Id>**>(pointer.GetRawPtr())));
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectScript;
                }
            }

            namespace InstanceTraits
            {
                class Function;
            }

            // src: PDB 1.10.155 (base, ForEachChild_GC; size)
            class VMFile : public GASRefCountBase
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

            private:
                uint8_t unknown028[0x70];
            };

            // src: PDB 1.10.155 (base, members, ForEachChild_GC)
            class VMAbcFile : public VMFile
            {
            private:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                uint8_t unknown098[0x8];
                HashSetLH<SPtr<GASRefCountBase> > AbsObjects;
                HashSetLH<SPtr<Instances::fl::GlobalObjectScript> > GlobalObjects;
                ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
                HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>, 340>
                    FunctionTraitsCache;
            };

            // The collector's walk over what this file holds: after the file's own references, every object of its
            // object table, its global objects, its child files and its cached function traits.
            void VMAbcFile::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                VMFile::ForEachChild_GC(prcc, op);

                unsigned __int64 child = 0;
                unsigned __int64 childCount = 0;

                {
                    HashSetLH<SPtr<GASRefCountBase> >::ConstIterator it = AbsObjects.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<GASRefCountBase, 328>(prcc, *it, op);
                    }
                }

                {
                    HashSetLH<SPtr<Instances::fl::GlobalObjectScript> >::ConstIterator it = GlobalObjects.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<Instances::fl::GlobalObjectScript, 328>(prcc, *it, op);
                    }
                }

                {
                    childCount = Children.GetSize();
                    for (child = 0; child < childCount; ++child)
                    {
                        AS3::ForEachChild_GC<VMAbcFile, 328>(prcc, Children[child], op);
                    }
                }

                {
                    HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>,
                           340>::ConstIterator it = FunctionTraitsCache.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<InstanceTraits::Function, 328>(prcc, it->Second, op);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_ForEachChild_GC

// @f4 0x14209ddb0  Scaleform/gfx/as3/as3_vm.cpp:1883
namespace ns_Scaleform_GFx_AS3_VMAppDomain_ForEachChild_GC {
struct Handler {
    virtual void ForEachChild_GC(void* arg1, void* arg2);
};

struct VMAppDomain {
    uint8_t ForEachChild_GC[0x40];
    Handler** handlers;
    uint64_t count;
};

void Scaleform_GFx_AS3_VMAppDomain_ForEachChild_GC(VMAppDomain* list, void* prcc, void* op)
{
    for (uint64_t i = 0; i < list->count; ++i) {
        list->handlers[i]->ForEachChild_GC(prcc, op);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_ForEachChild_GC

// @f4 0x14209de20  Scaleform/gfx/as3/as3_vm.cpp:450
namespace ns_Scaleform_GFx_AS3_VMFile_ForEachChild_GC {
// src: PC_PDB_2019 0x14209de20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    // src: PDB 1.10.155 (the cached-hash table: EntryCount, SizeMask, then entries of NextInChain, HashValue, Value;
    // ConstIterator, Begin, IsEnd, operator++, operator->)
    template <class Key, class Val>
    class HashLH
    {
    public:
        struct NodeType
        {
            Key First;
            Val Second;
        };

        struct EntryType
        {
            bool IsEmpty() const { return NextInChain == -2; }

            __int64 NextInChain;
            unsigned __int64 HashValue;
            NodeType Value;
        };

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
            EntryType Entries[1];
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashLH* hash, __int64 index) : pHash(hash), Index(index) {}

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 ||
                       Index > static_cast<__int64>(pHash->pTable->SizeMask);
            }

            void operator++()
            {
                if (Index <= static_cast<__int64>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<unsigned __int64>(Index) <= pHash->pTable->SizeMask &&
                           pHash->pTable->Entries[Index].IsEmpty())
                        Index++;
                }
            }

            const NodeType* operator->() const { return &pHash->pTable->Entries[Index].Value; }

            const HashLH* pHash;
            __int64 Index;
        };

        // a writable iterator; the read-only Begin is taken from it
        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashLH* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(0, 0);

            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && pTable->Entries[index].IsEmpty())
                index++;
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashLH*>(this)->Begin(); }

        TableType* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (GcOp, virtual slots 0-1, layout as a gap)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                typedef void (*GcOp)(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** child);

                virtual void ForEachChild_GC(RefCountCollector<Id>* prcc, GcOp op) const;
                virtual ~RefCountBaseGC();

                uint8_t unknown008[0x20];
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, GetRawPtr, operator bool)
            template <class T>
            class SPtr
            {
            public:
                operator bool() const { return pObject != 0; }
                T** GetRawPtr() const { return const_cast<T**>(&pObject); }

                T* pObject;
            };

            // a set child is reported to the collector's operation
            template <class T, int Id>
            void ForEachChild_GC(RefCountCollector<Id>* prcc, const SPtr<T>& child,
                                 typename RefCountBaseGC<Id>::GcOp op)
            {
                if (child)
                    (*op)(prcc, const_cast<const RefCountBaseGC<Id>**>(
                                    reinterpret_cast<RefCountBaseGC<Id>**>(child.GetRawPtr())));
            }

            class VM;
            class VMAppDomain;
            class NamespaceSet;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (size)
                struct MbiInd
                {
                    unsigned __int64 Ind;
                };
            }

            // src: PDB 1.10.155 (ForEachChild_GC; the multiname table as a gap)
            template <class Val, int Id>
            class AbcMultinameHash
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const;

                uint8_t unknown000[0x8];
            };

            // src: PDB 1.10.155 (members, virtual slot 0)
            class VMFile : public GASRefCountBase
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const;

                VM& VMRef;
                SPtr<VMAppDomain> AppDomain;
                AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340> IntNamespaces;
                ArrayLH<SPtr<NamespaceSet> > IntNamespaceSets;
                uint8_t unknown058[0x18];
                HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits> > ActivationTraitsCache;
                ArrayLH<SPtr<ClassTraits::Traits> > LoadedClasses;
                uint8_t unknown090[0x8];
            };

            // every held namespace, namespace set, cached activation traits, loaded class and the domain is
            // reported to the collector's operation
            void VMFile::ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const
            {
                IntNamespaces.ForEachChild_GC(prcc, op);

                {
                    unsigned __int64 count = IntNamespaceSets.GetSize();
                    for (unsigned __int64 i = 0; i < count; ++i)
                        AS3::ForEachChild_GC<NamespaceSet, 328>(prcc, IntNamespaceSets[i], op);
                }

                {
                    HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits> >::ConstIterator it =
                        ActivationTraitsCache.Begin();
                    for (; !it.IsEnd(); ++it)
                        AS3::ForEachChild_GC<InstanceTraits::Traits, 328>(prcc, it->Second, op);
                }

                {
                    unsigned __int64 count = LoadedClasses.GetSize();
                    for (unsigned __int64 i = 0; i < count; ++i)
                        AS3::ForEachChild_GC<ClassTraits::Traits, 328>(prcc, LoadedClasses[i], op);
                }

                AS3::ForEachChild_GC<VMAppDomain, 328>(prcc, AppDomain, op);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_ForEachChild_GC

// @f4 0x14209df90  Scaleform/gfx/as3/as3_vtable.cpp:203
namespace ns_Scaleform_GFx_AS3_VTable_ForEachChild_GC {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            // stand-in: only the kind, the weak flag and the two object slots are reached here
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
                bool IsGarbageCollectable() const { return GetKind() > kString && !IsWeakRef(); }
                const RefCountBaseGC<328>** GetObjectRef() const
                {
                    const KindType k = GetKind();
                    return (k >= kNamespace && k <= kThunkFunction) ? (const RefCountBaseGC<328>**)&VObj1 : 0;
                }

                unsigned Flags;
                void* Bonus;
                const RefCountBaseGC<328>* VObj1;
                const RefCountBaseGC<328>* VObj2;
            };

            inline void ForEachValueChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op)
            {
                if (v.IsGarbageCollectable())
                {
                    switch (v.GetKind())
                    {
                    case Value::kNamespace:
                    case Value::kObject:
                    case Value::kClass:
                    case Value::kFunction:
                    case Value::kThunkFunction:
                        if (v.VObj1)
                            (*op)(prcc, v.GetObjectRef());
                        break;
                    case Value::kThunkClosure:
                    case Value::kVTableIndClosure:
                        if (v.VObj2)
                            (*op)(prcc, (const RefCountBaseGC<328>**)&v.VObj2);
                        break;
                    default:
                        break;
                    }
                }
            }

            class VTable
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                void* pTraits;
                Value* VTMethods;
                UPInt VTMethodsSize;
            };

            // src: PC_PDB_2019 0x14209df90
            void VTable::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                const UPInt size = VTMethodsSize;
                for (UPInt i = 0; i < size; ++i)
                    ForEachValueChild_GC(prcc, VTMethods[i], op);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_ForEachChild_GC

// @f4 0x14209e040  Scaleform/gfx/as3/as3_vm.cpp:1141
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_XMLSupport_ForEachChild_GC() {
}

// @f4 0x14209e050  Scaleform/gfx/as3/as3_xmlsupport.cpp:96
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_XMLSupportImpl_ForEachChild_GC() {
}

// @f4 0x14209e060  Scaleform/gfx/as3/as3_gc.cpp:276
namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_Internal {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class RefCountBaseGC328;
class RefCountCollector328;

typedef void (*ForEachChildOp)(RefCountCollector328*, const RefCountBaseGC328**);

class Value
{
public:
    int Flags;
    unsigned char Bonus[8];
    unsigned char value[16];
};

// src: PC_PDB_2019 0x14209e060
void ForEachChild_GC_Internal(RefCountCollector328* prcc, const Value& v, ForEachChildOp op)
{
    int type = v.Flags & 0x1f;
    RefCountCollector328* collector = prcc;

    if (type < 0xb)
        return;

    if (type > 0xf)
    {
        if (type > 0x11)
            return;
        ((unsigned char*)&v)[0x18], ((unsigned char*)&v)[0x19];
        *(unsigned char*)&v = *(unsigned char*)&v;
        const RefCountBaseGC328** ptr = (const RefCountBaseGC328**)((unsigned char*)&v + 0x18);
        if (*ptr == 0)
            return;
        op(collector, ptr);
        return;
    }

    const RefCountBaseGC328** ptr = (const RefCountBaseGC328**)((unsigned char*)&v + 0x10);
    if (*ptr == 0)
        return;

    unsigned int adjusted = (unsigned int)(type - 0xb);
    const RefCountBaseGC328** selected = 0;
    if (adjusted <= 4)
        selected = ptr;
    op(collector, selected);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ForEachChild_GC_Internal

// @f4 0x14209e0b0  Scaleform/gfx/as3/as3_object.cpp:1390
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Object_ForEachChild_GC_NoValues(int64_t self,uint64_t prcc,Callback2V UNRECOVERED_JUMPTABLE)
{
  if (*(int64_t *)(self + 0x28) == 0) {
    return;
  }
                     (*UNRECOVERED_JUMPTABLE)((uint64_t)(prcc), (uint64_t)(self + 0x28));
  return;
}

// @f4 0x14209e0d0  Scaleform/gfx/as3/as3_traits.cpp:1311
namespace ns_Scaleform_GFx_AS3_Traits_ForEachChild_GC_Slot {
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt;
namespace GFx { namespace AS3 {

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*GcOp)(Collector*, const RefCountBaseGC<328>**);
class Object;

class AbsoluteIndex {
    SPInt Index;
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    bool operator<(UPInt other) { return Index < 0 ? true : static_cast<UPInt>(Index) < other; }
    uint32_t Get() const { return static_cast<uint32_t>(Index); }
};

class SlotInfo {
    uint8_t state[0x28];
public:
    void ForEachChild_GC(Collector* prcc, const Object& obj, GcOp op) const;
};

class Slots {
    struct Pair {
        void* Key;
        SPInt Prev;
        SlotInfo Value;
    };
    UPInt FirstOwnSlotNum;
    const Slots* Parent;
    struct VArrayType {
        Pair* Data;
        UPInt Size, Capacity;
        UPInt GetSize() const { return Size; }
        const Pair& operator[](UPInt index) const { return Data[index]; }
    } VArray;
    void* Set;
public:
    UPInt GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};

class GASRefCountBase { uint8_t state[0x28]; };
class Traits : public GASRefCountBase, public Slots {
public:
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    void ForEachChild_GC_Slot(Collector* prcc, const Object& obj, GcOp op) const;
};

// src: PC_PDB_2019 0x14209e0d0
void Traits::ForEachChild_GC_Slot(Collector* prcc, const Object& obj, GcOp op) const {
    const UPInt size = GetSlotInfoNum();
    for (UPInt i = 0; i < size; ++i) {
        const SlotInfo& si = GetSlotInfo(AbsoluteIndex(i));
        si.ForEachChild_GC(prcc, obj, op);
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Traits_ForEachChild_GC_Slot

// @f4 0x14209e170  Scaleform/gfx/as3/as3_gc.cpp:205
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect {
struct ASRefCountCollector
{
    uint8_t unk00[0x94];
    uint8_t flag94;
    uint8_t unk95[0x13];
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint8_t unkB8[0x18];
    uint32_t count;
    uint32_t divisorD4;
    uint32_t divisorD8;
    uint32_t divisorDC;
    uint32_t unkE0;
    uint8_t flagE4;
    void ForceCollect(void* argument, uint32_t flags);
};
struct CallData
{
    void* argument;
    uint32_t f08;
    uint64_t f0c;
    uint64_t f14;
};
extern "C" uint64_t Scaleform_GFx_AS3_RefCountCollector_328_GetRootsCount(ASRefCountCollector* object, uint32_t selector);
extern "C" void Scaleform_RefCountImpl_AddRef(void* argument);
extern "C" void Scaleform_GFx_AS3_RefCountCollector_328_Collect(ASRefCountCollector* object, uint32_t selector, bool flag, CallData* data);
extern "C" void Scaleform_RefCountImpl_Release(void* argument);
void ASRefCountCollector::ForceCollect(void* ampStats, uint32_t collectFlags)
{
    ASRefCountCollector* state = this;
    if (state->flagE4 > 0)
        return;

    uint64_t result;
    uint32_t mode = 0;
    bool flag = false;
    uint32_t selector = 2;
    uint32_t count = state->count;
    if (count != 0)
    {
        if (count % state->divisorDC == 0)
            mode = 2;
        else if (count % state->divisorD8 == 0)
            mode = 1;

        if (count % state->divisorD4 == 0)
            flag = true;
    }

    uint32_t flagBits = collectFlags & 3;
    if (flagBits != 0)
    {
        state->flag94 |= 0x20;
    }
    else
    {
        flag = false;
        if ((collectFlags & 0x20) == 0)
        {
            if (collectFlags & 0x10)
                selector = 1;
            else
                selector = (collectFlags & 8) ? 0 : mode;
        }
    }

    result = Scaleform_GFx_AS3_RefCountCollector_328_GetRootsCount(state, selector);
    if (ampStats)
        Scaleform_RefCountImpl_AddRef(ampStats);

    CallData stats;
    stats.argument = ampStats;
    *(uint64_t*)((char*)&stats + 0x14) = 0;
    *(uint64_t*)((char*)&stats + 0x0c) = 0;
    *(uint32_t*)((char*)&stats + 0x08) = 0;
    Scaleform_GFx_AS3_RefCountCollector_328_Collect(state, selector, flag, &stats);

    if (flagBits != 0)
        ++state->count;

    uint32_t oldMax = state->unkB0;
    uint32_t clamped = (uint32_t)result;
    state->unkA8 = 0;
    if ((uint32_t)result < oldMax)
        clamped = oldMax;
    state->unkB4 = (uint32_t)result;
    state->unkB0 = clamped;

    if (state->flag94 & 0x10)
        state->unkE0 = (collectFlags & ~7u) | 8u;

    if (stats.argument)
        Scaleform_RefCountImpl_Release(stats.argument);
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect

// @f4 0x14209e2f0  Scaleform/gfx/as3/as3_movieroot.cpp:1447
namespace ns_Scaleform_GFx_AS3_MovieRoot_ForceCollect {
namespace Scaleform { class AmpStats;
namespace GFx {
class MovieImpl {
public:
    unsigned GetFlags() const { return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x2f84); }   // Flags at +0x2f84 (layout between omitted)
    bool IsCollectDisabled() const { return ((GetFlags() >> 2) & 1) != 0; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    AmpStats* pAdvanceStats;   // 30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* pRenderContext;      // 88
};
namespace AS3 {
class ASRefCountCollector { public: void ForceCollect(AmpStats* stats, unsigned collectFlags); };
class VM { public: uint64_t unk00, unk08, unk10, unk18; ASRefCountCollector* GC; };
class MovieRoot {
public:
    virtual ~MovieRoot();
    virtual void ForceCollect(unsigned gcFlags);
    uint64_t unk08;
    MovieImpl* pMovieImpl;   // 10
    uint64_t unk18, unk20, unk28, unk30, unk38;
    VM* pAVM;                // 40
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14209e2f0
void AS3::MovieRoot::ForceCollect(unsigned gcFlags) {
    unsigned flags;
    switch (gcFlags) {
    case 0: flags = 8; break;
    case 1: flags = 0x10; break;
    case 2: flags = 0x20; break;
    default: flags = 0; break;
    }
    if (!pMovieImpl->pRenderContext || pMovieImpl->IsCollectDisabled())
        flags |= 1;
    pAVM->GC->ForceCollect(pMovieImpl->pAdvanceStats, flags);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ForceCollect

// @f4 0x14209e350  Scaleform/gfx/GFx_TextField.h:392
namespace ns_Scaleform_GFx_TextField_ForceCompleteReformat {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

struct DocView
{
    uint8_t unknown000[0x14b];
    uint8_t flags14b;
};

}
}

namespace GFx {

struct TextField
{
    uint8_t unknown000[0xe0];
    Scaleform::Render::Text::DocView* pDocument;
};

void Scaleform_GFx_TextField_ForceCompleteReformat(TextField* const object)
{
    object->pDocument->flags14b |= 2;
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_ForceCompleteReformat

// @f4 0x14209e360  Scaleform/gfx/as3/as3_gc.cpp:256
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ForceEmergencyCollect {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class AmpStats;

    namespace GFx
    {
        namespace AS3
        {
            class ASRefCountCollector
            {
            public:
                uint8_t unknown000[0xac];
                uint32_t unknown0ac;
                uint32_t unknown0b0;
                uint8_t unknown0b4[0x14];
                uint32_t unknown0c8;
                uint8_t unknown0cc[0x14];
                uint32_t unknown0e0;
                uint8_t unknown0e4;

                void ForceCollect(AmpStats* stats, unsigned int mode);
            };
        }
    }
}

void Scaleform_GFx_AS3_ASRefCountCollector_ForceEmergencyCollect(Scaleform::GFx::AS3::ASRefCountCollector* object, Scaleform::AmpStats* ampStats)
{
    if (object->unknown0e4 > 0)
    {
        object->unknown0e0 = 0xau;
    }
    else
    {
        object->ForceCollect(ampStats, 2u);
        uint32_t value = object->unknown0c8;
        object->unknown0b0 = 0u;
        object->unknown0ac = value;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ForceEmergencyCollect

// @f4 0x14209e3b0  Scaleform/gfx/as3/as3_movieroot.cpp:1464
namespace ns_Scaleform_GFx_AS3_MovieRoot_ForceEmergencyCollect {
struct ASRefCountCollector {
    uint8_t unk00[0xac];
    uint32_t MaxRootCount;
    uint32_t PeakRootCount;
    uint8_t unkb4[0x14];
    uint32_t PresetMaxRootCount;
    uint8_t unkcc[0x14];
    uint32_t CollectionScheduledFlags;
    uint8_t SuspendCnt;
};

struct MovieImpl {
    uint8_t unk00[0x30];
    void* arg;
};

struct MemoryContextImpl {
    uint8_t unk00[0x20];
    ASRefCountCollector* ASGC;
};

struct MovieRoot {
    uint8_t unk00[0x10];
    MovieImpl* subA;
    uint8_t unk18[0x28];
    MemoryContextImpl* subB;
};

void Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(ASRefCountCollector* target, void* arg, int mode);

void Scaleform_GFx_AS3_MovieRoot_ForceEmergencyCollect(MovieRoot* controller)
{
    void* arg = controller->subA->arg;
    ASRefCountCollector* target = controller->subB->ASGC;

    if (target->SuspendCnt > 0) {
        target->CollectionScheduledFlags = 10;
    } else {
        Scaleform_GFx_AS3_ASRefCountCollector_ForceCollect(target, arg, 2);
        uint32_t saved = target->PresetMaxRootCount;
        target->PeakRootCount = 0;
        target->MaxRootCount = saved;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ForceEmergencyCollect

// @f4 0x14209e410  Scaleform/gfx/as3/as3_avmbitmap.cpp:372
namespace ns_Scaleform_GFx_AS3_AvmBitmap_ForceShutdown {
struct AvmBitmap
{
    uint8_t unk000[0x98];
    uint64_t pAS3CollectiblePtr;
    uint64_t pAS3RawPtr;
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo(uint64_t value, uint32_t flags);

void Scaleform_GFx_AS3_AvmBitmap_ForceShutdown(AvmBitmap* owner)
{
    uint64_t slot = owner->pAS3RawPtr;
    if (slot == 0) {
        if (owner->pAS3CollectiblePtr == slot)
            return;
    }
    uint64_t value = slot;
    if (value == 0)
        value = owner->pAS3CollectiblePtr;
    if ((value & 1) != 0)
        --value;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo(value, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_ForceShutdown

// @f4 0x14209e460  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:59
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ForceShutdown {
struct LocalRefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct AvmDisplayObj
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void Scaleform_GFx_AS3_AvmDisplayObj_ForceShutdown(AvmDisplayObj* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted* object = (RefCounted*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ForceShutdown

// @f4 0x14209e4c0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:78
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ForceShutdown {
struct LocalRefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct AvmDisplayObjContainer
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t pAS3RawPtr;
};

void Scaleform_GFx_AS3_AvmDisplayObjContainer_ForceShutdown(AvmDisplayObjContainer* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted* object = (RefCounted*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->pAS3RawPtr = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ForceShutdown

// @f4 0x14209e520  Scaleform/gfx/as3/as3_avminteractiveobj.h:137
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ForceShutdown {
struct LocalRefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct AvmInteractiveObj
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
};

void Scaleform_GFx_AS3_AvmInteractiveObj_ForceShutdown(AvmInteractiveObj* holder)
{
    uintptr_t value = holder->ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            holder->ptr = value - 1;
        }
        else
        {
            RefCounted* object = (RefCounted*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
            }
        }
        holder->ptr = 0;
    }
    holder->unk10 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ForceShutdown

// @f4 0x14209e580  Scaleform/gfx/as3/as3_avmsprite.cpp:54
namespace ns_Scaleform_GFx_AS3_AvmSprite_ForceShutdown {
struct LoaderInfo;
struct RefCountBaseGC;

struct AvmDisplayObjContainer
{
    LoaderInfo* loaderInfo;
    LoaderInfo* loaderInfo2;
    uint8_t pad10[0x40];
};

struct AvmSpriteBase
{
    uint8_t pad0[0x20];
};

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    virtual void ForceShutdown();
    uint8_t pad50[0x38];
    uint8_t Flags;
    uint8_t pad69[3];
};
}
}
}

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo(LoaderInfo*, int);

// src: PC_PDB_2019 0x14209e580
void Scaleform::GFx::AS3::AvmSprite::ForceShutdown()
{
    LoaderInfo* value = this->loaderInfo;
    if (value != 0)
    {
        if ((((unsigned __int64)value) & 1) != 0)
        {
            this->loaderInfo = (LoaderInfo*)((uint8_t*)value - 1);
        }
        else
        {
            if ((*(int*)((uint8_t*)value + 0x20) & 0x3fffff) != 0)
            {
                void* object = value;
                *(int*)((uint8_t*)value + 0x20) = *(int*)((uint8_t*)value + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
        this->loaderInfo = 0;
    }
    LoaderInfo* loader = this->loaderInfo;
    this->loaderInfo2 = 0;
    if (loader != 0)
    {
        if ((((unsigned __int64)loader) & 1) != 0)
        {
            loader = (LoaderInfo*)((uint8_t*)loader - 1);
        }
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo(loader, 0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ForceShutdown

// @f4 0x14209e600  Scaleform/gfx/GFx_DisplayObject.h:386
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_ForceShutdown() {
}

// @f4 0x14209e610  Scaleform/gfx/as3/as3_avmstage.cpp:59
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_FrameCounter_ForceShutdown() {
}

// @f4 0x14209e620  Scaleform/gfx/as3/as3_avmstage.cpp:172
namespace ns_Scaleform_GFx_AS3_Stage_ForceShutdown {
namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        virtual void Slot00();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual void Slot06();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12();
        virtual void Slot13();
        virtual void Slot14();
        virtual void Slot15();
        virtual void Slot16();
        virtual void Slot17();
        virtual void Slot18();
        virtual void Slot19();
        virtual void Slot20();
        virtual void Slot21();
        virtual void Slot22();
        virtual void Slot23();
        virtual void Slot24();
        virtual void Slot25();
        virtual void Slot26();
        virtual void Slot27();
        virtual void Slot28();
        virtual void Slot29();
        virtual void Slot30();
        virtual void Slot31();
        virtual void Slot32();
        virtual void Slot33();
        virtual void Slot34();
        virtual void Slot35();
        virtual void Slot36();
        virtual void Slot37();
        virtual void Slot38();
        virtual void Slot39();
        virtual void Slot40();
        virtual void Slot41();
        virtual void Slot42();
        virtual void Slot43();
        virtual void Slot44();
        virtual void Slot45();
        virtual void Slot46();
        virtual void Slot47();
        virtual void Slot48();
        virtual void Slot49();
        virtual void Slot50();
        virtual void Slot51();
        virtual void Slot52();
        virtual void Slot53();
        virtual void Slot54();
        virtual void Slot55();
        virtual void Slot56();
        virtual void Slot57();
        virtual void Slot58();
        virtual void Slot59();
        virtual void ForceShutdown();
        void Release() const;
        void AddRef() { ++RefCount; }
        int RefCount;
    };

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
        Ptr& operator=(T* p)
        {
            if (p) p->AddRef();
            if (pObject) pObject->Release();
            pObject = p;
            return *this;
        }
    };

    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:

            void SetDirtyFlag();
        };

        class DisplayList
        {
        public:
            void Clear(DisplayObjectBase* owner);
        };

        class InteractiveObject
        {
        public:
            void RemoveFromPlayList();
        };

        class DisplayObjContainer : public DisplayObjectBase
        {
        public:
            char pad[0xc8];
            DisplayList mDisplayList;
        };
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

void Scaleform_GFx_DisplayObjContainer_ForceShutdown(DisplayObjContainer* self);

class Stage : public DisplayObjContainer
{
public:
    virtual void ForceShutdown();
    char pad2[0x110 - sizeof(DisplayObjContainer)];
    Ptr<DisplayObjContainer> pRoot;
    InteractiveObject* FrameCounterObj;
};

}}}

// src: PC_PDB_2019 0x14209e620
void Scaleform::GFx::AS3::Stage::ForceShutdown()
{
    FrameCounterObj->RemoveFromPlayList();
    mDisplayList.Clear(this);
    SetDirtyFlag();
    if (pRoot.pObject) pRoot.pObject->ForceShutdown();
    pRoot = 0;
    Scaleform_GFx_DisplayObjContainer_ForceShutdown(this);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_ForceShutdown

// @f4 0x14209e8d0  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_GASRefCountBase {
struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Handle
{
    uint64_t value;
    uint64_t unk08;
    uint64_t ptr;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted* object);

void Scaleform_HashsetCachedEntry_Free_GASRefCountBase(Handle* handle)
{
    LocalRefCounted* object = (LocalRefCounted*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_GASRefCountBase

// @f4 0x14209e920  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_Instances {
struct LocalRefCounted;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Handle
{
    uint64_t value;
    uint64_t unk08;
    uint64_t ptr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);

void Scaleform_HashsetCachedEntry_Free_Instances(Handle* handle)
{
    RefCounted* object = (RefCounted*)handle->ptr;

    if (object != 0)
    {
        if (((uintptr_t)object & 1) != 0)
        {
            uint64_t* ptrSlot = &handle->ptr;
            uint64_t* valueSlot = &handle->value;
            *ptrSlot = (uintptr_t)object - 1;
            *valueSlot = 0xfffffffffffffffe;
            return;
        }

        if ((object->flags & 0x3fffff) != 0)
        {
            --object->flags;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
        }
    }

    handle->value = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_Instances

// @f4 0x14209e970  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_ASString {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
};

} // namespace GFx

template<class K> class FixedSizeHash {};

template<class V, class H>
struct HashsetCachedEntry
{
    void* NextInChain;
    unsigned __int64 HashValue;
    V Value;
    void Free();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14209e970
void Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> >::Free()
{
    Scaleform::GFx::ASStringNode* node = Value.pNode;
    if (--node->RefCount == 0)
        node->ReleaseNode();
    NextInChain = (void*)-2;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_ASString

// @f4 0x14209e9a0  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ulong {
namespace Scaleform {

template <class K> class FixedSizeHash {};

namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    char pad00[0x20];
    uint32_t RefCount;      // 0x20
private:
    void ReleaseInternal() const throw();
public:
    void Release() const throw()
    {
        if (RefCount & 0x3fffff)
        {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
};

namespace InstanceTraits {
class Function : public RefCountBaseGC<328>
{
};
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else
                p->Release();
        }
    }
    T* pObject;
};

}
}

template <class C, class HashF>
struct HashNode
{
    struct NodeHashF {};
    C First;
    GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function> Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    void Free() throw();

    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

typedef HashNode<uint32_t, FixedSizeHash<uint32_t> > Node;

// src: PC_PDB_2019 0x14209e9a0
template <class C, class H>
void HashsetCachedNodeEntry<C, H>::Free() throw()
{
    Value.~C();
    NextInChain = -2;
}

template void HashsetCachedNodeEntry<Node, Node::NodeHashF>::Free() throw();

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ulong

// @f4 0x14209ea00  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Object {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_dtor_Object(void*);

void Scaleform_HashsetCachedNodeEntry_Free_Object(Object* apArg1)
{
    Scaleform_HashNode_dtor_Object(&apArg1->m10);
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Object

// @f4 0x14209ea20  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_AbcMultinameHash {
struct Object;
struct Object2;

struct Object
{
    __int64 m0;
    uint8_t pad8[0x18];
    Object2* m20;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_HashsetCachedNodeEntry_Free_AbcMultinameHash(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((((unsigned __int64)apArg1->m20) & 1) != 0)
        {
            apArg1->m20 = (Object2*)((uint8_t*)apArg1->m20 - 1);
            (&apArg1->m0)[0] = -2;
            return;
        }
        if ((apArg1->m20->m20 & 0x3fffff) != 0)
        {
            void* value3 = apArg1->m20;
            apArg1->m20->m20 = apArg1->m20->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
        }
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_AbcMultinameHash

// @f4 0x14209ea70  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ClassTraits {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct TaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Context
{
    int64_t state;
    uint64_t unk08;
    ASStringNode* other;
    uintptr_t taggedPtr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashsetCachedNodeEntry_Free_ClassTraits(Context* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject* object = reinterpret_cast<TaggedObject*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
            }
        }
    }

    ASStringNode* other = self->other;
    if (--other->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(other);

    self->state = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ClassTraits

// @f4 0x14209eac0  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_MultinameHash_2 {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct TaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Context
{
    int64_t state;
    uint64_t unk08;
    ASStringNode* other;
    uintptr_t taggedPtr;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_HashsetCachedNodeEntry_Free_MultinameHash_2(Context* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject* object = reinterpret_cast<TaggedObject*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)object);
            }
        }
    }

    ASStringNode* other = self->other;
    if (--other->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(other);

    self->state = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_MultinameHash_2

// @f4 0x14209eb10  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Abc {
struct Object;
struct Object2;

struct Object
{
    __int64 m0;
    uint8_t pad8[0x10];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_HashsetCachedNodeEntry_Free_Abc(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object2*)((uint8_t*)apArg1->m18 - 1);
            (&apArg1->m0)[0] = -2;
            return;
        }
        if ((apArg1->m18->m20 & 0x3fffff) != 0)
        {
            void* value3 = apArg1->m18;
            apArg1->m18->m20 = apArg1->m18->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
        }
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_Abc

// @f4 0x14209eb60  Scaleform/kernel/sf_hash.h:136
namespace ns_Scaleform_HashsetEntry_Free {
void Scaleform_GFx_ASStringNode_ReleaseNode(void* ptr);

struct Handle
{
    uint64_t unk00;
    struct ASStringNode* block;
};

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void Scaleform_HashsetEntry_Free(Handle* handle)
{
    ASStringNode* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetEntry_Free

// @f4 0x14209ebb0  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_MovieDefImpl {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void Scaleform_GFx_Resource_Release(void*);

void Scaleform_HashsetNodeEntry_Free_MovieDefImpl(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_MovieDefImpl

// @f4 0x14209ebe0  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_ASStringNode {
void Scaleform_GFx_ASStringNode_ReleaseNode(void* ptr);

struct Handle
{
    uint64_t unk00;
    struct ASStringNode* block;
};

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void Scaleform_HashsetNodeEntry_Free_ASStringNode(Handle* handle)
{
    ASStringNode* block = handle->block;
    if (block != 0 && --block->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(block);
    handle->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_ASStringNode

// @f4 0x14209ec10  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_MovieImpl {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void Scaleform_HashsetNodeEntry_Free_MovieImpl(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_MovieImpl

// @f4 0x14209ec40  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_Value {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

void Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(void*);

void Scaleform_HashsetNodeEntry_Free_Value(Object* apArg1)
{
    Scaleform_HashNode_dtor_ASString_ASStringHashFunctor(&apArg1->m8);
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_Value

// @f4 0x14209ecd0  Scaleform/gfx/as3/as3_gc.h:322
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Free_GC {
struct Object;

struct Object
{
    virtual void vf0(void*, void (*)());
    virtual void vf1(int);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall();

void Scaleform_GFx_AS3_RefCountBaseGC_328_Free_GC(Object* apArg1, void* prcc)
{
    apArg1->vf0(prcc, Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall);
    apArg1->vf1(1);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Free_GC

// @f4 0x14209ef80  Scaleform/gfx/gfx_asmovierootbase.h:102
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_GenerateGestureEvents() {
}

// @f4 0x14209fe00  Scaleform/gfx/gfx_asmovierootbase.h:95
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_GenerateTouchEvents() {
}

// @f4 0x14209fe10  Scaleform/gfx/as3/as3_vm.h:311
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Get_Abc {
struct Multiname {
    long Ind;
    long NextIndex;
    long NameIndex;
    unsigned long Kind;
};

struct HashContext;

extern "C" void* Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64(HashContext* self, unsigned long long key, long index);

struct AbcMultinameHash {
    void* Get(const Multiname& mn);
};

// src: PC_PDB_2019 0x14209fe10
void* AbcMultinameHash::Get(const Multiname& mn)
{
    switch (mn.Kind & 3u) {
    case 0:
    case 1:
        return Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64((HashContext*)this, (unsigned long long)(long long)mn.Ind, mn.NextIndex);
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Get_Abc

// @f4 0x14209fe30  Scaleform/gfx/as3/as3_vm.h:307
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64 {
// src: PC_PDB_2019 0x14209fe30

namespace Scaleform {

template <class K>
class FixedSizeHash {
public:
    size_t operator()(const K& data) const {
        size_t i = sizeof(K);
        size_t hash = 0x1505;
        const unsigned char* bytes = (const unsigned char*)&data;
        do {
            --i;
            size_t product = hash * 0x1003f;
            hash = bytes[i] + product;
        } while (i);
        return hash;
    }
};

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;
    template <class K>
    bool operator==(const K& src) const { return First == src; }
    template <class K>
    static size_t CalcHash(const K& data) { return H()(data); }
    size_t GetHash() const { return H()(First); }
    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const { return HashNode::CalcHash(data); }
    };
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    size_t CachedHash;
    C Value;
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    TableType* pTable;
    Entry& E(size_t index) { return *(((Entry*)(pTable + 1)) + index); }
    const Entry& E(size_t index) const { return *(((const Entry*)(pTable + 1)) + index); }

    template <class K>
    __int64 findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty())
            return -1;
        if (e->GetCachedHash(pTable->SizeMask) != (size_t)index)
            return -1;
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == -1)
                break;
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    C* GetAlt(const K& key) {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
    template <class K>
    C* Get(const K& key) { return this->GetAlt(key); }
};

template <class K, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    Container mHash;
    U* Get(const C& key) {
        HashNodeT* p = mHash.Get(key);
        return p ? &p->Second : 0;
    }
};

template <class C, class U, class HashF, int SID, class HashNodeT, class Entry>
class HashLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNodeT, Entry,
    HashSet<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, AllocatorLH<C, SID>, Entry> > {
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}

template <class T>
class SPtr {
public:
    T* pObject;
};

template <class T, int SID>
class AbcMultinameHash {
public:
    struct Key {
        unsigned __int64 Ind;
        __int64 NextInd;
        Key(unsigned __int64 ind, long next_ind) : Ind(ind), NextInd(next_ind) {}
        bool operator==(const Key& other) const {
            return Ind == other.Ind && NextInd == other.NextInd;
        }
    };

    typedef HashNode<Key, T, FixedSizeHash<Key> > Node_t;
    typedef HashsetCachedNodeEntry<Node_t, typename Node_t::NodeHashF> Entry_t;
    HashLH<Key, T, FixedSizeHash<Key>, SID, Node_t, Entry_t> Entries;

    T* Get(unsigned __int64 ind, long next_ind);
};

template <class T, int SID>
T* AbcMultinameHash<T, SID>::Get(unsigned __int64 ind, long next_ind) {
    Key k(ind, next_ind);
    return Entries.Get(k);
}

template SPtr<Instances::fl::Namespace>* AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::Get(unsigned __int64, long);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64

// @f4 0x14209ff00  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_int_AutoPtr_ArrayLH_AS3_All {
// src: PC_PDB_2019 0x14209ff00
// Scaleform Hash<int, AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>::Get: looks the id up (identity hash) and
// returns a pointer to its display-object list, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class DisplayObject;
}

template <class C>
class WeakPtr
{
public:
    void* pProxy;
};

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    bool Owner;
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef int MovieDefKey;
typedef AutoPtr<ArrayLH<WeakPtr<GFx::DisplayObject>, 2, ArrayDefaultPolicy> > LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorLH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_int_AutoPtr_ArrayLH_AS3_All

// @f4 0x14209ff50  Scaleform/kernel/sf_hash.h:1354
namespace ns_Scaleform_Hash_Get_int_AutoPtr_ArrayLH_AS3_All_2 {
// src: PC_PDB_2019 0x14209ff50
// Scaleform Hash<int, AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>::Get (const): looks the id up (identity hash)
// and returns a pointer to its display-object list, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class DisplayObject;
}

template <class C>
class WeakPtr
{
public:
    void* pProxy;
};

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class AutoPtr
{
public:
    C* pObject;
    bool Owner;
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    const U* Get(const C& key) const;

    Container mHash;
};

typedef int MovieDefKey;
typedef AutoPtr<ArrayLH<WeakPtr<GFx::DisplayObject>, 2, ArrayDefaultPolicy> > LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
const LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorLH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key) const
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return &p->Second;
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_int_AutoPtr_ArrayLH_AS3_All_2

// @f4 0x14209ffa0  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_Function {
struct TArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    TArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Function(Container* container);

void* Scaleform_Hash_Get_Function(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Function(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_Function

// @f4 0x14209ffe0  Scaleform/kernel/sf_hash.h:1354
namespace ns_Scaleform_Hash_Get_int64 {
extern "C" __int64 Scaleform_HashSetBase_findIndexCore_int64(void*, void*, unsigned __int64);

struct ASStringNode { char pad[0x1c]; unsigned int hash; };
struct Hash
{
    void* m_table;
    const __int64* Get(ASStringNode* const& key) const;
};

// src: PC_PDB_2019 0x14209ffe0
const __int64* Hash::Get(ASStringNode* const& key) const
{
    void* tbl = m_table;
    if (tbl)
    {
        unsigned int h = (*key).hash;
        unsigned __int64 mask = *(unsigned __int64*)((char*)tbl + 8);
        __int64 idx = Scaleform_HashSetBase_findIndexCore_int64((void*)this, (void*)&key, h & mask);
        if (idx >= 0)
        {
            void* p = (char*)tbl + (idx * 3 + 3) * 8;
            if (p)
                return (const __int64*)((char*)p + 8);
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_int64

// @f4 0x1420a0030  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_GASRefCountBase {
namespace Scaleform {
namespace GFx { namespace AS3 { class GASRefCountBase; class WeakProxy; } }
template <class T> class FixedSizeHash {};
template <class C, int SID> struct AllocatorGH {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* Get(const K& key) const {
        intptr_t index = Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    intptr_t Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(GFx::AS3::GASRefCountBase* const& key) const;   // findIndex (folded)
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    bool Get(const C& key, U* pvalue) const;
    Container mHash;
};
}

using namespace Scaleform;
typedef GFx::AS3::GASRefCountBase* GKey;
typedef GFx::AS3::WeakProxy* GVal;
typedef HashNode<GKey, GVal, FixedSizeHash<GKey> > GNode;
typedef HashsetCachedNodeEntry<GNode, GNode::NodeHashF> GEntry;
typedef HashSet<GNode, GNode::NodeHashF, GNode::NodeAltHashF, AllocatorGH<GKey, 2>, GEntry> GSet;
typedef Hash<GKey, GVal, FixedSizeHash<GKey>, AllocatorGH<GKey, 2>, GNode, GEntry, GSet> GHash;

// src: PC_PDB_2019 0x1420a0030
template <>
bool GHash::Get(const GKey& key, GVal* pvalue) const {
    const GNode* p = mHash.Get(key);
    if (p) {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_GASRefCountBase

// @f4 0x1420a0080  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_MovieDefImpl {
// src: PC_PDB_2019 0x1420a0080
// Scaleform Hash<MovieDefImpl*, MovieRoot::LoadedMovieDefInfo>::Get: looks the movie definition up (identity hash)
// and returns a pointer to its loaded-movie info, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class MovieDefImpl;

namespace AS3
{
class MovieRoot
{
public:
    struct LoadedMovieDefInfo
    {
        int Level;
        void* pMovieDef;
    };
};
}
}

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::MovieDefImpl* MovieDefKey;
typedef GFx::AS3::MovieRoot::LoadedMovieDefInfo LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 2>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorLH<MovieDefKey, 2>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_MovieDefImpl

// @f4 0x1420a00c0  Scaleform/kernel/sf_hash.h:1349
void* Scaleform_HashSetBase_GetAlt_DynAttrsKey(void* first, void* second, void* third, void* fourth);

void* Scaleform_Hash_Get_Object(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt_DynAttrsKey(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}

// @f4 0x1420a00e0  Scaleform/kernel/sf_hash.h:1349
namespace ns_Hash_Get_Key {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class C>
class FixedSizeHash {
};

template <class T, int SID>
struct AllocatorLH {
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    C* GetAlt(const K& key) {
        SPInt index = findIndexAlt(key);
        if (index >= 0) {
            return &E(index).Value;
        }
        return 0;
    }

    TableType* pTable;

private:
    template <class K>
    SPInt findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash {
public:
    template <class K>
    U* Get(const K& key);

    U* Get(const C& key) {
        HashNode* p = mHash.GetAlt(key);
        if (p) {
            return &p->Second;
        }
        return 0;
    }

    Container mHash;
};

namespace GFx {
namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace;
} // namespace fl
} // namespace Instances

template <class T, int SID>
class AbcMultinameHash {
public:
    struct Key {
        const void* pName;
        const void* pNamespace;
    };
};

typedef AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::Key NamespaceKey;
typedef SPtr<Instances::fl::Namespace> NamespacePtr;
typedef HashNode<NamespaceKey, NamespacePtr, FixedSizeHash<NamespaceKey> > NamespaceNode;
typedef HashsetCachedNodeEntry<NamespaceNode, NamespaceNode::NodeHashF> NamespaceEntry;
typedef HashSet<NamespaceNode, NamespaceNode::NodeHashF, NamespaceNode::NodeAltHashF, AllocatorLH<NamespaceKey, 340>,
                NamespaceEntry>
    NamespaceSet;

} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420a00e0
template GFx::AS3::NamespacePtr*
Hash<GFx::AS3::NamespaceKey, GFx::AS3::NamespacePtr, FixedSizeHash<GFx::AS3::NamespaceKey>,
     AllocatorLH<GFx::AS3::NamespaceKey, 340>, GFx::AS3::NamespaceNode, GFx::AS3::NamespaceEntry,
     GFx::AS3::NamespaceSet>::Get(const GFx::AS3::NamespaceKey& key);

} // namespace Scaleform
}   // namespace ns_Hash_Get_Key

// @f4 0x1420a0120  Scaleform/kernel/sf_hash.h:1349
void* Scaleform_HashSetBase_GetAlt_ClassTraits(void* first, void* second, void* third, void* fourth);

void* Scaleform_Hash_Get_ClassTraits(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt_ClassTraits(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}

// @f4 0x1420a0140  Scaleform/kernel/sf_hash.h:1349
void* Scaleform_HashSetBase_GetAlt_bool(void* first, void* second, void* third, void* fourth);

void* Scaleform_Hash_Get_bool(void* first, void* second, void* third, void* fourth)
{
    void* result = Scaleform_HashSetBase_GetAlt_bool(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 0x10;
    return 0;
}

// @f4 0x1420a0160  Scaleform/kernel/sf_hash.h:1354
namespace ns_Scaleform_Hash_Get_ASStringNodePtrHashFunc {
struct ASStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    unsigned long unk18;
    unsigned long m_hash; // hash value of the string
};

struct Ptr {
    ASStringNode* pObject;
};

struct HashHeader {
    void* unk00;
    unsigned long long m_mask;
    void* unk10;
};

struct HashNode {
    void* unk00;
    unsigned long m_value;
    unsigned long unk0c;
    void* unk10;
};

struct HashData {
    HashHeader m_header;
    HashNode m_nodes[1];
};

struct Hash {
    HashData* mHash;
    const unsigned long* Get(const Ptr* key) const;
};

long long Scaleform_HashSetBase_findIndexCore_ulong(Hash* self, const Ptr* key, unsigned long long hashValue);

// src: PC_PDB_2019 0x1420a0160
const unsigned long* Hash::Get(const Ptr* key) const
{
    HashData* hash = mHash;
    if (hash) {
        unsigned long long hashValue = key->pObject->m_hash & hash->m_header.m_mask;
        long long index = Scaleform_HashSetBase_findIndexCore_ulong((Hash*)this, key, hashValue);
        if (index >= 0) {
            HashNode* node = hash->m_nodes + index;
            if (node)
                return &node->m_value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_ASStringNodePtrHashFunc

// @f4 0x1420a01b0  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_MovieImpl {
struct Element
{
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
};

struct Container
{
    Element* elements;
};

struct Key
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

int64_t Scaleform_HashSetBase_findIndexCore_MovieImpl(Container* container, Key** keySource, uint64_t mask);

bool Scaleform_Hash_Get_MovieImpl(Container* container, Key** keySource, uint64_t* pvalue)
{
    Element* elements = container->elements;
    if (elements != 0)
    {
        Key* key = *keySource;
        uint64_t mask = (uint64_t)key->unk1c & elements->value;
        int64_t index = Scaleform_HashSetBase_findIndexCore_MovieImpl(container, keySource, mask);
        if (index >= 0)
        {
            Element* element = &elements[index + 1];
            if (element != 0)
            {
                if (pvalue != 0)
                    *pvalue = element->value;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_MovieImpl

// @f4 0x1420a0220  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_ASString_ASStringHashFunctor {
// src: PC_PDB_2019 0x1420a0220
// Scaleform Hash<ASString, AS3::Value>::Get: looks the string up by its cached hash and returns a pointer to its
// value, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned GetHash() const { return pNode->HashFlags; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        unsigned __int64 hashValue = AltHashF()(key);
        hashValue &= ptable->SizeMask;
        __int64 index = findIndexCore(key, hashValue);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::ASString MovieDefKey;
typedef GFx::AS3::Value LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor, AllocatorLH<MovieDefKey, 324>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace ns_Scaleform_Hash_Get_ASString_ASStringHashFunctor

// @f4 0x1420a0270  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_Abc {
struct BSTArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    BSTArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Abc(Container* container);

void* Scaleform_Hash_Get_Abc(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Abc(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_Abc

// @f4 0x1420a02b0  Scaleform/gfx/as3/as3_vm.h:216
namespace ns_Scaleform_GFx_AS3_MultinameHash_Get_ASString {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    ASStringNode* pLower;
    uint64_t unknown10;
    uint32_t RefCount;
    uint32_t HashFlags;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {
namespace ClassTraits {
class Traits;
}
namespace Instances {
namespace fl {
class Namespace {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint32_t RefCount;
    uint32_t unknown24;
    int64_t Kind : 4;
    uint64_t IsInterface : 1;
    void* VMRef;
    ASString Uri;
};
}
}

template <class T>
struct MultinameEntry {
    ASStringNode* Name;
    Instances::fl::Namespace* Ns;
    T Value;
};

template <class T>
struct MultinameSlot {
    int64_t Next;
    uint64_t Hash;
    MultinameEntry<T> Entry;
};

template <class T>
struct MultinameTable {
    uint64_t EntryCount;
    uint64_t Mask;
    MultinameSlot<T> Slots[1];
};

template <class T, unsigned int Stat>
class MultinameHash {
public:
    MultinameTable<T>* Table;
    T* Get(const ASString& name, const Instances::fl::Namespace& ns);
};
}
}
}

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const Scaleform::GFx::AS3::Instances::fl::Namespace* ns);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420a02b0
template <>
ClassTraits::Traits** MultinameHash<ClassTraits::Traits*, 329>::Get(
    const ASString& name, const Instances::fl::Namespace& ns)
{
    ASStringNode* nameNode = name.pNode;
    ++nameNode->RefCount;

    Instances::fl::Namespace* context = const_cast<Instances::fl::Namespace*>(&ns);
    if (context != 0) {
        uint32_t flags = context->RefCount;
        context->RefCount = (flags + 1) & 0x8fbfffff;
    }

    MultinameTable<ClassTraits::Traits*>* table = Table;
    ClassTraits::Traits** result;
    if (table == 0)
        goto notFound;

    uint32_t nameHash = nameNode->HashFlags;
    ASStringNode* uri = context->Uri.pNode;
    int64_t kind = context->Kind;
    uint32_t uriHash = uri->HashFlags;
    uint32_t nameBits = nameHash & 0xffffff;
    uint32_t uriBits = (uriHash & 0xffffff) << 2;
    uint32_t kindBits = static_cast<uint32_t>(kind);
    uint64_t hash = (static_cast<uint64_t>(uriBits) ^ nameBits ^ kindBits) & table->Mask;

    int64_t index = static_cast<int64_t>(hash);
    MultinameSlot<ClassTraits::Traits*>* slot = &table->Slots[hash];
    if (slot->Next == -2 || slot->Hash != hash)
        goto notFound;

    for (;;) {
        if (slot->Hash == hash && slot->Entry.Name == nameNode
            && slot->Entry.Ns->Uri.pNode == uri && slot->Entry.Ns->Kind == kind) {
            if (index < 0)
                goto notFound;

            MultinameEntry<ClassTraits::Traits*>* found = &table->Slots[index].Entry;
            if (found == 0)
                goto notFound;

            result = &found->Value;
            goto release;
        }

        index = slot->Next;
        if (index == -1)
            goto notFound;
        slot = &table->Slots[index];
    }

notFound:
    result = 0;
release:
    if (context != 0 && (reinterpret_cast<uintptr_t>(context) & 1) == 0) {
        uint32_t flags = context->RefCount;
        if ((flags & 0x3fffff) != 0) {
            context->RefCount = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(context);
        }
    }

    if (--nameNode->RefCount == 0)
        nameNode->ReleaseNode();

    return result;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Get_ASString

// @f4 0x1420a04b0  Scaleform/gfx/as3/as3_vm.h:216
namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_Get {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint32_t unk1c;
};

struct Sibling {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Namespace {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
    int64_t tag;
    uint64_t unk30;
    Sibling* sibling;
};

struct ValueNode {
    Object* name;
    Namespace* ns;
    uint8_t value;
};

struct Node {
    int64_t parent;
    uint64_t key;
    ValueNode val;
};

struct Table {
    uint64_t unk00;
    uint64_t mask;
    Node nodes[1];
};

struct Registry {
    Table* table;
};

extern "C" { void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace* context); void Scaleform_GFx_ASStringNode_ReleaseNode(Object* object); }

static inline int64_t lowNibble(int64_t value)
{
    return (int64_t)((uint64_t)value << 60) >> 60;
}

uint8_t* Scaleform_GFx_AS3_MultinameHash_bool_2_Get(Registry* registry, Object** objectHandle, Namespace* context)
{
    Object* object = *objectHandle;
    ++object->refCount;

    if (context != 0) {
        uint32_t flags = context->refCount;
        context->refCount = (flags + 1) & 0x8fbfffff;
    }

    Table* table = registry->table;
    uint8_t* result;

    if (table == 0)
        goto setResultNull;

    uint32_t objectKey = object->unk1c;
    Sibling* sibling = context->sibling;
    int64_t tag = lowNibble(context->tag);
    uint32_t siblingKey = sibling->unk1c;
    uint32_t objectBits = objectKey & 0xffffff;
    uint32_t siblingBits = (siblingKey & 0xffffff) << 2;
    uint32_t tagBits = (uint32_t)tag;
    uint64_t key = ((uint64_t)siblingBits ^ objectBits ^ tagBits) & table->mask;

    int64_t index = (int64_t)key;
    Node* node = &table->nodes[key];

    if (node->parent == -2 || node->key != key)
        goto setResultNull;

    for (;;) {
        if (node->key == key
            && node->val.name == object
            && node->val.ns->sibling == sibling
            && lowNibble(node->val.ns->tag) == tag) {
            if (index < 0)
                goto setResultNull;

            ValueNode* found = &table->nodes[index].val;
            if (found == 0)
                goto setResultNull;

            result = &found->value;
            goto tail;
        }

        index = node->parent;
        if (index == -1)
            goto setResultNull;
        node = &table->nodes[index];
    }

setResultNull:
    result = 0;

tail:
    if (context != 0 && ((uintptr_t)context & 1) == 0) {
        uint32_t flags = context->refCount;
        if ((flags & 0x3fffff) != 0) {
            context->refCount = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(context);
        }
    }

    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_bool_2_Get

// @f4 0x1420a06d0  Scaleform/gfx/as3/as3_aotc2execute.cpp:25
namespace ns_Scaleform_GFx_AS3_AOT_GetAOReg {
namespace Scaleform { namespace GFx { namespace AS3 {
struct MemberInfo;
namespace AOT {
struct AOReg
{
    unsigned long MBInd;
    const MemberInfo* MI;
    unsigned long MINum;
};

// src: PC_PDB_2019 0x1420a06d0
const AOReg* GetAOReg(unsigned long ind, const AOReg* t, unsigned long size)
{
    unsigned long lo = 0;
    unsigned long hi = size - 1;
    while (lo <= hi)
    {
        unsigned long mid = (lo + hi) >> 1;
        const AOReg* e = &t[mid];
        if (e->MBInd == ind)
        {
            lo = mid;
            break;
        }
        if (ind < e->MBInd)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return t[lo].MBInd == ind ? &t[lo] : 0;
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_AOT_GetAOReg

// @f4 0x1420a0760  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:313
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt {
namespace Scaleform {
namespace GFx {

class DisplayObjectBase {
public:
    uint32_t slots[0x1b];
    unsigned char reserved;
    unsigned char kind;  // +0x6d
};

class DisplayObjContainer {
public:
    DisplayObjectBase* GetChildAt(unsigned int index) const;
};

class ChildObject {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void Choose(bool flag) = 0;

    void* first;
    void* second;
};

class DisplayObject {
public:
    unsigned char reserved[0x20];
    uint32_t refCount;  // +0x20
};

}  // namespace GFx
}  // namespace Scaleform

struct PtrBox {
    Scaleform::GFx::DisplayObject* p;
};

inline uint32_t scale4(uint32_t value) { return value * 4; }

struct SPtrResult {
    Scaleform::GFx::DisplayObject* pObject;

    SPtrResult() : pObject(0) {}
    SPtrResult(Scaleform::GFx::DisplayObject* p) : pObject(p) {
        if (p) {
            uint32_t count = p->refCount + 1;
            p->refCount = count & 0x8fbfffffu;
        }
    }
};

struct AvmDisplayObjContainer {
    unsigned char reserved[0x18];
    Scaleform::GFx::DisplayObjContainer* pContainer;  // +0x18

    SPtrResult Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt(unsigned int index);
};

SPtrResult AvmDisplayObjContainer::Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt(unsigned int index)
{
    Scaleform::GFx::DisplayObjectBase* child = pContainer->GetChildAt(index);
    if (child) {
        unsigned int slot = child->kind;
        Scaleform::GFx::ChildObject* obj =
            reinterpret_cast<Scaleform::GFx::ChildObject*>(&child->slots[slot]);
        obj->Choose(true);
        PtrBox box;
        box.p = obj->second
            ? reinterpret_cast<Scaleform::GFx::DisplayObject*>(obj->second)
            : reinterpret_cast<Scaleform::GFx::DisplayObject*>(obj->first);
        if (reinterpret_cast<uintptr_t>(box.p) & 1)
            box.p = reinterpret_cast<Scaleform::GFx::DisplayObject*>(reinterpret_cast<uintptr_t>(box.p) - 1);
        Scaleform::GFx::DisplayObject* selected = box.p;
        return SPtrResult(selected);
    }
    return SPtrResult();
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt

// @f4 0x1420a07e0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:325
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildByName {
namespace Scaleform {
namespace GFx {
class ASString;
class DisplayList;
class DisplayObject;
}
}
uint8_t * Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildByName(uint8_t *self, uint8_t *a1, uint8_t *a2);
namespace Scaleform {
namespace GFx {
class DisplayList {
public:
    Scaleform::GFx::DisplayObject * GetDisplayObjectByName(Scaleform::GFx::ASString const &, bool) const;
};
}
}

uint8_t * Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildByName(uint8_t *self, uint8_t *a1, uint8_t *name)
{
    uint8_t *v1;
    struct { uint64_t v; } w_v2;

    v1 = ((uint8_t *)(((Scaleform::GFx::DisplayList *)((uint8_t *)(*(int64_t *)(self + 0x18) + 0xd8)))->GetDisplayObjectByName(*(Scaleform::GFx::ASString const *)(name), true)));
    if (v1 != (uint8_t *)0x0) {
        v1 = v1 + (uint64_t)(uint8_t)v1[0x6d] * 4;
        (*(void (**)(uint8_t *, bool))(*(int64_t *)v1 + 0x70))(v1,true);
        w_v2.v = *(uint64_t *)(v1 + 0x10);
        if (w_v2.v == 0) {
            w_v2.v = *(uint64_t *)(v1 + 8);
        }
        if ((w_v2.v & 1) != 0) {
            w_v2.v = w_v2.v - 1;
        }
        *(uint64_t *)a1 = w_v2.v;
        if (w_v2.v != 0) {
            *(uint32_t *)(w_v2.v + 0x20) = *(int *)(w_v2.v + 0x20) + 1U & 0x8fbfffff;
            return a1;
        }
    }
    else {
        *(uint64_t *)a1 = 0;
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildByName

// @f4 0x1420a08c0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:723
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Parent {
struct AvmDisplayObjBase {
    virtual void Unk_00();
    virtual __int64 ToAvmInteractiveObjBase();
};
typedef __int64 (*Callback)(__int64, __int64);

__int64 Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Parent(__int64 obj)
{
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 ptr2;
    __int64 value3;
    __int64 ptr3;
    __int64 result;
    ptr = *(__int64*)((char*)*(__int64*)(obj + 0x18) + 0x38);
    if (ptr != 0) {
        value = (unsigned int)*(unsigned char*)(ptr + 0x6d);
        value2 = ((Callback)*(__int64*)((char*)*(__int64*)(ptr + value * 4) + 8))(ptr + (value << 2), ptr);
        if (value2 != 0) {
            if (value2 + -56 != 0) {
                ptr2 = *(__int64*)((char*)*(__int64*)(obj + 0x18) + 0x38);
                if (ptr2 != 0) {
                    value3 = ((AvmDisplayObjBase*)(ptr2 + ((__int64)(unsigned int)*(unsigned char*)(ptr2 + 0x6d) << 2)))->ToAvmInteractiveObjBase();
                    if (value3 != 0) {
                        ptr3 = value3 + -56;
                        goto done;
                    }
                }
                ptr3 = 0;
                done:
                result = *(__int64*)(ptr3 + 0x10);
                if (result == 0) {
                    result = *(__int64*)(ptr3 + 8);
                }
                if (((unsigned char)result & 1) == 0) goto done2;
                return result - 1;
            }
        }
    }
    result = 0;
    done2:
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Parent

// @f4 0x1420a0940  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:528
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Root {
struct AvmDisplayObj;
struct Object2;

struct AvmDisplayObj
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    void* GetAS3Root();
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* AvmDisplayObj::GetAS3Root()
{
    return m18->m20;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Root

// @f4 0x1420a0950  Scaleform/gfx/as3/as3_avmbitmap.h:58
void Scaleform_String_operator_assign_char(void*, const char*);

void* Scaleform_GFx_AS3_AvmBitmap_GetASClassName(void* apArg1, void* apArg2)
{
    Scaleform_String_operator_assign_char(apArg2, "flash.display.Bitmap");
    return apArg2;
}

// @f4 0x1420a0980  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:533
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetASClassName {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void* unk78();

    uint8_t field08[0x10];
    void* owner;
    void* cached;
};

class DisplayObjectBase {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void* unk210();

    uint8_t field08[0x20];
    uint32_t id;
};

void* Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource(void* manager, uint32_t* id);
void Scaleform_String_operator_assign_char(void* destination, void* source);
void Scaleform_String_operator_assign_SF_String(void* destination, void* source);

void* Scaleform_GFx_AS3_AvmDisplayObj_GetASClassName(Object* object, void* className)
{
    void* source = object->cached;

    if (source != 0)
    {
        Scaleform_String_operator_assign_char(className, source);
        return className;
    }

    DisplayObjectBase* owner = (DisplayObjectBase*)object->owner;
    uint32_t id = owner->id;
    void* manager = owner->unk210();
    void* found = Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource(manager, &id);

    if (found == 0)
    {
        found = object->unk78();
        Scaleform_String_operator_assign_char(className, found);
    }
    else
    {
        Scaleform_String_operator_assign_SF_String(className, found);
    }

    return className;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetASClassName

// @f4 0x1420a0a00  Scaleform/gfx/as3/as3_avmloader.h:54
void Scaleform_String_operator_assign_char(void*, const char*);

void* Scaleform_GFx_AS3_AvmLoader_GetASClassName(void* apArg1, void* apArg2)
{
    Scaleform_String_operator_assign_char(apArg2, "flash.display.Loader");
    return apArg2;
}

// @f4 0x1420a0a30  Scaleform/gfx/as3/as3_avmstatictext.h:42
void Scaleform_String_operator_assign_char(void*, const char*);

void* Scaleform_GFx_AS3_AvmStaticText_GetASClassName(void* apArg1, void* apArg2)
{
    Scaleform_String_operator_assign_char(apArg2, "flash.text.StaticText");
    return apArg2;
}

// @f4 0x1420a0a70  Scaleform/gfx/as3/as3_vm.h:2810
namespace ns_Scaleform_GFx_AS3_Object_GetASString {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile int RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            uint64_t HeapTypeBits;
        };
    };

    namespace GFx
    {
        struct ASStringNode
        {
            uint8_t m_pad[0x18];
            volatile int RefCount;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str, size_t len);
        };

        class ASConstString
        {
        public:
            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                uint8_t m_pad[0x208];
                ASStringManager* pStringMgr;
            };

            class VM
            {
            public:
                uint8_t m_pad[0x10];
                MovieRoot* pMovieRoot;
            };

            class Traits
            {
            public:
                uint8_t m_pad[0x80];
                VM* pVM;
            };

            class Object
            {
            public:
                ASString GetASString(const String& str) const;

                uint8_t m_pad[0x28];
                Traits* pTraits;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420a0a70
Scaleform::GFx::ASString Scaleform::GFx::AS3::Object::GetASString(Scaleform::String const& str) const
{
    ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
    String::DataDesc* desc = reinterpret_cast<String::DataDesc*>(str.HeapTypeBits & ~static_cast<uint64_t>(3));
    ASStringNode* node = mgr->CreateStringNode(desc->Data, desc->Size & static_cast<size_t>(0x7fffffffffffffffULL));
    ASString result;
    result.pNode = node;
    ++node->RefCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetASString

// @f4 0x1420a1790  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:193
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAVM {
struct Object;
struct Object2;
struct MovieRoot;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    MovieRoot* m20; // +0x20
};

struct MovieRoot
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    uint8_t pad8[0x40];
    void* m48; // +0x48
};


void* Scaleform_GFx_AS3_AvmDisplayObj_GetAVM(Object* apArg1)
{
    apArg1->m18->m20->vf4();
    return apArg1->m18->m20->m48;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAVM

// @f4 0x1420a1820  Scaleform/gfx/as3/as3_value.cpp:1894
namespace ns_Scaleform_GFx_AS3_GetAbsObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }

class Object {
public:
    void* vtable;
    void* pRCCollector;
    void* pPrev;
    void* pNext;
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};
class Class : public Object {};
struct ValueUnion {
    Object* VObj;
    void* V2;
    ValueUnion() {}
    ValueUnion(Object* apObject) : VObj(apObject) {}
};
class Value {
public:
    enum KindType { kUndefined = 0, kObject = 12, kClass = 13 };
    struct Extra {
        void* pWeakProxy;
        Extra() : pWeakProxy(0) {}
    };
    unsigned long Flags;
    Extra Bonus;
    ValueUnion value;
    Value() : Flags(0) {}
    void SetKind(KindType aKind) { Flags = (Flags & ~0x1fu) | aKind; }
    void AssignUnsafe(Object* apObject) {
        SetKind(kObject);
        value = ValueUnion(apObject);
        if (apObject) apObject->AddRef();
    }
    void AssignUnsafe(Class* apClass) {
        SetKind(kClass);
        value = ValueUnion(apClass);
        if (apClass) apClass->AddRef();
    }
    void AssignUnsafe(Instances::fl::Namespace* apNamespace);
};
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Namespace(Value* apValue, void* apObj);
// src: PC_PDB_2019 0x1420a1820
Value GetAbsObject(unsigned __int64 addr) {
    Value result;
    int type = static_cast<int>(addr & 6);
    addr -= type;
    switch (type) {
    case 0: result.AssignUnsafe(reinterpret_cast<Object*>(addr)); break;
    case 2: result.AssignUnsafe(reinterpret_cast<Class*>(addr)); break;
    case 4: result.AssignUnsafe(reinterpret_cast<Instances::fl::Namespace*>(addr)); break;
    case 6: Scaleform_GFx_AS3_Value_AssignUnsafe_Namespace(&result, reinterpret_cast<void*>(addr)); break;
    }
    return result;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_GetAbsObject

// @f4 0x1420a18b0  Scaleform/gfx/as3/as3_avmbutton.h:81
void Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();

void Scaleform_GFx_AS3_AvmButton_GetAbsolutePath(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();
    return;
}

// @f4 0x1420a18b8
namespace ns_Scaleform_GFx_AS3_AvmButton_GetAbsolutePath_AS3_All_2 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x30];
};

struct AvmButtonSecondaryBase {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420a18b8
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_GetAbsolutePath_AS3_All_2

// @f4 0x1420a18c4
namespace ns_Scaleform_GFx_AS3_AvmButton_GetAbsolutePath_AS3_All_3 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x40];
};

struct AvmButtonSecondaryBase {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420a18c4
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_GetAbsolutePath_AS3_All_3

// @f4 0x1420a1950  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:110
void Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();

void Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAbsolutePath(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();
    return;
}

// @f4 0x1420a1958
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAbsolutePath_AS3_All_2 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase {
    virtual ~AvmInteractiveObjPrimaryBase();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x30];
};

struct AvmInteractiveObjSecondaryBase {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase, public AvmInteractiveObjSecondaryBase {
public:
    // src: RTTI 0x1420a1958
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateAvmInteractiveObjVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateAvmInteractiveObjVtable<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAbsolutePath_AS3_All_2

// @f4 0x1420a1964
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAbsolutePath_AS3_All_3 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase {
    virtual ~AvmInteractiveObjPrimaryBase();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x40];
};

struct AvmInteractiveObjSecondaryBase {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase, public AvmInteractiveObjSecondaryBase {
public:
    // src: RTTI 0x1420a1964
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAbsolutePath_AS3_All_3

// @f4 0x1420a1970  Scaleform/gfx/as3/as3_avminteractiveobj.h:86
void Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();

void Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();
    return;
}

// @f4 0x1420a1978
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420a1978
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetAbsolutePath_AS3_All_2

// @f4 0x1420a1990  Scaleform/gfx/as3/as3_avmsprite.h:122
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All {
namespace Scaleform
{
class String;

namespace GFx
{
namespace AS3
{
// src: PC_PDB_2019 0x1420a1990
class AvmDisplayObj
{
public:
    virtual const char* GetAbsolutePath(String* ppath) const;
};

class AvmInteractiveObj : public AvmDisplayObj
{};

class AvmTextField : public AvmInteractiveObj
{
public:
    virtual const char* GetAbsolutePath(String* ppath) const;
};

// src: PC_PDB_2019 0x1420a1990
const char* AvmTextField::GetAbsolutePath(String* ppath) const
{
    return AvmDisplayObj::GetAbsolutePath(ppath);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All

// @f4 0x1420a1998
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420a1998
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_2

// @f4 0x1420a19a4
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420a19a4
    virtual void Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_3

// @f4 0x1420a19b0
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_4 {
namespace Scaleform
{
    class String;

    namespace GFx
    {
        class DisplayObject;

        namespace AS3
        {
            // src: reasoned from the neighbouring GetAbsolutePath overrides and base adjustment.
            // Only the extent of the primary base is known. Its members are inferred.
            class DisplayObjectAdapter
            {
            public:
                virtual const char* Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath(String*) const = 0;

                DisplayObject* displayObject;
                void* scriptObject;
                void* appDomain;
                void* className;
                void* eventHandlers;
                void* parent;
                void* root;
                void* displayList;
                void* timeline;
            };

            class SpriteInterface
            {
            public:
                virtual const char* Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath(String*) const = 0;
            };

            // src: reasoned secondary interface thunk for the path override
            template <class Interface>
            class SpriteAdapter : public DisplayObjectAdapter, public Interface
            {
            public:
                SpriteAdapter() {}
                virtual const char* Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath(String*) const;
            };

            template SpriteAdapter<SpriteInterface>::SpriteAdapter();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetAbsolutePath_AS3_All_4

// @f4 0x1420a19c0  Scaleform/gfx/as3/as3_avmtextfield.h:119
void Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();

void Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_GetAbsolutePath();
    return;
}

// @f4 0x1420a19c8
namespace ns_Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420a19c8
    virtual void Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_GetAbsolutePath_AS3_All_2

// @f4 0x1420a19e0  Scaleform/gfx/GFx_DisplayObject.h:923
namespace ns_Scaleform_GFx_DisplayObject_GetAcceptAnimMoves {
struct DisplayObject
{
    uint8_t unk00[0x88];
    uint16_t flags;
};

uint32_t Scaleform_GFx_DisplayObject_GetAcceptAnimMoves(const DisplayObject* self)
{
    return (self->flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetAcceptAnimMoves

// @f4 0x1420a19f0  Scaleform/gfx/GFx_Loader.h:1308
namespace ns_Scaleform_GFx_StateBag_GetActionControl {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetActionControl(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(3);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetActionControl

// @f4 0x1420a1a20  Scaleform/gfx/as3/as3_vm.cpp:528
namespace ns_Scaleform_GFx_AS3_VMFile_GetActivationInstanceTraits {
namespace Scaleform {

template<class T>
class FixedSizeHash;

template<class T, int SID>
struct AllocatorLH;

template<class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };
    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template<class C, class HashF>
class HashsetCachedNodeEntry;

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    char* pTable;

private:
    template<class K>
    __int64 findIndexAlt(const K& key) const;

    template<class K>
    void add(void* pmemAddr, const K& key, unsigned __int64 hashValue) throw();

public:
    template<class K>
    const C* GetAlt(const K& key) const {
        __int64 idx = findIndexAlt(key);
        if (idx >= 0) {
            return reinterpret_cast<const C*>(pTable + ((idx + 1) << 5));
        }
        return 0;
    }

    template<class K>
    void Add(void* pmemAddr, const K& key, unsigned __int64 hashValue) {
        add(pmemAddr, key, hashValue);
    }
};

template<class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {}
};

namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount; // +0x20

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<class T>
class SPtr {
public:
    T* pObject;

    SPtr(T* p) : pObject(p) {}
    ~SPtr() {
        T* p = pObject;
        if (p && ((reinterpret_cast<unsigned __int64>(p) & 1) == 0)) {
            p->Release();
        }
    }
};

namespace Abc {
class MbiInd {
public:
    int Ind;
};
}

namespace InstanceTraits {
class Traits : public RefCountBaseGC<328> {};
}

typedef HashNode<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>> Node;
typedef HashSetBase<
    Node,
    Node::NodeHashF,
    Node::NodeAltHashF,
    AllocatorLH<Abc::MbiInd, 340>,
    HashsetCachedNodeEntry<Node, Node::NodeHashF>
> Map;

class VMAbcFile {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual Pickable<InstanceTraits::Traits> MakeFunctionTraits(Abc::MbiInd ind);

    char pad08[0x68];
    Map FunctionTraits; // +0x70

    InstanceTraits::Traits* GetFunctionTraits(Abc::MbiInd mbi_ind);
};

InstanceTraits::Traits* VMAbcFile::GetFunctionTraits(Abc::MbiInd mbi_ind) {
    Abc::MbiInd ind = mbi_ind;
    const Node* node = FunctionTraits.GetAlt(mbi_ind);
    if (node) {
        const SPtr<InstanceTraits::Traits>* sp = &node->Second;
        if (sp) {
            return sp->pObject;
        }
    }
    Pickable<InstanceTraits::Traits> t = MakeFunctionTraits(ind);
    {
        SPtr<InstanceTraits::Traits> tmp(t.pV);
        Node::NodeRef ref;
        ref.pFirst = &mbi_ind;
        ref.pSecond = &tmp;
        unsigned __int64 hash = 5381;
        unsigned __int64 size = sizeof(Abc::MbiInd);
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&mbi_ind);
        while (size) {
            hash = hash * 65599 + bytes[--size];
        }
        FunctionTraits.Add(&FunctionTraits, ref, hash);
    }
    return t.pV;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_GetActivationInstanceTraits

// @f4 0x1420a1cf0  Scaleform/gfx/as3/as3_traits.cpp:1235
namespace ns_Scaleform_GFx_AS3_Traits_GetAppDomain {
struct Traits;
struct Object2;
struct Object3;

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual Object2* vf7();
    uint8_t pad8[0x78];
    Object3* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
};


void* Scaleform_GFx_AS3_Traits_GetAppDomain(Traits* apArg1)
{
    Object2* result = apArg1->vf7();
    if (result != 0)
    {
        return result->m30;
    }
    return apArg1->m80->m198;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetAppDomain

// @f4 0x1420a1d40  Scaleform/gfx/as3/as3_vm.cpp:1256
__int64 Scaleform_GFx_AS3_Value_Convert2UInt32(__int64, __int64);
__int64 Scaleform_GFx_AS3_GetArrayInd_ASStringNode(__int64, __int64);

__int64 Scaleform_GFx_AS3_GetArrayInd_Multiname(__int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 value4;
    unsigned int aSStringNode;
    __int64 result2;
    unsigned int convert2UInt;
    __int64 result3;
    unsigned int value = *(int*)(obj2 + 0x10);
    __int64 result = obj;
    __int64 ptr = obj2 + 16;
    unsigned int value2 = value & 31;
    if (value2 == 10) {
        value3 = *(__int64*)(ptr + 0x10);
        aSStringNode = *(unsigned char*)Scaleform_GFx_AS3_GetArrayInd_ASStringNode((__int64)&value4, value3);
        result2 = result;
        *(unsigned char*)result = (unsigned char)aSStringNode;
        return result2;
    }
    if (value2 + -2 <= 2) {
        convert2UInt = *(unsigned char*)Scaleform_GFx_AS3_Value_Convert2UInt32(ptr, (__int64)&value4);
        result3 = result;
        *(unsigned char*)result = (unsigned char)convert2UInt;
        return result3;
    }
    *(unsigned char*)result = 0;
    return result;
}

// @f4 0x1420a1da0  Scaleform/gfx/as3/as3_vm.cpp:1218
namespace ns_Scaleform_GFx_AS3_GetArrayInd_ASStringNode {
#pragma warning(suppress: 4273)
extern "C" double __cdecl strtod(const char* str, char** endptr);
extern const double real_41efffffffe00000; // 4294967295.0

// src: PC_PDB_2019 0x1420a1da0
namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;            // +0x00
    ASStringManager* pManager;    // +0x08
    ASStringNode* pLower;         // +0x10
    unsigned long RefCount;       // +0x18
    unsigned long HashFlags;      // +0x1c
    unsigned int Size;            // +0x20
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

CheckResult GetArrayInd(ASStringNode* sn, unsigned long& ind)
{
    unsigned int len = sn->Size;
    if (len != 0)
    {
        const char* str = sn->pData;
        if (str[0] == '0')
        {
            ind = 0;
            return len == 1;
        }
        if (str[0] >= '0' && str[0] <= '9')
        {
            for (unsigned int i = 1; i < len; ++i)
            {
                if (str[i] < '0' || str[i] > '9')
                    return false;
            }
            char* end;
            double d = strtod(str, &end);
            if (d <= real_41efffffffe00000)
            {
                ind = (unsigned long)d;
                return true;
            }
        }
    }
    return false;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_GetArrayInd_ASStringNode

// @f4 0x1420a1e60  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:779
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetArraySize {
// src: PC_PDB_2019 0x1420a1e60
namespace Scaleform {
namespace GFx {
namespace Value {
class ObjectInterface {
public:
    unsigned int GetArraySize(void *) const;
};
}
}
}

unsigned int Scaleform::GFx::Value::ObjectInterface::GetArraySize(void * pdata) const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pdata) + 0x40);
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetArraySize

// @f4 0x1420a1e70  Scaleform/gfx/as3/as3_tracer.h:1636
namespace ns_Scaleform_GFx_AS3_TR_State_GetArrayType {
struct State;
struct Tracer;
struct CallFrame;
struct VMAbcFile;
struct VM;
struct Array;

struct State
{
    Tracer* m0; // +0x0
    void* GetArrayType();
};

struct Tracer
{
    uint8_t pad0[0x20];
    CallFrame* m20; // +0x20
};

struct CallFrame
{
    uint8_t pad0[0x28];
    VMAbcFile* m28; // +0x28
};

struct VMAbcFile
{
    uint8_t pad0[0x28];
    VM* m28; // +0x28
};

struct VM
{
    uint8_t pad0[0x218];
    Array* m218; // +0x218
};

struct Array
{
    uint8_t pad0[0xc8];
    void* ITraits; // +0xc8
};


void* State::GetArrayType()
{
    return m0->m20->m28->m28->m218->ITraits;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetArrayType

// @f4 0x1420a1e90  Scaleform/gfx/as3/as3_tracer.h:1277
namespace ns_Scaleform_GFx_AS3_Tracer_GetArrayType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    void* GetArrayType();
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x218];
    Object5* m218; // +0x218
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Tracer::GetArrayType()
{
    return m20->m28->m28->m218->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetArrayType

// @f4 0x1420a1eb0  Scaleform/render/Render_Image.h:1514
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t Scaleform_Render_ImageDelegate_GetAsImage(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x1420a1ec0  Scaleform/render/Render_Image.h:1455
namespace ns_Scaleform_Render_Image_GetAsMemoryImage {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_Image_GetAsMemoryImage();
};

int BGSActionData::Scaleform_Render_Image_GetAsMemoryImage() {
    return 0;
}
}   // namespace ns_Scaleform_Render_Image_GetAsMemoryImage

// @f4 0x1420a1ed0  Scaleform/render/Render_Image.h:1515
namespace ns_Scaleform_Render_ImageDelegate_GetAsMemoryImage {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
    virtual void GetAsImage();
    virtual void IsDelegate();
    virtual void CreateSubImage();
    virtual void GetUse();
    virtual void SetMatrix();
    virtual void GetMatrix();
    virtual void SetMatrixInverse();
    virtual void GetMatrixInverse();
    virtual void Map();
    virtual void Unmap();
    virtual void vf19();
    virtual void vf20();
    virtual void GetTexture();
    virtual void GetUVGenMatrix();
    virtual void GetUVNormMatrix();
    virtual void TextureLost();
    virtual void GetAsMemoryImage();
};


void Scaleform_Render_ImageDelegate_GetAsMemoryImage(ImageDelegate* apArg1)
{
    apArg1->pImage->GetAsMemoryImage();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetAsMemoryImage

// @f4 0x1420a1ee0  Scaleform/gfx/as3/as3_object.h:370
// Returns the tagged word stored at the pointer with flag bit 1 (mask ~2) cleared.
unsigned __int64 Scaleform_GFx_AS3_PropRef_GetAsObject(const unsigned __int64* word)
{
    return *word & ~static_cast<unsigned __int64>(2);
}

// @f4 0x1420a1ef0  Scaleform/gfx/as3/as3_object.h:360
namespace ns_Scaleform_GFx_AS3_PropRef_GetAsSlotInfo {
struct PropRef
{
    void* pSI;
    void* Scaleform_GFx_AS3_PropRef_GetAsSlotInfo();
};

void* PropRef::Scaleform_GFx_AS3_PropRef_GetAsSlotInfo()
{
    return pSI;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_GetAsSlotInfo

// @f4 0x1420a1f00  Scaleform/gfx/as3/as3_object.h:365
// Returns the tagged word stored at the pointer with flag bit 0 (mask ~1) cleared.
unsigned __int64 Scaleform_GFx_AS3_PropRef_GetAsValue(const unsigned __int64* word)
{
    return *word & ~static_cast<unsigned __int64>(1);
}

// @f4 0x1420a1f10  Scaleform/render/Render_TreeNode.h:548
namespace ns_Scaleform_Render_TreeContainer_GetAt {
struct LookupTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* entries[1];
};

struct HeapRegion;

struct HeapRegion {
    uint8_t unk00[0x20];
    LookupTable* lookup;
};

void* Scaleform_Render_TreeContainer_GetAt(void* block, uint64_t index)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t slotIndex = offset / 56;
    uintptr_t entry = (uintptr_t)region->lookup->entries[(uint32_t)slotIndex];
    uint8_t flags = *(uint8_t*)(entry + 0x90);
    if ((flags & 1) != 0) {
        uintptr_t base = *(uintptr_t*)(entry + 0x90) & 0xfffffffffffffffeULL;
        return *(void**)(base + index * 8 + 0x10);
    }
    return *(void**)(entry + index * 8 + 0x90);
}
}   // namespace ns_Scaleform_Render_TreeContainer_GetAt

// @f4 0x1420a1f70  Scaleform/render/Render_TreeNode.h:462
namespace ns_Scaleform_Render_TreeNodeArray_GetAt {
namespace Scaleform
{
namespace Render
{

class TreeNode;

class TreeNodeArray
{
public:
    TreeNode* GetAt(unsigned __int64 index) const;

private:
    // The first word holds the inline node pointers, or a heap pointer whose
    // low bit marks the indirect form.
    union
    {
        unsigned __int64 Tagged;
        struct
        {
            unsigned char Tag;
            unsigned char Tail[7];
        } Bytes;
    };
};

// src: PC_PDB_2019 0x1420a1f70
TreeNode* TreeNodeArray::GetAt(unsigned __int64 index) const
{
    if (Bytes.Tag & 1)
        return reinterpret_cast<TreeNode* const*>(Tagged & ~static_cast<unsigned __int64>(1))[index + 2];
    return reinterpret_cast<TreeNode* const*>(this)[index];
}

}
}
}   // namespace ns_Scaleform_Render_TreeNodeArray_GetAt

// @f4 0x1420a1f90  Scaleform/gfx/GFx_InteractiveObject.h:470
namespace ns_Scaleform_GFx_InteractiveObject_GetAvmIntObj {
namespace Scaleform { namespace GFx {

class AvmInteractiveObjBase;

struct Bridge
{
    void* m_vtable;
    virtual void* first();
    virtual AvmInteractiveObjBase* GetAvmIntObj();
};

class InteractiveObject
{
public:
    AvmInteractiveObjBase* GetAvmIntObj();

    char m_lead[0x6d];
    unsigned char m_kind;
};

}}

// src: PC_PDB_2019 0x1420a1f90
Scaleform::GFx::AvmInteractiveObjBase* Scaleform::GFx::InteractiveObject::GetAvmIntObj()
{
    Scaleform::GFx::Bridge* bridge = (Scaleform::GFx::Bridge*)((char*)this + (unsigned __int64)m_kind * 4);
    return bridge->GetAvmIntObj();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetAvmIntObj

// @f4 0x1420a1fa0  Scaleform/gfx/as3/as3_movieroot.h:932
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetAvmMainMovie {
struct AvmDisplayObjContainer
{
    uint8_t unk00[0x48];
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual AvmDisplayObjContainer* ToAvmDispContainerBase();
};

struct InteractiveObject
{
    uint32_t slots[27];
    uint8_t BlendMode;
    uint8_t index;
};

struct MovieImpl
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
    uint64_t unk48;
    InteractiveObject* node;
};

struct MovieRoot
{
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* level1;
    AvmDisplayObjContainer* GetAvmMainMovie();
};

AvmDisplayObjContainer* MovieRoot::GetAvmMainMovie()
{
    MovieImpl* level1 = this->level1;
    InteractiveObject* node = level1->node;
    if (node)
    {
        uint8_t index = node->index;
        AvmDisplayObjBase* target = (AvmDisplayObjBase*)(node->slots + index);
        AvmDisplayObjContainer* result = target->ToAvmDispContainerBase();
        if (result)
            return result - 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetAvmMainMovie

// @f4 0x1420a1ff0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:718
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAvmParent {
struct DisplayObject;

struct AvmDisplayObj
{
    uint64_t unk00;
    uint64_t pAS3CollectiblePtr;
    uint64_t pAS3RawPtr;
    DisplayObject* pDispObj;
    char* GetAvmParent() const;
};

struct InteractiveObject
{
    uint32_t entries[4];
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t selector;
};

struct DisplayObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    InteractiveObject* container;
};

struct AvmDisplayObjBase
{
    virtual void unk00() = 0;
    virtual char* ToAvmInteractiveObjBase() = 0;
};

char* AvmDisplayObj::GetAvmParent() const
{
    DisplayObject* inner = pDispObj;
    InteractiveObject* container = inner->container;
    if (container != 0)
    {
        uint8_t index = container->selector;
        AvmDisplayObjBase* dispatch = (AvmDisplayObjBase*)&container->entries[index];
        char* result = dispatch->ToAvmInteractiveObjBase();
        if (result != 0)
            return result - 0x38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetAvmParent

// @f4 0x1420a2040  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:152
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetAvmTopParent {
struct State
{
    uint8_t unk00[0x20];
    uint8_t kind;
};

struct Enclosing
{
    uint8_t unk00[0x38];
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual Enclosing* ToAvmInteractiveObjBase();
};

struct Result
{
    uint32_t unk00[0x1b];
    uint8_t unk6c;
    uint8_t selector;
};

struct DisplayObjectBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual Result* unk220();

    uint8_t unk08Data[0x18];
    State* state;
};

struct DisplayObject
{
    uint8_t unk00[0x38];
    DisplayObjectBase* manager;
};

struct AvmInteractiveObj
{
    uint8_t unk00[0x18];
    DisplayObject* outer;
};

Enclosing* Scaleform_GFx_AS3_AvmInteractiveObj_GetAvmTopParent(AvmInteractiveObj* context)
{
    DisplayObject* outer = context->outer;
    DisplayObjectBase* manager = outer->manager;
    State* state = manager->state;
    if (state->kind == 2)
    {
        Result* result = manager->unk220();
        uint32_t index = result->selector;
        AvmDisplayObjBase* target = reinterpret_cast<AvmDisplayObjBase*>(&result->unk00[index]);
        Enclosing* child = target->ToAvmInteractiveObjBase();
        if (child)
            return reinterpret_cast<Enclosing*>(reinterpret_cast<char*>(child) - 0x38);
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetAvmTopParent

// @f4 0x1420a2090  Scaleform/gfx/GFx_ImageResource.h:169
namespace ns_Scaleform_GFx_ImageResource_GetBaseImageId {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* Scaleform_GFx_ImageResource_GetBaseImageId(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_ImageResource_GetBaseImageId

// @f4 0x1420a20a0  Scaleform/gfx/GFx_MovieDef.h:1349
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindStateFlags {
struct BindTaskData;

struct BindTaskData
{
    uint8_t pad0[0xe0];
    int BindState; // +0xe0
    int GetBindStateFlags();
};


int BindTaskData::GetBindStateFlags()
{
    return BindState & 0xfffffff0;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindStateFlags

// @f4 0x1420a20b0  Scaleform/gfx/GFx_MovieDef.h:1348
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindStateType {
struct BindTaskData;

struct BindTaskData
{
    uint8_t pad0[0xe0];
    int BindState; // +0xe0
    int GetBindStateType();
};


int BindTaskData::GetBindStateType()
{
    return BindState & 0xf;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindStateType

// @f4 0x1420a20c0  Scaleform/gfx/as3/as3_slot.h:269
namespace ns_Scaleform_GFx_AS3_SlotInfo_GetBindingType {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class SlotInfo
{
public:
    enum BindingType
    {
        BT_None,
        BT_ConstChar,
        BT_Value,
        BT_ValueRef,
        BT_DisplayObject,
        BT_Class,
        BT_Function,
        BT_Namespace,
        BT_ValueHolder,
        BT_ConstValue
    };

    BindingType GetBindingType() const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
};

// src: PC_PDB_2019 0x1420a20c0
SlotInfo::BindingType SlotInfo::GetBindingType() const
{
    return static_cast<BindingType>(BindType);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_GetBindingType

// @f4 0x1420a20d0  Scaleform/gfx/as3/as3_traits.cpp:377
namespace ns_Scaleform_GFx_AS3_Traits_GetBindingType {
// src: PC_PDB_2019 0x1420a20d0 (function name, class names)
// src: PDB 1.10.155 (class, member and enumerator names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (enum type, enumerators up to QName; the game's order has no byte array or typed vectors)
            enum BuiltinTraitsType
            {
                Traits_Unknown,
                Traits_Boolean,
                Traits_SInt,
                Traits_UInt,
                Traits_Number,
                Traits_String,
                Traits_Namespace,
                Traits_Array,
                Traits_Date,
                Traits_Function,
                Traits_Dictionary,
                Traits_Vector_object,
                Traits_QName
            };

            // src: PDB 1.10.155 (class, enum type BindingType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray,
                    BT_Value,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String,
                    BT_ConstChar,
                    BT_Code,
                    BT_Get,
                    BT_Set,
                    BT_GetSet
                };
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (class, members Ind, NameIndex and Kind, IsAnyType)
                class Multiname
                {
                public:
                    enum MultinameKind
                    {
                        MN_QName = 0
                    };

                    MultinameKind GetKind() const { return Kind; }

                    // a qualified name with neither a name nor a namespace
                    bool IsAnyType() const
                    {
                        return GetKind() == MN_QName && NameIndex == 0 && Ind == 0;
                    }

                private:
                    int Ind;
                    int unknown004;
                    int NameIndex;
                    MultinameKind Kind;
                };
            }

            class VMFile
            {
            };

            // src: PDB 1.10.155 (class, base)
            class VMAbcFile : public VMFile
            {
            };

            class VM;

            // src: PDB 1.10.155 (class, members TraitsType and VMRef, GetTraitsType, GetVM, GetBindingType)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                VM& GetVM() const { return VMRef; }

            protected:
                SlotInfo::BindingType GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const;

            private:
                unsigned char unknown000[0x78];
                BuiltinTraitsType TraitsType;
                VM& VMRef;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Traits
                    {
                    };
                }
            }

            template <class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, members TraitsObject, Resolve2ClassTraits, GetClassTraitsObject, IsObject)
            class VM
            {
            public:
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.pObject; }
                bool IsObject(const ClassTraits::Traits& c) const { return &c == &GetClassTraitsObject(); }

            private:
                unsigned char unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            // The slot binding of a declared type: the any type and anything unresolved are plain values, the
            // primitives have their own bindings, and the Object class is a value as well
            // src: PC_PDB_2019 0x1420a20d0 (function name)
            // written after the Scaleform GFx 4.3 source
            SlotInfo::BindingType Traits::GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const
            {
                VM& machine = GetVM();
                SlotInfo::BindingType binding;

                if (mn.IsAnyType())
                {
                    binding = SlotInfo::BT_Value;
                }
                else
                {
                    const ClassTraits::Traits* resolved = machine.Resolve2ClassTraits(file, mn);

                    if (resolved)
                    {
                        const BuiltinTraitsType type = resolved->GetTraitsType();

                        switch (type)
                        {
                        case Traits_Boolean:
                            binding = SlotInfo::BT_Boolean;
                            break;
                        case Traits_SInt:
                            binding = SlotInfo::BT_Int;
                            break;
                        case Traits_UInt:
                            binding = SlotInfo::BT_UInt;
                            break;
                        case Traits_Number:
                            binding = SlotInfo::BT_Number;
                            break;
                        case Traits_String:
                            binding = SlotInfo::BT_String;
                            break;
                        case Traits_Function:
                            // a function can be a method closure
                            binding = SlotInfo::BT_Value;
                            break;
                        default:
                            if (machine.IsObject(*resolved))
                                binding = SlotInfo::BT_Value;
                            else
                                binding = SlotInfo::BT_ObjectAS;
                        }
                    }
                    else
                        binding = SlotInfo::BT_Value;
                }

                return binding;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetBindingType

// @f4 0x1420a2430  Scaleform/gfx/GFx_DisplayObjContainer.h:57
namespace ns_Scaleform_GFx_DisplayObjContainer_GetBounds {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void Scaleform_GFx_DisplayList_GetBounds(void*, void*);

void* Scaleform_GFx_DisplayObjContainer_GetBounds(DisplayObjContainer* apArg1, void* apArg2)
{
    Scaleform_GFx_DisplayList_GetBounds(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetBounds

// @f4 0x1420a2450  Scaleform/gfx/GFx_DisplayObject.h:462
namespace ns_Scaleform_GFx_DisplayObjectBase_GetBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_DisplayObjectBase_GetBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetBounds

// @f4 0x1420a2690  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:692
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetByteArraySize {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
    StringDataPtr(const char* p, unsigned __int64 l) { Length = l; pString = p; }
    ~StringDataPtr() throw() {}
};

namespace GFx { namespace AS3 {

class CheckResult {
public:
    bool ok;
    CheckResult(bool v = false) : ok(v) {}
    operator bool() const { return ok; }
};

class VMAppDomain;

class RefCount {
public:
    int count;
};

class IRelease {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Release(RefCount*);
};
extern "C" {
    extern void* Scaleform_Memory_pGlobalHeap;
    void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
}

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    unsigned __int64 Bonus;
    union VU {
        int SInt;
        unsigned int UInt;
        void* Ptr;
        unsigned __int64 q[2];
    } value;

    __forceinline void AddRef() {}
    __forceinline void Release()
    {
        unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9) {
            unsigned int shifted = flags >> 9;
            bool isRef = (shifted & 1) != 0;
            if (isRef) {
                RefCount* ref = reinterpret_cast<RefCount*>(Bonus);
                if (--ref->count == 0)
                    reinterpret_cast<IRelease*>(Scaleform_Memory_pGlobalHeap)->Release(ref);
                unsigned __int64 z = 0;
                Flags &= 0xfffffde0;
                Bonus = z;
                value.Ptr = reinterpret_cast<void*>(z);
                value.q[1] = z;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

template <class T> class SPtr;

template <unsigned int N> class RefCountBaseGC {
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
private:
    friend class SPtr<RefCountBaseGC<N> >;
    void ReleaseInternal() const throw();
};

class VM;

template <class T> class SPtr {
public:
    T* pObject;
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((size_t)p & 1) return;
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
    Multiname(const VM&, const StringDataPtr&) throw();
    ~Multiname() throw() {}
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits&) const;
};
}

class VM {
public:
    char pad0[0x1a0];
    VMAppDomain* pAppDomain;
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname&, VMAppDomain&);
};

class TraitsHolder {
public:
    char pad0[0x28];
    ClassTraits::Traits* pTraits;
};

class Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void EnsureTraits();
    char pad0[0x80];
    TraitsHolder* pTraits;
};
struct VMContainer {
    char pad0[0x48];
    VM* pVM;
};

struct MovieRoot {
    char pad0[0x18];
    VMContainer* pVMContainer;
};

struct ObjectData {
    char pad0[0x28];
    Object* pObject;
    char pad1[0x18];
    unsigned int Size;
};

} } }

namespace Scaleform { namespace GFx { namespace Value {

class ObjectInterface {
public:
    void* pBase;
    Scaleform::GFx::AS3::MovieRoot* pMovieRoot;
    unsigned int GetByteArraySize(void* pdata) const throw();
};

// src: PC_PDB_2019 0x1420a2690
unsigned int ObjectInterface::GetByteArraySize(void* pdata) const throw()
{
    Scaleform::GFx::AS3::MovieRoot* root = pMovieRoot;
    Scaleform::GFx::AS3::VM* vm = root->pVMContainer->pVM;
    Scaleform::GFx::AS3::Multiname mn(*vm, Scaleform::StringDataPtr("flash.utils.ByteArray", 0x15));
    const Scaleform::GFx::AS3::ClassTraits::Traits* traits =
        vm->Resolve2ClassTraits(mn, *vm->pAppDomain);

    unsigned int size;
    if (!traits) goto zero_result;
    {
        Scaleform::GFx::AS3::ObjectData* data =
            reinterpret_cast<Scaleform::GFx::AS3::ObjectData*>(pdata);
        Scaleform::GFx::AS3::Object* object = data->pObject;
        if (!object->pTraits) object->EnsureTraits();
        Scaleform::GFx::AS3::ClassTraits::Traits* typeTraits = object->pTraits->pTraits;
        if (!typeTraits->IsOfType(*traits)) goto zero_result;
        size = data->Size;
        goto result_done;
    }
zero_result:
    size = 0;
result_done:
    mn.Name.Release();
    return size;
}

} } }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetByteArraySize

// @f4 0x1420a27e0  Scaleform/gfx/as3/as3_vm.cpp:1527
namespace ns_Scaleform_GFx_AS3_CallFrame_GetCP {
struct CallFrame {
    uint64_t unk00;
    uint64_t unk08;
    void* cached;
    uint64_t unk18;
    uint64_t unk20;
    void* owner;
    void* GetCP();
};

void** Scaleform_GFx_AS3_VMAbcFile_GetOpCode(void* owner, CallFrame* self);

void* CallFrame::GetCP()
{
    if (cached == 0) {
        void** result = Scaleform_GFx_AS3_VMAbcFile_GetOpCode(owner, this);
        cached = *result;
    }
    return cached;
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_GetCP

// @f4 0x1420a2930  Scaleform/gfx/GFx_PlayerImpl.h:381
namespace ns_Scaleform_GFx_MovieImpl_GetCachedLog {
struct MovieImpl {
    uint8_t unk00[0x10];
    uint8_t unk10[0x210];
    void* current;
    uint8_t unk228[0x2d58];
    uint32_t flags;
    void* GetCachedLog();
};

struct Result {
    void* value;
};

Result* Scaleform_GFx_StateBag_GetLog(void* source, void** out);
void Scaleform_RefCountImpl_AddRef(void* item);
void Scaleform_RefCountImpl_Release(void* item);

void* MovieImpl::GetCachedLog()
{
    if (!((uint8_t)(flags >> 1) & 1))
    {
        void* local;
        Result* result = Scaleform_GFx_StateBag_GetLog(unk10, &local);

        if (result->value)
            Scaleform_RefCountImpl_AddRef(result->value);

        if (current)
            Scaleform_RefCountImpl_Release(current);

        void* pending = local;
        current = result->value;
        if (pending)
            Scaleform_RefCountImpl_Release(pending);
    }
    return current;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetCachedLog

// @f4 0x1420a2cd0  Scaleform/gfx/as3/as3_movieroot.cpp:2997
namespace ns_Scaleform_GFx_AS3_EventChains_GetChain {
namespace Scaleform {
template <class T> class AutoPtr {
public:
    T* GetPtr() const { return pObject; }
    T* pObject;
    bool Owner;
};
template <class T> class WeakPtr { public: void* pProxy; };
struct ArrayDefaultPolicy {};
template <class T, int SID, class P> class ArrayLH { public: T* Data; size_t Size; size_t Policy; };
template <class T> struct IdentityHash { size_t operator()(const T& v) const { return static_cast<size_t>(v); } };
namespace GFx {
class DisplayObject;
struct EventId { enum IdCode { Event_Invalid = 0 }; };
namespace AS3 {
typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> ChainArray;
struct ChainNode {
    int First;
    AutoPtr<ChainArray> Second;
};
struct ChainEntry {
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t mask) const { return IdentityHash<int>()(Value.First) & mask; }
    intptr_t NextInChain;
    ChainNode Value;
};
class ChainHash {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    const ChainEntry& E(size_t index) const { return reinterpret_cast<const ChainEntry*>(pTable + 1)[index]; }
    intptr_t findIndexCore(const int& key, size_t hashValue) const {
        size_t index = hashValue;
        const ChainEntry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while (1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                return index;
            index = e->NextInChain;
            if (index == static_cast<size_t>(-1))
                break;
            e = &E(index);
        }
        return -1;
    }
    intptr_t findIndex(const int& key) const {
        if (!pTable)
            return -1;
        size_t hashValue = IdentityHash<int>()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    const ChainNode* GetNode(const int& key) const {
        intptr_t index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    const AutoPtr<ChainArray>* Get(const int& key) const {
        const ChainNode* p = GetNode(key);
        if (p)
            return &p->Second;
        return 0;
    }
    TableType* pTable;
};
class EventChains {
public:
    const ChainArray* GetChain(EventId::IdCode evtId) const;
    ChainHash Chains;
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1420a2cd0
const AS3::ChainArray* AS3::EventChains::GetChain(EventId::IdCode evtId) const {
    const AutoPtr<ChainArray>* ppchain = Chains.Get(evtId);
    if (!ppchain)
        return 0;
    return ppchain->GetPtr();
}
}   // namespace ns_Scaleform_GFx_AS3_EventChains_GetChain

// @f4 0x1420a2d90  Scaleform/gfx/as3/as3_avmbitmap.h:73
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetCharacterDef {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmBitmap_GetCharacterDef();
};

int BGSActionData::Scaleform_GFx_AS3_AvmBitmap_GetCharacterDef() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetCharacterDef

// @f4 0x1420a2da0  Scaleform/gfx/as3/as3_avmloader.h:64
namespace ns_Scaleform_GFx_AS3_AvmLoader_GetCharacterDef {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmLoader_GetCharacterDef();
};

int BGSActionData::Scaleform_GFx_AS3_AvmLoader_GetCharacterDef() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_GetCharacterDef

// @f4 0x1420a2db0  Scaleform/gfx/GFx_DisplayObjContainer.h:60
namespace ns_Scaleform_GFx_DisplayObjContainer_GetCharacterDef {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObjContainer_GetCharacterDef();
};

int BGSActionData::Scaleform_GFx_DisplayObjContainer_GetCharacterDef() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetCharacterDef

// @f4 0x1420a2dc0  Scaleform/gfx/as3/as3_avmstage.cpp:48
namespace ns_Scaleform_GFx_AS3_FrameCounter_GetCharacterDef {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_FrameCounter_GetCharacterDef();
};

int BGSActionData::Scaleform_GFx_AS3_FrameCounter_GetCharacterDef() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_GetCharacterDef

// @f4 0x1420a2dd0  Scaleform/gfx/as3/as3_avmdisplayobj.h:241
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetCharacterDef {
struct ShapeObject;

struct ShapeObject
{
    uint8_t pad0[0xc8];
    void* pDef; // +0xc8
};


void* Scaleform_GFx_AS3_ShapeObject_GetCharacterDef(ShapeObject* apArg1)
{
    return apArg1->pDef;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetCharacterDef

// @f4 0x1420a2de0  Scaleform/gfx/GFx_DisplayObject.h:885
namespace ns_Scaleform_GFx_DisplayObject_GetCharacterHandle {
// src: PC_PDB_2019 0x1420a2de0
//
// Scaleform::GFx::DisplayObject::GetCharacterHandle: the character handle the
// object already has, or a freshly created one when it has none yet.

namespace Scaleform
{
	namespace GFx
	{
		class CharacterHandle;

		class DisplayObject
		{
		public:
			CharacterHandle* GetCharacterHandle() const;

		protected:
			CharacterHandle* CreateCharacterHandle() const;

			unsigned char    m_reserved[0x70];   // the part of the object modelled elsewhere
			CharacterHandle* pCharacterHandle;   // +0x70
		};
	}
}

Scaleform::GFx::CharacterHandle* Scaleform::GFx::DisplayObject::GetCharacterHandle() const
{
	if (pCharacterHandle)
		return pCharacterHandle;
	return CreateCharacterHandle();
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetCharacterHandle

// @f4 0x1420a2df0  Scaleform/gfx/GFx_Button.h:204
namespace ns_Scaleform_GFx_Button_GetCharacters_ButtonState {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Button
{
public:
    struct StateCharacters
    {
        uint8_t unknown000[0x20];
    };

    enum ButtonState
    {
    };

    uint8_t unknown000[0xe0];
    StateCharacters States[4];
};

}
}

Scaleform::GFx::Button::StateCharacters& Scaleform_GFx_Button_GetCharacters_ButtonState(Scaleform::GFx::Button* const button, Scaleform::GFx::Button::ButtonState buttonState)
{
    return button->States[buttonState];
}
}   // namespace ns_Scaleform_GFx_Button_GetCharacters_ButtonState

// @f4 0x1420a2e00  Scaleform/gfx/GFx_DisplayObjContainer.h:111
namespace ns_Scaleform_GFx_DisplayObjContainer_GetChildByName {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
    void GetChildByName(void* apArg2);
};

void Scaleform_GFx_DisplayList_GetDisplayObjectByName(void*, void*, unsigned char);

void DisplayObjContainer::GetChildByName(void* name)
{
    Scaleform_GFx_DisplayList_GetDisplayObjectByName(&md8, name, 1);
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetChildByName

// @f4 0x1420a2e10  Scaleform/gfx/as3/as3_traits.h:923
typedef void (*Callback1V)(uint64_t);

int64_t Scaleform_GFx_AS3_Object_GetClass_AS3_All(int64_t self)
{
  int64_t *value1;

  value1 = *(int64_t **)(self + 0x28);
  if (value1[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1));
  }
  return value1[0x11];
}

// @f4 0x1420a2e40  Scaleform/gfx/as3/as3_traits.h:917
typedef void (*Callback1V)(uint64_t);

int64_t Scaleform_GFx_AS3_Object_GetClass_AS3_All_2(int64_t self)
{
  int64_t *value1;

  value1 = *(int64_t **)(self + 0x28);
  if (value1[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1));
  }
  return value1[0x11];
}

// @f4 0x1420a2e70  Scaleform/gfx/as3/as3_traits.h:389
namespace ns_Scaleform_GFx_AS3_Traits_GetClass_AS3_All {
struct Traits {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
    void* GetClass();
};

void* Traits::GetClass()
{
    if (cachedValue == 0)
        unk50();
    return cachedValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetClass_AS3_All

// @f4 0x1420a2eb0  Scaleform/gfx/as3/as3_traits.h:385
namespace ns_Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2 {
struct Traits {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
    void* GetClass();
};

void* Traits::GetClass()
{
    if (cachedValue == 0)
        buildCache();
    return cachedValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2

// @f4 0x1420a2ef0  Scaleform/gfx/as3/as3_vm.cpp:4684
namespace ns_Scaleform_GFx_AS3_VM_GetClass {
extern "C" int strncmp(const char *, const char *, size_t);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
namespace Scaleform {
struct MemoryHeap {
  struct Ops {
    void *unused[12];
    void (*Free)(MemoryHeap *, void *);
  } *ops;
};
class StringDataPtr {
public:
  const char *pStr;
  size_t Size;
  StringDataPtr(const char *p, size_t n) : pStr(p), Size(n) {}
  StringDataPtr TrimLeft(size_t n) const {
    size_t cut = Size < n ? Size : n;
    return StringDataPtr(pStr + cut, Size - cut);
  }
  StringDataPtr TrimRight(size_t n) const {
    return StringDataPtr(pStr, Size - (Size < n ? Size : n));
  }
  void RemoveSuffix(size_t n) {
    if (Size < n)
      n = Size;
    Size -= n;
  }
  bool operator==(const StringDataPtr &rhs) const {
    return rhs.Size == Size &&
           (rhs.pStr == pStr ||
            (pStr && rhs.pStr && !strncmp(pStr, rhs.pStr, Size)));
  }
  __int64 FindLastChar(char, size_t) const;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Class;
class VMAppDomain;
struct GCObject {
  struct Ops {
    void *prior[10];
    void (*Initialize)(GCObject *);
  } *ops;
  char gcState[0x18];
  unsigned RefCount;
  void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
  }
};
class Value {
public:
  unsigned Flags;
  struct WeakProxy {
    unsigned refCount;
  };
  WeakProxy *pWeakProxy;
  GCObject *object;
  void *second;
  Value(GCObject *p) : Flags(13), pWeakProxy(0), object(p) { p->AddRef(); }
  void Release() {
    if (static_cast<int>(Flags & 31) <= 9)
      return;
    if (static_cast<unsigned char>(Flags >> 9) & 1) {
      WeakProxy *proxy = pWeakProxy;
      if (!--proxy->refCount)
        Scaleform_Memory_pGlobalHeap->ops->Free(Scaleform_Memory_pGlobalHeap, proxy);
      pWeakProxy = 0;
      object = 0;
      second = 0;
      Flags &= ~0x21fu;
    } else
      Scaleform_GFx_AS3_Value_ReleaseInternal(this);
  }
};
class VM;
class Multiname {
public:
  int Kind;
  GCObject *ns;
  Value Name;
  Multiname(VM const &, StringDataPtr const &);
};
struct Traits : GCObject {
  char traitsData[0x88 - sizeof(GCObject)];
  Class *pClass;
  char classState[0xc8 - 0x90];
  Traits *instanceTraits;
};
class Class : public GCObject {};
class VectorClass {
public:
  struct Ops {
    void *prior[22];
    Class *(*Apply)(VectorClass *, unsigned, Value *);
  } *ops;
};
class VM {
public:
  char vmState[0xa8];
  bool Exception;
  Class *GetClass(StringDataPtr const &, VMAppDomain &);
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
extern Scaleform::GFx::AS3::Traits *Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(void *, void *, void *);
extern Scaleform::GFx::AS3::VectorClass *Scaleform_GFx_AS3_VM_GetClassVector(void *);
extern unsigned S12_AS3_All;
extern Scaleform::StringDataPtr vecPref;
namespace Scaleform {
namespace GFx {
namespace AS3 {
Class *VM::GetClass(StringDataPtr const &gname, VMAppDomain &appDomain) {
  Class *result = 0;
  if (gname.Size) {
    if (!(S12_AS3_All & 1)) {
      S12_AS3_All |= 1;
      vecPref = StringDataPtr("Vector.<", 8);
    }
    const StringDataPtr &prefix = vecPref;
    if (gname.Size > prefix.Size &&
        gname.TrimRight(gname.Size - prefix.Size) == prefix) {
      __int64 close = gname.FindLastChar('>', ~size_t(0));
      if (close > 0) {
        StringDataPtr subtype_name = gname.TrimLeft(prefix.Size);
        subtype_name.RemoveSuffix(gname.Size - close);
        Class *element = GetClass(subtype_name, appDomain);
        if (element) {
          Value subtype_value(element);
          VectorClass *vec = Scaleform_GFx_AS3_VM_GetClassVector(this);
          result = vec->ops->Apply(vec, 1, &subtype_value);
          subtype_value.Release();
        }
      }
    } else {
      Multiname mn(*this, gname);
      Traits *traits = Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(this, &mn, &appDomain);
      if (traits) {
        traits->ops->Initialize(traits);
        if (!Exception) {
          Traits *instance = traits->instanceTraits;
          if (!instance->pClass)
            instance->ops->Initialize(instance);
          result = instance->pClass;
        }
      }
      mn.Name.Release();
      if (mn.ns && !(reinterpret_cast<size_t>(mn.ns) & 1))
        mn.ns->Release();
    }
  }
  return result;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClass

// @f4 0x1420a3190  Scaleform/gfx/as3/as3_vm.cpp:5716
namespace ns_Scaleform_GFx_AS3_VM_GetClassArray {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct Array
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t ExceptionObj_Bonus;
    uint64_t ExceptionObj_value_VNumber;
    uint64_t ExceptionObj_value_VS__2;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unkE8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    uint64_t TraitsBoolean;
    uint64_t TraitsNumber;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    Array* middle;
    void* GetClassArray();
};

void* VM::GetClassArray()
{
    Traits* inner = middle->ITraits;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassArray

// @f4 0x1420a31d0  Scaleform/gfx/as3/as3_vm.cpp:5664
namespace ns_Scaleform_GFx_AS3_VM_GetClassBoolean {
struct Traits
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* pConstructor;
};

struct Boolean
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t field20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t field68;
    uint64_t Flags;
    uint64_t field78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t ExceptionObj_Bonus;
    uint64_t ExceptionObj_value_VNumber;
    uint64_t ExceptionObj_value_VS__2;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unkE8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    Boolean* middle1F0;
    void* GetClassBoolean();
};

void* VM::GetClassBoolean()
{
    Traits* inner = middle1F0->ITraits;
    if (inner->pConstructor == 0)
        inner->unk50();
    return inner->pConstructor;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassBoolean

// @f4 0x1420a3210  Scaleform/gfx/as3/as3_vm.h:2007
namespace ns_Scaleform_GFx_AS3_VM_GetClassClass {
struct Traits
{
    void** vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    void* pConstructor;
};

struct ClassClass
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    ClassClass* middle1D0;
    void* GetClassClass();
};

void* VM::GetClassClass()
{
    Traits* inner = middle1D0->ITraits;
    if (inner->pConstructor == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->pConstructor;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassClass

// @f4 0x1420a3260  Scaleform/gfx/as3/as3_vm.h:2055
namespace ns_Scaleform_GFx_AS3_VM_GetClassFunction {
struct Traits
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    void* pConstructor;
};

struct VM
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    void* unk1E8;
    void* GetClassFunction();
};

struct Inner
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Traits* unkC8;
};

void* VM::GetClassFunction()
{
    Inner* inner = static_cast<Inner*>(unk1E8);
    Traits* obj = inner->unkC8;
    if (obj->pConstructor == 0)
        obj->unk50();
    return obj->pConstructor;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassFunction

// @f4 0x1420a32e0  Scaleform/gfx/as3/as3_vm.cpp:5675
namespace ns_Scaleform_GFx_AS3_VM_GetClassNumber {
struct Traits
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint8_t unk88[0x80];
    void* unk108;
};

struct Number
{
    uint8_t unk00[0xc8];
    Traits* ITraits;
};

struct VM
{
    uint8_t unk00[0x1f8];
    Number* middle;
    void* GetClassNumber();
};

void* VM::GetClassNumber()
{
    Traits* inner = middle->ITraits;
    if (inner->unk108 == 0)
        inner->unk50();
    return inner->unk108;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassNumber

// @f4 0x1420a3320  Scaleform/gfx/as3/as3_vm.h:2023
namespace ns_Scaleform_GFx_AS3_VM_GetClassObject {
struct Traits
{
    void** vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    void* unk88;
};

struct Object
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Traits* innerC8;
};

struct VM
{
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
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    Object* middle1D8;
    void* GetClassObject();
};

void* VM::GetClassObject()
{
    Traits* inner = middle1D8->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassObject

// @f4 0x1420a3360  Scaleform/gfx/as3/as3_vm.cpp:5726
namespace ns_Scaleform_GFx_AS3_VM_GetClassQName {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* pConstructor;
};

struct QName
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    uint64_t TraitsBoolean;
    uint64_t TraitsNumber;
    uint64_t TraitsInt;
    uint64_t TraitsUint;
    uint64_t TraitsString;
    uint64_t TraitsArray;
    QName* middle220;
    void* GetClassQName();
};

void* VM::GetClassQName()
{
    Traits* inner = middle220->ITraits;
    if (inner->pConstructor == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->pConstructor;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassQName

// @f4 0x1420a33a0  Scaleform/gfx/as3/as3_vm.cpp:5686
namespace ns_Scaleform_GFx_AS3_VM_GetClassSInt {
struct Traits
{
    virtual void ForEachChild_GC();
    virtual void unk08();
    virtual void Finalize_GC();
    virtual void IsGlobal();
    virtual void GetName();
    virtual void GetQualifiedName();
    virtual void GetFixedMemSize();
    virtual void GetFilePtr();
    virtual void SetupSlotValues();
    virtual void GetGlobalObjectScript();
    virtual void InitOnDemand();
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t field20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* pConstructor;
};

struct int_
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t field20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t ExceptionObj_Bonus;
    uint64_t ExceptionObj_value_VNumber;
    uint64_t ExceptionObj_value_VS__2;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unkE8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    uint64_t TraitsBoolean;
    uint64_t TraitsNumber;
    int_* middle200;
    void* GetClassSInt();
};

void* VM::GetClassSInt()
{
    Traits* inner = middle200->ITraits;
    if (inner->pConstructor == 0)
        inner->InitOnDemand();
    return inner->pConstructor;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassSInt

// @f4 0x1420a33e0  Scaleform/gfx/as3/as3_vm.cpp:5706
namespace ns_Scaleform_GFx_AS3_VM_GetClassString {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct String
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Traits* innerC8;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t ExceptionObj_Bonus;
    uint64_t ExceptionObj_value_VNumber;
    uint64_t ExceptionObj_value_VS__2;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unkE8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    uint64_t TraitsBoolean;
    uint64_t TraitsNumber;
    uint64_t TraitsInt;
    uint64_t TraitsUint;
    String* middle210;
    void* GetClassString();
};

void* VM::GetClassString()
{
    Traits* inner = middle210->innerC8;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassString

// @f4 0x1420a3420  Scaleform/gfx/as3/as3_vm.cpp:1812
namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString {
namespace Scaleform { namespace GFx {
struct ASString
{
    unsigned char data[8];
};
namespace AS3 {
namespace ClassTraits { struct Traits; }
namespace Instances { namespace fl { struct Namespace; } }
} } }

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAppDomain;

struct MultinameHashGetFn
{
};

ClassTraits::Traits** Scaleform_GFx_AS3_MultinameHash_Get_ASString(MultinameHashGetFn* self, const GFx::ASString& name, const Instances::fl::Namespace& ns);

struct VMAppDomain
{
    void* pad00[5];
    VMAppDomain* ParentDomain;
    MultinameHashGetFn ClassTraitsSet;
    void* pad38[4];
};

// src: REASONED 0x1420a3420 - the shared name for this body is bound to the sibling at 0x1420a3470.
ClassTraits::Traits** Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString(VMAppDomain* self, const GFx::ASString& name, const Instances::fl::Namespace& ns)
{
    VMAppDomain* parent = self->ParentDomain;
    if (parent != 0)
    {
        ClassTraits::Traits** result = Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString(parent, name, ns);
        if (result != 0)
            return result;
    }
    return Scaleform_GFx_AS3_MultinameHash_Get_ASString(&self->ClassTraitsSet, name, ns);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString

// @f4 0x1420a3470  Scaleform/gfx/as3/as3_vm.cpp:1831
uint8_t * * Scaleform_GFx_AS3_MultinameHash_Get_Multiname(uint8_t *, uint8_t *);

uint8_t * * Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(uint8_t *self,uint8_t *mn)
{
    uint8_t **v1;

    if ((*(uint8_t **)(self + 0x28) != (uint8_t *)0x0) && (v1 = Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(*(uint8_t **)(self + 0x28),mn), v1 != (uint8_t **)0x0)) {
        return v1;
    }
    v1 = Scaleform_GFx_AS3_MultinameHash_Get_Multiname((uint8_t *)(self + 0x30),mn);
    return v1;
}

// @f4 0x1420a3550  Scaleform/gfx/as3/as3_vm.cpp:4907
namespace ns_Scaleform_GFx_AS3_VM_GetClassTraits_Value {
// src: PC_PDB_2019 0x1420a3550

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {
class Traits;
}

class Value {
public:
    enum Kind {
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kObject = 5,
        kFunction = 7,
        kString = 10,
        kThunk = 11,
        kNamespace = 13
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t pad08;
    union {
        void* VStr;
        struct Object* VObj;
        struct Namespace* VNs;
        ClassTraits::Traits* VCTraits;
    } value;

    Kind GetKind() const {
        return static_cast<Kind>(Flags & 0x1f);
    }
};

namespace ClassTraits {

class Traits {
public:
    uint64_t unk00[5];
    Traits* pTraits;
};

} // namespace ClassTraits

struct TraitsBase {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void InitClassTraits() = 0;

    uint64_t unk08[16];
    ClassTraits::Traits* pClassTraits;
};

struct Object {
    uint64_t unk00[5];
    TraitsBase* pTraits;
};

struct Namespace {
    uint64_t unk00[5];
    ClassTraits::Traits* pTraits;
};

class VM {
public:
    uint64_t unk00[59];
    ClassTraits::Traits* TraitsNull;      // +0x1d8
    ClassTraits::Traits* TraitsFunction;  // +0x1e0
    ClassTraits::Traits* TraitsObject;    // +0x1e8
    ClassTraits::Traits* TraitsBoolean;   // +0x1f0
    ClassTraits::Traits* TraitsNumber;    // +0x1f8
    ClassTraits::Traits* TraitsInt;       // +0x200
    ClassTraits::Traits* TraitsUInt;      // +0x208
    ClassTraits::Traits* TraitsString;    // +0x210

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
};

const ClassTraits::Traits& VM::GetClassTraits(const Value& v) const {
    switch (v.GetKind()) {
    case 1:
        return *TraitsBoolean;
    case 2:
        return *TraitsInt;
    case 3:
        return *TraitsUInt;
    case 4:
        return *TraitsNumber;
    case 10:
        return v.value.VStr ? *TraitsString : *TraitsNull;
    case 13:
        return *v.value.VNs->pTraits;
    case 11:
        return *TraitsFunction;
    case 5:
    case 7:
    case 14:
    case 15:
    case 16:
    case 17:
        return *TraitsObject;
    case 9:
        return *v.value.VCTraits;
    default: {
        Object* obj = v.value.VObj;
        if (obj) {
            TraitsBase* tr = obj->pTraits;
            if (!tr->pClassTraits) {
                tr->InitClassTraits();
            }
            return *tr->pClassTraits->pTraits;
        }
        return *TraitsNull;
    }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassTraits_Value

// @f4 0x1420a37a0  Scaleform/gfx/as3/as3_vm.cpp:1190
namespace ns_Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXML {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXML();
};

int BGSActionData::Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXML() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXML

// @f4 0x1420a37b0  Scaleform/gfx/as3/as3_xmlsupport.cpp:818
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetClassTraitsXML {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {

class Traits {
public:
    unsigned char _reserved[208];
};

namespace fl {
struct XML : Traits {};
struct XMLList : Traits {};
} // namespace fl

} // namespace ClassTraits

template <class T>
struct SPtr {
    T* Ptr;
    operator T*() const { return Ptr; }
};

struct VM {};

struct XMLSupport {
    virtual ~XMLSupport() {}
    unsigned char _reserved[40];
};

struct XMLSupportImpl : XMLSupport {
    VM& VMRef;
    SPtr<ClassTraits::fl::XML> TraitsXML;
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;

    virtual ClassTraits::Traits const* GetClassTraitsXML() const;
};

// src: PC_PDB_2019 0x1420a37b0
ClassTraits::Traits const* XMLSupportImpl::GetClassTraitsXML() const {
    return TraitsXML;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetClassTraitsXML

// @f4 0x1420a37c0  Scaleform/gfx/as3/as3_vm.cpp:1200
namespace ns_Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXMLList {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXMLList();
};

int BGSActionData::Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXMLList() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_GetClassTraitsXMLList

// @f4 0x1420a37d0  Scaleform/gfx/as3/as3_xmlsupport.cpp:828
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetClassTraitsXMLList {
// src: PC_PDB_2019 0x1420a37d0
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace ClassTraits {

struct Traits {
};

} // namespace ClassTraits

namespace ClassTraits {
namespace fl {

struct XMLList : public ClassTraits::Traits {
};

} // namespace fl
} // namespace ClassTraits

template <class T>
struct SPtr {
    T* p;
    operator T*() const { return p; }
};

struct XMLSupport {
    virtual ~XMLSupport() {}
    char reserved[0x38];
};

struct XMLSupportImpl : public XMLSupport {
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;

    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
};

const ClassTraits::Traits* XMLSupportImpl::GetClassTraitsXMLList() const {
    return TraitsXMLList;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetClassTraitsXMLList

// @f4 0x1420a37e0  Scaleform/gfx/as3/as3_tracer.h:1269
namespace ns_Scaleform_GFx_AS3_Tracer_GetClassType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    void* GetClassType();
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x1d0];
    Object5* m1d0; // +0x1d0
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Tracer::GetClassType()
{
    return m20->m28->m28->m1d0->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetClassType

// @f4 0x1420a3800  Scaleform/gfx/as3/as3_vm.cpp:5696
namespace ns_Scaleform_GFx_AS3_VM_GetClassUInt {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct uint
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
{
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
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t CallStack_DefaultValue_Invoker_value_VNumber;
    uint64_t CallStack_DefaultValue_Invoker_value_VS__2;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
    uint64_t TraitsNamespace;
    uint64_t TraitsFunction;
    uint64_t TraitsBoolean;
    uint64_t TraitsNumber;
    uint64_t TraitsInt;
    uint* middle208;
    void* GetClassUInt();
};

void* VM::GetClassUInt()
{
    Traits* inner = middle208->ITraits;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassUInt

// @f4 0x1420a38e0  Scaleform/gfx/as3/as3_vm.cpp:5732
namespace ns_Scaleform_GFx_AS3_VM_GetClassVector {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct Vector
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    Vector* middle230;
    void* GetClassVector();
};

void*VM::GetClassVector()
{
    Traits* inner = middle230->ITraits;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassVector

// @f4 0x1420a3920  Scaleform/gfx/as3/as3_vm.cpp:5757
namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorNumber {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
};

struct Vector_double
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
{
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    Vector_double* middle248;
    void* GetClassVectorNumber();
};

void* VM::GetClassVectorNumber()
{
    Traits* inner = middle248->ITraits;
    if (inner->unk88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorNumber

// @f4 0x1420a3960  Scaleform/gfx/as3/as3_vm.cpp:5737
namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorSInt {
struct Traits
{
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* result88;
};

struct Vector_int
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    Vector_int* middle238;
    void* GetClassVectorSInt();
};

void* VM::GetClassVectorSInt()
{
    Traits* inner = middle238->ITraits;
    if (inner->result88 == 0)
        reinterpret_cast<void (*)(Traits*)>(inner->vtable[10])(inner);
    return inner->result88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorSInt

// @f4 0x1420a39a0  Scaleform/gfx/as3/as3_vm.cpp:5767
namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorString {
struct Traits
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* unk88;
};

struct Vector_String
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Traits* innerC8;
};

struct VM
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    Vector_String* middle250;
    void* GetClassVectorString();
};

void* VM::GetClassVectorString()
{
    Traits* inner = middle250->innerC8;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorString

// @f4 0x1420a39e0  Scaleform/gfx/as3/as3_vm.cpp:5747
namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorUInt {
struct Traits
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    void* unk88;
};

struct Vector_uint
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t field20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t field68;
    uint64_t Flags;
    uint64_t field78;
    uint64_t pVM;
    uint64_t pConstructor;
    uint64_t pParent;
    uint64_t pVTable_pObject;
    uint64_t unkA0;
    uint64_t InitScope_Data_Data;
    uint64_t InitScope_Data_Size;
    uint64_t InitScope_Data_Policy;
    uint64_t InitScope_Data_pHeap;
    Traits* ITraits;
};

struct VM
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    Vector_uint* middle240;
    void* GetClassVectorUInt();
};

void* VM::GetClassVectorUInt()
{
    Traits* inner = middle240->ITraits;
    if (inner->unk88 == 0)
        inner->unk50();
    return inner->unk88;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetClassVectorUInt

// @f4 0x1420a3a90  Scaleform/gfx/as3/as3_vm.cpp:5447
namespace ns_Scaleform_GFx_AS3_VM_GetCodeFileName {
// src: PC_PDB_2019 0x1420a3a90 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Size and Data members (the count between them is a byte gap), GetLengthFlagBit, GetSize, the union\n    // DataDescUnion with its members pData and HeapTypeBits, GetData, ToCStr, GetSize): a counted string
    // whose data pointer carries the heap type in its low bits and whose size word carries a flag in its top bit
    class String
    {
    public:
        struct DataDesc
        {
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            unsigned char unknown008[4];
            char Data[1];
        };

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class template, member pObject)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    // src: PDB 1.10.155 (class template, members Size and Pages, At, Back): the paged array the call stack keeps its frames in
    template <class T, int Shift, int SlotCount>
    class ArrayPagedCC
    {
    public:
        const T& At(unsigned __int64 index) const { return Pages[index >> Shift][index & (SlotCount - 1)]; }
        const T& Back() const { return At(Size - 1); }

        unsigned char unknown000[8];
        unsigned __int64 Size;
        unsigned char unknown010[0x10];
        T** Pages;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members pManager and RefCount, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            unsigned char unknown000[8];
            ASStringManager* pManager;
            unsigned char unknown010[8];
            unsigned long RefCount;
            unsigned char unknown01c[0xc];
        };

        // src: PDB 1.10.155 (class, CreateStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* data, unsigned __int64 size);
        };

        // src: PDB 1.10.155 (class, member pNode, GetNode, GetManager)
        class ASConstString
        {
        public:
            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, AssignNode): takes a new node and lets go of the old one
        class ASString : public ASConstString
        {
        public:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (class, member Source, GetName): a loaded code file; the bytes before the name are not read here
                class File
                {
                public:
                    const String& GetName() const { return Source; }

                    unsigned char unknown000[0x18];
                    String Source;
                    unsigned char unknown020[0x150];
                };
            }

            // src: PDB 1.10.155 (class, member File, GetAbcFile): a code file loaded into the machine
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                unsigned char unknown000[0x98];
                Ptr<Abc::File> File;
                unsigned char unknown0a0[0x48];
            };

            // src: PDB 1.10.155 (class, member pFile): one entry of the call stack, 0x88 bytes
            class CallFrame
            {
            public:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PDB 1.10.155 (class, member CallStack, GetCodeFileName)
            class VM
            {
            public:
                void GetCodeFileName(ASString& result) const;

                unsigned char unknown000[0xe8];
                ArrayPagedCC<CallFrame, 6, 64> CallStack;
                unsigned char unknown110[0x1c0];
            };

            void VM::GetCodeFileName(ASString& result) const
            {
                const String& name = CallStack.Back().pFile->GetAbcFile().GetName();
                result.AssignNode(result.GetManager()->CreateStringNode(name.ToCStr(), name.GetSize()));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetCodeFileName

// @f4 0x1420a3b70  Scaleform/gfx/as3/as3_traits.cpp:1272
namespace ns_Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All {
struct Traits {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
    void* GetConstructor();
};

void* Traits::GetConstructor()
{
    if (cachedValue == 0)
        buildCache();
    return cachedValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All

// @f4 0x1420a3bb0  Scaleform/gfx/as3/as3_traits.cpp:1261
namespace ns_Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2 {
struct Traits {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
    void* GetConstructor();
};

void* Traits::GetConstructor()
{
    if (cachedValue == 0)
        buildCache();
    return cachedValue;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2

// @f4 0x1420a3c90  Scaleform/gfx/GFx_DisplayObject.h:863
namespace ns_Scaleform_GFx_DisplayObject_GetContinueAnimationFlag {
struct DisplayObject {
    uint8_t unk00[0x88];
    uint16_t flags;
};

uint32_t Scaleform_GFx_DisplayObject_GetContinueAnimationFlag(const DisplayObject* obj)
{
    return (obj->flags >> 4) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetContinueAnimationFlag

// @f4 0x1420a3ca0  Scaleform/gfx/GFx_DisplayList.h:324
namespace ns_Scaleform_GFx_DisplayList_GetCount {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_DisplayList_GetCount();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_DisplayList_GetCount()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_DisplayList_GetCount

// @f4 0x1420a3cb0  Scaleform/gfx/GFx_DisplayObject.h:273
namespace ns_Scaleform_GFx_DisplayObjectBase_GetCreateFrame {
// src: PC_PDB_2019 0x1420a3cb0
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    unsigned int GetCreateFrame() const;
};
}
}

unsigned int Scaleform::GFx::DisplayObjectBase::GetCreateFrame() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetCreateFrame

// @f4 0x1420a3cc0  Scaleform/gfx/GFx_DisplayList.h:368
namespace ns_Scaleform_GFx_DisplayList_GetCurModId {
struct DisplayList
{
    unsigned __int64 DisplayObjectArray_Data_Data;
    unsigned __int64 DisplayObjectArray_Data_Size;
    unsigned __int64 DisplayObjectArray_Data_Policy;
    unsigned __int64 DepthToIndexMap;
    unsigned __int64 pCachedChar;
    unsigned short ModId;
    unsigned short GetCurModId() const;
};
unsigned short DisplayList::GetCurModId() const
{
    return ModId;
}
}   // namespace ns_Scaleform_GFx_DisplayList_GetCurModId

// @f4 0x1420a3cd0  Scaleform/gfx/as3/as3_vm.h:1863
int64_t Scaleform_GFx_AS3_VM_GetCurrCallFrame(int64_t self)
{
  uint64_t value1;

  value1 = *(int64_t *)(self + 0xf0) - 1;
  return (uint64_t)((uint32_t)value1 & 0x3f) * 0x88 +
         *(int64_t *)(*(int64_t *)(self + 0x108) + (value1 >> 6) * 8);
}

// @f4 0x1420a3d00  Scaleform/gfx/as3/as3_tracer.h:1181
namespace ns_Scaleform_GFx_AS3_Tracer_GetCurrOrigOpCode {
// src: PC_PDB_2019 0x1420a3d00

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
namespace Code
{
enum OpCode
{
};
}
}

class Tracer
{
private:
    // The opcode the file originally carried at this offset, before any tracing
    // substitution.
    Abc::Code::OpCode GetCurrOrigOpCode(unsigned __int64 opcode_offset) const;
};
}
}
}

// The table of original opcodes is reached through a pointer the class keeps;
// its layout is not part of the shared headers.
Scaleform::GFx::AS3::Abc::Code::OpCode Scaleform::GFx::AS3::Tracer::GetCurrOrigOpCode(
    unsigned __int64 opcode_offset) const
{
    const unsigned char* const* table = (const unsigned char* const*)(this + 0x48);
    return (Abc::Code::OpCode)(*table)[opcode_offset];
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetCurrOrigOpCode

// @f4 0x1420a3d10  Scaleform/gfx/as3/as3_valuestack.h:45
struct VSBase
{
    void* pCurrent;
    void* Scaleform_GFx_AS3_VSBase_GetCurrent();
};

void* VSBase::Scaleform_GFx_AS3_VSBase_GetCurrent()
{
    return pCurrent;
}

// @f4 0x1420a3d20  Scaleform/gfx/as3/as3_vm.h:2642
namespace ns_Scaleform_GFx_AS3_VM_GetCurrentAppDomain {
struct VM;

struct VM
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
    void* GetCurrentAppDomain();
};


void* VM::GetCurrentAppDomain()
{
    return m1a0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetCurrentAppDomain

// @f4 0x1420a3d30  Scaleform/gfx/GFx_InteractiveObject.h:386
namespace ns_Scaleform_GFx_InteractiveObject_GetCurrentFrame {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_InteractiveObject_GetCurrentFrame();
};

int BGSActionData::Scaleform_GFx_InteractiveObject_GetCurrentFrame() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetCurrentFrame

// @f4 0x1420a3d40  Scaleform/gfx/as3/as3_avmstage.cpp:409
namespace ns_Scaleform_GFx_AS3_Stage_GetCurrentFrame {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Movie
{
    virtual void unknown000();
    virtual void ProcessEvent();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnUnloading();
    virtual void OnEventUnload();
    virtual void GetLog();
    virtual void IsVerboseAction();
    virtual void IsUsedAsMask();
    virtual void SetStateChangeFlags();
    virtual void GetStateChangeFlags();
    virtual void GetType();
    virtual void CreateNewInstanceName();
    virtual void GetDrawingContext();
    virtual void DoDisplayCallback();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void IsTabable();
    virtual void IsFocusRectEnabled();
    virtual void IsFocusEnabled();
    virtual void OnFocus();
    virtual void OnGettingKeyboardFocus();
    virtual void OnLosingKeyboardFocus();
    virtual void GetFocusRect();
    virtual void CloneInternalData();
    virtual void SetPause();
    virtual void OnKeyEvent();
    virtual void OnCharEvent();
    virtual void OnMouseWheelEvent();
    virtual void PropagateMouseEvent();
    virtual void OnMouseEvent();
    virtual void PropagateKeyEvent();
    virtual void SetDisplayCallback();
    virtual void CheckAdvanceStatus();
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void PropagateFocusGroupMask();
    virtual uint32_t GetCurrentFrame();
};

struct Stage
{
    uint8_t unknown000[0x110];
    Movie* unknown110;
};

uint32_t Scaleform_GFx_AS3_Stage_GetCurrentFrame(const Stage* stage)
{
    Movie* movie = stage->unknown110;
    if (movie != nullptr)
        return movie->GetCurrentFrame();
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_GetCurrentFrame

// @f4 0x1420a3d60  Scaleform/gfx/as3/as3_avmsprite.h:211
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCurrentSprite {
struct AvmSprite;
struct Sprite;

struct AvmSprite
{
    uint8_t pad0[0x18];
    Sprite* m18; // +0x18
    void GetCurrentSprite();
};

struct Sprite
{
    virtual void vf0();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
    virtual void OnEventLoad();
    virtual void OnUnloading();
    virtual void OnEventUnload();
    virtual void GetLog();
    virtual void IsVerboseAction();
    virtual void IsUsedAsMask();
    virtual void SetStateChangeFlags();
    virtual void GetStateChangeFlags();
    virtual void GetType();
    virtual void CreateNewInstanceName();
    virtual void GetDrawingContext();
    virtual void DoDisplayCallback();
    virtual void vf85();
    virtual void vf86();
    virtual void IsTabable();
    virtual void IsFocusRectEnabled();
    virtual void IsFocusEnabled();
    virtual void OnFocus();
    virtual void OnGettingKeyboardFocus();
    virtual void OnLosingKeyboardFocus();
    virtual void GetFocusRect();
    virtual void CloneInternalData();
    virtual void SetPause();
    virtual void OnKeyEvent();
    virtual void OnCharEvent();
    virtual void OnMouseWheelEvent();
    virtual void PropagateMouseEvent();
    virtual void OnMouseEvent();
    virtual void PropagateKeyEvent();
    virtual void SetDisplayCallback();
    virtual void CheckAdvanceStatus();
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void PropagateFocusGroupMask();
    virtual void GetCurrentFrame();
};


void AvmSprite::GetCurrentSprite()
{
    m18->GetCurrentFrame();
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCurrentSprite

// @f4 0x1420a3d70  Scaleform/gfx/GFx_Button.h:221
namespace ns_Scaleform_GFx_Button_GetCurrentState {
struct Button;

struct Button
{
    uint8_t pad0[0x168];
    int MouseState; // +0x168
    void GetCurrentState();
};

void Scaleform_GFx_Button_GetButtonState(int);

void Button::GetCurrentState()
{
    Scaleform_GFx_Button_GetButtonState(MouseState);
}
}   // namespace ns_Scaleform_GFx_Button_GetCurrentState

// @f4 0x1420a3d80  Scaleform/gfx/as3/as3_avmbutton.cpp:150
namespace ns_Scaleform_GFx_AS3_AvmButton_GetCursorType_AS3_All {
// src: PC_PDB_2019 0x1420a3d80

namespace Scaleform
{
   namespace GFx
   {
      namespace AS3
      {
         // The interactive-object base of every AVM display object that takes input.
         class AvmInteractiveObj
         {
         public:
            void* vfTable;         // 0x00
            void* mpContext;       // 0x08
            void* mpOwner;         // 0x10
            void* mpNext;          // 0x18
            void* mpPrev;          // 0x20
            void* mpChildren;      // 0x28
            void* mpFocus;         // 0x30
            void* mpHitTest;       // 0x38
            void* mpCursor;        // 0x40
         };

         // The non-AS3 half of a button, carried after the interactive object.
         class AvmButtonBase
         {
         public:
            void* mpButton;        // 0x00
         };

         class AvmButton : public AvmInteractiveObj, public AvmButtonBase
         {
         public:
            virtual unsigned int GetCursorType() const;
         };

         // The AVM object that owns the button. Only its flag word is read here;
         // the cursor type is one bit of it.
         class AvmObject
         {
         public:
            void*        unk00;
            void*        unk08;
            void*        unk10;
            void*        unk18;
            void*        unk20;
            void*        unk28;
            void*        unk30;
            void*        unk38;
            void*        unk40;
            void*        unk48;
            void*        unk50;
            void*        unk58;
            void*        unk60;
            void*        unk68;
            void*        unk70;
            void*        unk78;
            void*        unk80;
            void*        unk88;
            void*        unk90;
            void*        unk98;
            void*        unkA0;
            void*        unkA8;
            void*        unkB0;
            unsigned int m_uiFlags;   // 0xb8
         };

         // A button is carried 0x20 into the record that points back at its owner.
         struct AvmButtonOwner
         {
            AvmObject* mpObject;      // 0x00
            void*      unk08;
            void*      unk10;
            void*      unk18;
            AvmButton  button;        // 0x20
         };
      }
   }
}

unsigned int Scaleform::GFx::AS3::AvmButton::GetCursorType() const
{
   const Scaleform::GFx::AS3::AvmObject* pObject =
      ((const Scaleform::GFx::AS3::AvmButtonOwner* const)((const char*)this - 0x20))->mpObject;

   unsigned char cFlags = (unsigned char)(pObject->m_uiFlags >> 4);
   const unsigned char* pcFlags = &cFlags;
   return *pcFlags & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_GetCursorType_AS3_All

// @f4 0x1420a3d94
namespace ns_Scaleform_GFx_AS3_AvmButton_GetCursorType_AS3_All_2 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual unsigned int GetCursorType() const;
    char pad[0x8];
};

struct AvmButtonSecondaryBase {
    virtual unsigned int GetCursorType() const;
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420a3d94
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_GetCursorType_AS3_All_2

// @f4 0x1420a3da0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:80
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType_AS3_All

// @f4 0x1420a3da4
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType_AS3_All_2 {
// src: reasoned from the secondary base adjustment between the cursor queries
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CursorProvider
{
    virtual unsigned int Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType() const = 0;
    void* owner;
};

struct CursorInterface
{
    virtual unsigned int Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType() const = 0;
};

template <class Provider>
class CursorAdapter : public Provider, public CursorInterface
{
public:
    CursorAdapter() {}
    virtual unsigned int Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType() const;
};

template CursorAdapter<CursorProvider>::CursorAdapter();

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_GetCursorType_AS3_All_2

// @f4 0x1420a3db0  Scaleform/gfx/as3/as3_avminteractiveobj.h:96
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetCursorType {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmInteractiveObj_GetCursorType();
};

int BGSActionData::Scaleform_GFx_AS3_AvmInteractiveObj_GetCursorType() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetCursorType

// @f4 0x1420a3dc0  Scaleform/gfx/as3/as3_avmsprite.cpp:608
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All {
struct AvmSprite;

struct AvmSprite
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};


int Scaleform_GFx_AS3_AvmSprite_GetCursorType(AvmSprite* apArg1)
{
    return apArg1->m30 & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All

// @f4 0x1420a3dc8
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All_2 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual unsigned int GetCursorType() const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase {
    virtual unsigned int GetCursorType() const;
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420a3dc8
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All_2

// @f4 0x1420a3dd4
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All_3 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual unsigned int GetCursorType() const;
    char pad[0x10];
};

struct AvmSpriteSecondaryBase {
    virtual unsigned int GetCursorType() const;
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420a3dd4
    virtual unsigned int GetCursorType() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetCursorType_AS3_All_3

// @f4 0x1420a3de0  Scaleform/gfx/as3/as3_avmtextfield.h:122
namespace ns_Scaleform_GFx_AS3_AvmTextField_GetCursorType_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmTextField_GetCursorType();
};

int BGSActionData::Scaleform_GFx_AS3_AvmTextField_GetCursorType() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_GetCursorType_AS3_All

// @f4 0x1420a3de4
namespace ns_Scaleform_GFx_AS3_AvmTextField_GetCursorType_AS3_All_2 {
namespace Scaleform
{
    namespace GFx
    {
        // src: reasoned from the shared virtual and the secondary base adjustment.
        class Resource
        {
        public:
            virtual void Scaleform_GFx_AS3_AvmTextField_GetCursorType() = 0;
            unsigned RefCount;
        };

        class StateBag
        {
        public:
            virtual void Scaleform_GFx_AS3_AvmTextField_GetCursorType() = 0;
        };

        class MovieDef : public Resource, public StateBag
        {
        };

        // src: PC_PDB_2019 0x1420a3de4
        // The StateBag entry forwards to the primary virtual override.
        class MovieDefImpl : public MovieDef
        {
        public:
            template <class T> explicit MovieDefImpl(T* stateBag) : pStateBag(stateBag) {}
            class StateBagImpl* pStateBag;
            virtual void Scaleform_GFx_AS3_AvmTextField_GetCursorType() override;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        template MovieDefImpl::MovieDefImpl(StateBagImpl*);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_GetCursorType_AS3_All_2

// @f4 0x1420a3df0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1485
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetCxform {
namespace Scaleform {

template <int Stat> class NewOverrideBase {};

namespace Render {
class __declspec(align(16)) Cxform {
public:
    float M[2][4]; // +0x00
};
} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    const Render::Cxform& GetCxform() const;
};

class MovieImpl;

namespace AS3 {

class Traits {
public:
    // Traits flags byte at +0x70 and the traits type at +0x78.
    uint8_t GetFlags() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x70); }
    bool IsInstanceTraits() const { return ((~(GetFlags() >> 5)) & 1) != 0; }
    uint32_t GetTraitsType() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x78); }
};

class Object {
public:
    const Traits& GetTraits() const { return *pTraits; }
    uint32_t GetTraitsType() const { return GetTraits().GetTraitsType(); }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    Traits* pTraits;           // +0x28
};

namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
public:
    void* unk30; // +0x30
    void* unk38; // +0x38
    void* unk40; // +0x40
    void* unk48; // +0x48
    void* unk50; // +0x50
    void* unk58; // +0x58
    DisplayObjectBase* pDispObj; // +0x60
};
} // namespace fl_display
} // namespace Instances

inline bool IsDisplayObject(uint32_t traitsType) { return traitsType - 0x11 < 0xc; }

} // namespace AS3

class Value {
public:
    class ObjectInterface : public NewOverrideBase<327> {
    public:
        virtual ~ObjectInterface();
        bool GetCxform(void* pdata, Render::Cxform* pcx) const;

        MovieImpl* pMovieRoot; // +0x08
    };
};

// Copies the color transform of the display object behind pdata; fails for anything that is not a display object
// instance.
bool Value::ObjectInterface::GetCxform(void* pdata, Render::Cxform* pcx) const // src: PC_PDB_2019 0x1420a3df0
{
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    if (!AS3::IsDisplayObject(obj->GetTraitsType()) || !obj->GetTraits().IsInstanceTraits()) {
        return false;
    }
    AS3::Instances::fl_display::DisplayObject* dobj = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj);
    *pcx = dobj->pDispObj->GetCxform();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetCxform

// @f4 0x1420a4110  Scaleform/gfx/as3/as3_avmbitmap.h:56
const char* Scaleform_GFx_AS3_AvmBitmap_GetDefaultASClassName()
{
    return "flash.display.Bitmap";
}

// @f4 0x1420a4120  Scaleform/gfx/as3/as3_avmbutton.h:121
const char* Scaleform_GFx_AS3_AvmButton_GetDefaultASClassName()
{
    return "flash.display.SimpleButton";
}

// @f4 0x1420a4130  Scaleform/gfx/as3/as3_avmdisplayobj.h:157
const char* Scaleform_GFx_AS3_AvmDisplayObj_GetDefaultASClassName()
{
    return "flash.display.DisplayObject";
}

// @f4 0x1420a4140  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:138
const char* Scaleform_GFx_AS3_AvmDisplayObjContainer_GetDefaultASClassName()
{
    return "flash.display.DisplayObjectContainer";
}

// @f4 0x1420a4150  Scaleform/gfx/as3/as3_avminteractiveobj.h:119
const char* Scaleform_GFx_AS3_AvmInteractiveObj_GetDefaultASClassName()
{
    return "flash.display.InteractiveObject";
}

// @f4 0x1420a4160  Scaleform/gfx/as3/as3_avmloader.h:52
const char* Scaleform_GFx_AS3_AvmLoader_GetDefaultASClassName()
{
    return "flash.display.Loader";
}

// @f4 0x1420a4170  Scaleform/gfx/as3/as3_avmsprite.h:274
const char* Scaleform_GFx_AS3_AvmMovieClip_GetDefaultASClassName()
{
    return "flash.display.MovieClip";
}

// @f4 0x1420a4180  Scaleform/gfx/as3/as3_avmsprite.h:170
const char* Scaleform_GFx_AS3_AvmSprite_GetDefaultASClassName()
{
    return "flash.display.Sprite";
}

// @f4 0x1420a4190  Scaleform/gfx/as3/as3_avmstage.h:136
const char* Scaleform_GFx_AS3_AvmStage_GetDefaultASClassName()
{
    return "flash.display.Stage";
}

// @f4 0x1420a41a0  Scaleform/gfx/as3/as3_avmstatictext.h:40
const char* Scaleform_GFx_AS3_AvmStaticText_GetDefaultASClassName()
{
    return "flash.text.StaticText";
}

// @f4 0x1420a41b0  Scaleform/gfx/as3/as3_avmtextfield.h:77
const char* Scaleform_GFx_AS3_AvmTextField_GetDefaultASClassName()
{
    return "flash.text.TextField";
}

// @f4 0x1420a41c0  Scaleform/gfx/as3/as3_avmdisplayobj.h:262
const char* Scaleform_GFx_AS3_ShapeObject_GetDefaultASClassName()
{
    return "flash.display.Shape";
}

// @f4 0x1420a41d0  Scaleform/gfx/as3/abc/AS3_Abc.h:745
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetDefaultValue {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ValueDetail; } } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo {
public:
    class Scaleform::GFx::AS3::Abc::ValueDetail const & GetDefaultValue() const;
};
}
}
}
}

class Scaleform::GFx::AS3::Abc::ValueDetail const & Scaleform::GFx::AS3::Abc::TraitInfo::GetDefaultValue() const
{
    return *reinterpret_cast<class Scaleform::GFx::AS3::Abc::ValueDetail const*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetDefaultValue

// @f4 0x1420a41e0  Scaleform/gfx/as3/as3_vm.cpp:5253
namespace ns_Scaleform_GFx_AS3_VM_GetDefaultValue_VMAbcFile {
struct CounterGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1C;
    volatile uint32_t unk20;
};

struct Request {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t* unk08;
    CounterGroup* unk10;
    CounterGroup* unk18;
};

extern uint32_t v_AS3_All;
extern uint32_t* v_Bonus_pWeakProxy_AS3_All;
extern CounterGroup* v_value_VNumber_AS3_All;
extern CounterGroup* v_value_VS_2_VObj_AS3_All;
extern uint32_t S9_AS3_All;

void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();
void atexit_atonexit(void (*callback)());
void* Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(void* context, void* source, const Request* request);
void Scaleform_GFx_AS3_VM_GetDefaultValue(void* context, Result* out, void* item);

// src: PC_PDB_2019 0x1420a41e0 (Scaleform::GFx::AS3::VM::GetDefaultValue)
Result* GetDefaultValue(void* context, Result* out, void* file, const Request* mn)
{
    if (mn->unk0C != 0 || mn->unk08 != 0 || mn->unk00 != 0)
    {
        void* item = Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(context, file, mn);
        if (item != 0)
        {
            Scaleform_GFx_AS3_VM_GetDefaultValue(context, out, item);
            return out;
        }
    }

    uint32_t flags = S9_AS3_All;
    if ((flags & 1) == 0)
    {
        S9_AS3_All = flags | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(&atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
    }

    out->unk00 = v_AS3_All;
    out->unk08 = v_Bonus_pWeakProxy_AS3_All;
    out->unk10 = v_value_VNumber_AS3_All;
    out->unk18 = v_value_VS_2_VObj_AS3_All;

    uint32_t code = v_AS3_All;
    int32_t index = (int32_t)(code & 0x1f);
    if (index <= 9)
        return out;

    if (((uint8_t)(code >> 9) & 1) != 0)
    {
        ++*v_Bonus_pWeakProxy_AS3_All;
        return out;
    }

    CounterGroup* counter;
    switch (index)
    {
    case 10:
        ++v_value_VNumber_AS3_All->unk18;
        return out;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        counter = v_value_VNumber_AS3_All;
        break;
    case 16:
    case 17:
        counter = v_value_VS_2_VObj_AS3_All;
        break;
    default:
        return out;
    }

    if (counter != 0)
    {
        ++counter->unk20;
        counter->unk20 &= 0x8fbfffff;
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetDefaultValue_VMAbcFile

// @f4 0x1420a4310  Scaleform/gfx/as3/as3_vm.cpp:5226
namespace ns_Scaleform_GFx_AS3_VM_GetDefaultValue_ClassTraits {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY(); // src: PC_PDB_2019 0x1421ae900
}

// src: reasoned partial layout of the string node
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    unsigned long RefCount;
};

namespace AS3
{
class ASRefCountCollector;
class FlashUI;
class StringManager;
class VM;
class VMAppDomain;
class XMLSupport;

namespace Instances
{
namespace fl
{
class GlobalObject;
class Namespace;
}
}

// src: reasoned layouts for the reference-counted payloads
class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & RefCountMask;
    }

private:
    enum { RefCountMask = 0x8fbfffff };

    GASRefCountBase* pNext;
    GASRefCountBase* pPrev;
    void* pCollector;
    mutable unsigned long RefCount;
};

class WeakProxy
{
public:
    void AddRef() { ++RefCount; }

private:
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420a4310
// Partial declaration for default-value construction.
class Value
{
public:
    enum NoInitType { NoInit };
    explicit Value(NoInitType) {}

    void CopyPayload(const Value& source)
    {
        Flags = source.Flags;
        Payload = source.Payload;
    }

    void SetDefaultBoolean()
    {
        Flags.Bits = kBoolean;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VBool));
    }

    void SetDefaultInt()
    {
        Flags.Bits = kInt;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VInt));
    }

    void SetDefaultUInt()
    {
        Flags.Bits = kUInt;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VUInt));
    }

    void SetNumberUnsafe(double data)
    {
        Flags.Bits = kNumber;
        Payload.Bonus = Extra();
        Payload.value.VNumber = data;
    }

    friend class VM;

    Value(const Value& other) : Flags(other.Flags), Payload(other.Payload)
    {
        other.AddRef();
    }


    static const Value& GetNull();      // src: PC_PDB_2019 0x1420a95a0
    static const Value& GetUndefined(); // src: PC_PDB_2019 0x1420ae1d0

private:
    // src: reasoned value tags and weak reference flag
    enum KindType
    {
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kLastNonRefCounted = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableClosure = 17,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
        uintptr_t Raw;
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        ASStringNode* pString;
        GASRefCountBase* pObject;

        struct Closure
        {
            uintptr_t Function;
            GASRefCountBase* pObject;
        } VClosure;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags.Bits & KindMask); }
    bool IsWeakRef() const { return ((Flags.Bits >> WeakRefShift) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > kLastNonRefCounted; }

    void AddRefWeakRef() const { Payload.Bonus.pWeakProxy->AddRef(); }
    void AddRefString() const { ++Payload.value.pString->RefCount; }

    static void AddRefObject(GASRefCountBase* object)
    {
        if (object)
            object->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject(Payload.value.pObject);
            break;
        case kThunkClosure:
        case kVTableClosure:
            AddRefObject(Payload.value.VClosure.pObject);
            break;
        }
    }

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    // src: reasoned grouping of the value tag and its payload
    struct FlagWord
    {
        FlagWord() {}

        unsigned long Bits;
    } Flags;
    struct ValuePayload
    {
        Extra Bonus;
        VU value;
    } Payload;
};

// src: reasoned layouts of paged stacks and array headers
template <class T>
struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};

template <class T>
struct ArrayDataDH
{
    ArrayData<T> Values;
    MemoryHeap* pHeap;
};

// src: reasoned partial layout of the common traits base
class Traits : public GASRefCountBase
{
public:
    enum PrimitiveType
    {
        Boolean = 1,
        Int = 2,
        UInt = 3,
        Number = 4
    };

    PrimitiveType GetPrimitiveType() const { return BuiltinType; }

private:
    VM& VMRef;
    const Traits* pParent;
    void* pConstructor;
    void* pVTable;
    ArrayDataDH<Value> StoredScopeStack;
    MemoryHeap* pHeap;
    unsigned int MemSize;
    unsigned int FixedMemSize;
    PrimitiveType BuiltinType;
};

namespace ClassTraits
{
// src: PC_PDB_2019 0x1420a4310
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420a4310
class VM
{
    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    ASRefCountCollector& GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    // The stack members have opaque layouts in this declaration.
    std::aligned_storage<32, 8>::type OpStack;
    std::aligned_storage<40, 8>::type RegisterFile;
    ArrayDataDH<Value> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayData<Instances::fl::GlobalObject*> GlobalObjects;
    std::aligned_storage<176, 8>::type CallStack;
    VMAppDomain* SystemDomain;
    VMAppDomain* CurrentDomain;
    Instances::fl::Namespace* PublicNamespace;
    Instances::fl::Namespace* AS3Namespace;
    Instances::fl::Namespace* VectorNamespace;
    Instances::fl::Namespace* ProxyNamespace;
    Instances::fl::Namespace* XMLNamespace;
    ClassTraits::Traits* TraitsClassClass;

    Value GetDefaultValue(const ClassTraits::Traits& ctr) const;
};

// src: PC_PDB_2019 0x1420a4310
Value VM::GetDefaultValue(const ClassTraits::Traits& ctr) const
{
    Value result(Value::NoInit);
    switch (ctr.GetPrimitiveType())
    {
    case Traits::Boolean:
        result.SetDefaultBoolean();
        return result;
    case Traits::Int:
        result.SetDefaultInt();
        return result;
    case Traits::UInt:
        result.SetDefaultUInt();
        return result;
    case Traits::Number:
        result.SetNumberUnsafe(NumberUtil::POSITIVE_INFINITY());
        return result;
    default:
        if (&ctr == TraitsClassClass)
        {
            const Value& fallback = Value::GetUndefined();
            result.CopyPayload(fallback);
            if (!fallback.IsRefCounted())
                return result;

            if (fallback.IsWeakRef())
            {
                fallback.AddRefWeakRef();
                return result;
            }

            GASRefCountBase* object;
            switch (fallback.GetKind())
            {
            case Value::kString:
                fallback.AddRefString();
                return result;
            case Value::kNamespace:
            case Value::kObject:
            case Value::kClass:
            case Value::kFunction:
            case Value::kThunkFunction:
                object = fallback.Payload.value.pObject;
                break;
            case Value::kThunkClosure:
            case Value::kVTableClosure:
                object = fallback.Payload.value.VClosure.pObject;
                break;
            default:
                return result;
            }
            Value::AddRefObject(object);
            return result;
        }

        const Value& fallback = Value::GetNull();
        result.CopyPayload(fallback);
        if (!fallback.IsRefCounted())
            return result;

        if (fallback.IsWeakRef())
        {
            fallback.AddRefWeakRef();
            return result;
        }

        GASRefCountBase* object;
        switch (fallback.GetKind())
        {
        case Value::kString:
            fallback.AddRefString();
            return result;
        case Value::kNamespace:
        case Value::kObject:
        case Value::kClass:
        case Value::kFunction:
        case Value::kThunkFunction:
            object = fallback.Payload.value.pObject;
            break;
        case Value::kThunkClosure:
        case Value::kVTableClosure:
            object = fallback.Payload.value.VClosure.pObject;
            break;
        default:
            return result;
        }
        Value::AddRefObject(object);
        break;
    }
    return result;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetDefaultValue_ClassTraits

// @f4 0x1420a4f20  Scaleform/gfx/as3/as3_object.cpp:1415
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Object_GetDescendants() {
}

// @f4 0x1420a5720  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:914
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetDisplayMatrix {
namespace Scaleform
{
namespace Render
{
template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
    }

    Matrix2x4& operator=(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
        return *this;
    }

    T& Tx() { return this->M[0][3]; }
    T& Ty() { return this->M[1][3]; }
};
} // namespace Render

template <int Stat>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

namespace AS3
{
class Traits
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    void* pReserved68;
    unsigned __int64 Flags;
    unsigned int TraitsType;

    bool IsInstanceTraits() const { return ((~static_cast<unsigned char>(Flags >> 5)) & 1) != 0; }
    unsigned int GetTraitsType() const { return TraitsType; }
};

class DisplayObject
{
public:
    virtual ~DisplayObject();
    virtual void Slot1();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
};

class Object
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    Traits* pTraits;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    DisplayObject* pDispObj;
};
} // namespace AS3

class Value
{
public:
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface();
        bool GetDisplayMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const;

        MovieImpl* pMovieRoot;
    };
};

// src: PC_PDB_2019 0x1420a5720
bool Value::ObjectInterface::GetDisplayMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const
{
    AS3::Object* pobj = static_cast<AS3::Object*>(pdata);
    AS3::Traits* ptr = pobj->pTraits;
    if ((ptr->GetTraitsType() - 0x11) < 0xC && ptr->IsInstanceTraits())
    {
        AS3::DisplayObject* pdispObj = pobj->pDispObj;
        Render::Matrix2x4<float> m = pdispObj->GetMatrix();
        m.Tx() *= 0.05f;
        m.Ty() *= 0.05f;
        *pmat = m;
        return true;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetDisplayMatrix

// @f4 0x1420a5840  Scaleform/gfx/gfx_asmovierootbase.h:149
namespace ns_Scaleform_GFx_ASMovieRootBase_GetDisplayObjectsTree {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ASMovieRootBase_GetDisplayObjectsTree();
};

int BGSActionData::Scaleform_GFx_ASMovieRootBase_GetDisplayObjectsTree() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_GetDisplayObjectsTree

// @f4 0x1420a5930  Scaleform/gfx/as3/as3_movieroot.cpp:448
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct DoubleClickInfo
{
    uint8_t unknown000[0xc];
};

struct MouseState
{
    uint8_t unknown000[0x20];
    DoubleClickInfo unknown020[5];
};

float logf_2(float value);

extern uint32_t ll_AS3_All[];

DoubleClickInfo& Scaleform_GFx_AS3_MovieRoot_MouseState_GetDoubleClickInfo(MouseState* object, uint32_t index)
{
    uint32_t result;
    if (index > 4)
        result = (uint32_t)(int64_t)logf_2((float)index);
    else
        result = ll_AS3_All[index];
    return object->unknown020[result];
}

// @f4 0x1420a59b0  Scaleform/gfx/GFx_DisplayObject.h:845
namespace ns_Scaleform_GFx_DisplayObject_GetDrawingContext {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObject_GetDrawingContext();
};

int BGSActionData::Scaleform_GFx_DisplayObject_GetDrawingContext() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_GetDrawingContext

// @f4 0x1420a59c0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:806
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetDrawingContext {
struct ASMovieRootBase {
    void* unk00;
    void* unk08;
    void* pMovieImpl;
};

struct DrawingContext {
    void* unk00;
    void* unk08;
    void* pVoidPrev;
    void* pNext;
    void* pTreeContainer_pObject;
};

struct ShapeObject {
    void* unk00;
    void* unk08;
    void* pWeakProxy;
    void* unk18;
    ASMovieRootBase* pASRoot;
    uint8_t unk28[0xa8];
    DrawingContext* pDrawing_pObject;
};

struct DisplayObject {
    void* unk00;
    uint32_t RefCount;
};

struct Temp;

DisplayObject* Scaleform_GFx_DisplayObject_GetMask(ShapeObject* owner);
void Scaleform_GFx_DisplayObject_SetMask(ShapeObject* owner, void* value);
DrawingContext* Scaleform_GFx_MovieImpl_CreateDrawingContext(void* source);
void Scaleform_RefCountNTSImpl_Release(void* object);
Temp* Scaleform_GFx_DisplayObjectBase_ConvertToTreeContainer(ShapeObject* owner);
void Scaleform_Render_TreeContainer_Remove(Temp* temp, int first, int second);
void Scaleform_Render_TreeContainer_Add(Temp* temp, void* callback);

DrawingContext* Scaleform_GFx_AS3_ShapeObject_GetDrawingContext(ShapeObject* owner)
{
    if (owner->pDrawing_pObject == 0) {
        DisplayObject* guard = Scaleform_GFx_DisplayObject_GetMask(owner);
        if (guard) {
            ++guard->RefCount;
            Scaleform_GFx_DisplayObject_SetMask(owner, 0);
        }

        DrawingContext* created = Scaleform_GFx_MovieImpl_CreateDrawingContext(owner->pASRoot->pMovieImpl);

        DrawingContext* previous = owner->pDrawing_pObject;
        if (previous)
            Scaleform_RefCountNTSImpl_Release(previous);
        owner->pDrawing_pObject = created;

        Temp* temp = Scaleform_GFx_DisplayObjectBase_ConvertToTreeContainer(owner);
        Scaleform_Render_TreeContainer_Remove(temp, 0, 1);
        Scaleform_Render_TreeContainer_Add(temp, owner->pDrawing_pObject->pTreeContainer_pObject);

        if (guard) {
            Scaleform_GFx_DisplayObject_SetMask(owner, guard);
            Scaleform_RefCountNTSImpl_Release(guard);
        }
    }
    return owner->pDrawing_pObject;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetDrawingContext

// @f4 0x1420a5aa0  Scaleform/gfx/as3/as3_vm.cpp:6231
namespace ns_Scaleform_GFx_AS3_Object_GetDynamicProperty {
struct Tag {};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    char pad0[0x8];
    void* m8; // +0x8
    bool m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*, void*, Object2*);

static inline void Advance(Object4*& cursor, __int64& index)
{
    index = index + 1;
    cursor = (Object4*)(cursor + 0x40);
}

void Scaleform_GFx_AS3_Object_GetDynamicProperty(Object* apArg1, int ind, void* value, Tag)
{
    void* out = value;
    void* __restrict limit = value;
    Object2* __restrict table;
    Object2* entry;
    void* node;
    __int64 index;
    Object4* cursor;
    entry = 0;
    table = (Object2*)&apArg1->m30;
    if ((&table->m0)[0])
    {
        node = &table->m0->m10;
        limit = (&table->m0->m8)[0];
        cursor = (Object4*)node;
        index = 0;
        do
        {
            if ((unsigned __int64)cursor->m0 != -2)
            {
                goto L_32;
            }
            {
                __int64& index_in1 = index;
                Object4*& cursor_in1 = cursor;
                cursor_in1 = (Object4*)((uint8_t*)cursor_in1 + 0x40);
                index_in1 = index_in1 + 1;
            }
        } while (((unsigned __int64)(index)) <= (unsigned __int64)limit);
        L_32: ;
        entry = table;
    }
    Scaleform_GFx_AS3_Value_Assign_AS3_All(out, ((char*)entry->m0) + ((((unsigned __int64)(uint32_t)ind) << 6) + 0x30), limit, table);
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetDynamicProperty

// @f4 0x1420a5b50  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:796
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetElement {
// src: PC_PDB_2019 0x1420a5b50

namespace Scaleform
{
namespace GFx
{

class Value;
class ObjectInterface;

namespace AS3
{

class Value
{
};

namespace Impl
{

class SparseArray
{
public:
    const AS3::Value& At(unsigned __int64 aIndex) const;
};

}  // namespace Impl

class MovieRoot
{
public:
    void ASValue2GFxValue(const AS3::Value& arValue, GFx::Value* pval) const;
};

}  // namespace AS3

class Value
{
    friend class ObjectInterface;   // the interface releases a managed value before overwriting it

protected:
    void ReleaseManagedValue();

public:
    void* m_pObjectInterface;      // +0x00
    union
    {
        unsigned int m_kType;  // +0x08

        struct
        {
            unsigned int m_uiPadType : 6;
            unsigned int m_bManaged : 1;
            unsigned int m_uiTypeRest : 25;
        };
    };

    unsigned int m_uiTypePad;      // +0x0C
    char m_kValue[0x08];           // +0x10
    unsigned __int64 m_uiDataAux;  // +0x18
};

class MovieImpl
{
public:
    char m_kUnused00[0x18];         // +0x00
    AS3::MovieRoot* pASMovieRoot;   // +0x18
};

class ObjectInterface
{
public:
    bool GetElement(void* pdata, unsigned int idx, Value* pval) const;

private:
    char m_kUnused00[0x08];
    MovieImpl* m_pMovieRoot;  // +0x08
};

bool ObjectInterface::GetElement(void* pdata, unsigned int idx, Value* pval) const
{
    const bool bManaged = (pval->m_bManaged != 0);

    if (bManaged)
        pval->ReleaseManagedValue();

    pval->m_kType = 0;

    const char* pArray = (const char*)pdata + 0x40;

    if (idx >= *(const unsigned int*)pArray)
        return false;

    AS3::MovieRoot* const pRoot = m_pMovieRoot->pASMovieRoot;
    const AS3::Value& kValue = ((const AS3::Impl::SparseArray*)pArray)->At(idx);

    pRoot->ASValue2GFxValue(kValue, pval);

    return true;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetElement

// @f4 0x1420a5c10  Scaleform/render/Render_Matrix3x4.h:578
namespace ns_Scaleform_Render_Matrix3x4_float_GetEulerAngles {
namespace Scaleform { namespace Render {
template<class T> class Matrix3x4Data {
public:
    T M[3][4];
};
template<class T> class Matrix3x4 : public Matrix3x4Data<T> {
    void GetEulerAngles(T* eX, T* eY, T* eZ) const;
public:
    Matrix3x4(const Matrix3x4& other) { memcpy(M, other.M, sizeof(M)); }
    void NormalizeColumn(int col) {
        T x = M[0][col], y = M[1][col], z = M[2][col];
        T inv = T(1) / sqrtf(x*x + y*y + z*z);
        M[0][col] *= inv;
        M[1][col] *= inv;
        M[2][col] *= inv;
    }
};
template<>
// src: PC_PDB_2019 0x1420a5c10
void Matrix3x4<float>::GetEulerAngles(float* eX, float* eY, float* eZ) const {
    Matrix3x4 copy(*this);
    copy.NormalizeColumn(0);
    copy.NormalizeColumn(1);
    copy.NormalizeColumn(2);
    if (copy.M[1][0] > 0.998f) {
        if (eY) *eY = atan2f(copy.M[0][2],copy.M[2][2]);
        if (eZ) *eZ = 1.57079632679f;
        if (eX) *eX = 0;
    } else if (copy.M[1][0] < -0.998f) {
        if (eY) *eY = atan2f(copy.M[0][2],copy.M[2][2]);
        if (eZ) *eZ = -1.57079632679f;
        if (eX) *eX = 0;
    } else {
        if (eY) *eY = atan2f(-copy.M[2][0],copy.M[0][0]);
        if (eX) *eX = atan2f(-copy.M[1][2],copy.M[1][1]);
        if (eZ) *eZ = asinf(copy.M[1][0]);
    }
}
}}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_GetEulerAngles

// @f4 0x1420a5ff0  Scaleform/gfx/as3/as3_traits.cpp:1230
namespace ns_Scaleform_GFx_AS3_Traits_GetFilePtr {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Traits_GetFilePtr();
};

int BGSActionData::Scaleform_GFx_AS3_Traits_GetFilePtr() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetFilePtr

// @f4 0x1420a6000  Scaleform/render/render_shapedatafloat.h:202
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Array {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct FillStyleType
{
    uint32_t Color;
    uint8_t unknown004[4];
    void* pFill_pObject;
};

struct ShapeData
{
    uint8_t Color[0x18];
    FillStyleType* fills;
};

void Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Array(const ShapeData* object, uint32_t idx, FillStyleType* p)
{
    FillStyleType* source = &object->fills[idx - 1];
    p->Color = source->Color;
    if (source->pFill_pObject)
        Scaleform_RefCountImpl_AddRef(source->pFill_pObject);
    if (p->pFill_pObject)
        Scaleform_RefCountImpl_Release(p->pFill_pObject);
    p->pFill_pObject = source->pFill_pObject;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyle_Array

// @f4 0x1420a6050  Scaleform/render/render_shapedatafloat.h:200
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Array {
struct Obj
{
    char pad[32];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Array();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Array()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetFillStyleCount_Array

// @f4 0x1420a6060  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All

// @f4 0x1420a6070  Scaleform/kernel/sf_list.h:143
namespace ns_Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All_2()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_GFx_AS3_TR_AS3_All_2

// @f4 0x1420a6080  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_MovieDefRootNode {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_MovieDefRootNode();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_MovieDefRootNode()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_MovieDefRootNode

// @f4 0x1420a6090  Scaleform/gfx/as3/as3_valuestack.h:249
namespace ns_Scaleform_GFx_AS3_ValueStack_GetFirst {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_AS3_ValueStack_GetFirst();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_AS3_ValueStack_GetFirst()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_GetFirst

// @f4 0x1420a60a0  Scaleform/gfx/as3/as3_tracer.h:1071
namespace ns_Scaleform_GFx_AS3_Tracer_GetFirstBlock {
struct Tracer;

struct Tracer
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
    void* GetFirstBlock();
};


void* Tracer::GetFirstBlock()
{
    return m110;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetFirstBlock

// @f4 0x1420a60b0  Scaleform/gfx/as3/as3_traits.h:585
namespace ns_Scaleform_GFx_AS3_Traits_GetFirstOwnSlotIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
};


Object2* Scaleform_GFx_AS3_Traits_GetFirstOwnSlotIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m58;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetFirstOwnSlotIndex

// @f4 0x1420a60c0  Scaleform/gfx/as3/as3_instance.cpp:315
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct NestedTraits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint32_t unknown030();
};

struct RTraits
{
    uint8_t unknown000[0x90];
    NestedTraits* nestedTraits;
};

uint32_t Scaleform_GFx_AS3_InstanceTraits_RTraits_GetFixedMemSize(const RTraits* object)
{
    NestedTraits* nestedTraits = object->nestedTraits;
    if (nestedTraits != nullptr)
        return nestedTraits->unknown030();
    return 0x40;
}

// @f4 0x1420a60e0  Scaleform/gfx/as3/as3_traits.cpp:925
namespace ns_Scaleform_GFx_AS3_Traits_GetFixedMemSize {
// src: PC_PDB_2019 0x1420a60e0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    virtual unsigned int GetFixedMemSize() const;
};
}
}
}

unsigned int Scaleform::GFx::AS3::Traits::GetFixedMemSize() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x68);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetFixedMemSize

// @f4 0x1420a60f0  Scaleform/gfx/as3/as3_traits.h:449
// Return the qword stored at offset 0x60 of the object.
struct SettingHolder {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
};

uint64_t Scaleform_GFx_AS3_Traits_GetFixedValueSlotNumber(SettingHolder* self) {
    return self->field60;
}

// @f4 0x1420a6100  Scaleform/gfx/GFx_ButtonDef.h:104
namespace ns_Scaleform_GFx_ButtonRecord_GetFlags {
namespace Scaleform {
namespace GFx {
class ButtonRecord {
public:
    unsigned char GetFlags() const;
};
}
}

unsigned char Scaleform::GFx::ButtonRecord::GetFlags() const
{
    return *(reinterpret_cast<const char*>(this) + 0x54);
}
}   // namespace ns_Scaleform_GFx_ButtonRecord_GetFlags

// @f4 0x1420a6110  Scaleform/render/Render_TreeNode.h:119
namespace ns_Scaleform_Render_TreeNode_NodeData_GetFlags {
struct NodeData
{
    unsigned __int64 unk00;
    unsigned short Type;
    unsigned short Flags;
    unsigned short GetFlags() const;
};
unsigned short NodeData::GetFlags() const
{
    return Flags;
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_GetFlags

// @f4 0x1420a6120  Scaleform/render/Render_TreeNode.h:227
namespace ns_Scaleform_Render_TreeNode_GetFlags {
struct HeapRegion;

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapSlotOwner {
    uint8_t unk00[0x0a];
    uint16_t value;
};

uint16_t Scaleform_Render_TreeNode_GetFlags(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)(index)];
    return owner->value;
}
}   // namespace ns_Scaleform_Render_TreeNode_GetFlags

// @f4 0x1420a6160  Scaleform/gfx/GFx_PlayerImpl.h:1039
int64_t Scaleform_GFx_MovieImpl_GetFocusGroup_AS3_All(int64_t self,uint64_t controllerIdx)
{
  return (uint64_t)*(uint8_t *)((controllerIdx & 0xffffffff) + 0x2f54 + self) * 0x60 + 0x2950 + self;
}

// @f4 0x1420a6180  Scaleform/gfx/GFx_PlayerImpl.h:1059
namespace ns_Scaleform_GFx_MovieImpl_GetFocusGroupIndex {
// src: PC_PDB_2019 0x1420a6180

namespace Scaleform
{
    namespace GFx
    {
        // The movie; its per-controller focus group indexes sit at 0x2f54.
        class MovieImpl
        {
        public:
            unsigned int GetFocusGroupIndex(unsigned int controllerIdx) const;

        private:
            uint8_t m_reserved[0x2f54];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PC_PDB_2019 0x1420a6180
        unsigned int MovieImpl::GetFocusGroupIndex(unsigned int controllerIdx) const
        {
            return FocusGroupIndexes[controllerIdx];
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetFocusGroupIndex

// @f4 0x1420a6330  Scaleform/gfx/GFx_DisplayObject.h:525
namespace ns_Scaleform_GFx_DisplayObjectBase_GetFontManager {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{
class FontManager;

class InteractiveObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual Scaleform::GFx::FontManager* unknown218();
};

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x38];
    InteractiveObject* pParent;
};
}
}

Scaleform::GFx::FontManager* Scaleform_GFx_DisplayObjectBase_GetFontManager(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::InteractiveObject* parent = object->pParent;
    if (parent != nullptr)
        return parent->unknown218();
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetFontManager

// @f4 0x1420a6350  Scaleform/render/Render_Image.h:1472
namespace ns_Scaleform_Render_ImageDelegate_GetFormat {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
};


void Scaleform_Render_ImageDelegate_GetFormat(ImageDelegate* apArg1)
{
    apArg1->pImage->GetFormat();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetFormat

// @f4 0x1420a6360  Scaleform/gfx/as3/as3_vm.cpp:2041
namespace ns_Scaleform_GFx_AS3_VM_GetFrameAppDomain {
extern bool Scaleform_GFx_AS3_VMAppDomain_Enabled;

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAppDomain;

class VMAbcFile {
public:
    VMAppDomain& GetAppDomain() const
    {
        return **reinterpret_cast<VMAppDomain* const*>(reinterpret_cast<const char*>(this) + 0x30);
    }
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const
    {
        return **reinterpret_cast<VMAbcFile* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};
}
}

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC;

template <> class ArrayPagedCC<GFx::AS3::CallFrame, 6, 64, 329> {
    typedef GFx::AS3::CallFrame CallFrame;

public:
    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x08);
    }

    const CallFrame& Back() const
    {
        const size_t index = GetSize() - 1;
        const char* const* pages =
            *reinterpret_cast<const char* const* const*>(reinterpret_cast<const char*>(this) + 0x20);
        const size_t framesPerPage = 64;
        const size_t frameSize = 0x88;
        return *reinterpret_cast<const CallFrame*>(pages[index / framesPerPage] +
                                                   index % framesPerPage * frameSize);
    }
};

namespace GFx {
namespace AS3 {
class VM {
    const ArrayPagedCC<CallFrame, 6, 64, 329>& GetCallStack() const
    {
        return *reinterpret_cast<const ArrayPagedCC<CallFrame, 6, 64, 329>*>(
            this + 0xe8);
    }

    VMAppDomain& GetCurrentDomain() const
    {
        return **reinterpret_cast<VMAppDomain* const*>(reinterpret_cast<const char*>(this) + 0x1a0);
    }

public:
    VMAppDomain& GetFrameAppDomain() const;
};

// src: PC_PDB_2019 0x1420a6360
VMAppDomain& VM::GetFrameAppDomain() const
{
    if (GetCallStack().GetSize() != 0 && Scaleform_GFx_AS3_VMAppDomain_Enabled)
        return GetCallStack().Back().GetFile().GetAppDomain();
    return GetCurrentDomain();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetFrameAppDomain

// @f4 0x1420a63b0  Scaleform/gfx/GFx_InteractiveObject.h:389
namespace ns_Scaleform_GFx_InteractiveObject_GetFrameLabel {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_InteractiveObject_GetFrameLabel();
};

int BGSActionData::Scaleform_GFx_InteractiveObject_GetFrameLabel() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetFrameLabel

// @f4 0x1420a63c0  Scaleform/gfx/as3/as3_avmstage.cpp:423
namespace ns_Scaleform_GFx_AS3_Stage_GetFrameLabel {
// src: PC_PDB_2019 0x1420a63c0

namespace Scaleform
{

class String
{
};

// A reference-counted pointer; only the wrapped pointer is read here.
template <typename T>
class Ptr
{
public:
    T* m_pObject;  // 0x00
};

namespace GFx
{

// The display container the stage forwards to; only the frame-label slot is described.
class DisplayObjContainer
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual const Scaleform::String* GetFrameLabel(unsigned int fr, unsigned int* pdestfr);  // 0x368
};

namespace AS3
{

class Stage
{
public:
    virtual const Scaleform::String* GetFrameLabel(unsigned int fr, unsigned int* pdestfr) const;

    unsigned char m_unk000[0x108];         // 0x000
    Scaleform::Ptr<DisplayObjContainer> pRoot;  // 0x110
};

const Scaleform::String* Stage::GetFrameLabel(unsigned int fr, unsigned int* pdestfr) const
{
    if (pRoot.m_pObject)
        return pRoot.m_pObject->GetFrameLabel(fr, pdestfr);

    return 0;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Stage_GetFrameLabel

// @f4 0x1420a63e0  Scaleform/gfx/as3/as3_avmsprite.cpp:423
namespace ns_Scaleform_GFx_AS3_AvmSprite_GetFrameScript {
struct Sprite
{
    virtual void ForEachChild_GC();
    virtual void unk08();
    virtual void Finalize_GC();
    virtual void SetProperty();
    virtual void GetProperty();
    virtual void GetDynamicProperty();
    virtual void HasProperty();
    virtual void GetDescendants();
    virtual void DeleteProperty();
    virtual void Call();
    virtual void ExecutePropertyUnsafe();
    virtual void AS3Constructor();
    virtual void Construct();
    virtual void InitInstance();
    virtual void AddDynamicSlotValuePair();
    virtual void GetNextPropertyName();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyValue();
    virtual void FindDynamicSlot();
    virtual void InitializeOnDemand();
    virtual void CreateStageObject();
    virtual void HasFrameScript();
    virtual void GetFrameScript(void* firstArgument, void* secondArgument);
};

struct AvmSprite
{
    uint64_t unk00;
    uint64_t pAS3CollectiblePtr;
    Sprite* pAS3RawPtr;
    void GetFrameScript(void* firstArgument, void* secondArgument);
};

void AvmSprite::GetFrameScript(void* frame, void* pmethod)
{
    Sprite* object = pAS3RawPtr;
    uint64_t raw = (uint64_t)object;
    if (object == 0)
        raw = pAS3CollectiblePtr;
    if ((raw & 1) != 0)
        raw -= 1;
    if (raw == 0)
        return;
    Sprite* target = object;
    if (target == 0)
        target = (Sprite*)pAS3CollectiblePtr;
    if (((uintptr_t)target & 1) != 0)
        target = (Sprite*)((uintptr_t)target - 1);
    target->GetFrameScript(frame, pmethod);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_GetFrameScript

// @f4 0x1420a6420  Scaleform/gfx/as3/as3_tracer.h:175
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_GFx_AS3_TR_Block_GetFrom();
};

// Scaleform_GFx_AS3_TR_Block_GetFrom: returns the pointer stored at offset 0x20 of the object.
void * Object20::Scaleform_GFx_AS3_TR_Block_GetFrom()
{
    return this->unk20;
}

// @f4 0x1420a6430  Scaleform/gfx/as3/abc/AS3_Abc.h:1484
// Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_GetFrom: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_GetFrom(int* self)
{
    return *self;
}

// @f4 0x1420a6700  Scaleform/gfx/as3/as3_vm.cpp:5286
namespace ns_Scaleform_GFx_AS3_VM_GetFunctReturnType_Value {
extern "C" {
void* Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType(void* pFunctionTraits);
void* Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(void* vm, void* file, const void* multiname);
void* Scaleform_GFx_AS3_Traits_GetVT(void* traits);
void* Scaleform_GFx_AS3_VM_GetFunctReturnType_ThunkInfo(void* vm, const void* thunk, void* appDomain);
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Abc {
struct Multiname {
    char unused[16];
};
struct MethodInfo {
    int Reserved;
    int RetTypeInd;
};
struct ConstPool {
    char before[0xb0];
    Multiname* Multinames;
    char between[0x28];
    MethodInfo** Methods;
};
}

struct VMFile {
    char before[0x98];
    Abc::ConstPool* pConstPool;
};

struct VTable {
    void* unused;
    void* Methods;
};

class GASRefCountBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual VMFile& GetFile();
};

class Traits {
public:
    VTable& GetVT() const;
};

struct ThunkInfo {
    char unused[0x48];
};

struct VMAppDomain {
    char unused[8];
};

class Value {
public:
    unsigned int Flags;
    unsigned int reserved;
    void* Bonus;
    union {
        void* pThunk;
        int VInt;
        unsigned int VUInt;
    } v1;
    union {
        Traits* pTraits;
        GASRefCountBase* pObj;
    } v2;
};

struct FunctionObject {
    char before[0x28];
    void* pFunctionTraits;
    char between[0x18];
    const ThunkInfo* pThunk;

    const ThunkInfo& GetThunk() const { return *pThunk; }
};

class FunctionTraits {
public:
    char before[0xf8];
    VMFile* pFile;
};

class InstanceTraits {
public:
    char unused[0xd0];
};

class ClassTraits {
public:
    char before[0xc8];
    InstanceTraits* pInstanceTraits;
};

class VM {
public:
    char before[0x1d8];
    ClassTraits* TraitsObject;

    __forceinline InstanceTraits& GetMethodReturnType(const Value& method)
    {
        GASRefCountBase* obj = method.v2.pObj;
        int index = method.v1.VInt;
        VMFile* file = &obj->GetFile();
        Abc::ConstPool* pool = file->pConstPool;
        Abc::MethodInfo* info = pool->Methods[index];
        const Abc::Multiname& name = pool->Multinames[info->RetTypeInd];
        ClassTraits* found = (ClassTraits*)Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(this, file, &name);
        return found ? *found->pInstanceTraits : *TraitsObject->pInstanceTraits;
    }
};

}
}
}

extern "C" void* Scaleform_GFx_AS3_VM_GetFunctReturnType_Value(void* vm, const void* valuePtr, void* appDomain)
{
    int kind = (int)(((const Scaleform::GFx::AS3::Value*)valuePtr)->Flags & 0x1f);
    Scaleform::GFx::AS3::VMAppDomain* domain = (Scaleform::GFx::AS3::VMAppDomain*)appDomain;
    const Scaleform::GFx::AS3::Value& value = *(const Scaleform::GFx::AS3::Value*)valuePtr;
    Scaleform::GFx::AS3::VM* self = (Scaleform::GFx::AS3::VM*)vm;

    switch (kind) {
    case 14: {
        Scaleform::GFx::AS3::FunctionObject* functionObject =
            (Scaleform::GFx::AS3::FunctionObject*)value.v1.pThunk;
        Scaleform::GFx::AS3::FunctionTraits* function =
            (Scaleform::GFx::AS3::FunctionTraits*)functionObject->pFunctionTraits;
        const Scaleform::GFx::AS3::Abc::Multiname& name =
            *(const Scaleform::GFx::AS3::Abc::Multiname*)Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType(function);
        function = (Scaleform::GFx::AS3::FunctionTraits*)functionObject->pFunctionTraits;
        Scaleform::GFx::AS3::VMFile* file = function->pFile;
        Scaleform::GFx::AS3::ClassTraits* found =
            (Scaleform::GFx::AS3::ClassTraits*)Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(self, file, &name);
        return found ? found->pInstanceTraits : self->TraitsObject->pInstanceTraits;
    }
    case 7:
    case 17: {
        Scaleform::GFx::AS3::VTable* table =
            (Scaleform::GFx::AS3::VTable*)Scaleform_GFx_AS3_Traits_GetVT(value.v2.pTraits);
        const Scaleform::GFx::AS3::Value& method =
            ((const Scaleform::GFx::AS3::Value*)table->Methods)[value.v1.VUInt];
        if ((method.Flags & 0x1f) == 6)
            return &self->GetMethodReturnType(method);
        if (kind != 7 && kind != 17) {
            if ((int)kind & 1)
                return self->TraitsObject->pInstanceTraits;
            else
                return self->TraitsObject->pInstanceTraits;
        }
        return Scaleform_GFx_AS3_VM_GetFunctReturnType_ThunkInfo(self, method.v1.pThunk, domain);
    }
    case 6:
        return &self->GetMethodReturnType(value);
    case 5:
    case 16:
        return Scaleform_GFx_AS3_VM_GetFunctReturnType_ThunkInfo(self, value.v1.pThunk, domain);
    case 15: {
        Scaleform::GFx::AS3::FunctionObject* functionObject =
            (Scaleform::GFx::AS3::FunctionObject*)value.v1.pThunk;
        return Scaleform_GFx_AS3_VM_GetFunctReturnType_ThunkInfo(self, &functionObject->GetThunk(), domain);
    }
    default:
        return self->TraitsObject->pInstanceTraits;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetFunctReturnType_Value

// @f4 0x1420a6850  Scaleform/gfx/as3/as3_tracer.cpp:277
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_GetFunctType {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Function;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                ClassTraits::Function& GetClassTraitsFunction() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kThunk = 5,
                    kVTableIndTraits = 7,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                Scaleform_Memory_pGlobalHeap->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace ClassTraits
            {
                // stand-in: the Function class traits keep the traits of every callable kind
                class Function : public Traits
                {
                public:
                    InstanceTraits::Traits& GetThunkTraits() const { return *ThunkTraits; }
                    InstanceTraits::Traits& GetThunkFunctionTraits() const { return *ThunkFunctionTraits; }
                    InstanceTraits::Traits& GetVTableTraits() const { return *VTableTraits; }

                    InstanceTraits::Traits* ThunkTraits;
                    InstanceTraits::Traits* ThunkFunctionTraits;
                    InstanceTraits::Traits* MethodClosureTraits;
                    InstanceTraits::Traits* VTableTraits;
                };
            }

            // stand-in: only the Function class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1e8];
                ClassTraits::Function* TraitsFunction;
            };

            inline ClassTraits::Function& VM::GetClassTraitsFunction() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsFunction; }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:

                private:
                    InstanceTraits::Traits& GetFunctType(const Value& value) const;

                public:

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420a6850
                InstanceTraits::Traits& State::GetFunctType(const Value& value) const
                {
                    switch (value.GetKind())
                    {
                    case Value::kThunk:
                        return GetVM().GetClassTraitsFunction().GetThunkTraits();
                    case Value::kVTableIndTraits:
                    case Value::kVTableIndClosure:
                        return GetVM().GetClassTraitsFunction().GetVTableTraits();
                    case Value::kThunkClosure:
                        return GetVM().GetClassTraitsFunction().GetThunkFunctionTraits();
                    default:
                        break;
                    }
                    return GetVM().GetClassTraitsFunction().GetInstanceTraits();
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetFunctType
#pragma pop_macro("SF_INLINE")

// @f4 0x1420a6ac0  Scaleform/gfx/as3/as3_vm.cpp:1739
namespace ns_Scaleform_GFx_AS3_CallFrame_GetGlobalObject {
// src: PC_PDB_2019 0x1420a6ac0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObjectScript {
    unsigned char storage[72];
};

} // namespace fl
} // namespace Instances

struct ScopeArray {
    void*              data;
    unsigned __int64   count;
};

struct GlobalTraits {
    unsigned int       kind;
    unsigned char      pad[12];
    void*              global;
};

struct FrameRegisters {
    void*              reserved;
    GlobalTraits*      traits;
};

class CallFrame {
    unsigned char          reserved[0x18];
    FrameRegisters*        pRegisterFile;
    unsigned char          reserved2[0x18];
    ScopeArray*            pSavedScope;
public:
    Instances::fl::GlobalObjectScript* GetGlobalObject() const;
};

Instances::fl::GlobalObjectScript* CallFrame::GetGlobalObject() const
{
    ScopeArray* scope = pSavedScope;
    if (scope->count != 0)
        return (Instances::fl::GlobalObjectScript*)*((void**)((unsigned char*)scope->data + 0x10));

    GlobalTraits* traits = pRegisterFile->traits;
    switch (traits->kind & 0x1fu)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        return (Instances::fl::GlobalObjectScript*)*((void**)((unsigned char*)traits + 0x10));
    default:
        return 0;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_GetGlobalObject

// @f4 0x1420a6af0  Scaleform/gfx/as3/as3_tracer.cpp:9054
namespace ns_Scaleform_GFx_AS3_Tracer_GetGlobalObject {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template)
template <class ElemT, int Tag>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, member pHeap)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : public ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void* pHeap;
};

// src: PDB 1.10.155 (class template, member Data, operator[], IsEmpty)
template <class DataT>
class ArrayBase
{
public:
    typedef typename DataT::ValueType ValueType;

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    bool IsEmpty() const { return Data.Size == 0; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef)
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment, SetState,
// AddRef, the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

private:
    void Increment() const { ++RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x20];
};

class Traits;

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned __int64 v) : Index(v) {}

    unsigned __int64 Get() const { return Index; }

private:
    unsigned __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the copy constructor, the kind
// enumerators, GetKind, the reference helpers, AddRef, AddRefInternal)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, AddRef and Release force-inlined
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, members up to pSavedScope, GetSavedScope)
class CallFrame
{
public:
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return *pSavedScope; }

    unsigned char unknown000[0x38];
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* pSavedScope;
    unsigned char unknown040[0x48];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, members CF, GetSavedScope, GetGlobalObject)
class Tracer
{
public:
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return CF.GetSavedScope(); }

private:
    friend class TR::State;

    Value GetGlobalObject(const TR::State& st) const;

    unsigned char unknown000[0x20];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};

namespace TR
{
// src: PDB 1.10.155 (members up to Registers, GetRegister)
class State
{
public:
    const Value& GetRegister(AbsoluteIndex index) const { return Registers[index.Get()]; }

    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    unsigned char unknown038[0x50];
};
}

// The global object of the traced frame: the first saved scope, else the first register
// src: PC_PDB_2019 0x1420a6af0 (function name)
// written after the Scaleform GFx 4.3 source
Value Tracer::GetGlobalObject(const TR::State& st) const
{
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& savedScope = GetSavedScope();

    if (!savedScope.IsEmpty())
        return savedScope[0];

    return st.GetRegister(AbsoluteIndex(0));
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetGlobalObject

// @f4 0x1420a6ba0  Scaleform/gfx/as3/as3_vm.cpp:5019
namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObject {
struct Value {
    uint32_t Flags;
    uint8_t pad0[0xc];
    void* VStr;
};

struct ScopeArray {
    Value* Data;
    uint64_t Size;
};

struct ValueRegisterFile {
    uint8_t pad0[8];
    Value* pRF;
};

struct CallFrame {
    uint8_t pad0[0x18];
    ValueRegisterFile* pRegisterFile;
    uint8_t pad1[0x18];
    ScopeArray* pSavedScope;
    uint8_t pad2[0x48];
};

struct CountView {
    uint8_t pad0[8];
    uint64_t Count;
    uint8_t pad1[0x48];
};

struct CallStack {
    void* Data;
    uint64_t Size;
    uint8_t pad0[0x10];
    CallFrame** Pages;
};

struct VM {
    uint8_t pad0[0xe8];
    union {
        CallStack CallStack_;
        CountView CountView_;
    };
    void* GetGlobalObject();
};

void* VM::GetGlobalObject()
{
    if (CountView_.Count != 0) {
        CallStack* stack = &CallStack_;
        CallFrame** pages = stack->Pages;
        uint64_t index = stack->Size - 1;
        CallFrame* frame = &pages[index >> 6][index & 0x3f];

        ScopeArray* scope = frame->pSavedScope;
        if (scope->Size != 0)
            return scope->Data->VStr;

        ValueRegisterFile* regFile = frame->pRegisterFile;
        Value* value = regFile->pRF;
        uint32_t type = value->Flags & 0x1f;
        if (type == 12 || type == 13 || type == 14 || type == 15)
            return value->VStr;

        return nullptr;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObject

// @f4 0x1420a6c10  Scaleform/gfx/as3/as3_vm.h:2440
namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObjectCPP {
struct VM;

struct VM
{
    uint8_t pad0[0x290];
    void* GlobalObject; // +0x290
    void* GetGlobalObjectCPP();
};


void* VM::GetGlobalObjectCPP()
{
    return GlobalObject;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObjectCPP

// @f4 0x1420a6c20  Scaleform/gfx/as3/as3_traits.cpp:242
namespace ns_Scaleform_GFx_AS3_Traits_GetGlobalObjectScript {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_Traits_GetGlobalObjectScript();
};

int BGSActionData::Scaleform_GFx_AS3_Traits_GetGlobalObjectScript() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetGlobalObjectScript

// @f4 0x1420a6c30  Scaleform/gfx/as3/as3_vm.h:1975
namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObjects {
struct VM;

struct VM
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    void* GetGlobalObjects();
};


void* VM::GetGlobalObjects()
{
    return &md0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetGlobalObjects

// @f4 0x1420a6c40  Scaleform/kernel/sf_array.h:65
// Fixed result: always reports four.
int Scaleform_ArrayConstPolicy_0_4_1_GetGranularity()
{
    return 4;
}

// @f4 0x1420a6c50  Scaleform/kernel/sf_array.h:41
// Fixed result: always reports four.
int Scaleform_ArrayDefaultPolicy_GetGranularity()
{
    return 4;
}

// @f4 0x1420a6c60  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_int {
struct Obj
{
    int f;
    __int64 Scaleform_HashNode_GetHash_int();
};

__int64 Obj::Scaleform_HashNode_GetHash_int()
{
    return f;
}
}   // namespace ns_Scaleform_HashNode_GetHash_int

// @f4 0x1420a6c70  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_ulong(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1420a6ca0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_int64 {
// A string node caches its hash in the 32-bit field at offset 0x1c.
struct ASStringNode
{
    unsigned char reserved[0x1c];
    unsigned int hash;
};

// A hash node holds the key whose cached hash it reports.
struct HashNode
{
    ASStringNode* key;
    unsigned __int64 GetHash() const;
};

// src: PC_PDB_2019 0x1420a6ca0
unsigned __int64 HashNode::GetHash() const
{
    return key->hash;
}
}   // namespace ns_Scaleform_HashNode_GetHash_int64

// @f4 0x1420a6cb0  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_GASRefCountBase(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1420a6ce0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_MovieDefImpl {
struct Obj
{
    void* f;
    void* Scaleform_HashNode_GetHash_MovieDefImpl();
};

void* Obj::Scaleform_HashNode_GetHash_MovieDefImpl()
{
    return f;
}
}   // namespace ns_Scaleform_HashNode_GetHash_MovieDefImpl

// @f4 0x1420a6cf0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_Object {
struct Object;
struct ASStringNode;

struct Object
{
    uint8_t pad0[0x8];
    ASStringNode* m8; // +0x8
};

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int HashFlags; // +0x1c
};


int Scaleform_HashNode_GetHash_Object(Object* apArg1)
{
    return apArg1->m8->HashFlags & 0xffffff;
}
}   // namespace ns_Scaleform_HashNode_GetHash_Object

// @f4 0x1420a6d00  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_AbcMultinameHash(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 0x10;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1420a6d30  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_ClassTraits {
struct Object;
struct Namespace;
struct Node;
struct ASStringNode;

struct Object
{
    ASStringNode* unknown000;
    Namespace* unknown008;
};

struct Namespace
{
    uint8_t unknown000[0x28];
    int64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct ASStringNode
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

uint64_t Scaleform_HashNode_GetHash_ClassTraits(Object* object)
{
    return (uint64_t)(((uint32_t)((object->unknown008->unknown028 << 0x3c) >> 0x3c) ^ ((object->unknown008->unknown038->unknown01c & 0xffffff) << 2)) ^ (object->unknown000->HashFlags & 0xffffff));
}
}   // namespace ns_Scaleform_HashNode_GetHash_ClassTraits

// @f4 0x1420a6d70  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_MultinameHash_bool {
struct Object;
struct Namespace;
struct Node;
struct ASStringNode;

struct Object
{
    ASStringNode* unknown000;
    Namespace* unknown008;
};

struct Namespace
{
    uint8_t unknown000[0x28];
    int64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct ASStringNode
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

uint64_t Scaleform_HashNode_GetHash_bool(Object* object)
{
    return (uint64_t)(((uint32_t)((object->unknown008->unknown028 << 0x3c) >> 0x3c) ^ ((object->unknown008->unknown038->unknown01c & 0xffffff) << 2)) ^ (object->unknown000->HashFlags & 0xffffff));
}
}   // namespace ns_Scaleform_HashNode_GetHash_MultinameHash_bool

// @f4 0x1420a6db0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_ASStringNodePtrHashFunc {
namespace Scaleform {
namespace GFx {

// String payload referenced by an ASString; the cached hash lives at offset 0x1c.
struct ASStringData {
    unsigned char reserved[0x1c];
    unsigned int hash;
};

class ASString {
public:
    ASStringData* data_;
};

struct ASStringHashFunctor {};

namespace AS3 {

class Value {
    unsigned char reserved[32];
};

} // namespace AS3
} // namespace GFx

template <class Key, class ValueType, class HashFunctor>
class HashNode {
public:
    Key First;
    ValueType Second;

    unsigned __int64 GetHash() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1420a6db0
unsigned __int64 Scaleform::HashNode<
    Scaleform::GFx::ASString,
    Scaleform::GFx::AS3::Value,
    Scaleform::GFx::ASStringHashFunctor>::GetHash() const
{
    return static_cast<unsigned __int64>(First.data_->hash);
}
}   // namespace ns_Scaleform_HashNode_GetHash_ASStringNodePtrHashFunc

// @f4 0x1420a6dc0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_MovieImpl {
// A key object caches its hash in a 32-bit field at offset 0x1c.
struct ASStringNode
{
    unsigned char unk00[0x1c];
    unsigned int HashFlags;
};

struct HashNode
{
    const ASStringNode* key;
    unsigned __int64 GetHash() const;
};

unsigned __int64 HashNode::GetHash() const
{
    return key->HashFlags;
}
}   // namespace ns_Scaleform_HashNode_GetHash_MovieImpl

// @f4 0x1420a6dd0  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_ASString_Value {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    char mData[24];
};

} // namespace AS3

class ASString {
public:
    struct Data {
        char mPadding[0x1c];
        unsigned int hash;
    };

    Data* mpData;
};

struct ASStringHashFunctor {
};

} // namespace GFx

template <class Key, class Value, class Functor>
class HashNode {
public:
    GFx::ASString First;
    GFx::AS3::Value Second;

    unsigned __int64 GetHash() const;
};

// src: PC_PDB_2019 0x1420a6dd0
unsigned __int64 HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor>::GetHash() const
{
    return First.mpData->hash;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_GetHash_ASString_Value

// @f4 0x1420a6de0  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_Abc(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1420a6e10  Scaleform/gfx/GFx_ASString.h:196
namespace ns_Scaleform_GFx_ASConstString_GetHash {
struct ASConstString;
struct ASStringNode;

struct ASConstString
{
    ASStringNode* pNode; // +0x0
    int GetHash();
};

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int HashFlags; // +0x1c
};


int ASConstString::GetHash()
{
    return pNode->HashFlags & 0xffffff;
}
}   // namespace ns_Scaleform_GFx_ASConstString_GetHash

// @f4 0x1420a6e20  Scaleform/gfx/as3/obj/as3_obj_namespace.h:154
uint32_t Scaleform_GFx_AS3_Instances_fl_Namespace_GetHash(int64_t self)
{
  return ((*(uint32_t *)(*(int64_t *)(self + 0x38) + 0x1c) & 0xffffff) << 2) ^
         (uint32_t)((*(int64_t *)(self + 0x28) << 0x3c) >> 0x3c);
}

// @f4 0x1420a6e40  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_int {
// src: PC_PDB_2019 0x1420a6e40
namespace Scaleform {
namespace GFx { class DisplayObject; }

struct ArrayDefaultPolicy {};
template <class T> class WeakPtr;
template <class T, int N, class P> class ArrayLH;
template <class T> class AutoPtr;
template <class T> class IdentityHash {};

template <class K, class V, class H>
class HashNode {
public:
    struct NodeRef {
        const K* pFirst;
        const V* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<
    int,
    Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> >,
    Scaleform::IdentityHash<int>
>::NodeRef::GetHash() const {
    return (unsigned __int64)*pFirst;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_int

// @f4 0x1420a6e50  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_Function {
// src: PC_PDB_2019 0x1420a6e50

namespace Scaleform
{

namespace GFx
{
namespace AS3
{

class GASRefCountBase;
class WeakProxy;

}   // namespace AS3
}   // namespace GFx

template<class T>
class FixedSizeHash
{
};

inline unsigned __int64 BernsteinHashCIS(const unsigned char *pdata, unsigned __int64 size, unsigned __int64 seed)
{
    unsigned __int64 hash = seed;

    while (size)
    {
        --size;
        hash = hash * 0x1003f + pdata[size];
    }
    return hash;
}

template<class Key, class Value, class HashFunctor>
class HashNode
{
public:
    class NodeRef
    {
    public:
        unsigned __int64 GetHash() const;

    private:
        const unsigned char *m_pKey;   // 0x00
    };
};

unsigned __int64 HashNode<GFx::AS3::GASRefCountBase *, GFx::AS3::WeakProxy *,
                          FixedSizeHash<GFx::AS3::GASRefCountBase *> >::NodeRef::GetHash() const
{
    return BernsteinHashCIS(m_pKey, 4, 0x1505);
}

}   // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_Function

// @f4 0x1420a6e80  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_int64 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_int64(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_int64

// @f4 0x1420a6e90  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_GASRefCountBase {
namespace Scaleform
{
    template <class T> class FixedSizeHash;

    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;
            class WeakProxy;
        }
    }

    // Hash table node holding a key, its value and the hash policy. The reference
    // wrapper exposes the hash of the referenced key.
    template <class Key, class Value, class Hash>
    class HashNode
    {
    public:
        class NodeRef
        {
        public:
            Key pKey;

            unsigned __int64 GetHash() const;
        };
    };

    template <class Key, class Value, class Hash>
    unsigned __int64 HashNode<Key, Value, Hash>::NodeRef::GetHash() const
    {
        size_t n = 8;
        unsigned __int64 h = 0x1505;
        do
        {
            --n;
            h = h * 0x1003f + reinterpret_cast<const unsigned char*>(pKey)[n];
        } while (n != 0);
        return h;
    }

    // src: PC_PDB_2019 0x1420a6e90
    template unsigned __int64 HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeRef::GetHash() const;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_GASRefCountBase

// @f4 0x1420a6ec0  Scaleform/kernel/sf_hash.h:1141
// Object whose first pointer-sized field is handed back.
struct Unk_Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk_Holder {
    Unk_Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* Scaleform_HashNode_NodeRef_GetHash_MovieDefImpl(Unk_Holder* holder) {
    return holder->unk00->unk00;
}
