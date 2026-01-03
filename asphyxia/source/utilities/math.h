#pragma once

#include "../common.h"
#include <type_traits>
#include <corecrt_math.h>
#include <cstdlib>
#include <ctime>

#define M_DEG2RAD(DEGREES) ((DEGREES) * (MATH::_PI / 180.f))
#define M_RAD2DEG(RADIANS) ((RADIANS) * (180.f / MATH::_PI))
#define M_LERP(X0, X1, FACTOR) ((X0) + ((X1) - (X0)) * (FACTOR))
#define M_COS(ANGLE) cos(ANGLE)
#define M_SIN(ANGLE) sin(ANGLE)
#define M_TAN(ANGLE) tan(ANGLE)
#define M_POW(BASE, EXPONENT) pow(BASE, EXPONENT)
#define M_ABS(VALUE) abs(VALUE)
#define M_SQRT(VALUE) sqrt(VALUE)
#define M_FLOOR(VALUE) floor(VALUE)

namespace MATH
{
	

	inline constexpr float _PI = 3.141592654f;
	inline constexpr float _2PI = 6.283185307f;
	inline constexpr float _HPI = 1.570796327f;
	inline constexpr float _QPI = 0.785398163f;
	inline constexpr float _1DIV2PI = 0.159154943f;
	inline constexpr float _PHI = 1.618033988f;

	bool Setup();

	template <typename T>
	[[nodiscard]] CS_INLINE constexpr const T& Min(const T& left, const T& right) noexcept
	{
		return (right < left) ? right : left;
	}

	template <typename T>
	[[nodiscard]] CS_INLINE constexpr const T& Max(const T& left, const T& right) noexcept
	{
		return (right > left) ? right : left;
	}

	template <typename T>
	[[nodiscard]] CS_INLINE constexpr const T& Clamp(const T& value, const T& minimal, const T& maximal) noexcept
	{
		return (value < minimal) ? minimal : (value > maximal) ? maximal : value;
	}

	template <typename T> requires (std::is_integral_v<T>)
		[[nodiscard]] CS_INLINE constexpr bool IsPowerOfTwo(const T value) noexcept
	{
		return value != 0 && (value & (value - 1)) == 0;
	}

	inline int(CS_CDECL* fnRandomSeed)(int iSeed) = nullptr;
	inline float(CS_CDECL* fnRandomFloat)(float flMinValue, float flMaxValue) = nullptr;
	inline float(CS_CDECL* fnRandomFloatExp)(float flMinValue, float flMaxValue, float flExponent) = nullptr;
	inline int(CS_CDECL* fnRandomInt)(int iMinValue, int iMaxValue) = nullptr;
	inline float(CS_CDECL* fnRandomGaussianFloat)(float flMean, float flStdDev) = nullptr;

}