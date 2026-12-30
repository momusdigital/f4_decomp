// Functions of Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <new>
#include "shared/Counted.h"
#include "shared/HandleTarget.h"
#include "shared/Less.h"
#include "shared/MemoryHeap.h"

// @f4 0x1424177b0  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.cpp:108
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_xml_XMLDocumentCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_vftable;
    }
    static Pickable<XMLDocument> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_vftable;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLDocument;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19630 (TypeInfo "XMLDocument", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLDocument> ClassTraits::fl_xml::XMLDocument::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLDocument> ctr(new (mh) XMLDocument(vm, Scaleform_GFx_AS3_fl_xml_XMLDocumentCI));
    Pickable<InstanceTraits::fl_xml::XMLDocument> itr(new (mh) InstanceTraits::fl_xml::XMLDocument(vm, Scaleform_GFx_AS3_fl_xml_XMLDocumentCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_MakeClassTraits

// @f4 0x142417890  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnodetype.cpp:64
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_xml_XMLNodeTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_vftable;
    }
    static Pickable<XMLNodeType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNodeType;
}}

namespace Classes { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t ELEMENT_NODE;
    uint32_t TEXT_NODE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(ClassTraits::fl_xml::XMLNodeType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_vftable;
        ELEMENT_NODE = 1;
        TEXT_NODE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f191e0 (TypeInfo "XMLNodeType", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNodeType> ClassTraits::fl_xml::XMLNodeType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNodeType> ctr(new (mh) XMLNodeType(vm, Scaleform_GFx_AS3_fl_xml_XMLNodeTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_xml::XMLNodeType> itr(static_cast<InstanceTraits::fl_xml::XMLNodeType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_xml_XMLNodeTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_xml::XMLNodeType> cl(new (mh) Classes::fl_xml::XMLNodeType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_MakeClassTraits

// @f4 0x142417990  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.cpp:136
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_xml_XMLNodeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_vftable;
    }
    static Pickable<XMLNode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_vftable;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLNode;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19270 (TypeInfo "XMLNode", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNode> ClassTraits::fl_xml::XMLNode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNode> ctr(new (mh) XMLNode(vm, Scaleform_GFx_AS3_fl_xml_XMLNodeCI));
    Pickable<InstanceTraits::fl_xml::XMLNode> itr(new (mh) InstanceTraits::fl_xml::XMLNode(vm, Scaleform_GFx_AS3_fl_xml_XMLNodeCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_MakeClassTraits

// @f4 0x142417a70  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void *);

void *Scaleform_GFx_AS3_Value_operator_assign_XMLDocument(void *object)
{
    Scaleform_GFx_AS3_Value_Pick_Object(object);
    return object;
}

// @f4 0x142417a90  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_XMLNode(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x142417ab0  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_fl_xml: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_fl_xml(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x142417ac0  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x142417b10  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.cpp:101
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_ctor

// @f4 0x142417b40  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.cpp:79
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_ctor

// @f4 0x142417b70  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.cpp:41
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_ctor {
struct XMLDocument
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 docTypeDecl;
	unsigned __int64 idMap;
	unsigned char ignoreWhite;
	char pad91[0x7];
	unsigned __int64 xmlDecl;
};
extern void* Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable[];
void Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(XMLDocument* apThis);

XMLDocument* Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_ctor(XMLDocument* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable;
	apThis->docTypeDecl = 0;
	apThis->idMap = 0;
	apThis->ignoreWhite = 0;
	apThis->xmlDecl = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_ctor

// @f4 0x142417bb0  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.cpp:129
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_ctor

// @f4 0x142417be0  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.cpp:107
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_ctor

// @f4 0x142417c10  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.cpp:45
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor {
struct XMLNode;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct XMLNode
{
    void* m0; // +0x0
    uint8_t pad8[0x20]; // +0x8
    Object2* m28; // +0x28
    uint8_t pad30[0x10]; // +0x30
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4]; // +0x64
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x80]; // +0x0
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10]; // +0x0
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208]; // +0x0
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40]; // +0x0
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18]; // +0x0
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(XMLNode*, void*, void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(XMLNode* apArg1, void* t, void* apArg3, void* apArg4)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1, t, apArg3, apArg4);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_vftable;
    (&apArg1->m40)[0] = 0;
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    Object5* nameStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m58 = nameStr;
    ++((Object6*)nameStr)->m18;
    apArg1->m60 = 0;
    Object5* valueStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m68 = valueStr;
    ++((Object6*)valueStr)->m18;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor

// @f4 0x142417c90  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnodetype.cpp:57
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_ctor

// @f4 0x142417cc0  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnodetype.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_ctor {
struct XMLNodeType
{
	void** pVtable;
	char pad08[0x48];
	unsigned int ELEMENT_NODE;
	unsigned int TEXT_NODE;
};
extern void* Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_vftable[];
void Scaleform_GFx_AS3_Class_ctor(XMLNodeType* apThis);

XMLNodeType* Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_ctor(XMLNodeType* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_vftable;
	apThis->ELEMENT_NODE = 1;
	apThis->TEXT_NODE = 3;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_ctor

// @f4 0x142417d20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct XMLDocument {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(XMLDocument* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_dtor(XMLDocument* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_dtor

// @f4 0x142417d90
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor {

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* object);

static inline void Release(uintptr_t* slot)
{
    uintptr_t value = *slot;
    if (value)
    {
        if (value & 1)
            *slot = value - 1;
        else
        {
            Counted* object = (Counted*)value;
            uint32_t count = object->refs;
            if (count & 0x3fffff)
            {
                object->refs = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }
}

class XMLDocument
{
public:
    void Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor();
    void Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor();

    char pad00[0x80];
    uintptr_t c80;
    uintptr_t c88;
    char pad90[8];
    uintptr_t c98;
};

void XMLDocument::Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor()
{
    Release(&c98);
    Release(&c88);
    Release(&c80);
    Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor

// @f4 0x142417e50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct XMLNode {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(XMLNode* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_dtor(XMLNode* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_dtor

// @f4 0x142417ec0
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned RefCount;   // 20
private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
}}}

namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pThisNode = pNode;
        if (--pThisNode->RefCount == 0)
            pThisNode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Object : public RefCountBaseGC<328> {
};
namespace Instances { namespace fl_xml {
// XMLNode as laid out after its base (the base destructor is Scaleform_GFx_AS3_Instance_dtor).
class XMLNode {
public:
    void Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor();   // XMLNode::~XMLNode
    void Scaleform_GFx_AS3_Instance_dtor();   // base class destructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SPtr<Object> pFirstChild;      // 40
    SPtr<Object> pLastChild;       // 48
    SPtr<Object> pParent;          // 50
    ASString kLocalName;           // 58
    uint64_t unk60;
    ASString kNodeValue;           // 68
    SPtr<Object> pPrevSibling;     // 70
    SPtr<Object> pNextSibling;     // 78
};
}}
}
}}

// src: PC_PDB_2019 0x142417ec0 (XMLNode::~XMLNode: members in reverse order, then the base destructor)
void Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor() {
    pNextSibling.~SPtr();
    pPrevSibling.~SPtr();
    kNodeValue.~ASString();
    kLocalName.~ASString();
    pParent.~SPtr();
    pLastChild.~SPtr();
    pFirstChild.~SPtr();
    Scaleform_GFx_AS3_Instance_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor

// @f4 0x142417fe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct XMLNodeType {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

void Scaleform_GFx_AS3_Traits_dtor(XMLNodeType* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_dtor(XMLNodeType* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_dtor

// @f4 0x142418050
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_scalar_deleting_dtor {
struct XMLDocument {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(XMLDocument* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
XMLDocument* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_scalar_deleting_dtor(XMLDocument* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLDocument_scalar_deleting_dtor

// @f4 0x1424180c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_scalar_deleting_dtor

// @f4 0x142418100
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_scalar_deleting_dtor

// @f4 0x142418140
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_scalar_deleting_dtor {
struct XMLNode {
    char field_00[0xc8];
    int64_t ITraits;
};

struct MemoryHeap {
    virtual void slot_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void Realloc();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(XMLNode* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
XMLNode* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_scalar_deleting_dtor(XMLNode* object, uint32_t flags)
{
    int64_t tagged = object->ITraits;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->ITraits = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNode_scalar_deleting_dtor

// @f4 0x1424181b0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Realloc();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_scalar_deleting_dtor

// @f4 0x1424181f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_scalar_deleting_dtor

// @f4 0x142418230
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_scalar_deleting_dtor {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct Traits {
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<Traits*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    Traits* object;
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct XMLNodeType {
    ~XMLNodeType()
    {
        reference.Release();
        Scaleform_GFx_AS3_Traits_dtor();
    }

    void Scaleform_GFx_AS3_Traits_dtor();
    XMLNodeType* Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_scalar_deleting_dtor(uint32_t flags);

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
    CollectedPointer reference;
};

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
XMLNodeType* XMLNodeType::Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_scalar_deleting_dtor(uint32_t flags)
{
    this->~XMLNodeType();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_xml_XMLNodeType_scalar_deleting_dtor

// @f4 0x1424182a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_xml_XMLNodeType_scalar_deleting_dtor

// @f4 0x142418320  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.h:122
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_MakeInstance {
struct MovieContext;

struct MovieObject
{
    const void* vtable;
};

struct MovieObjectState
{
    void* firstBinding;
    void* lastBinding;
    bool pendingUpdate;
    void* displayObject;
};

extern const void* Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable[];
MovieObject* Scaleform_GFx_AS3_Traits_Alloc(MovieContext* context);
void Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(MovieObject* object, MovieContext* context);

struct MovieObjectHandle
{
    MovieObject* object;

    explicit MovieObjectHandle(MovieObject* value) : object(value) {}
};

MovieObjectHandle Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_MakeInstance(MovieContext* t)
{
    MovieObject* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object)
    {
        Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(object, t);
        MovieObjectHandle handle(object);
        object->vtable = Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable;
        MovieObjectState& state = *reinterpret_cast<MovieObjectState*>(
            reinterpret_cast<unsigned char*>(object) + 0x80);
        state.firstBinding = 0;
        state.lastBinding = 0;
        state.pendingUpdate = false;
        state.displayObject = 0;
        return handle;
    }
    return MovieObjectHandle(object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_MakeInstance

// @f4 0x1424183b0  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.h:130
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x142418400  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmldocument.cpp:86
extern uint8_t Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void* Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(void*,void*);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLDocument_MakeObject(void* target, void* result, void* t)
{
    void* saved = result;
    void* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object)
    {
        Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(object, t);
        *(void**)object = &Scaleform_GFx_AS3_Instances_fl_xml_XMLDocument_vftable;
        *(void**)((char*)object + 0x80) = 0;
        *(void**)((char*)object + 0x88) = 0;
        *(uint8_t*)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0x98) = 0;
    }
    else
    {
        object = 0;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(saved, object);
}

// @f4 0x142418480  Scaleform/gfx/as3/obj/xml/as3_obj_xml_xmlnode.cpp:114
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_xml_XMLNode_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_xml_XMLNode_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}
