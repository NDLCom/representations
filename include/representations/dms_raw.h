#ifndef REPRESENTATIONS_DMS_RAW_H
#define REPRESENTATIONS_DMS_RAW_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_DMS_RAW_ADC_NUM 8
#define REPRESENTATIONS_DMS_RAW_TEMP_NUM 2

#ifdef __cplusplus
namespace Representations
{
#endif
    /**
     * \brief ADC measurements.
     * Contains a CMD-id plus a specific payload. Both may be defined in the
     * user code.
     */
    struct DmsRaw
    {
        struct Representation mBase;

        /** Raw adc values */
        uint16_t adc[REPRESENTATIONS_DMS_RAW_ADC_NUM];
        uint16_t temp[REPRESENTATIONS_DMS_RAW_TEMP_NUM];
    } __attribute__((packed));
#ifdef __cplusplus
}; //of namespace
#endif

#endif //of guard
