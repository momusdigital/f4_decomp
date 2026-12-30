#include "f4_common.h"

typedef unsigned int hknpShapeKey;

class hknpShape
{
public:
    struct GetShapeKeysConfig
    {
        char data[0x18];
    };

    virtual void v00();
    virtual void v08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey startKey, const GetShapeKeysConfig& config) const;   // 0xA0
};

template <int N>
class hknpShapeKeyIterator
{
public:
    void next();

    const hknpShape& m_shape;                   // 0x000
    hknpShape::GetShapeKeysConfig m_config;     // 0x008
    hknpShapeKey m_keys[N];                     // 0x020
    int m_numKeys;                              // 0x120
    int m_index;                                // 0x124
};

// src: PC_PDB_2019 0x1406406f0
template <int N>
void hknpShapeKeyIterator<N>::next()
{
    m_index++;
    if (m_numKeys == N && m_index >= N)
    {
        m_keys[0] = hknpShapeKey(-1);
        m_numKeys = m_shape.getShapeKeys(m_keys, N, m_keys[N - 1], m_config);
        m_index = 0;
    }
}

template class hknpShapeKeyIterator<64>;
