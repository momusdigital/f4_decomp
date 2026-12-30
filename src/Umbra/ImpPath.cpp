// Functions of Umbra/ImpPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290f280
namespace Umbra
{
class Vector3
{
 public:
    float x;
    float y;
    float z;
};

class ImpPath
{
 public:
    struct __declspec(align(16)) Node
    {
        Node(const Vector3& p, int idx, float d) : pos(p), index(idx), distance(d), portal(0), tile(0), flags(0)
        {
        }

        Vector3 pos;
        int index;
        float distance;
        int portal;
        int tile;
        int flags;
    };

    bool pushNode(const Vector3& pos, int index, float distance);

 private:
    Node* m_nodes;
    int m_capacity;
    int m_numNodes;
};

// src: PDB 1.10.155 0x14290f280 (Umbra::ImpPath::pushNode)
bool ImpPath::pushNode(const Vector3& pos, int index, float distance)
{
    Node node(pos, index, distance);
    bool ok = m_numNodes < m_capacity;
    if (ok)
        memcpy(m_nodes + m_numNodes, &node, sizeof(node));
    m_numNodes++;
    return ok;
}
}
