// hkMeshVertexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkVertexFormat;

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum LockResult
    {
        RESULT_FAILURE,
        RESULT_SUCCESS,
        RESULT_IN_USE,
    };

    virtual ~hkMeshVertexBuffer();
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
    virtual void lock();
    virtual void partialLock();
    virtual void getElementVectorArray();
    virtual void setElementVectorArray();
    virtual void getElementIntArray();
    virtual void setElementIntArray();
    virtual void unlock();
};   // 0x10
