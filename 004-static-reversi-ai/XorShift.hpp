#include <cstdint>

class XorShift {
   public:
    XorShift(uint32_t seed = 2463534242) : x(seed) {}

    uint32_t next() {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        return x;
    }

   private:
    uint32_t x;
};
