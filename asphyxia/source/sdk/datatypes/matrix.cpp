#include "matrix.h"

#include "qangle.h"

#include "../../utilities/math.h"

[[nodiscard]] QAngle_t Matrix3x4_t::ToAngles() const
{
	const Vector_t vecForward = this->GetForward();
	const Vector_t vecLeft = this->GetLeft();
	const float flUpZ = this->arrData[2][2];

	const float flLength2D = vecForward.Length2D();
	const float flPitch = M_RAD2DEG(std::atan2f(-vecForward.z, flLength2D));

	if (flLength2D > 0.001f)
		return { flPitch, M_RAD2DEG(std::atan2f(vecForward.y, vecForward.x)), M_RAD2DEG(std::atan2f(vecLeft.z, flUpZ)) };

	return { flPitch, M_RAD2DEG(std::atan2f(-vecLeft.x, vecLeft.y)), 0.0f };
}