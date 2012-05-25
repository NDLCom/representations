#ifndef REPRESENTATIONS_DMS_DAC_VALUES_H
#define REPRESENTATIONS_DMS_DAC_VALUES_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_DMS_DAC_VALUES_NUM 6

/**
 * \brief DAC Values.
 */
struct DMSDACValues
{
    struct Representation mBase;
    /**gain value for these dac values. 0..7 */
    uint8_t gain;
    /** Raw dac values */
    uint16_t dac[REPRESENTATIONS_DMS_DAC_VALUES_NUM];
} __attribute__((packed));
#ifdef __cplusplus
namespace Representations
{
    struct DMSDACValues : public ::DMSDACValues {} __attribute__((packed));
}; //of namespace
#endif

#endif //of guard
