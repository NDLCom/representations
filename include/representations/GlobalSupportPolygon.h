#ifndef REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H
#define REPRESENTATIONS_GLOBALSUPPORTPOLYGON_H

#include "representation.h"

struct RepresentationsGlobalSupportPolygon
{
    struct Representation mBase;

    /* x, y, and z position for the FL, FR, RL and RR leg */
    float footPosition[3][4];

    /* position of the support polygon and the center of pressure */
    float supportPolygonX;
    float supportPolygonY;

    float CoPX;
    float CoPY;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct GlobalSupportPolygon : public ::RepresentationsGlobalSupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
