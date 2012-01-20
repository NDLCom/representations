/**
 * @file include/representations/gripperstate.h
 *
 * @author Peter Kampmann
 * @date January 2012
 */
#ifndef REPRESENTATIONS_GRIPPER_STATE_H
#define REPRESENTATIONS_GRIPPER_STATE_H

#include "representation.h"
#include "pustate.h"

struct RepresentationsGripperState
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * @brief pustates includes the state of the three fingers of the
     * SeeGrip gripper.
     */
    struct RepresentationsPUState pustate[3];
} __attribute__((packed));

#ifdef __cplusplus
#include <ostream>
#include <iomanip>

namespace Representations
{
    class RepresentationsGripperState : public ::RepresentationsGripperState {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_GRIPPER_STATE_H*/

