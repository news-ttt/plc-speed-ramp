#include "speed_ramp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    int32_t current = 0;
    int i;
    for (i = 1; i <= 20; ++i) {
        current = speed_ramp_step(current, 100, 5);
        assert(current == i * 5);
    }
    assert(speed_ramp_step(98, 100, 5) == 100);
    assert(speed_ramp_step(100, 0, 5) == 95);
    assert(speed_ramp_step(2, 0, 5) == 0);
    assert(speed_ramp_step(2, -10, 5) == -3);
    assert(speed_ramp_step(-10, 10, 5) == -5);
    assert(speed_ramp_step(7, 7, 5) == 7);
    assert(speed_ramp_step(7, 100, 0) == 7);
    assert(speed_ramp_step(7, 100, -1) == 7);
    assert(speed_ramp_step(7, 100, INT32_MIN) == 7);
    assert(speed_ramp_step(INT32_MIN, INT32_MAX, INT32_MAX) == -1);
    assert(speed_ramp_step(INT32_MAX, INT32_MIN, INT32_MAX) == 0);
    assert(speed_ramp_step(INT32_MAX - 1, INT32_MAX, 5) == INT32_MAX);
    assert(speed_ramp_step(INT32_MIN + 1, INT32_MIN, 5) == INT32_MIN);
    /* 小范围穷举：方向正确、不会越过目标、每次变化不超过步长。 */
    for (int32_t c = -30; c <= 30; ++c) {
        for (int32_t target = -30; target <= 30; ++target) {
            for (int32_t step = -1; step <= 12; ++step) {
                int32_t next = speed_ramp_step(c, target, step);
                if (step <= 0) { assert(next == c); continue; }
                int64_t change = (int64_t)next - c;
                assert(change >= -step && change <= step);
                if (c <= target) { assert(next >= c && next <= target); }
                else { assert(next <= c && next >= target); }
            }
        }
    }
    puts("speed_ramp: all tests passed");
    return 0;
}
