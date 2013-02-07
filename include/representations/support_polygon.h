#ifndef REPRESENTATIONS_SUPPORT_POLYGON_H
#define REPRESENTATIONS_SUPPORT_POLYGON_H

#include "representation.h"

#define MAX_POLYGON_VERTICES 16

// Defines a point in x-y plane in foot coordinate system
struct SupportPolygonPoint {
    float x;
    float y;
} __attribute__((packed));

struct SupportPolygon
{

    struct Representation mBase;

    /**
     * Array contains the coordinates of foot support polygon vertices
     * NOTE: The coordinates are local coordinates in x-y plane
     */
    struct SupportPolygonPoint mVertices[MAX_POLYGON_VERTICES];

    /**
     * Number of support polygon vertices
     */
    uint8_t mNumOfVertices;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct SupportPolygonPoint : public ::SupportPolygonPoint {} __attribute__((packed));
    struct SupportPolygon : public ::SupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
