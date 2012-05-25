#ifndef REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H
#define REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H

#include "representation.h"

struct RepresentationsGlobalSupportPolygon
{

    enum State
    {
        inair = 0,
        touchdown
    };

    struct Representation mBase;

    /* a 3D coordinate in robot reference frame, given in mm */
    struct Coordinate
    {
        float x;
        float y;
        float z;
    } __attribute__((packed));

    /* x, y, and z position for the FL, FR, RL and RR leg aswell as the current state of the foot */
    struct Foot
    {
        Coordinate position;
        uint8_t state;
    } __attribute__((packed));
    Foot feet[4];

    /* the calculated center of the polygon of all touch'downed feet */
    Coordinate CenterOfSupportPolygon;

    /* the calculated center of pressure of all touch'downed feet */
    Coordinate CenterOfPressure;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct GlobalSupportPolygon : public ::RepresentationsGlobalSupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
