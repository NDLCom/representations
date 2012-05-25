#ifndef REPRESENTATIONS_DMS_BOARD_CONFIG_H
#define REPRESENTATIONS_DMS_BOARD_CONFIG_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_DMS_BOARD_CONFIG_NUM_DAC 6
#define REPRESENTATIONS_DMS_BOARD_CONFIG_NUM_GAIN_VALUES 8


/**
 * \brief DAC Values.
 */
struct DMSBoardConfig
{
    struct Representation mBase;
    /** Selected gains. */
    uint8_t gain[REPRESENTATIONS_DMS_BOARD_CONFIG_NUM_DAC];
    /** Raw dac values for each gain: dac[gain][dac-port] */
    uint16_t dac[REPRESENTATIONS_DMS_BOARD_CONFIG_NUM_GAIN_VALUES][REPRESENTATIONS_DMS_BOARD_CONFIG_NUM_DAC];
} __attribute__((packed));

/**
 * \brief DAC Values.
 */
struct DMSBoardConfigQuery
{
    struct Representation mBase;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct DMSBoardConfig : public ::DMSBoardConfig {} __attribute__((packed));
    struct DMSBoardConfigQuery : public ::DMSBoardConfigQuery {} __attribute__((packed));
};
#endif

#endif //of guard
