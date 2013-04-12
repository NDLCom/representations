#ifndef REPRESENTATIONS_GRIPPERANGLES_H
#define REPRESENTATIONS_GRIPPERANGLES_H

#include "representations/Representation.h"

struct RepresentationsGripperAngles
{
    struct Representation mBase;

    /* 16bit fixed point angles, where i just propose to use
     *   -32768 .. +32765
     *    -pi   ..   pi
     * so we don't have to care about wrap-arounds since the integer itself will do this for us.
     *
     * this message contains the set of angles for a complete gripper-state, all angles as they are
     * seens from a "high-level perspective"
     */
    int16_t leftProximal;
    int16_t leftDistal;
    int16_t middleProximal;
    int16_t middleDistal;
    int16_t rightProximal;
    int16_t rightDistal;
    int16_t swing;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsGripperAngles: public ::RepresentationsGripperAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif/*REPRESENTATIONS_GRIPPERANGLES_H*/
