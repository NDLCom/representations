/**
 * @file include/representations/valve_control_board.h
 *
 * @author Peter Kampmann
 * @date February 2012
 */
#ifndef VALVE_CONTROL_BOARD_H
#define VALVE_CONTROL_BOARD_H

#include "Representation.h"

#define MAX_VALVE_CONTROL_PAYLOAD 60

#define VALVECONTROL_ID 2
#define BASEBOARD_ID 1

/** message identifiers from ValveControl to BaseBoard */
#define VALVECONTROL_BOARD_STATE 1
#define VALVECONTROL_BOARD_STATE_SIZE 5
#define VALVECONTROL_ENCODER_1 2
#define VALVECONTROL_ENCODER_1_SIZE 8
#define VALVECONTROL_ENCODER_2 3
#define VALVECONTROL_ENCODER_2_SIZE 8
#define VALVECONTROL_TEMP 4
#define VALVECONTROL_TEMP_SIZE 2
#define VALVECONTROL_PRESSURE 5
#define VALVECONTROL_PRESSURE_SIZE 60
#define VALVECONTROL_TEMP_PRES 6
#define VALVECONTROL_TEMP_PRES_SIZE 60

/** message identifiers from BaseBoard to ValveControl */
#define BASEBOARD_CONTROL_FLAGS 1
#define BASEBOARD_PWM_VALVE_COMMAND 6
#define BASEBOARD_PROGRAM_SENSOR_LIMITS 2
#define BASEBOARD_VALVE_PROPERTIES 3
#define BASEBOARD_PROGRAM_CAN_IDENTIFIER 3
#define BASEBOARD_CTRL_CMD 4
#define BASEBOARD_SLIP_DETECTION 6

/* temporary defines, to be removed later... */
#define FINGER_LEFT 0
#define FINGER_MIDDLE 1
#define FINGER_RIGHT 2
#define SWING 3
#define PROXIMAL 0
#define DISTAL 1

struct RepresentationsValveControl
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * @brief this register contains the necessary message id for the
     *        can controller packet transmission
     *        Ids that only transmit a partial set of information are
     *        processed in a way that all data belonging to the
     *        message set are transmitted at once.
     */
    uint8_t messageId;

    /**
     * @brief this array contains the actual payload
     */
    uint8_t messageContent[MAX_VALVE_CONTROL_PAYLOAD];

    /**
     *  @brief enhancement that makes it able to distinguish between
     *         an valve control state that is zero and an inactive valve control.
     *         this package prevents us sending the packet with a constant frequency
     */
    uint8_t isActive;
    
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsValveControl : public ::RepresentationsValveControl {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_PU_STATE_H*/

