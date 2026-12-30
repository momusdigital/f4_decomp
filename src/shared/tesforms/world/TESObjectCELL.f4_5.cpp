// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "types/BSInstanceTriShape.h"

// @f4 0x1403c5c00  shared/tesforms/world/TESObjectCELL.cpp:13408
namespace ns_CellGrassData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


template <class T>
class NiPointer
{
public:
    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    void Release()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            m_pObject = 0;
            DecRef(pObject);
        }
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};



class CellGrassData
{
public:
    ~CellGrassData();

    unsigned __int64 uiGrassTypeKey;
    BSFixedString GrassModelKey;
    NiPointer<BSInstanceTriShape> pTriShape;
    BSTArray<unsigned int> HandleA;
};

// src: PC_PDB_2019 0x1403c5c00
CellGrassData::~CellGrassData()
{
    pTriShape.Release();
}
}   // namespace ns_CellGrassData_dtor
