#include "speed_ramp.h"

int32_t speed_ramp_step(int32_t current, int32_t target, int32_t max_step)
{
    if (max_step <= 0) {
        return current;
    }

    /* 先扩展再相减，保证 INT32_MIN 到 INT32_MAX 的跨度不会溢出。 */
    int64_t delta = (int64_t)target - (int64_t)current;
    if (delta > max_step) {
        delta = max_step;
    } else if (delta < -(int64_t)max_step) {
        delta = -(int64_t)max_step;
    }

    /* 结果位于 current 与 target 之间，转换回 int32_t 不会越界。 */
    return (int32_t)((int64_t)current + delta);
}
