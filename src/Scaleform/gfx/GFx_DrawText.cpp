// Functions of Scaleform/gfx/GFx_DrawText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "shared/ObjectSlot.h"
#include "shared/AllocInfo.h"

// @f4 0x1422e9ad0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ResourceLib_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x1422e9ba0  Scaleform/gfx/GFx_DrawText.cpp:360
namespace ns_Scaleform_GFx_DrawTextImpl_ctor {
struct DrawTextImpl;
struct DrawTextManager;
struct Object3;
struct DrawTextManagerImpl;
struct MemoryHeap;
struct TreeText;
struct Object7;
struct Object8;
struct Object9;

struct DrawTextImpl
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object7* m10; // +0x10
    TreeText* pTextNode_pObject; // +0x18
    void* m20; // +0x20
};

struct DrawTextManager
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    DrawTextManagerImpl* pImpl; // +0x18
};

struct Object3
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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual void vf14();
    virtual void* GetAllocHeap(void*);
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    MemoryHeap* m70; // +0x70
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
    virtual void* vf10(int, int);
};

struct TreeText
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

struct Object7
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object9* m18; // +0x18
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_DrawTextImpl_vftable[];
void* Scaleform_RefCountImpl_Release(void*);
Object8* Scaleform_GFx_StateBag_GetLog(void*, void*);
void* Scaleform_Render_ContextImpl_Context_createEntryHelper(void*, void*);
void* Scaleform_Render_ContextImpl_Entry_destroyHelper(void*);
void* Scaleform_Render_TreeText_NodeData_ctor_2(void*);
void* Scaleform_Render_TreeText_Init_Allocator(void*, void*, void*, void*);

void* Scaleform_GFx_DrawTextImpl_ctor(DrawTextImpl* apArg1, DrawTextManager* pdtMgr)
{
    void* tmp;
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_GFx_DrawTextImpl_vftable;
    if (pdtMgr != 0)
    {
        ++pdtMgr->m8;
    }
    apArg1->m10 = (Object7*)pdtMgr;
    apArg1->pTextNode_pObject = 0;
    void* result = Scaleform_Memory_pGlobalHeap->GetAllocHeap(apArg1);
    apArg1->m20 = result;
    DrawTextManagerImpl* value2 = pdtMgr->pImpl;
    void* result2 = pdtMgr->pImpl->m70->vf10(0xb0, 0);
    if (result2 != 0)
    {
        Scaleform_Render_TreeText_NodeData_ctor_2(result2);
    }
    void* result4 = Scaleform_Render_ContextImpl_Context_createEntryHelper(&value2->m70, result2);
    if (apArg1->pTextNode_pObject != 0)
    {
        void* value6 = apArg1->pTextNode_pObject;
        if (--apArg1->pTextNode_pObject->m8 == 0)
        {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(value6);
        }
    }
    (&apArg1->pTextNode_pObject)[0] = (TreeText*)result4;
    Object8* result6 = (Object8*)(Scaleform_GFx_StateBag_GetLog(&apArg1->m10->m10, &tmp));
    Scaleform_Render_TreeText_Init_Allocator(apArg1->pTextNode_pObject, apArg1->m10->m18->m18, apArg1->m10->m18->m20, result6->m0);
    if (tmp != 0)
    {
        Scaleform_RefCountImpl_Release(tmp);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_ctor

// @f4 0x1422ea800  Scaleform/gfx/GFx_DrawText.cpp:50
namespace ns_Scaleform_GFx_DrawTextManagerImpl_ctor {
// src: PC_PDB_2019 0x1422ea800

// The Scaleform draw-text manager and the pieces its constructor initialises are not part of the
// shared headers, so the shapes this constructor touches are declared here.

namespace Scaleform
{

class MemoryHeap;

template <typename T>
class Ptr
{
public:
    Ptr() : m_ptr(0) {}
    Ptr(T* p) : m_ptr(p) {}

    T* m_ptr;  // 0x00
};

namespace Render
{

class TreeRoot;

namespace Text
{
class Allocator;
}

namespace ContextImpl
{

// The render context the manager draws through; only its size and its heap-taking constructor
// matter here.
class Context
{
public:
    Context(MemoryHeap* p);

    void* m_data[34];  // 0x00: opaque render state
};

template <typename T>
class DisplayHandle
{
public:
    DisplayHandle(T* p = 0) : m_root(p) {}

    T* m_root;  // 0x00
};

}  // namespace ContextImpl
}  // namespace Render

namespace GFx
{

class StateBagImpl;
class MovieDef;
class FontManager;
class FontManagerStates;
class ResourceWeakLib;
class LoaderImpl;

class DrawTextManager
{
public:
    class TextParams
    {
    public:
        TextParams();

        unsigned char m_size[40];  // 0x00
    };
};

class DrawTextManagerImpl
{
public:
    DrawTextManagerImpl();

    Ptr<Render::TreeRoot> pRootNode;                        // 0x00
    Ptr<StateBagImpl> pStateBag;                            // 0x08
    Ptr<MovieDef> pMovieDef;                                // 0x10
    Ptr<Render::Text::Allocator> pTextAllocator;            // 0x18
    Ptr<FontManager> pFontManager;                          // 0x20
    Ptr<FontManagerStates> pFontStates;                     // 0x28
    Ptr<ResourceWeakLib> pWeakLib;                          // 0x30
    DrawTextManager::TextParams DefaultTextParams;          // 0x38
    Ptr<LoaderImpl> pLoaderImpl;                            // 0x60
    unsigned char RTFlags;                                  // 0x68
    Render::ContextImpl::Context RenderContext;             // 0x70
    Render::ContextImpl::DisplayHandle<Render::TreeRoot> DispHandle;  // 0x180
};

}  // namespace GFx
}  // namespace Scaleform

// The heap the render context allocates through.
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::GFx::DrawTextManagerImpl::DrawTextManagerImpl()
    : pRootNode(0),
      pStateBag(0),
      pMovieDef(0),
      pTextAllocator(0),
      pFontManager(0),
      pFontStates(0),
      pWeakLib(0),
      DefaultTextParams(),
      pLoaderImpl(0),
      RTFlags(0),
      RenderContext(Scaleform_Memory_pGlobalHeap),
      DispHandle(0)
{
}
}   // namespace ns_Scaleform_GFx_DrawTextManagerImpl_ctor

// @f4 0x1422ea870  Scaleform/gfx/GFx_DrawText.cpp:629
namespace ns_Scaleform_GFx_DrawTextManager_TextParams_ctor {
namespace Scaleform {

class String {
public:
    void* pData;

    String();
    void operator=(const char* str);
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };

    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }
};

} // namespace Render

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left = 0,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };
    enum VAlignment {
        VAlign_Top = 0,
        VAlign_Center = 1,
        VAlign_Bottom = 2
    };
    enum FontStyle {
        Normal = 0,
        Bold = 1,
        Italic = 2,
        BoldItalic = 3
    };
};

class DrawTextManager {
public:
    struct TextParams {
        Scaleform::Render::Color TextColor;
        Scaleform::GFx::DrawText::Alignment HAlignment;
        Scaleform::GFx::DrawText::VAlignment VAlignment;
        Scaleform::GFx::DrawText::FontStyle FontStyle;
        float FontSize;
        Scaleform::String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;

        TextParams();
    };
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ea870
Scaleform::GFx::DrawTextManager::TextParams::TextParams()
{
    TextColor = Scaleform::Render::Color(0, 0, 0, 255);
    HAlignment = Scaleform::GFx::DrawText::Align_Left;
    VAlignment = Scaleform::GFx::DrawText::VAlign_Top;
    FontStyle = Scaleform::GFx::DrawText::Normal;
    FontSize = 12.0f;
    FontName = "Times New Roman";
    Underline = false;
    Multiline = true;
    WordWrap = true;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_TextParams_ctor

// @f4 0x1422ea930  Scaleform/gfx/GFx_DrawText.cpp:368
namespace ns_Scaleform_GFx_DrawTextImpl_dtor {
extern uint8_t Scaleform_GFx_DrawTextImpl_vftable[];
extern uint8_t Scaleform_GFx_DrawText_vftable[];

void Scaleform_RefCountNTSImplCore_dtor(void* obj);
void Scaleform_RefCountNTSImpl_Release(void* obj);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* obj);
void Scaleform_Render_TreeContainer_Remove(void* container, uint64_t depth, uint64_t flags);

namespace Scaleform {
namespace GFx {

class DrawTextImpl {
public:
    virtual ~DrawTextImpl();

    uint8_t pad08[0x8];
    void* pDrawTextCtxt;
    void* pTextNode;
    void* pHeap;
};

uint32_t Scaleform_GFx_DrawTextImpl_GetDepth(const DrawTextImpl* obj);

// src: PC_PDB_2019 0x1422ea930
DrawTextImpl::~DrawTextImpl()
{
    *reinterpret_cast<void**>(this) = Scaleform_GFx_DrawTextImpl_vftable;
    uint32_t depth = Scaleform_GFx_DrawTextImpl_GetDepth(this);
    if (depth != 0xFFFFFFFFu) {
        void* context = pDrawTextCtxt;
        void* container = *reinterpret_cast<void**>(static_cast<uint8_t*>(context) + 0x18);
        Scaleform_Render_TreeContainer_Remove(*reinterpret_cast<void**>(container), depth, 1u);
    }
    void* node = pTextNode;
    if (node) {
        if (--*reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8) == 0) {
            Scaleform_Render_ContextImpl_Entry_destroyHelper(node);
        }
    }
    void* context = pDrawTextCtxt;
    if (context) {
        Scaleform_RefCountNTSImpl_Release(context);
    }
    *reinterpret_cast<void**>(this) = Scaleform_GFx_DrawText_vftable;
    Scaleform_RefCountNTSImplCore_dtor(this);
}

}
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_dtor

// @f4 0x1422ea9a0  Scaleform/gfx/GFx_DrawText.cpp:608
namespace ns_Scaleform_GFx_DrawTextManager_dtor {
struct DrawTextManager;
struct Object2;
struct MemoryHeap;

struct DrawTextManager
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    MemoryHeap* m20; // +0x20
};

struct Object2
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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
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
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_DrawTextManager_vftable_RefCountBaseNTS[];
extern unsigned char Scaleform_GFx_DrawTextManager_vftable_StateBag[];
void Scaleform_RefCountNTSImplCore_dtor(DrawTextManager*);
void Scaleform_GFx_DrawTextManagerImpl_dtor(void*);

void Scaleform_GFx_DrawTextManager_dtor(DrawTextManager* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = Scaleform_GFx_DrawTextManager_vftable_RefCountBaseNTS;
    apArg1->m10 = Scaleform_GFx_DrawTextManager_vftable_StateBag;
    if (value != 0)
    {
        Scaleform_GFx_DrawTextManagerImpl_dtor(value);
        Scaleform_Memory_pGlobalHeap->Free(value);
    }
    apArg1->m20->Release();
    apArg1->m10 = Scaleform_GFx_StateBag_vftable;
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_dtor

// @f4 0x1422eaa10  Scaleform/gfx/GFx_DrawText.cpp:53
namespace ns_Scaleform_GFx_DrawTextManagerImpl_dtor {
namespace Scaleform
{
	// Memory heap; only the free slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void Slot10() throw();
		virtual void Slot11() throw();
		virtual void Free(void* p) throw();
	};
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	// Thread-safe reference count with a virtual destructor.
	class RefCountVImpl
	{
	public:
		// Scaleform::RefCountVImpl::Release
		void Scaleform_RefCountImpl_Release() throw();

		void Release()
		{
			Scaleform_RefCountImpl_Release();
		}
	};

	// Reference count for objects used from one thread.
	class RefCountNTSImpl
	{
	public:
		// Scaleform::RefCountNTSImpl::Release
		void Scaleform_RefCountNTSImpl_Release() throw();

		void Release()
		{
			Scaleform_RefCountNTSImpl_Release();
		}
	};

	template <class T>
	class Ptr
	{
	public:
		T* pObject;

		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}

		void Clear()
		{
			if (pObject)
				pObject->Release();
			pObject = 0;
		}
	};

	// Reference-counted string; the low two bits of the data pointer hold the heap type.
	class String
	{
	public:
		struct DataDesc
		{
			unsigned __int64 Size;	// 00
			long RefCount;			// 08
		};

		unsigned __int64 HeapTypeBits;

		DataDesc* GetData() const
		{
			return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
		}

		~String()
		{
			DataDesc* data = GetData();
			if (_InterlockedDecrement(&data->RefCount) == 0)
				Scaleform_Memory_pGlobalHeap->Free(data);
		}
	};

	namespace Render
	{
		namespace ContextImpl
		{
			// Node shared with the render thread.
			class Entry
			{
			public:
				void* pContext;				// 00
				unsigned __int64 RefCount;	// 08

				// Scaleform::Render::ContextImpl::Entry::destroyHelper
				void Scaleform_Render_ContextImpl_Entry_destroyHelper() throw();

				void Release()
				{
					if (--RefCount == 0)
						Scaleform_Render_ContextImpl_Entry_destroyHelper();
				}
			};

			class Context
			{
			public:
				unsigned __int64 State[0x110 / 8];

				// Scaleform::Render::ContextImpl::Context::Shutdown
				void Shutdown(bool waitFlag) throw();
				// Scaleform::Render::ContextImpl::Context::~Context
				void Scaleform_Render_ContextImpl_Context_dtor() throw();
			};

			// Shared handle data of a render-thread object.
			class HandleData : public RefCountVImpl
			{
			};

			class RTHandle
			{
			public:
				HandleData* pData;

				void Clear()
				{
					if (pData)
						pData->Release();
					pData = 0;
				}

				// Scaleform::Render::ContextImpl::RTHandle::~RTHandle
				void Scaleform_Render_ContextImpl_RTHandle_dtor() throw();
			};
		}

		class TreeRoot : public ContextImpl::Entry
		{
		};

		namespace Text
		{
			class Allocator : public RefCountNTSImpl
			{
			};
		}
	}

	namespace GFx
	{
		class StateBagImpl : public RefCountVImpl
		{
		};

		// Movie definition; released as a Resource.
		class MovieDef
		{
		public:
			// Scaleform::GFx::Resource::Release
			void Scaleform_GFx_Resource_Release() throw();

			void Release()
			{
				Scaleform_GFx_Resource_Release();
			}
		};

		class FontManager : public RefCountVImpl
		{
		};

		class FontManagerStates : public RefCountNTSImpl
		{
		};

		class ResourceWeakLib : public RefCountVImpl
		{
		};

		class LoaderImpl : public RefCountVImpl
		{
		};

		// Text formatting used when a call gives none.
		struct TextParams
		{
			unsigned TextColor;		// 00
			int HAlignment;			// 04
			int VAlignment;			// 08
			int FontStyle;			// 0C
			float FontSize;			// 10
			char pad14[0x04];
			String FontName;		// 18
			bool Underline;			// 20
			bool Multiline;			// 21
			bool WordWrap;			// 22
			int Leading;			// 24
		};

		class DrawTextManagerImpl
		{
		public:
			Ptr<Render::TreeRoot> pRootNode;				// 000
			Ptr<StateBagImpl> pStateBag;					// 008
			Ptr<MovieDef> pMovieDef;						// 010
			Ptr<Render::Text::Allocator> pTextAllocator;	// 018
			Ptr<FontManager> pFontManager;					// 020
			Ptr<FontManagerStates> pFontStates;				// 028
			Ptr<ResourceWeakLib> pWeakLib;					// 030
			TextParams DefaultTextParams;					// 038
			Ptr<LoaderImpl> pLoaderImpl;					// 060
			unsigned char RTFlags;							// 068
			Render::ContextImpl::Context RenderContext;		// 070
			Render::ContextImpl::RTHandle DispHandle;		// 180

			~DrawTextManagerImpl() throw();
		};
	}
}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422eaa10
DrawTextManagerImpl::~DrawTextManagerImpl() throw()
{
	DispHandle.Clear();
	pRootNode.Clear();
	RenderContext.Shutdown(true);
	DispHandle.Scaleform_Render_ContextImpl_RTHandle_dtor();
	RenderContext.Scaleform_Render_ContextImpl_Context_dtor();
}
}   // namespace ns_Scaleform_GFx_DrawTextManagerImpl_dtor

// @f4 0x1422eabc0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_DrawText {
// src: PC_PDB_2019 0x1422eabc0
namespace Scaleform
{
	namespace GFx
	{
		class ResourceWeakLib;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ResourceWeakLib>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ResourceWeakLib_operator_assign_GFx_DrawText

// @f4 0x1422eac00  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TreeText_operator_assign {
// Scaleform::Ptr<Scaleform::Render::TreeText> const& Scaleform::Ptr<Scaleform::Render::TreeText>::operator=(Scaleform::Render::TreeText& src)
// src: PC_PDB_2019 0x1422eac00
namespace Scaleform { namespace Render {

class ContextImpl
{
public:
    class Entry
    {
    public:
        void* pad;
        __int64 RefCount;
        void Release()
        {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    };
};

class TreeText : public ContextImpl::Entry
{
};

}

struct LocalPtr
{
    Render::TreeText* pObject;
    const LocalPtr& Scaleform_Ptr_Scaleform_Render_TreeText_operator_assign(Render::TreeText& src);
};

const LocalPtr& LocalPtr::Scaleform_Ptr_Scaleform_Render_TreeText_operator_assign(Render::TreeText& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}

}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TreeText_operator_assign

// @f4 0x1422eac50
namespace ns_Scaleform_GFx_DrawTextManager_TextParams_operator_assign {
namespace Scaleform {

class String {
public:
    void operator=(const String& src);

    void* pData;
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };
};

}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManager {
public:
    struct TextParams {
        TextParams& operator=(const TextParams& other);

        Render::Color TextColor;           // 00
        DrawText::Alignment HAlignment;    // 04
        DrawText::VAlignment VAlignment;   // 08
        DrawText::FontStyle FontStyle;     // 0C
        float FontSize;                    // 10
        String FontName;                   // 18
        bool Underline;                    // 20
        bool Multiline;                    // 21
        bool WordWrap;                     // 22
    };
};

// src: PC_PDB_2019 0x1422eac50
DrawTextManager::TextParams& DrawTextManager::TextParams::operator=(const TextParams& other)
{
    TextColor = other.TextColor;
    HAlignment = other.HAlignment;
    VAlignment = other.VAlignment;
    FontStyle = other.FontStyle;
    FontSize = other.FontSize;
    FontName = other.FontName;
    Underline = other.Underline;
    Multiline = other.Multiline;
    WordWrap = other.WordWrap;
    return *this;
}

}
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_TextParams_operator_assign

// @f4 0x1422eacd0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawText {
struct MemoryHeap;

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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawText(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawText

// @f4 0x1422ead10
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawTextManager {
struct MemoryHeap;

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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawTextManager(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_DrawTextManager

// @f4 0x1422ead50
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_325 {
struct MemoryHeap;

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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_325(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_325

// @f4 0x1422ead90
namespace ns_Scaleform_GFx_DrawText_scalar_deleting_dtor {
struct DrawText;
struct MemoryHeap;

struct DrawText
{
    void* m0; // +0x0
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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_DrawText_vftable[];
void Scaleform_RefCountNTSImplCore_dtor(DrawText*, int);

void* Scaleform_GFx_DrawText_scalar_deleting_dtor(DrawText* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_DrawText_vftable;
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawText_scalar_deleting_dtor

// @f4 0x1422eade0
namespace ns_Scaleform_GFx_DrawTextImpl_scalar_deleting_dtor {
struct MemoryHeap;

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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_DrawTextImpl_dtor(void*, int);

void* Scaleform_GFx_DrawTextImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DrawTextImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_scalar_deleting_dtor

// @f4 0x1422eae20
namespace ns_Scaleform_GFx_DrawTextManager_scalar_deleting_dtor {
struct MemoryHeap;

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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_DrawTextManager_dtor(void*, int);

void* Scaleform_GFx_DrawTextManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DrawTextManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_scalar_deleting_dtor

// @f4 0x1422eae60
namespace ns_Scaleform_GFx_DrawTextManagerImpl_scalar_deleting_dtor {
struct MemoryHeap;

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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_DrawTextManagerImpl_dtor(void*, int);

void* Scaleform_GFx_DrawTextManagerImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_DrawTextManagerImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_DrawTextManagerImpl_scalar_deleting_dtor

// @f4 0x1422eaea0  Scaleform/gfx/GFx_DrawText.cpp:977
extern void Scaleform_Render_ContextImpl_Context_Capture(uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Context_HasChanges(uint64_t);

void Scaleform_GFx_DrawTextManager_Capture(int64_t self,char onChangeOnly)
{
  char hasChanges;

  if (onChangeOnly != '\0') {
    hasChanges = (char)Scaleform_Render_ContextImpl_Context_HasChanges((uint64_t)(*(int64_t *)(self + 0x18) + 0x70));
    if (hasChanges == '\0') {
      return;
    }
  }
  Scaleform_Render_ContextImpl_Context_Capture((uint64_t)(*(int64_t *)(self + 0x18) + 0x70));
  return;
}

// @f4 0x1422eafc0  Scaleform/gfx/GFx_DrawText.cpp:314
namespace ns_Scaleform_GFx_DrawTextImpl_ClearFilters {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_ClearFilters(void*);

void Scaleform_GFx_DrawTextImpl_ClearFilters(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_ClearFilters(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_ClearFilters

// @f4 0x1422eafd0  Scaleform/kernel/SF_MemoryHeap.h:368
namespace ns_Scaleform_MemoryHeap_CreateHeap {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve), Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId, Arena;
    };
    virtual ~MemoryHeap();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    MemoryHeap* CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena);
};
}

// src: PC_PDB_2019 0x1422eafd0
Scaleform::MemoryHeap* Scaleform::MemoryHeap::CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena) {
    HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
    return CreateHeap(name, desc);
}
}   // namespace ns_Scaleform_MemoryHeap_CreateHeap

// @f4 0x1422eb120  Scaleform/gfx/GFx_DrawText.cpp:761
namespace ns_Scaleform_GFx_DrawTextManager_CreateHtmlText_char {
struct DrawTextImpl;
typedef DrawTextImpl DrawText;
class DrawTextManager;
struct TextParams;
struct TreeContainer;
class MemoryHeap;

namespace Render
{
template <class T>
struct Rect
{
    uint8_t data[sizeof(T) * 4];
};
}

extern "C" DrawTextImpl* Scaleform_GFx_DrawTextImpl_ctor(void* allocation, DrawTextManager* manager);
extern "C" void* Scaleform_Render_TreeText_GetDocView(void* node);
extern "C" void Scaleform_GFx_DrawTextManager_SetTextParams(DrawTextManager* manager, void* docView, const TextParams* params, const void* textFormat, const void* paragraphFormat);
extern "C" bool Scaleform_Render_TreeContainer_Add(TreeContainer* container, void* node);
extern "C" bool Scaleform_Render_TreeContainer_Insert(TreeContainer* container, uint64_t depth, void* node);


class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

struct TextParams
{
    uint8_t data[1];
};

struct TreeContainer
{
    uint8_t data[1];
};

struct DrawTextImpl
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void SetText(const char* text, uint64_t length);
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void SetViewRect(const Render::Rect<float>& viewRect);

    uint8_t base[0x10];
    void* pNode;
    uint8_t tail[0x8];
};

struct DrawTextManagerImpl
{
    TreeContainer* pRoot;
    uint8_t pad[0x30];
    TextParams defaultParams;
};

class DrawTextManager
{
public:
    DrawText* CreateHtmlText(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth);

private:
    uint8_t base[0x18];
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

DrawText* DrawTextManager::CreateHtmlText(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth)
{
    void* allocation = pHeap->Alloc(sizeof(DrawTextImpl), 0);
    DrawTextImpl* ptext = allocation ? Scaleform_GFx_DrawTextImpl_ctor(allocation, this) : 0;
    ptext->SetViewRect(viewRect);
    if (ptxtParams == 0)
        ptxtParams = &pImpl->defaultParams;
    void* docView = Scaleform_Render_TreeText_GetDocView(ptext->pNode);
    Scaleform_GFx_DrawTextManager_SetTextParams(this, docView, ptxtParams, 0, 0);
    ptext->SetText(putf8Str, (uint64_t)-1);
    if (depth == 0xffffffffu)
        Scaleform_Render_TreeContainer_Add(pImpl->pRoot, ptext->pNode);
    else
        Scaleform_Render_TreeContainer_Insert(pImpl->pRoot, depth, ptext->pNode);
    return ptext;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_CreateHtmlText_char

// @f4 0x1422eb550  Scaleform/gfx/GFx_DrawText.cpp:722
namespace ns_Scaleform_GFx_DrawTextManager_CreateText_char {
struct DrawTextManager;
struct MemoryHeap;
struct Object3;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18;
    MemoryHeap* m20;

    Object3* Scaleform_GFx_DrawTextManager_CreateText_char(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth);
};

struct MemoryHeap
{
    virtual void vf1();
    virtual void vf0() throw();
    virtual void vf3();
    virtual void vf2();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf4();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(unsigned int, int32_t);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, __int64);
    virtual void GetText();
    virtual void vf6();
    virtual void vf8();
    virtual void vf5();
    virtual void GetHtmlText();
    virtual void SetColor();
    virtual void SetFont();
    virtual void SetFontSize();
    virtual void SetLetterSpacing();
    virtual void SetFontStyle();
    virtual void SetUnderline();
    virtual void SetMultiline();
    virtual void IsMultiline();
    virtual void SetWordWrap();
    virtual void IsWordWrap();
    virtual void* SetRect(void*);
    uint8_t pad8[0x10];
    void* __restrict m18;
};

struct DrawTextManagerImpl
{
    void* __restrict m0;
    uint8_t pad8[0x30];
    bool m38;
};

void* Scaleform_Render_TreeContainer_Add(void*, void*);
void* Scaleform_Render_TreeContainer_Insert(void*, uint64_t, void*);
Object3* Scaleform_GFx_DrawTextImpl_ctor(void*, void*);
void* Scaleform_GFx_DrawTextManager_SetTextParams(void*, void*, void*, int32_t, __int64);
void* Scaleform_Render_TreeText_GetDocView(void*);

Object3* DrawTextManager::Scaleform_GFx_DrawTextManager_CreateText_char(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth)
{
    void* result = m20->vf10(0x28, 0);
    Object3* value4;
    if (result != nullptr)
    {
        value4 = Scaleform_GFx_DrawTextImpl_ctor(result, this);
    }
    else
    {
        value4 = 0;
    }
    value4->SetRect(viewRect);
    value4->vf3(putf8Str, -1);
    if (ptxtParams == 0)
    {
        ptxtParams = &m18->m38;
    }
    Scaleform_GFx_DrawTextManager_SetTextParams(this, Scaleform_Render_TreeText_GetDocView(value4->m18), ptxtParams, 0, 0);
    if (depth == -1)
    {
        Scaleform_Render_TreeContainer_Add(m18->m0, value4->m18);
    }
    else
    {
        Scaleform_Render_TreeContainer_Insert(m18->m0, depth, value4->m18);
    }
    return value4;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_CreateText_char

// @f4 0x1422eb730  Scaleform/gfx/GFx_DrawText.cpp:717
namespace ns_Scaleform_GFx_DrawTextManager_CreateText {
struct MemoryHeap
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
    virtual void* unk50(uint32_t size, uint32_t alignment);
};

struct DrawTextManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    MemoryHeap* allocator;
    void CreateText();
};

void Scaleform_GFx_DrawTextImpl_ctor(void* memory, DrawTextManager* object);

void DrawTextManager::CreateText()
{
    void* memory = allocator->unk50(0x28, 0);
    if (memory != 0)
        Scaleform_GFx_DrawTextImpl_ctor(memory, this);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_CreateText

// @f4 0x1422eb7b0  Scaleform/gfx/GFx_DrawText.cpp:301
namespace ns_Scaleform_GFx_DrawTextImpl_GetAAMode {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetAAMode(void*);

void Scaleform_GFx_DrawTextImpl_GetAAMode(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_GetAAMode(apArg1->m18);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetAAMode

// @f4 0x1422eb7c0  Scaleform/gfx/GFx_DrawText.cpp:229
namespace ns_Scaleform_GFx_DrawTextImpl_GetAlignment {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_GetAlignment(void*);

void Scaleform_GFx_DrawTextImpl_GetAlignment(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_GetAlignment(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetAlignment

// @f4 0x1422eb7d0  Scaleform/gfx/GFx_DrawText.cpp:252
namespace ns_Scaleform_GFx_DrawTextImpl_GetBackgroundColor {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetBackgroundColor(void*, void*);

void* Scaleform_GFx_DrawTextImpl_GetBackgroundColor(Object* apArg1, void* apArg2)
{
    Scaleform_Render_TreeText_GetBackgroundColor(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetBackgroundColor

// @f4 0x1422eb7f0  Scaleform/gfx/GFx_DrawText.cpp:246
namespace ns_Scaleform_GFx_DrawTextImpl_GetBorderColor {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetBorderColor(void*, void*);

void* Scaleform_GFx_DrawTextImpl_GetBorderColor(Object* apArg1, void* apArg2)
{
    Scaleform_Render_TreeText_GetBorderColor(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetBorderColor

// @f4 0x1422eb810  Scaleform/gfx/GFx_DrawText.cpp:175
namespace ns_Scaleform_GFx_DrawTextImpl_GetCxform {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x50];
    uint8_t payload[1];
};

struct DrawTextImpl {
    uint8_t unk00[0x18];
    void* block;
};

uint8_t* Scaleform_GFx_DrawTextImpl_GetCxform(DrawTextImpl* holder)
{
    uintptr_t address = (uintptr_t)holder->block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    return owner->payload;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetCxform

// @f4 0x1422eb850  Scaleform/gfx/GFx_DrawText.cpp:648
namespace ns_Scaleform_GFx_DrawTextManager_GetDefaultTextParams {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18; // +0x18
    void* GetDefaultTextParams();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* DrawTextManager::GetDefaultTextParams()
{
    return &m18->m38;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_GetDefaultTextParams

// @f4 0x1422eb860  Scaleform/gfx/GFx_DrawText.cpp:328
namespace ns_Scaleform_GFx_DrawTextImpl_GetDepth {
// src: PC_PDB_2019 0x1422eb860 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        class TreeNode;

        // src: PDB 1.10.155 (class, members pNodes, pData, ArrayData; GetSize, GetAt)
        class TreeNodeArray
        {
        public:
            struct ArrayData
            {
                int RefCount;
                size_t Size;
                TreeNode* pNodes[2];
            };

            union
            {
                TreeNode* pNodes[2];
                size_t pData[2];
            };

            static bool hasArrayDataBit(size_t data) { return (data & 1) != 0; }
            static ArrayData* toArrayData(size_t data) { return (ArrayData*)(data & ~(size_t)1); }

            bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
            ArrayData* getArrayData() const { return toArrayData(pData[0]); }

            size_t GetSize() const
            {
                if (!pNodes[0])
                    return 0;
                if (hasArrayData())
                    return getArrayData()->Size;
                return pNodes[1] ? 2 : 1;
            }

            TreeNode* GetAt(size_t index) const
            {
                TreeNode* const* nodes;
                if (hasArrayData())
                {
                    ArrayData* data = getArrayData();
                    nodes = data->pNodes;
                }
                else
                {
                    nodes = pNodes;
                }
                return nodes[index];
            }
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class)
            class EntryData
            {
            public:
                unsigned char unknown000[0x90];
            };

            struct SnapshotPage
            {
                unsigned char unknown000[0x28];
                EntryData* pData[72];
            };

            struct EntryPage;

            // src: PDB 1.10.155 (class)
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

                unsigned char unknown000[0x38];
            };

            struct EntryPage
            {
                unsigned char unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                unsigned char unknown028[0x10];
                Entry Entries[72];
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const
            {
                EntryPage* page = (EntryPage*)(((size_t)this) & ~(size_t)0xfff);
                unsigned index = unsigned(this - &page->Entries[0]);
                return page->pSnapshotPage->pData[index];
            }
        }

        // src: PDB 1.10.155 (class, base Entry)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode, nested NodeData with Children, GetReadOnlyData, GetAt, GetSize)
        class TreeContainer : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                TreeNodeArray Children;
            };

            const NodeData* GetReadOnlyData() const
            {
                return static_cast<const NodeData*>(GetReadOnlyDataBase());
            }

            TreeNode* GetAt(size_t index) const { return GetReadOnlyData()->Children.GetAt(index); }
            size_t GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
        };

        // src: PDB 1.10.155 (class, base TreeContainer)
        class TreeRoot : public TreeContainer
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode)
        class TreeText : public TreeNode
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, member pRootNode)
        class DrawTextManagerImpl
        {
        public:
            Render::TreeRoot* pRootNode;
        };

        // src: PDB 1.10.155 (class, member pImpl)
        class DrawTextManager
        {
        public:
            unsigned char unknown000[0x18];
            DrawTextManagerImpl* pImpl;
        };

        // src: PDB 1.10.155 (class, members pDrawTextCtxt, pTextNode; GetDepth)
        class DrawTextImpl
        {
        public:
            virtual unsigned GetDepth() const;

            unsigned char unknown008[8];
            DrawTextManager* pDrawTextCtxt;
            Render::TreeText* pTextNode;
        };

        unsigned DrawTextImpl::GetDepth() const
        {
            size_t n = pDrawTextCtxt->pImpl->pRootNode->GetSize();
            for (size_t i = 0; i < n; ++i)
            {
                if (pDrawTextCtxt->pImpl->pRootNode->GetAt(i) == pTextNode)
                    return unsigned(i);
            }
            return ~0u;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetDepth

// @f4 0x1422eb960  Scaleform/gfx/GFx_DrawText.cpp:988
namespace ns_Scaleform_GFx_DrawTextManager_GetDisplayHandle {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* pImpl; // +0x18
    void* GetDisplayHandle();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x180];
    unsigned char m180; // +0x180
};


void* DrawTextManager::GetDisplayHandle()
{
    return &pImpl->m180;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_GetDisplayHandle

// @f4 0x1422eb970  Scaleform/gfx/GFx_DrawText.cpp:350
namespace ns_Scaleform_GFx_DrawTextImpl_GetDocView {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
    void GetDocView();
};

void Scaleform_Render_TreeText_GetDocView(void*);

void DrawTextImpl::GetDocView()
{
    Scaleform_Render_TreeText_GetDocView(pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetDocView

// @f4 0x1422eb980  Scaleform/kernel/SF_MemoryHeap.h:382
namespace ns_Scaleform_MemoryHeap_GetFlags {
// src: PC_PDB_2019 0x1422eb980
namespace Scaleform {
class MemoryHeap {
public:
    unsigned int GetFlags() const;
};
}

unsigned int Scaleform::MemoryHeap::GetFlags() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace ns_Scaleform_MemoryHeap_GetFlags

// @f4 0x1422eb990  Scaleform/gfx/GFx_DrawText.cpp:945
namespace ns_Scaleform_GFx_DrawTextManager_GetFontManager {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* pImpl; // +0x18
    void* GetFontManager();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* DrawTextManager::GetFontManager()
{
    return pImpl->m20;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_GetFontManager

// @f4 0x1422eb9a0  Scaleform/gfx/GFx_DrawText.cpp:950
namespace ns_Scaleform_GFx_DrawTextManager_GetFontManagerStates {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18; // +0x18
    void* GetFontManagerStates();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* DrawTextManager::GetFontManagerStates()
{
    return m18->m28;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_GetFontManagerStates

// @f4 0x1422eb9b0  Scaleform/gfx/GFx_Loader.h:1390
namespace ns_Scaleform_GFx_StateBag_GetFontProvider {
struct StateBag;
struct Object2;

struct StateBag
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


void* Scaleform_GFx_StateBag_GetFontProvider(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x16);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetFontProvider

// @f4 0x1422eb9d0  Scaleform/gfx/GFx_DrawText.cpp:142
namespace ns_Scaleform_GFx_DrawTextImpl_GetHtmlText {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetHtmlText(void*, void*);

void* Scaleform_GFx_DrawTextImpl_GetHtmlText(Object* apArg1, void* apArg2)
{
    Scaleform_Render_TreeText_GetHtmlText(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetHtmlText

// @f4 0x1422ebf60  Scaleform/gfx/GFx_DrawText.cpp:163
namespace ns_Scaleform_GFx_DrawTextImpl_GetMatrix {
struct Matrix2F {
    float M[2][4];
};

struct NodeData {
    char pad00[0x10];
    Matrix2F Mat; // +0x10
};

struct DataTable {
    char pad00[0x28];
    NodeData* Items[1]; // +0x28
};

struct Page {
    char pad00[0x20];
    DataTable* pTable; // +0x20
    char pad28[0x10];
    char Nodes[1]; // +0x38
};

struct TreeText {
    char pad00[0x38];

    const NodeData* GetReadOnlyData() const {
        unsigned __int64 addr = reinterpret_cast<unsigned __int64>(this);
        Page* page = reinterpret_cast<Page*>(addr & ~static_cast<unsigned __int64>(0xFFF));
        unsigned int idx = static_cast<unsigned int>((reinterpret_cast<const char*>(this) - page->Nodes) / static_cast<__int64>(sizeof(TreeText)));
        return page->pTable->Items[idx];
    }
};

class DrawTextImpl {
public:
    char pad00[0x18];
    TreeText* pNode; // +0x18

    Matrix2F GetMatrix() const;
};

Matrix2F DrawTextImpl::GetMatrix() const {
    const Matrix2F& src = pNode->GetReadOnlyData()->Mat;
    Matrix2F m;
    m.M[0][0] = src.M[0][0];
    m.M[0][1] = src.M[0][1];
    m.M[0][2] = src.M[0][2];
    m.M[0][3] = src.M[0][3] * 0.05f;
    m.M[1][0] = src.M[1][0];
    m.M[1][1] = src.M[1][1];
    m.M[1][2] = src.M[1][2];
    m.M[1][3] = src.M[1][3] * 0.05f;
    return m;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetMatrix

// @f4 0x1422ec090  Scaleform/gfx/GFx_DrawText.cpp:935
namespace ns_Scaleform_GFx_DrawTextManager_GetStateBagImpl {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DrawTextManager;

class StateBag
{
public:
    virtual void unknown000();
};

class DrawTextManagerImpl
{
public:
    uint8_t unknown000[8];
    DrawTextManager* manager;
};

class ObjectBase
{
public:
    virtual void unknown000();
    DrawTextManagerImpl* pImpl;
};

class DrawTextManager : public ObjectBase, public StateBag
{
public:
    uint8_t unknown018[0x10];
};

}
}

Scaleform::GFx::StateBag* Scaleform_GFx_DrawTextManager_GetStateBagImpl(const Scaleform::GFx::DrawTextManager* object)
{
    Scaleform::GFx::DrawTextManager* manager = object->pImpl->manager;
    if (manager != NULL)
        return manager;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_GetStateBagImpl

// @f4 0x1422ec0b0  Scaleform/gfx/GFx_DrawText.cpp:107
namespace ns_Scaleform_GFx_DrawTextImpl_GetText {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetText(void*, void*);

void* Scaleform_GFx_DrawTextImpl_GetText(Object* apArg1, void* apArg2)
{
    Scaleform_Render_TreeText_GetText(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetText

// @f4 0x1422ec600  Scaleform/gfx/GFx_DrawText.cpp:238
namespace ns_Scaleform_GFx_DrawTextImpl_GetVAlignment {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_GetVAlignment(void*);

void Scaleform_GFx_DrawTextImpl_GetVAlignment(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_GetVAlignment(apArg1->m18);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetVAlignment

// @f4 0x1422ec610  Scaleform/gfx/GFx_DrawText.cpp:624
namespace ns_Scaleform_GFx_DrawTextManager_IsBeginDisplayInvokedFlagSet {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* pImpl; // +0x18
    int IsBeginDisplayInvokedFlagSet();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


int DrawTextManager::IsBeginDisplayInvokedFlagSet()
{
    return pImpl->m68 & 1;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_IsBeginDisplayInvokedFlagSet

// @f4 0x1422ec620  Scaleform/gfx/GFx_DrawText.cpp:209
namespace ns_Scaleform_GFx_DrawTextImpl_IsMultiline {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_IsMultiline(void*);

void Scaleform_GFx_DrawTextImpl_IsMultiline(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_IsMultiline(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_IsMultiline

// @f4 0x1422ec630  Scaleform/gfx/GFx_DrawText.cpp:1003
namespace ns_Scaleform_GFx_DrawTextManager_IsShutdownRenderingComplete {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18; // +0x18
    void IsShutdownRenderingComplete();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void Scaleform_Render_ContextImpl_Context_IsShutdownComplete(void*);

void DrawTextManager::IsShutdownRenderingComplete()
{
    Scaleform_Render_ContextImpl_Context_IsShutdownComplete(&m18->m70);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_IsShutdownRenderingComplete

// @f4 0x1422ec640  Scaleform/gfx/GFx_DrawText.cpp:68
namespace ns_Scaleform_GFx_DrawTextManagerImpl_IsShutdownRenderingComplete {
struct DrawTextManagerImpl;

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    void IsShutdownRenderingComplete();
};

void Scaleform_Render_ContextImpl_Context_IsShutdownComplete(void*);

void DrawTextManagerImpl::IsShutdownRenderingComplete()
{
    Scaleform_Render_ContextImpl_Context_IsShutdownComplete(&m70);
}
}   // namespace ns_Scaleform_GFx_DrawTextManagerImpl_IsShutdownRenderingComplete

// @f4 0x1422ec650  Scaleform/gfx/GFx_DrawText.cpp:346
namespace ns_Scaleform_GFx_DrawTextImpl_IsVisible {
struct TreeText;

struct ChunkHeader
{
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable* table;
};

struct ChunkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TreeText* slots[1];
};

struct TreeText
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
};

struct DrawTextImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TreeText* node;
};

bool Scaleform_GFx_DrawTextImpl_IsVisible(DrawTextImpl* holder)
{
    TreeText* node = holder->node;
    uintptr_t address = (uintptr_t)node;
    ChunkHeader* chunk = (ChunkHeader*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    TreeText* entry = chunk->table->slots[(uint32_t)index];
    return (entry->flags0a & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_IsVisible

// @f4 0x1422ec6a0  Scaleform/gfx/GFx_DrawText.cpp:220
namespace ns_Scaleform_GFx_DrawTextImpl_IsWordWrap {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_IsWordWrap(void*);

void Scaleform_GFx_DrawTextImpl_IsWordWrap(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_IsWordWrap(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_IsWordWrap

// @f4 0x1422ec6b0  Scaleform/render/text/Text_DocView.h:407
namespace ns_Scaleform_Render_Text_DocView_ParseHtml_char {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int SID, class SizePolicy>
class ArrayDH;

namespace Render {
namespace Text {
class StyledText
{
public:
    struct HTMLImageTagInfo;
};
class StyleManagerBase;
class TextFormat;
class ParagraphFormat;

class DocView
{
public:
    void ParseHtml(const char* putf8Str, unsigned __int64 utf8Len, ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr, const StyleManagerBase* pstyleMgr, const TextFormat* defTxtFmt, const ParagraphFormat* defParaFmt);
};
}
}
}

void Scaleform_Render_Text_DocView_ParseHtml_char(void*, const char*, unsigned __int64, int, void*, const void*, const void*, const void*);

namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1422ec6b0
void DocView::ParseHtml(const char* putf8Str, unsigned __int64 utf8Len, ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr, const StyleManagerBase* pstyleMgr, const TextFormat* defTxtFmt, const ParagraphFormat* defParaFmt)
{
    Scaleform_Render_Text_DocView_ParseHtml_char(this, putf8Str, utf8Len, 0, pimgInfoArr, pstyleMgr, defTxtFmt, defParaFmt);
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_DocView_ParseHtml_char

// @f4 0x1422ecd40  Scaleform/gfx/GFx_DrawText.cpp:296
namespace ns_Scaleform_GFx_DrawTextImpl_SetAAMode {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetAAMode(void*);

void Scaleform_GFx_DrawTextImpl_SetAAMode(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetAAMode(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetAAMode

// @f4 0x1422ecd50  Scaleform/gfx/GFx_DrawText.cpp:225
namespace ns_Scaleform_GFx_DrawTextImpl_SetAlignment {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetAlignment(void*);

void Scaleform_GFx_DrawTextImpl_SetAlignment(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetAlignment(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetAlignment

// @f4 0x1422ecd60  Scaleform/gfx/GFx_DrawText.cpp:249
namespace ns_Scaleform_GFx_DrawTextImpl_SetBackgroundColor {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetBackgroundColor_Color(void*);

void Scaleform_GFx_DrawTextImpl_SetBackgroundColor(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetBackgroundColor_Color(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetBackgroundColor

// @f4 0x1422ecd70  Scaleform/gfx/GFx_DrawText.cpp:614
namespace ns_Scaleform_GFx_DrawTextManager_SetBeginDisplayInvokedFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

struct DrawTextManagerImpl
{
    uint8_t unknown000[0x68];
    uint8_t unknown068;
};

class DrawTextManager
{
public:
    uint8_t unknown000[0x18];
    DrawTextManagerImpl* pImpl;
};

}
}

void Scaleform_GFx_DrawTextManager_SetBeginDisplayInvokedFlag(Scaleform::GFx::DrawTextManager* object, bool v)
{
    Scaleform::GFx::DrawTextManagerImpl* impl = object->pImpl;
    if (v)
        impl->unknown068 |= 1;
    else
        impl->unknown068 &= 0xfe;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SetBeginDisplayInvokedFlag

// @f4 0x1422ecd90  Scaleform/gfx/GFx_DrawText.cpp:243
namespace ns_Scaleform_GFx_DrawTextImpl_SetBorderColor {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_SetBorderColor_Color(void*);

void Scaleform_GFx_DrawTextImpl_SetBorderColor(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetBorderColor_Color(apArg1->m18);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetBorderColor

// @f4 0x1422ecda0  Scaleform/gfx/GFx_DrawText.cpp:993
namespace ns_Scaleform_GFx_DrawTextManager_SetCaptureThread {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18; // +0x18
    void SetCaptureThread();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void Scaleform_Render_ContextImpl_Context_SetCaptureThreadId(void*);

void DrawTextManager::SetCaptureThread()
{
    Scaleform_Render_ContextImpl_Context_SetCaptureThreadId(&m18->m70);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SetCaptureThread

// @f4 0x1422ecdb0  Scaleform/gfx/GFx_DrawText.cpp:180
namespace ns_Scaleform_GFx_DrawTextImpl_SetColor {
struct Object;
struct DrawTextImpl;

struct Object
{
    int m0; // +0x0
};

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_Render_TreeText_SetColor(void*, void*);

void Scaleform_GFx_DrawTextImpl_SetColor(DrawTextImpl* apArg1, Object* c)
{
    int tmp;
    void* value = apArg1->m18;
    tmp = c->m0;
    Scaleform_Render_TreeText_SetColor(value, &tmp);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetColor

// @f4 0x1422ecdd0  Scaleform/gfx/GFx_DrawText.cpp:171
namespace ns_Scaleform_GFx_DrawTextImpl_SetCxform {
// src: PC_PDB_2019 0x1422ecdd0
namespace Scaleform {
namespace GFx { class DrawTextImpl; }
namespace Render {

// A color transform matrix: four rows of two factors.
class __declspec(align(16)) Cxform
{
public:
    float M[4][2];
};

namespace ContextImpl {

class Entry
{
public:
    virtual ~Entry();

    friend class GFx::DrawTextImpl;

protected:
    // Returns the entry's data block, made writable for the given tree node data type.
    class EntryData* getWritableData(unsigned type);
};

class EntryData
{
public:
    virtual ~EntryData();

private:
    unsigned char Padding[0x48];
};

} // ContextImpl

class TreeText : public ContextImpl::Entry
{
public:
    class Data : public ContextImpl::EntryData
    {
    public:
        // The text node's color transform.
        Cxform Cxform;
    };
};

} // Render

namespace GFx {

class DrawText
{
public:
    virtual void SetCxform(Render::Cxform const& cx);

protected:
    void* pContext;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetCxform(Render::Cxform const& cx);

protected:
    void*              pDrawTextCtxt;
    Render::TreeText*  pTextNode;
    void*              pHeap;
};

void DrawTextImpl::SetCxform(Render::Cxform const& cx)
{
    Render::TreeText::Data* pdata =
        (Render::TreeText::Data*)pTextNode->getWritableData(2);
    pdata->Cxform = cx;
}

} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetCxform

// @f4 0x1422ece00  Scaleform/gfx/GFx_DrawText.cpp:642
namespace ns_Scaleform_GFx_DrawTextManager_SetDefaultTextParams {
struct TextParams
{
    uint32_t TextColor;
    uint32_t HAlignment;
    uint32_t VAlignment;
    uint32_t FontStyle;
    uint32_t FontSize;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t Underline;
    uint8_t Multiline;
    uint8_t WordWrap;
};

struct DrawTextManagerImpl
{
    uint8_t unk00[0x38];
    uint32_t DefaultTextParams_TextColor;
    uint32_t DefaultTextParams_HAlignment;
    uint32_t DefaultTextParams_VAlignment;
    uint32_t DefaultTextParams_FontStyle;
    uint32_t DefaultTextParams_FontSize;
    uint8_t unk4c[0x50 - 0x4c];
    uint8_t unk50[0x58 - 0x50];
    uint8_t DefaultTextParams_Underline;
    uint8_t DefaultTextParams_Multiline;
    uint8_t DefaultTextParams_WordWrap;
};

struct DrawTextManager
{
    uint8_t unk00[0x18];
    DrawTextManagerImpl* target;
    void SetDefaultTextParams(const TextParams* source);
};

void Scaleform_String_operator_assign_SF_String(void* dest, const void* src);

void DrawTextManager::SetDefaultTextParams(const TextParams* params)
{
    DrawTextManagerImpl* target = this->target;
    target->DefaultTextParams_TextColor = params->TextColor;
    target->DefaultTextParams_HAlignment = params->HAlignment;
    target->DefaultTextParams_VAlignment = params->VAlignment;
    target->DefaultTextParams_FontStyle = params->FontStyle;
    target->DefaultTextParams_FontSize = params->FontSize;
    Scaleform_String_operator_assign_SF_String(target->unk50, &params->unk18);
    target->DefaultTextParams_Underline = params->Underline;
    target->DefaultTextParams_Multiline = params->Multiline;
    target->DefaultTextParams_WordWrap = params->WordWrap;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SetDefaultTextParams

// @f4 0x1422ece60  Scaleform/gfx/GFx_DrawText.cpp:319
namespace ns_Scaleform_GFx_DrawTextImpl_SetDepth {
namespace Scaleform {
namespace Render {

class TreeNode;

class TreeContainer
{
public:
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
    uintptr_t firstChildOrArray;
    TreeNode* secondChild;
};

struct ChildArray
{
    TreeNode** children;
    uint64_t count;
};

struct ContainerData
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
    uintptr_t firstChildOrArray;
    TreeNode* secondChild;
    uint64_t GetSize() const { if (!firstChildOrArray) return 0; if (firstChildOrArray & 1) return reinterpret_cast<const ChildArray*>(firstChildOrArray & ~uintptr_t(1))->count; return secondChild ? 2 : 1; }
};

struct NodePageData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ContainerData* containers[1];
};

struct NodePage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodePageData* data;
    uint64_t unk28;
    uint64_t unk30;
    struct RawNode
    {
        uint64_t f00;
        uint64_t f08;
        uint64_t f10;
        uint64_t f18;
        uint64_t f20;
        uint64_t f28;
        uint64_t f30;
    } nodes[1];
};

}

namespace GFx {

struct DrawTextManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Render::TreeContainer** root;
};

class DrawText
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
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
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual unsigned int GetDepth() const;
    virtual void SetDepth(unsigned int newDepth);

    uintptr_t refCount;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetDepth(unsigned int newDepth);

    DrawTextManager* pDrawTextCtxt;
    Render::TreeNode* pTextNode;
    void* pHeap;
};

}
}

uint64_t Scaleform_Render_TreeContainer_GetSize(Scaleform::Render::TreeContainer* container);
void Scaleform_Render_TreeContainer_Remove(Scaleform::Render::TreeContainer* container, uint64_t index, uint64_t count);
bool Scaleform_Render_TreeContainer_Insert(Scaleform::Render::TreeContainer* container, uint64_t index, Scaleform::Render::TreeNode* node);

// src: PC_PDB_2019 0x1422ece60
void Scaleform::GFx::DrawTextImpl::SetDepth(unsigned int newDepth)
{
    unsigned int oldDepth = GetDepth();

    Render::TreeContainer* container = *pDrawTextCtxt->root;
    const Render::NodePage* page = reinterpret_cast<const Render::NodePage*>(
        reinterpret_cast<uintptr_t>(container) & ~uintptr_t(0xFFF));
    unsigned int slot = static_cast<unsigned int>(
        reinterpret_cast<const Render::NodePage::RawNode*>(container) - page->nodes);
    const Render::ContainerData* data = page->data->containers[slot];

    if (newDepth > data->GetSize())
        newDepth = (unsigned int)Scaleform_Render_TreeContainer_GetSize(container);
    Scaleform_Render_TreeContainer_Remove(container, oldDepth, 1);
    Scaleform_Render_TreeContainer_Insert(*pDrawTextCtxt->root, newDepth, pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetDepth

// @f4 0x1422ecf40  Scaleform/gfx/GFx_DrawText.cpp:308
namespace ns_Scaleform_GFx_DrawTextImpl_SetFilters {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetFilters(void*);

void Scaleform_GFx_DrawTextImpl_SetFilters(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetFilters(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetFilters

// @f4 0x1422ecf50  Scaleform/gfx/GFx_DrawText.cpp:184
namespace ns_Scaleform_GFx_DrawTextImpl_SetFont {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetFont(void*);

void Scaleform_GFx_DrawTextImpl_SetFont(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetFont(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetFont

// @f4 0x1422ecf60  Scaleform/gfx/GFx_Loader.h:1389
namespace ns_Scaleform_GFx_StateBag_SetFontProvider {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetFontProvider(void* apArg2);
};


void StateBag::SetFontProvider(void* ptr)
{
    SetState(0x16, ptr);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetFontProvider

// @f4 0x1422ecf70  Scaleform/gfx/GFx_DrawText.cpp:188
namespace ns_Scaleform_GFx_DrawTextImpl_SetFontSize {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetFontSize(void*);

void Scaleform_GFx_DrawTextImpl_SetFontSize(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetFontSize(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetFontSize

// @f4 0x1422ecf80  Scaleform/gfx/GFx_DrawText.cpp:197
namespace ns_Scaleform_GFx_DrawTextImpl_SetFontStyle {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetFontStyle(void*);

void Scaleform_GFx_DrawTextImpl_SetFontStyle(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetFontStyle(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetFontStyle

// @f4 0x1422ecf90  Scaleform/gfx/GFx_DrawText.cpp:132
namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_String {
struct DrawTextManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t field20;
};

struct DrawTextImpl {
    uint64_t unk00;
    uint64_t unk08;
    DrawTextManager* pDrawTextCtxt;
    void* pTextNode;
};

struct String {
    uint64_t pData;
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct MemoryHeap {
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(uint64_t value);
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(DrawTextManager* obj);
void* Scaleform_String_GetLength(String* source);
void Scaleform_Render_TreeText_SetHtmlText_char(void* obj18, uint64_t length, void* value, Result* result);
void* Scaleform_Render_TreeText_GetDocView(void* obj18);
void Scaleform_GFx_DrawTextImpl_ProcessImageTags(void* value, DrawTextManager* obj10, Result* result);
void Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(uint64_t first, uint64_t second);

void Scaleform_GFx_DrawTextImpl_SetHtmlText_String(DrawTextImpl* context, String* str)
{
    Scaleform_GFx_DrawTextManager_CheckFontStatesChange(context->pDrawTextCtxt);

    void* obj18;
    uint64_t raw = str->pData;
    uint64_t extra = context->pDrawTextCtxt->field20;
    obj18 = context->pTextNode;

    Result imgInfoArr;
    imgInfoArr.unk00 = 0;
    imgInfoArr.unk08 = 0;
    imgInfoArr.unk18 = extra;
    imgInfoArr.unk10 = 0;

    uint64_t masked = raw & ~3ULL;
    void* value = Scaleform_String_GetLength(str);
    Scaleform_Render_TreeText_SetHtmlText_char(obj18, masked + 0xc, value, &imgInfoArr);

    if (imgInfoArr.unk08 != 0) {
        DrawTextManager* obj10 = context->pDrawTextCtxt;
        void* obj182 = Scaleform_Render_TreeText_GetDocView(context->pTextNode);
        Scaleform_GFx_DrawTextImpl_ProcessImageTags(obj182, obj10, &imgInfoArr);
    }

    Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(imgInfoArr.unk00, imgInfoArr.unk08);
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(imgInfoArr.unk00);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_String

// @f4 0x1422ed060  Scaleform/gfx/GFx_DrawText.cpp:112
namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_char {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct DrawTextImpl;
struct DrawTextManager;
struct MemoryHeap;

struct DrawTextImpl
{
    uint8_t pad0[0x10];
    DrawTextManager* pDrawTextCtxt; // +0x10
    void* pTextNode; // +0x18
};

struct DrawTextManager
{
    uint8_t pad0[0x20];
    void* pHeap; // +0x20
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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(void*, void*);
void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Scaleform_GFx_DrawTextImpl_ProcessImageTags(void*, void*, void*);
void* Scaleform_Render_TreeText_GetDocView(void*, void*);
void Scaleform_Render_TreeText_SetHtmlText_char(void*, void*, void*, void*);

void Scaleform_GFx_DrawTextImpl_SetHtmlText_char(DrawTextImpl* apArg1, void* putf8Str, void* lengthInBytes)
{
    StackObj20 imgInfoArr;
    Scaleform_GFx_DrawTextManager_CheckFontStatesChange(apArg1->pDrawTextCtxt, putf8Str, lengthInBytes);
    void* value2 = apArg1->pTextNode;
    imgInfoArr.m18 = apArg1->pDrawTextCtxt->pHeap;
    imgInfoArr.m0 = 0;
    imgInfoArr.m8 = 0;
    imgInfoArr.m10 = 0;
    Scaleform_Render_TreeText_SetHtmlText_char(value2, putf8Str, lengthInBytes, &imgInfoArr);
    if (imgInfoArr.m8 != 0)
    {
        void* value4 = apArg1->pDrawTextCtxt;
        void* result3 = Scaleform_Render_TreeText_GetDocView(apArg1->pTextNode, imgInfoArr.m8);
        Scaleform_GFx_DrawTextImpl_ProcessImageTags(result3, value4, &imgInfoArr);
    }
    Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(imgInfoArr.m0, imgInfoArr.m8);
    Scaleform_Memory_pGlobalHeap->Free(imgInfoArr.m0);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_char

// @f4 0x1422ed110  Scaleform/gfx/GFx_DrawText.cpp:122
namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_wchar_t {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct DrawTextImpl;
struct DrawTextManager;
struct MemoryHeap;

struct DrawTextImpl
{
    uint8_t pad0[0x10];
    DrawTextManager* pDrawTextCtxt_pObject; // +0x10
    void* pTextNode_pObject; // +0x18
};

struct DrawTextManager
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(void*, void*);
void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Scaleform_GFx_DrawTextImpl_ProcessImageTags(void*, void*, void*);
void* Scaleform_Render_TreeText_GetDocView(void*, void*);
void Scaleform_Render_TreeText_SetHtmlText_wchar_t(void*, void*, void*, void*);

void Scaleform_GFx_DrawTextImpl_SetHtmlText_wchar_t(DrawTextImpl* apArg1, void* pstr, void* lengthInChars)
{
    StackObj20 imgInfoArr;
    Scaleform_GFx_DrawTextManager_CheckFontStatesChange(apArg1->pDrawTextCtxt_pObject, pstr, lengthInChars);
    void* value2 = apArg1->pTextNode_pObject;
    imgInfoArr.m18 = apArg1->pDrawTextCtxt_pObject->m20;
    imgInfoArr.m0 = 0;
    imgInfoArr.m8 = 0;
    imgInfoArr.m10 = 0;
    Scaleform_Render_TreeText_SetHtmlText_wchar_t(value2, pstr, lengthInChars, &imgInfoArr);
    if (imgInfoArr.m8 != 0)
    {
        void* value4 = apArg1->pDrawTextCtxt_pObject;
        void* result3 = Scaleform_Render_TreeText_GetDocView(apArg1->pTextNode_pObject, imgInfoArr.m8);
        Scaleform_GFx_DrawTextImpl_ProcessImageTags(result3, value4, &imgInfoArr);
    }
    Scaleform_ConstructorMov_DestructArray_HTMLImageTagInfo(imgInfoArr.m0, imgInfoArr.m8);
    Scaleform_Memory_pGlobalHeap->Free(imgInfoArr.m0);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetHtmlText_wchar_t

// @f4 0x1422ed1c0  Scaleform/gfx/GFx_DrawText.cpp:192
namespace ns_Scaleform_GFx_DrawTextImpl_SetLetterSpacing {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetLetterSpacing(void*);

void Scaleform_GFx_DrawTextImpl_SetLetterSpacing(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetLetterSpacing(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetLetterSpacing

// @f4 0x1422ed270  Scaleform/gfx/GFx_DrawText.cpp:205
namespace ns_Scaleform_GFx_DrawTextImpl_SetMultiline {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetMultiline(void*);

void Scaleform_GFx_DrawTextImpl_SetMultiline(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetMultiline(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetMultiline

// @f4 0x1422ed300  Scaleform/gfx/GFx_DrawText.cpp:102
extern void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(uint64_t);
extern void Scaleform_Render_TreeText_SetText_char(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_DrawTextImpl_SetText_String(int64_t self,uint64_t *str)
{
  Scaleform_GFx_DrawTextManager_CheckFontStatesChange((uint64_t)(*(uint64_t *)(self + 0x10)));
  Scaleform_Render_TreeText_SetText_char((uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)((int64_t)(*str & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*str & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return;
}

// @f4 0x1422ed350  Scaleform/gfx/GFx_DrawText.cpp:92
namespace ns_Scaleform_GFx_DrawTextImpl_SetText_char {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x10];
    void* pDrawTextCtxt; // +0x10
    void* pTextNode; // +0x18
};

void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Scaleform_Render_TreeText_SetText_char(void*, void*, void*);

void Scaleform_GFx_DrawTextImpl_SetText_char(DrawTextImpl* apArg1, void* putf8Str, void* lengthInBytes)
{
    Scaleform_GFx_DrawTextManager_CheckFontStatesChange(apArg1->pDrawTextCtxt, putf8Str, lengthInBytes);
    Scaleform_Render_TreeText_SetText_char(apArg1->pTextNode, putf8Str, lengthInBytes);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetText_char

// @f4 0x1422ed390  Scaleform/gfx/GFx_DrawText.cpp:97
namespace ns_Scaleform_GFx_DrawTextImpl_SetText_wchar_t {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x10];
    void* pDrawTextCtxt; // +0x10
    void* pTextNode; // +0x18
};

void Scaleform_GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Scaleform_Render_TreeText_SetText_wchar_t(void*, void*, void*);

void Scaleform_GFx_DrawTextImpl_SetText_wchar_t(DrawTextImpl* apArg1, void* pstr, void* lengthInChars)
{
    Scaleform_GFx_DrawTextManager_CheckFontStatesChange(apArg1->pDrawTextCtxt, pstr, lengthInChars);
    Scaleform_Render_TreeText_SetText_wchar_t(apArg1->pTextNode, pstr, lengthInChars);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetText_wchar_t

// @f4 0x1422ed5f0  Scaleform/gfx/GFx_DrawText.cpp:201
namespace ns_Scaleform_GFx_DrawTextImpl_SetUnderline {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetUnderline(void*);

void Scaleform_GFx_DrawTextImpl_SetUnderline(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetUnderline(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetUnderline

// @f4 0x1422ed600  Scaleform/gfx/GFx_DrawText.cpp:234
namespace ns_Scaleform_GFx_DrawTextImpl_SetVAlignment {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetVAlignment(void*);

void Scaleform_GFx_DrawTextImpl_SetVAlignment(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetVAlignment(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetVAlignment

// @f4 0x1422ed6c0  Scaleform/gfx/GFx_DrawText.cpp:341
namespace ns_Scaleform_GFx_DrawTextImpl_SetVisible {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeNode_SetVisible(void*);

void Scaleform_GFx_DrawTextImpl_SetVisible(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeNode_SetVisible(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetVisible

// @f4 0x1422ed6d0  Scaleform/gfx/GFx_DrawText.cpp:215
namespace ns_Scaleform_GFx_DrawTextImpl_SetWordWrap {
struct DrawTextImpl;

struct DrawTextImpl
{
    uint8_t pad0[0x18];
    void* pTextNode; // +0x18
};

void Scaleform_Render_TreeText_SetWordWrap(void*);

void Scaleform_GFx_DrawTextImpl_SetWordWrap(DrawTextImpl* apArg1)
{
    Scaleform_Render_TreeText_SetWordWrap(apArg1->pTextNode);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetWordWrap

// @f4 0x1422ed6e0  Scaleform/gfx/GFx_DrawText.cpp:998
namespace ns_Scaleform_GFx_DrawTextManager_ShutdownRendering {
struct DrawTextManager;
struct DrawTextManagerImpl;

struct DrawTextManager
{
    uint8_t pad0[0x18];
    DrawTextManagerImpl* m18; // +0x18
    void ShutdownRendering();
};

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void Scaleform_Render_ContextImpl_Context_Shutdown(void*);

void DrawTextManager::ShutdownRendering()
{
    Scaleform_Render_ContextImpl_Context_Shutdown(&m18->m70);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_ShutdownRendering

// @f4 0x1422ed6f0  Scaleform/gfx/GFx_DrawText.cpp:65
namespace ns_Scaleform_GFx_DrawTextManagerImpl_ShutdownRendering {
struct DrawTextManagerImpl;

struct DrawTextManagerImpl
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    void ShutdownRendering();
};

void Scaleform_Render_ContextImpl_Context_Shutdown(void*);

void DrawTextManagerImpl::ShutdownRendering()
{
    Scaleform_Render_ContextImpl_Context_Shutdown(&m70);
}
}   // namespace ns_Scaleform_GFx_DrawTextManagerImpl_ShutdownRendering

// @f4 0x1422ed700  Scaleform/gfx/GFx_DrawText.cpp:960
namespace ns_Scaleform_GFx_DrawTextManager_SwapDepths {
// Scaleform's text objects and their manager; the shared headers do not carry them yet.
namespace Scaleform
{
namespace GFx
{
// The display-object part of a drawable text: the slots below the two this unit uses.
class DrawTextBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
};

class DrawText : public DrawTextBase
{
public:
    virtual void SetDepth(int depth);   // vtable slot 37
    virtual int GetDepth();             // vtable slot 38
};

class DrawTextManager
{
public:
    void SwapDepths(DrawText* t1, DrawText* t2) const;
};
}
}

// src: PC_PDB_2019 0x1422ed700
void Scaleform::GFx::DrawTextManager::SwapDepths(Scaleform::GFx::DrawText* t1, Scaleform::GFx::DrawText* t2) const
{
    int const depth1 = t1->GetDepth();
    int const depth2 = t2->GetDepth();
    t2->SetDepth(depth1);
    t1->SetDepth(depth2);
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SwapDepths

// @f4 0x142b243e0  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_DrawText()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
