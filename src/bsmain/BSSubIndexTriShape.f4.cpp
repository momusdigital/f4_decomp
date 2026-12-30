// Functions of bsmain/BSSubIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BSTriShape.h"

// @f4 0x141cd4b70  bsmain/BSSubIndexTriShape.cpp:174
namespace ns_BSSubIndexTriShape_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};


class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    NiObject* Clone();
};




class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

protected:
    unsigned char m_padding[344 - 16];
    unsigned char ucType;

private:
    unsigned char m_tail[352 - 345];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char m_padding[368 - 352];
};

class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape()
        : spSegmentData(), pCustomIndexBuffer(nullptr), uiNumCustomIndices(0)
    {
        ucType = 8;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPointer<BSGeometrySegmentData> spSegmentData;
    void* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char m_padding[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4b70
NiObject* BSSubIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSSubIndexTriShape* clone = new BSSubIndexTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    clone->spSegmentData = static_cast<BSGeometrySegmentData*>(spSegmentData->Clone());
    return clone;
}
}   // namespace ns_BSSubIndexTriShape_CreateClone

// @f4 0x141cd4f20  bsmain/BSSubIndexTriShape.cpp:26
namespace ns_BSSubIndexTriShape_ctor_uint64 {
// src: PC_PDB_2019 0x141cd4f20
//
// Builds an indexed triangle shape: the base shape takes the vertex data, then the segment records
// are carved out of the engine heap and the custom-index members are cleared.

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(unsigned __int64 size, unsigned int align, bool zeroed);

	// Carves a block for one engine object out of the shared heap.
	static void* AllocateBlock(unsigned __int64 size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
	}
};

class BSTriShape
{
public:
	BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
			   unsigned int auiVertexCount, unsigned int auiTriangleCount);

	virtual void BaseVirtual();

protected:
	unsigned char m_pad0[0x150];	// 0x000
	unsigned char m_ucField158;		// 0x158
	unsigned char m_pad1[0x17];		// 0x159
};

class BSGeometrySegmentData
{
public:
	BSGeometrySegmentData(unsigned int auiTriangleCount, unsigned int auiSegmentCount);

	static void* operator new(size_t size)
	{
		return MemoryManager::AllocateBlock(size);
	}

	static void operator delete(void* pMem)
	{
	}

	void AddRef()
	{
		_InterlockedIncrement(&m_refCount);
	}

private:
	unsigned char m_pad0[8];	// 0x00
	long m_refCount;				// 0x08
	unsigned char m_pad1[0x34];	// 0x0C
};

template <class T>
class NiPointer
{
public:
	NiPointer() { }

	NiPointer& operator=(T* pObject)
	{
		m_pObject = pObject;
		if (pObject != NULL)
			pObject->AddRef();
		return *this;
	}

private:
	T* m_pObject;	// 0x00
};

class BSSubIndexTriShape : public BSTriShape
{
public:
	BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
					   unsigned int auiVertexCount, unsigned int auiTriangleCount,
					   unsigned int auiSegmentCount);

	virtual void ShapeVirtual();

private:
	NiPointer<BSGeometrySegmentData> spSegmentData;	// 0x170
	void* pCustomIndexBuffer;						// 0x178
	unsigned int uiNumCustomIndices;				// 0x180
	unsigned char m_pad[0x0C];						// 0x184
};

BSSubIndexTriShape::BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
									   unsigned int auiVertexCount, unsigned int auiTriangleCount,
									   unsigned int auiSegmentCount)
	: BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount)
{
	spSegmentData = new BSGeometrySegmentData(auiSegmentCount, auiTriangleCount);
	pCustomIndexBuffer = NULL;
	uiNumCustomIndices = 0;
	m_ucField158 = 8;
}


}   // namespace ns_BSSubIndexTriShape_ctor_uint64

// @f4 0x141cd5090  bsmain/BSSubIndexTriShape.cpp:50



namespace BSGraphics
{
    class IndexBuffer;
    class Renderer
    {
    public:
        void DecRef(IndexBuffer* apBuffer);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;


// src: RTTI (class name)
class BSSubIndexTriShape : public BSTriShape
{
public:
    virtual ~BSSubIndexTriShape();

    NiPointer<BSGeometrySegmentData> spSegmentData;     // 0x170
    BSGraphics::IndexBuffer* pCustomIndexBuffer;        // 0x178
    unsigned int uiNumCustomIndices;                    // 0x180
};

// src: PC_PDB_2019 0x141cd5090
BSSubIndexTriShape::~BSSubIndexTriShape()
{
    if (pCustomIndexBuffer)
    {
        BSGraphics_gRenderer.DecRef(pCustomIndexBuffer);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
}

// @f4 0x141cd53a0  bsmain/BSSubIndexTriShape.cpp:115
namespace ns_BSSubIndexTriShape_lambda_015c1785_operator_call {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);

extern "C" BSFixedString BSSegmentDataStorage_TagS;



class NiExtraData : public NiRefObject
{
public:
    NiExtraData(const BSFixedString& arName);

    BSFixedString m_kName;
};

class BSSegmentDataStorage : public NiExtraData
{
public:
    static void* operator new(size_t aSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
    }

    BSSegmentDataStorage(BSGeometrySegmentData* apSegmentData)
        : NiExtraData(BSSegmentDataStorage_TagS)
        , m_spSegmentData(apSegmentData)
    {
    }

    virtual ~BSSegmentDataStorage();

    NiPointer<BSGeometrySegmentData> m_spSegmentData;
};

class BSSubIndexTriShape
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150; uint64_t m_kField158;
    uint64_t m_kField160; uint64_t m_kField168;
    BSGeometrySegmentData* m_pSegmentData;
};

struct SegmentStorageCreator
{
    BSSubIndexTriShape* m_pShape;

    BSSegmentDataStorage* BSSubIndexTriShape_lambda_015c1785_operator_call() const;
};

// src: PC_PDB_2019 0x141cd53a0
BSSegmentDataStorage* SegmentStorageCreator::BSSubIndexTriShape_lambda_015c1785_operator_call() const
{
    return new BSSegmentDataStorage(m_pShape->m_pSegmentData);
}
}   // namespace ns_BSSubIndexTriShape_lambda_015c1785_operator_call

// @f4 0x141cd5450  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_015c1785 {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct NiExtraDataContainer
{
    void** ExtraA_pBuffer;
    uint32_t ExtraA_iAllocSize;
    uint32_t unk0C;
    uint32_t ExtraA_iSize;
    uint32_t unk14;
    BSReadWriteLock lock;
    void* GetOrCreate(void* key, void* data);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* list, void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* list, void* entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* list);
void* BSSubIndexTriShape_lambda_015c1785_operator_call(void* data);

void* NiExtraDataContainer::GetOrCreate(void* arKey, void* arFunc)
{
    BSAutoWriteLock guard(&lock);
    void* entry;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        entry = ExtraA_pBuffer[(uint32_t)index];
    }
    else
    {
        entry = BSSubIndexTriShape_lambda_015c1785_operator_call(arFunc);
        if (entry)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, entry);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return entry;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_015c1785
