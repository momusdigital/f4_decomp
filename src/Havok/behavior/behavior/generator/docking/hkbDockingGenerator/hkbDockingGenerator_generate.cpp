#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"

// The destination is the object argument of setRotatedInverseDir.
// @f4-second-body 0x141654260
void hkVector4f_setRotatedInverseDir_hkQuaternionf(hkVector4f* self, const hkQuaternionf& quat, const hkVector4f& direction)
{
    self->_setRotatedInverseDir(quat, direction);
}

struct hkbGeneratorOutput::Tracks {
  enum TrackId { TRACK_WORLD_FROM_MODEL = 0, TRACK_EXTRACTED_MOTION = 1, TRACK_DOCKING_CONTROLS = 7 };
  enum { TRACK_FLAG_DISABLED = 0x10 };
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  hkInt32 m_numBytes;
  hkInt32 m_numTracks;
  hkInt8 m_unused[8];
  TrackHeader m_trackHeaders[1];

  template <class T>
  T& access(TrackId trackId) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_trackHeaders[trackId].m_dataOffset);
  }
};

class hkbGeneratorOutputUtils {
public:
  static void copyGeneratorOutput(const hkbGeneratorOutput &from, hkbGeneratorOutput &to);
};

struct hkbDockingControlData {
  hkReal m_dockingBlend;
  hkReal m_previousDockingBlend;
  hkReal m_timeOffset;
  hkReal m_dockingBone;
  hkQsTransformf m_modelSpaceTarget;
};

class hkbDockingGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                        hkbGeneratorOutput &output, hkReal timeOffset = 0.0f) const;
  enum { FLAG_DOCK_TO_FUTURE_POSITION = 1, FLAG_OVERRIDE_MOTION = 2 };
  enum { BLEND_TYPE_BLEND_IN = 0, BLEND_TYPE_FULL_ON = 1 };
  char m_pad[0x80];
  hkInt16 m_dockingBone;
  hkVector4f m_translationOffset;
  hkQuaternionf m_rotationOffset;
  hkInt8 m_blendType;
  hkUint16 m_flags;
  class hkbGenerator* m_child;
  hkInt32 m_intervalStart;
  hkInt32 m_intervalEnd;
  hkReal m_localTime;
  hkReal m_previousLocalTime;
  hkReal m_intervalStartLocalTime;
  hkReal m_intervalEndLocalTime;
};


// src: PC_PDB_2019 0x141ecfcc0
void hkbDockingGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                   hkbGeneratorOutput &output, hkReal timeOffset) const {
  if (&output != activeChildrenOutput[0])
    hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

  typedef hkbGeneratorOutput::Tracks Tracks;
  Tracks *tracks = output.m_tracks;
  if (tracks->m_numTracks > Tracks::TRACK_DOCKING_CONTROLS &&
      !(tracks->m_trackHeaders[Tracks::TRACK_DOCKING_CONTROLS].m_flags & Tracks::TRACK_FLAG_DISABLED)) {
    if ((m_flags & FLAG_OVERRIDE_MOTION) && tracks->m_numTracks > Tracks::TRACK_EXTRACTED_MOTION &&
        !(tracks->m_trackHeaders[Tracks::TRACK_EXTRACTED_MOTION].m_flags & Tracks::TRACK_FLAG_DISABLED)) {
      const int worldFromModelOffset = tracks->m_trackHeaders[Tracks::TRACK_WORLD_FROM_MODEL].m_dataOffset;
      const hkQsTransformf& extractedMotion = tracks->access<hkQsTransformf>(Tracks::TRACK_EXTRACTED_MOTION);
      hkQsTransformf inverse;
      hkVector4f_setRotatedInverseDir_hkQuaternionf(&inverse.m_translation, extractedMotion.m_rotation, extractedMotion.m_translation);
      inverse.m_translation.setNeg<4>(inverse.m_translation);
      inverse.m_rotation.setInverse(extractedMotion.m_rotation);
      const hkVector4f scale = extractedMotion.m_scale;
      inverse.m_scale.setReciprocal(scale);
      inverse.m_scale.zeroComponent<3>();
      reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + worldFromModelOffset)->setMulEq(inverse);
    }

    hkbDockingControlData data;
    data.m_modelSpaceTarget.setIdentity();
    data.m_modelSpaceTarget.m_rotation = m_rotationOffset;
    data.m_modelSpaceTarget.m_translation = m_translationOffset;
    if (m_blendType == BLEND_TYPE_BLEND_IN && m_intervalStartLocalTime != -1.0f &&
        m_intervalEndLocalTime != -1.0f) {
      const hkReal duration = m_intervalEndLocalTime - m_intervalStartLocalTime;
      if (duration > 0.0f) {
        const hkReal inv = 1.0f / duration;
        const hkReal current = (m_localTime - m_intervalStartLocalTime) * inv;
        const hkReal previous = (m_previousLocalTime - m_intervalStartLocalTime) * inv;
        const hkReal lower = 0.0f;
        const hkReal upper = 1.0f;
        const __m128 bounded = _mm_max_ss(_mm_load_ss(&previous), _mm_load_ss(&lower));
        data.m_previousDockingBlend = _mm_cvtss_f32(_mm_min_ss(bounded, _mm_load_ss(&upper)));
        data.m_dockingBlend = hkMath::clamp(current, 0.0f, 1.0f);
      } else {
        data.m_dockingBlend = 0.0f;
        data.m_previousDockingBlend = 0.0f;
      }
      if (m_flags & FLAG_DOCK_TO_FUTURE_POSITION)
        data.m_timeOffset = hkMath::clamp(m_intervalEndLocalTime - m_localTime, 0.0f, duration);
      else
        data.m_timeOffset = 0.0f;
    } else {
      data.m_dockingBlend = 1.0f;
      data.m_previousDockingBlend = 0.0f;
      data.m_timeOffset = 0.0f;
    }
    data.m_dockingBone = (hkReal)m_dockingBone;
    tracks = output.m_tracks;
    hkMemUtil::memCpyOneAligned<sizeof(data), 16>(&tracks->access<hkbDockingControlData>(Tracks::TRACK_DOCKING_CONTROLS), &data);
    tracks->m_trackHeaders[Tracks::TRACK_DOCKING_CONTROLS].m_onFraction = 1.0f;
  }
}
