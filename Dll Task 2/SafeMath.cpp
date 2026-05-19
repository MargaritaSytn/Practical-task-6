#include "SafeMath.h"
#include <climits>

SAFEMATH_API bool safeAdd(long long a, long long b, long long* result) {
    if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b)) {
        return false;
    }
    *result = a + b;
    return true;
}

SAFEMATH_API bool safeSub(long long a, long long b, long long* result) {
    if ((b > 0 && a < LLONG_MIN + b) || (b < 0 && a > LLONG_MAX + b)) {
        return false;
    }
    *result = a - b;
    return true;
}

SAFEMATH_API bool safeMul(long long a, long long b, long long* result) {
    if (a == 0 || b == 0) {
        *result = 0;
        return true;
    }
    if (a > 0 && b > 0 && a > LLONG_MAX / b) return false;
    if (a > 0 && b < 0 && b < LLONG_MIN / a) return false;
    if (a < 0 && b > 0 && a < LLONG_MIN / b) return false;
    if (a < 0 && b < 0 && a < LLONG_MAX / b) return false;

    *result = a * b;
    return true;
}

SAFEMATH_API bool safeDiv(long long a, long long b, long long* result) {
    if (b == 0) return false;
    if (a == LLONG_MIN && b == -1) return false;

    *result = a / b;
    return true;
}