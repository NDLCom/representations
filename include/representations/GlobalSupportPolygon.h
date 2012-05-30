#ifndef REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H
#define REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H

#include "representation.h"

/* a 3D coordinate in robot reference frame, given in mm */
struct RepresentationsCoordinate
{
    float x;
    float y;
    float z;
} __attribute__((packed));

struct RepresentationsFoot
{
    struct RepresentationsCoordinate position;
    uint8_t state; /* this in fact is the enum in "kinemtaics::Walking" which can be found in "kinematics/walking.h" */
} __attribute__((packed));


struct RepresentationsGlobalSupportPolygon
{
    struct Representation mBase;

    /* x, y, and z position for the FL, FR, RL and RR leg aswell as the current state of the foot */
    struct RepresentationsFoot feet[4];

    /* the calculated center of the polygon of all touch'downed feet */
    struct RepresentationsCoordinate centerOfSupportPolygon;

    /* the calculated center of pressure of all touch'downed feet */
    struct RepresentationsCoordinate centerOfPressure;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct GlobalSupportPolygon : public ::RepresentationsGlobalSupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
