// Functions of Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"

// @f4 0x1419b11b0  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionGenerator.cpp:66
namespace ns_hkbParametricMotionGenerator_dtor {
// src: PC_PDB_2019 0x1419b11b0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbProceduralBlenderGenerator : public hkReferencedObject {
public:
    virtual ~hkbProceduralBlenderGenerator();
    uint8_t unk10[0x88];
};

struct Elem16 {
    uint8_t b[16];
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
private:
    virtual void cleanup();
public:
    virtual ~hkbParametricMotionGenerator();
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk98; // +0x98
    uint8_t unkA8[0x30];                               // +0xa8
    hkPodArray<Elem16> m_unkD8;                        // +0xd8
};

hkbParametricMotionGenerator::~hkbParametricMotionGenerator() {
    cleanup();
}
}   // namespace ns_hkbParametricMotionGenerator_dtor

// @f4 0x1419b1520  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionGenerator.cpp:248
namespace ns_hkbParametricMotionGenerator_precompute {
class hkbCharacter;

struct ErrString {
  const char *m_stringAndFlag;
};
extern void hkStringPtr_ctor(ErrString *self) throw();
extern void hkStringPtr_dtor(ErrString *self) throw();
struct LocalErrString : ErrString {
  __forceinline LocalErrString() throw() { hkStringPtr_ctor(this); }
  __forceinline ~LocalErrString() throw() { hkStringPtr_dtor(this); }
};

class hkbNode : public hkReferencedObject {
public:
  virtual void pad0();
  virtual void pad1();
  virtual void pad2();
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, int);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *, ErrString &) const;
  __forceinline bool isValidNT(const hkbCharacter *c, ErrString &e) const throw() { return isValid(c, e); }
  __forceinline void activateNT(const hkbContext &x) throw() { activate(x); }
  __forceinline void deactivateNT(const hkbContext &x) throw() { deactivate(x); }
  virtual void precompute(const hkbContext &);
};

class hkaAnimatedReferenceFrame {
public:
  virtual void pad0();
  virtual void pad1();
  virtual void pad2();
  virtual void pad3();
  virtual void pad4();
  virtual void pad5();
  virtual void pad6();
  virtual void getMotion(hkVector4f &motionOut) const;
  __forceinline void getMotionNT(hkVector4f &m) const throw() { getMotion(m); }
  char m_pad[8];
  signed char m_frameType;
};

class hkaAnimation {
public:
  char m_pad[0x14];
  float m_duration;
  char m_pad2[8];
  hkaAnimatedReferenceFrame *m_extractedMotion;
};

class hkaAnimationBinding {
public:
  char m_pad[0x18];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl {
public:
  char m_pad[0x38];
  hkaAnimationBinding *m_binding;
};

class hkbGenerator : public hkbNode {};

class hkbClipGenerator : public hkbGenerator {
public:
  char m_pad0[0x33];
  unsigned char m_type;
  char m_pad1[0x8c];
  hkaDefaultAnimationControl *m_animationControl;
  char m_pad2[0x10];
  hkaAnimationBinding* m_binding;
};

struct hkGeometry : public hkReferencedObject {
  hkArray<hkVector4f> m_vertices;
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<Triangle> m_triangles;
};

static __forceinline hkGeometry *newGeometry() throw() { return new hkGeometry(); }

class hkbParametricMotionTriangulator {
public:
  static void triangulate(const hkVector4f *points, int numPoints, hkGeometry &geometryOut, hkAabb &outParamsDomain,
                          hkArray<int> &outHullIndices) throw();
};

class hkbProceduralBlenderGenerator : public hkbGenerator {
public:
  char m_pad[0x88];
  virtual void precompute(const hkbContext &context);
  __forceinline void basePrecompute(const hkbContext &context) throw() { hkbProceduralBlenderGenerator::precompute(context); }
};

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
public:
  virtual void precompute(const hkbContext &context);

protected:
  void paramToAnimationSpace(const hkVector4f &inMotionSpaceParam, hkVector4f &outAnimSpacePt) const throw();

public:
  hkArray<hkRefPtr<hkbGenerator> > m_generators;
  float m_xAxisParameterValue;
  float m_yAxisParameterValue;
  hkAabb m_paramsDomain;
  hkGeometry *m_animationSpace;
  hkArray<hkSimdFloat32> m_clipDurations;
};

// src: PC_PDB_2019 0x1419b1520
void hkbParametricMotionGenerator::precompute(const hkbContext &context) {
  basePrecompute(context);
  LocalErrString errorStr;
  if (m_animationSpace != 0 || !isValidNT(0, errorStr))
    return;
  const int numGenerators = m_generators.getSize();
  m_clipDurations.expandBy(numGenerators);
  hkArray<hkVector4f> samplePoints;
  hkVector4f motionParam;
  for (int i = 0; i < numGenerators; i++) {
    hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(m_generators[i].val());
    if (clip->m_type == 4) {
      bool activated = false;
      if (clip->m_binding == 0) {
        clip->activateNT(context);
        activated = true;
      }
      hkaAnimation *animation = clip->m_animationControl->m_binding->m_animation;
      m_clipDurations[i].setFromFloat(animation->m_duration);
      hkaAnimatedReferenceFrame *frame = animation->m_extractedMotion;
      if (frame && frame->m_frameType == 2) {
        frame->getMotionNT(motionParam);
        hkVector4f &point = samplePoints.expandOne();
        point.setZero();
        paramToAnimationSpace(motionParam, point);
        point.setInt24W(i);
      }
      if (activated)
        clip->deactivateNT(context);
    }
  }
  if (samplePoints.getSize() < 3)
    return;
  m_animationSpace = newGeometry();
  hkArray<int> convexHullPoints;
  hkbParametricMotionTriangulator::triangulate(samplePoints.begin(), samplePoints.getSize(), *m_animationSpace,
                                               m_paramsDomain, convexHullPoints);
}
}   // namespace ns_hkbParametricMotionGenerator_precompute

// @f4 0x1419b18a0  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionGenerator.cpp:71
namespace ns_hkbParametricMotionGenerator_copyNode {
class hkbGenerator : public hkReferencedObject {};
class hkbBlenderGenerator;
class hkbProceduralBlenderGenerator {
protected:
    struct Dispatch {
        void* nodeMethods[33];
        void (*cleanup)(hkbProceduralBlenderGenerator*);
    };
    const Dispatch* methods;
    char generatorState[128];
    hkbBlenderGenerator* m_blender;
    hkbBlenderGenerator* getBlender() const;
    void setBlender(hkbBlenderGenerator*);
};
struct hkGeometry : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<Triangle> m_triangles;
    hkGeometry(const hkGeometry&);
};
class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
    signed char m_motionSpace;
    hkArray<hkRefPtr<hkbGenerator> > m_generators;
    float m_xAxisParameterValue, m_yAxisParameterValue;
    hkAabb m_paramsDomain;
    hkGeometry* m_animationSpace;
    hkArray<hkSimdFloat32> m_clipDurations;
public:
    void copyNode(const hkbParametricMotionGenerator&, bool);
};

// src: PC_PDB_2019 0x1419b18a0
void hkbParametricMotionGenerator::copyNode(const hkbParametricMotionGenerator& gen, bool shouldCleanup) {
    if (shouldCleanup) methods->cleanup(this);
    m_motionSpace = gen.m_motionSpace;
    m_xAxisParameterValue = gen.m_xAxisParameterValue;
    m_yAxisParameterValue = gen.m_yAxisParameterValue;
    setBlender(gen.getBlender());
    m_paramsDomain = gen.m_paramsDomain;
    m_animationSpace = 0;
    m_generators = gen.m_generators;
    if (gen.m_animationSpace) m_animationSpace = new hkGeometry(*gen.m_animationSpace);
    m_clipDurations = gen.m_clipDurations;
}
}   // namespace ns_hkbParametricMotionGenerator_copyNode
