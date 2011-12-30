/**
 * @file include/representations/pustate.h
 *
 * @author Peter Kampmann
 * @date Dezember 2012
 */
#ifndef REPRESENTATIONS_PU_STATE_H
#define REPRESENTATIONS_PU_STATE_H

#include "representation.h"

#define REPRESENTATIONS_PUSTATE_BASEBOARD 0x1
#define REPRESENTATIONS_PUSTATE_SENSORFUSION 0x2
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_FPGA_PROXIMAL 0x3
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_FPGA_DISTAL 0x4
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_PSOC_PROXIMAL 0x5
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_PSOC_DISTAL 0x6
#define REPRESENTATIONS_PUSTATE_FORCETORQUE 0x7

/** error codes for the upper 4 Bit in mBoardState, values
 *  here should not be higher than 15 decimal.
 */
#define BOARD_STATUS_OK 0x0
#define BOARD_STATUS_OVER_TEMP 0x1
#define BOARD_STATUS_DEVICE_0_MISSING 0x2
#define BOARD_STATUS_DEVICE_1_MISSING 0x3
#define BOARD_STATUS_DEVICE_2_MISSING 0x4
#define BOARD_STATUS_DEVICE_3_MISSING 0x5
#define BOARD_STATUS_DEVICE_4_MISSING 0x6
#define BOARD_STATUS_DEVICE_5_MISSING 0x7
#define BOARD_STATUS_DEVICE_6_MISSING 0x8
#define BOARD_STATUS_DEVICE_7_MISSING 0x9

struct RepresentationsPUState
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * @brief this decides which type of status packet is here
     * 
     * this values is filled with one of the defines REPRESENTATIONS_PUSTATE_*
     * which are defined above.
     */
    uint8_t mType;
    /**
     * @brief this flag describes the status of the board from which this packet 
     *        comes from.
     *
     * - number of devices attached to this board (0-7), lower 3 bit
     * - general health state (0-1), 1 bit
     * - more defined failure message (0-15), upper 4 bit
     */
    uint8_t mBoardState;
} __attribute__((packed));

#ifdef __cplusplus
#include <ostream>
#include <iomanip>

namespace Representations
{
    class RepresentationsPUState : public ::RepresentationsPUState {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_PU_STATE_H*/

