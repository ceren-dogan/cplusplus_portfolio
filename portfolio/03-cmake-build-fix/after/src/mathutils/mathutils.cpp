#include "mathutils.h"

namespace mathutils {
    long long sumRange(long long start, long long end) {
        long long sum = 0;
        for (long long i = start; i <= end; ++i) {
            sum += i;
        }
        return sum;
    }
}
