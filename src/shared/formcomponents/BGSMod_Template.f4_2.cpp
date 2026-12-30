// Functions of shared/formcomponents/BGSMod_Template in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"

// @f4 0x140051060  shared/formcomponents/BGSMod_Template.cpp:51
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
extern void BSTArrayBase_dtor(BSTArrayBase* elements);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
struct ModItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ModItemArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};
namespace BGSMod { namespace Template {
class Items : public BaseFormComponent {
public:
    virtual ~Items();
    ModItemArray items;
};
}}
extern void BGSMod_Template_Items_ClearDataComponent(BGSMod::Template::Items* items);

// src: RTTI for BGSMod::Template::Items; destroys its item contents and storage.
BGSMod::Template::Items::~Items()
{
    BGSMod_Template_Items_ClearDataComponent(this);
}
