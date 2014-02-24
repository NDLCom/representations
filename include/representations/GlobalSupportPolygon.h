#ifndef REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H
#define REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H

#include "Representation.h"

/* a 3D coordinate in robot reference frame, given in mm */
struct RepresentationsCoordinate
{
    float x;
    float y;
    float z;
} __attribute__((packed));

struct RepresentationsQuaternion
{
    float w;
    float x;
    float y;
    float z;
} __attribute__((packed));

struct RepresentationsFoot
{
    struct RepresentationsCoordinate position;
    uint8_t groundContact; /* this in fact is an bool, with "true" for ground contact, and "false" for in air */
} __attribute__((packed));


struct RepresentationsGlobalSupportPolygon
{
    struct Representation mBase;

    /* x, y, and z position for the FL, FR, RL and RR leg as well as the current state of the foot */
    struct RepresentationsFoot feet[4];

    /* the calculated center of the polygon of all touch'downed feet */
    struct RepresentationsCoordinate centerOfSupportPolygon;

    /* the calculated center of pressure of all touch'downed feet */
    struct RepresentationsCoordinate centerOfPressure;

    /* the calculated zero moment point */
    struct RepresentationsCoordinate zeroMomentPoint;

    /* the calculated Center of Mass */
    struct RepresentationsCoordinate centerOfMass;

    /* the estimated floor from MotionFloorEstimator Module*/
    struct RepresentationsCoordinate estimatedFloorNormal;

    /* oh, this is so hacky... just adding another member into this "megapacket" */
    struct RepresentationsQuaternion measuredBodyOrientation;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct GlobalSupportPolygon : public ::RepresentationsGlobalSupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
