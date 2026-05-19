#pragma once

#ifdef SAFEMATH_EXPORTS
#define SAFEMATH_API extern "C" __declspec(dllexport)
#else
#define SAFEMATH_API extern "C" __declspec(dllimport)
#endif

SAFEMATH_API bool safeAdd(long long a, long long b, long long* result);
SAFEMATH_API bool safeSub(long long a, long long b, long long* result);
SAFEMATH_API bool safeMul(long long a, long long b, long long* result);
SAFEMATH_API bool safeDiv(long long a, long long b, long long* result);