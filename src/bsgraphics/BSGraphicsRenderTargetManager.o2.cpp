// Functions of bsgraphics/BSGraphicsRenderTargetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiAVObject.h"

// @f4 0x141d33fe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CubeMapRenderTargetProperties {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSGraphics
{
struct DepthStencilTargetProperties;

class RenderTargetManager
{
public:
    template <class T>
    struct TTargetHandles
    {
    };
};
} // namespace BSGraphics

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>* DepthTargetHandlesPtr;

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x141d33fe0
template class BSTArray<DepthTargetHandlesPtr, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ctor_CubeMapRenderTargetProperties

// @f4 0x141d34010  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DepthStencilTargetProperties {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSGraphics
{
struct DepthStencilTargetProperties;

class RenderTargetManager
{
public:
    template <class T>
    struct TTargetHandles
    {
    };
};
} // namespace BSGraphics

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>* DepthTargetHandlesPtr;

template <class T, class Allocator>
class BSTArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    BSTArrayCopy() {}
};

// src: PC_PDB_2019 0x141d34010
template class BSTArrayCopy<DepthTargetHandlesPtr, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ctor_DepthStencilTargetProperties

// @f4 0x141d34040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RenderTargetProperties {
// src: PC_PDB_2019 0x141d34040

namespace BSGraphics
{
    struct RenderTargetProperties;

    class RenderTargetManager
    {
    public:
        template <class T>
        struct TTargetHandles
        {
        };
    };
}

// The two base parts of the array have constructors of their own, defined in their own units.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> TTargetHandles;

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class Allocator>
struct ArrayHeapPart
{
    __forceinline ArrayHeapPart() { BSTArrayHeapAllocator_ctor(&allocator); }
    ~ArrayHeapPart();

    Allocator allocator;
};

struct ArrayBasePart
{
    __forceinline ArrayBasePart() { BSTArrayBase_ctor(&base); }

    BSTArrayBase base;
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray();

    ArrayHeapPart<Allocator> heap;  // +0x0
    ArrayBasePart base;             // +0x10
};

// Builds both halves; a half that fails is left empty and the failure is passed on.
template <>
BSTArray<TTargetHandles*, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_ctor_RenderTargetProperties

// @f4 0x141d341b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DepthStencilTargetProperties {
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*, BSTArrayHeapAllocator>::~BSTArray
// src: PC_PDB_2019 0x141d341b0
void BSTArrayBase_dtor(BSTArrayBase* base);               // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct AllocatorPart
{
    BSTArrayHeapAllocator allocator;
    ~AllocatorPart() { BSTArrayHeapAllocator_dtor(&allocator); }
};

struct BasePart
{
    BSTArrayBase base;
    ~BasePart() { BSTArrayBase_dtor(&base); }
};

struct Array : AllocatorPart, BasePart
{
    ~Array()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void BSTArray_dtor_DepthStencilTargetProperties(Array* array)
{
    array->~Array();
}
}   // namespace ns_BSTArray_dtor_DepthStencilTargetProperties

// @f4 0x141d341f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RenderTargetProperties {
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*, BSTArrayHeapAllocator>::~BSTArray
// src: PC_PDB_2019 0x141d341f0
void BSTArrayBase_dtor(BSTArrayBase* base);               // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct AllocatorPart
{
    BSTArrayHeapAllocator allocator;
    ~AllocatorPart() { BSTArrayHeapAllocator_dtor(&allocator); }
};

struct BasePart
{
    BSTArrayBase base;
    ~BasePart() { BSTArrayBase_dtor(&base); }
};

struct Array : AllocatorPart, BasePart
{
    ~Array()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void BSTArray_dtor_RenderTargetProperties(Array* array)
{
    array->~Array();
}
}   // namespace ns_BSTArray_dtor_RenderTargetProperties

// @f4 0x141d34750  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CubeMapRenderTargetProperties {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()

// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_AddUninitialized_CubeMapRenderTargetProperties

// @f4 0x141d34790  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DepthStencilTargetProperties {
// src: PC_PDB_2019 0x141d34790 (BSGraphics/BSGraphicsRenderTargetManager.cpp)
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*,
// BSTArrayHeapAllocator>::AddUninitialized


namespace BSGraphics
{
	struct DepthStencilTargetProperties
	{
	};

	class RenderTargetManager
	{
	public:
		template <class T>
		struct TTargetHandles
		{
			unsigned long long m_handleMask;
		};
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*,
								BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_AddUninitialized_DepthStencilTargetProperties

// @f4 0x141d347d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RenderTargetProperties {
// src: PC_PDB_2019 0x141d347d0 (BSGraphics/BSGraphicsRenderTargetManager.cpp)
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*,
// BSTArrayHeapAllocator>::AddUninitialized()


namespace BSGraphics
{
	struct RenderTargetProperties
	{
	};

	class RenderTargetManager
	{
	public:
		template <class T>
		struct TTargetHandles
		{
			unsigned long long m_handleMask;
		};
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*,
								BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_AddUninitialized_RenderTargetProperties
