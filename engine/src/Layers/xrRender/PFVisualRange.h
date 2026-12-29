#pragma once

#include "../../xrEngine/Environment.h"

// COP_ENGINE_PATCH: COP-ENG-350
// The static pass tests the closest point of each bounding sphere. The R4
// composite must reach the sky at that same radial distance, even when the
// weather fog extends past the camera. Keep the simulation fog untouched.
struct PFVisualRange
{
	float fogFar;
	float limit;

	PFVisualRange(u32 profile, float farPlane, float weatherFogFar)
	{
		float nearDistance = 0.f;
		// COP_ENGINE_PATCH: COP-ENG-017
		// COP_ENGINE_PATCH: COP-ENG-018
		if (!PFFarViewAbsoluteVisualFog(profile, nearDistance, fogFar))
			fogFar = weatherFogFar * PFFarViewDistanceScale(profile) + PFFarViewFogExtension(profile);

		limit = _min(farPlane, fogFar);
	}
};
