/**
 * @file include/representations/pustate.h
 *
 * @author Peter Kampmann
 * @date Dezember 2012
 */
#ifndef REPRESENTATIONS_PU_STATE_H
#define REPRESENTATIONS_PU_STATE_H

#include "representation.h"

#define REPRESENTATIONS_PUSTATE_BASEBOARD 1
#define REPRESENTATIONS_PUSTATE_SENSORFUSION 2
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_FPGA_PROXIMAL 4
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_FPGA_DISTAL 8
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_PSOC_PROXIMAL 16
#define REPRESENTATIONS_PUSTATE_CAMCONTROL_PSOC_DISTAL 32
#define REPRESENTATIONS_PUSTATE_FORCETORQUE 64

#define BOARD_STATUS_OK 1
#define BOARD_STATUS_OVER_TEMP 2
#define BOARD_STATUS_DEVICE_0_MISSING 4
#define BOARD_STATUS_DEVICE_1_MISSING 8
#define BOARD_STATUS_DEVICE_2_MISSING 16
#define BOARD_STATUS_DEVICE_3_MISSING 32
#define BOARD_STATUS_DEVICE_4_MISSING 64
#define BOARD_STATUS_DEVICE_5_MISSING 128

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

