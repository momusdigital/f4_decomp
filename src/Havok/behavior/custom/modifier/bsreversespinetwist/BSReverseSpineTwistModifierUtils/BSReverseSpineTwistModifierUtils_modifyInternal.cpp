// src: PC_PDB_2019 0x14200dfa0
// BSReverseSpineTwistModifierUtils::modifyInternal
#include "f4_common.h"

// Havok's global constant tables are not in the symbol map; bind them by address for the shared prelude.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"
#include "types/hkbNodeInfo.h"

class hkbGeneratorOutput
{
public:
	enum StandardTracks
	{
		TRACK_POSE = 2
	};

	struct TrackHeader
	{
		hkInt16 m_capacity;
		hkInt16 m_numData;
		hkInt16 m_dataOffset;
		hkInt16 m_elementSizeBytes;
		hkReal m_onFraction;
		hkInt8 m_flags;
		hkInt8 m_type;
	};

	struct TrackMasterHeader
	{
		hkInt32 m_numBytes;
		hkInt32 m_numTracks;
		hkInt8 m_unused[8];
	};

	struct Tracks
	{
		TrackMasterHeader m_masterHeader;
		TrackHeader m_trackHeaders[1];
	};

	bool isValid(int track) const
	{
		return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
	}

	int getNumPoseLocal() const
	{
		return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0;
	}

	hkQsTransformf* accessPoseLocal()
	{
		return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
	}

	Tracks* m_tracks;
	bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
	static void forceDensePose(hkbGeneratorOutput& output, const hkQsTransformf* referencePose);
};

class hkbVariableBindingSet;
class hkbModifier : public hkReferencedObject
{
public:
	hkbVariableBindingSet* m_variableBindingSet;
	hkArray<void*> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
	hkUlong m_userData;
	hkStringPtr m_name;
	hkUint16 m_id;
	hkInt8 m_cloneState;
	hkInt8 m_type;
	hkbNodeInfo* m_nodeInfo;
	hkBool m_enable;
};

class BSReverseSpineTwistModifier : public hkbModifier
{
public:
	hkInt16 m_rootBoneIndex;
	hkInt16 m_comBoneIndex;
	hkInt16 m_bone0Index;
	hkVector4f m_bone0ConstraintTranslation;
	hkQuaternionf m_bone0ConstraintRotation;
	hkInt16 m_bone1Index;
	hkVector4f m_bone1ConstraintTranslation;
	hkQuaternionf m_bone1ConstraintRotation;
	hkInt16 m_bone2Index;
	hkVector4f m_twistAxis;
	hkReal m_minAngle;
	hkReal m_maxAngle;
	hkReal m_twistAngle;
	hkReal m_gain;
	void* m_character;
	hkArray<hkInt16> m_comToBone0ParentBones;
};

class BSReverseSpineTwistModifierUtils
{
public:
	static void modifyInternal(BSReverseSpineTwistModifier& mod, hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose);
};

inline bool isBoneIndexValid(hkInt16 boneIndex, int numBones)
{
	return boneIndex >= 0 && boneIndex < numBones;
}

void BSReverseSpineTwistModifierUtils::modifyInternal(BSReverseSpineTwistModifier& mod, hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose)
{
	const int numPoseLocal = inOut.getNumPoseLocal();

	if (isBoneIndexValid(mod.m_comBoneIndex, numPoseLocal) &&
		isBoneIndexValid(mod.m_bone0Index, numPoseLocal) &&
		isBoneIndexValid(mod.m_bone1Index, numPoseLocal) &&
		isBoneIndexValid(mod.m_bone2Index, numPoseLocal))
	{
		hkbGeneratorOutputUtils::forceDensePose(inOut, referencePose);

		hkQsTransformf* poseLocal = inOut.accessPoseLocal();

		// Accumulate the chain between the centre-of-mass bone and the parent of bone 0.
		hkQsTransformf refCOMFromBone0Parent(hkQsTransformf::getIdentity());
		const int numChainBones = mod.m_comToBone0ParentBones.getSize();
		for (int i = 0; i < numChainBones; i++)
		{
			refCOMFromBone0Parent.setMul(poseLocal[mod.m_comToBone0ParentBones[i]], refCOMFromBone0Parent);
		}

		hkQsTransformf refModelFromBone0Parent;
		refModelFromBone0Parent.setMul(poseLocal[mod.m_comBoneIndex], refCOMFromBone0Parent);

		hkQsTransformf refModelFromBone0;
		refModelFromBone0.setMul(refModelFromBone0Parent, poseLocal[mod.m_bone0Index]);

		hkQsTransformf refModelFromBone1;
		refModelFromBone1.setMul(refModelFromBone0, poseLocal[mod.m_bone1Index]);

		hkQsTransformf refModelFromBone2;
		refModelFromBone2.setMul(refModelFromBone1, poseLocal[mod.m_bone2Index]);

		mod.m_bone1ConstraintRotation.setFromEulerAngles(0.0f, mod.m_twistAngle * 0.01745329238474369f, 0.0f);

		// Twist bone 2 against bone 1 about a model-aligned frame at bone 2.
		hkQsTransformf modelFromBone1Constraint(refModelFromBone2.m_translation, hkQuaternionf::getIdentity());
		hkQsTransformf bone1ConstraintXForm(mod.m_bone1ConstraintTranslation, mod.m_bone1ConstraintRotation);

		hkQsTransformf bone2FromBone1;
		hkQsTransformf bone2FromModel;
		bone2FromModel.setInverse(refModelFromBone2);
		bone2FromBone1.setMul(bone2FromModel, modelFromBone1Constraint);
		bone2FromBone1.setMulEq(bone1ConstraintXForm);
		bone2FromBone1.setMulMulInverse(bone2FromBone1, modelFromBone1Constraint);
		bone2FromBone1.setMulEq(refModelFromBone1);

		// Twist bone 1 against bone 0 about a model-aligned frame at bone 1.
		hkQsTransformf refModelFromBone0Constraint(refModelFromBone1.m_translation, hkQuaternionf::getIdentity());
		hkQsTransformf bone1FromBone0Constraint;
		hkQsTransformf bone1FromModel;
		bone1FromModel.setInverse(refModelFromBone1);
		bone1FromBone0Constraint.setMul(bone1FromModel, refModelFromBone0Constraint);

		hkQsTransformf bone0ConstraintXForm(mod.m_bone0ConstraintTranslation, mod.m_bone0ConstraintRotation);

		hkQsTransformf modelFromBone0Constraint;
		modelFromBone0Constraint.setMul(refModelFromBone2, bone2FromBone1);
		modelFromBone0Constraint.setMulEq(bone1FromBone0Constraint);

		hkQsTransformf bone1FromBone0;
		hkQsTransformf bone1FromRefModel;
		bone1FromRefModel.setInverse(refModelFromBone1);
		bone1FromBone0.setMul(bone1FromRefModel, modelFromBone0Constraint);
		bone1FromBone0.setMulEq(bone0ConstraintXForm);
		bone1FromBone0.setMulMulInverse(bone1FromBone0, modelFromBone0Constraint);
		bone1FromBone0.setMulEq(refModelFromBone0);

		// Rebuild the centre-of-mass bone so that bone 2 keeps its model-space transform.
		hkQsTransformf modelFromCOM;
		modelFromCOM.setMul(refModelFromBone2, bone2FromBone1);
		modelFromCOM.setMulEq(bone1FromBone0);

		hkQsTransformf refBone0FromBone0Parent;
		refBone0FromBone0Parent.setInverse(poseLocal[mod.m_bone0Index]);
		modelFromCOM.setMulEq(refBone0FromBone0Parent);

		hkQsTransformf refBone0ParentFromCOM;
		refBone0ParentFromCOM.setInverse(refCOMFromBone0Parent);
		modelFromCOM.setMulEq(refBone0ParentFromCOM);

		poseLocal[mod.m_comBoneIndex] = modelFromCOM;
		poseLocal[mod.m_bone1Index].setInverse(bone1FromBone0);
		poseLocal[mod.m_bone2Index].setInverse(bone2FromBone1);
	}
}
