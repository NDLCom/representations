/**
 * @file include/representations/valve_control_board.h
 *
 * @author Peter Kampmann
 * @date February 2012
 */
#ifndef VALVE_CONTROL_BOARD_H
#define VALVE_CONTROL_BOARD_H

#include "representation.h"

#define MAX_VALVE_CONTROL_PAYLOAD 16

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
    
} __attribute__((packed));

#ifdef __cplusplus
#include <ostream>
#include <iomanip>

namespace Representations
{
    class RepresentationsValveControl : public ::RepresentationsValveControl {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_PU_STATE_H*/

