#pragma once
#include <cstdint>

class XorShift {
   public:
    XorShift(uint32_t seed = 123456789) : x(seed) {}

    uint32_t next() {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }

    uint32_t next(uint32_t n) {
        return next() % n;
    }

    float nextFloat() {
        return static_cast<float>(next()) / static_cast<float>(UINT32_MAX);
    }

    float nextFloat(float min, float max) {
        return min + (max - min) * nextFloat();
    }

   private:
    uint32_t x;
};
