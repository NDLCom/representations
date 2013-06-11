/**
 * @file include/representations/JoystickInput.h
 *
 * @author Ahmed Rehman Ghazi
 * @date June 2013
 */
#ifndef REPRESENTATIONS_JOYSTICKINPUT_H
#define REPRESENTATIONS_JOYSTICKINPUT_H

#include "Representation.h"

/**
 * Command to set the desired walking speed in reference to the body coordinate system.
 * This means that you have to change your walking direction if the posture of the robot changes.
 */
struct RepresentationsJoystickInput
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /**
    *  Array of the 12 buttons, true if pressed, false otherwise
    */
    int Button[12];

    /**
    *  Array of the 6 Axis, which each int representing the displacement from origin 
    */
    int Axis[6];


} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct JoystickInput : public ::RepresentationsJoystickInput {} __attribute__((packed));
};
#endif /*__cplusplus*/

#endif /*REPRESENTATIONS_JOYSTICKINPUT_H*/