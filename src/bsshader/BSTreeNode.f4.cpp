// Functions of bsshader/BSTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x1427d4410  bsshader/BSTreeNode.cpp:67
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

// The scene node base that BSTreeNode builds on; its destructor is the shared tail call.
class BSTreeNodeBase_BSLeafAnimNode_dtor
{
public:
	virtual ~BSTreeNodeBase_BSLeafAnimNode_dtor();
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
};

struct HeapArray
{
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;

	~HeapArray()
	{
		if (alloc.data) {
			alloc.Deallocate();
			base.size = 0;
		}
		BSTArrayBase_dtor(&base);
		BSTArrayHeapAllocator_dtor(&alloc);
	}
};

// src: RTTI (vtable name BSTreeNode): destructor that frees its two heap arrays.
class BSTreeNode : public BSTreeNodeBase_BSLeafAnimNode_dtor
{
public:
	virtual ~BSTreeNode();

	HeapArray array1F0;
	HeapArray array208;
};

BSTreeNode::~BSTreeNode()
{
}
