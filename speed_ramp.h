#ifndef PLC_SPEED_RAMP_H
#define PLC_SPEED_RAMP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 每次调用向目标移动最多 max_step，禁止越过目标。
 * max_step <= 0 时保持 current。参数及返回值均可映射到 PLC DINT。
 * 无内部状态；调用方保存返回值，供下一周期作为 current 传入。
 */
int32_t speed_ramp_step(int32_t current, int32_t target, int32_t max_step);

#ifdef __cplusplus
}
#endif

#endif
