// Functions of Havok/common/visualize/hkDebugDisplayHandler in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419cff30  Havok/common/visualize/hkDebugDisplayHandler.cpp:137
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// 0x1419cff30 (1054 B) - hkDebugDisplayHandler::displayModelSpacePose (PDB 1.10.155)
// src: havok2013 Common\Visualize\hkDebugDisplayHandler.cpp:124
#define HK_DISABLE_MATH_CONSTRUCTORS

// Stand-in for hkDebugDisplayHandler: displayLine is virtual slot 17 (vtable offset 0x88).
class hkDebugDisplayHandler
{
public:
	virtual ~hkDebugDisplayHandler() {}
	virtual hkResult addGeometry1() = 0;
	virtual hkResult addGeometry2() = 0;
	virtual hkResult addGeometryInstance() = 0;
	virtual hkResult setGeometryPickable() = 0;
	virtual hkResult setGeometryVisibility() = 0;
	virtual hkResult setGeometryColor() = 0;
	virtual hkResult setGeometryTransparency() = 0;
	virtual hkResult updateGeometry1() = 0;
	virtual hkResult updateGeometry2() = 0;
	virtual hkResult skinGeometry1() = 0;
	virtual hkResult skinGeometry2() = 0;
	virtual hkResult removeGeometry() = 0;
	virtual hkResult updateCamera() = 0;
	virtual hkResult displayPoint() = 0;
	virtual hkResult displayPoint2d() = 0;
	virtual hkResult displayLine2d() = 0;
	virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkUint32 color, int id, int tag) = 0;

	void displayModelSpacePose(int numTransforms, const hkInt16* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkUint32 color, int id, int tag);
};

void hkDebugDisplayHandler::displayModelSpacePose(int numTransforms, const hkInt16* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkUint32 color, int id, int tag)
{
	const hkInt16 numBones = static_cast<hkInt16>(numTransforms);

	for (hkInt16 i = 0; i < numBones; i++)
	{
		hkVector4f p1;

		p1.setTransformedPos(worldFromModel, modelSpacePose[i].getTranslation());

		hkReal boneLen = 1.0f;

		const hkInt16 parent = parentIndices[i];

		// Display connections between child and parent
		if (parent == -1)
		{
			hkVector4f p2;
			p2.set(0, 0, 0);

			p2.setTransformedPos(worldFromModel, p2);
			displayLine(p1, p2, color, id, tag);
		}
		else
		{
			hkVector4f p2;
			p2.setTransformedPos(worldFromModel, modelSpacePose[parent].getTranslation());
			displayLine(p1, p2, color, id, tag);

			hkVector4f bone; bone.setSub(p1, p2);
			boneLen = bone.length<3>().getReal();
			boneLen = (boneLen > 10.0f) ? 10.0f : boneLen;
			boneLen = (boneLen < 0.1f) ? 0.1f : boneLen;
		}

		const hkVector4f worldPosition = p1;
		hkQuaternionf worldRotation; worldRotation.setMul(worldFromModel.getRotation(), modelSpacePose[i].getRotation());

		// Display local axis
		{
			hkVector4f boneLocalFrame;
			const hkReal boneAxisSize = 0.25f;

			hkVector4f p2;
			p1 = worldPosition;
			boneLocalFrame.set(boneAxisSize * boneLen, 0, 0, 0);
			p2.setRotatedDir(worldRotation, boneLocalFrame);
			p2.add(p1);
			displayLine(p1, p2, 0x7fff0000, id, tag);
			p1 = worldPosition;
			boneLocalFrame.set(0, boneAxisSize * boneLen, 0);
			p2.setRotatedDir(worldRotation, boneLocalFrame);
			p2.add(p1);
			displayLine(p1, p2, 0x7f00ff00, id, tag);
			p1 = worldPosition;
			boneLocalFrame.set(0, 0, boneAxisSize * boneLen);
			p2.setRotatedDir(worldRotation, boneLocalFrame);
			p2.add(p1);
			displayLine(p1, p2, 0x7f0000ff, id, tag);
		}
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
