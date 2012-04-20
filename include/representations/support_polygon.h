#ifndef REPRESENTATIONS_SUPPORT_POLYGON_H
#define REPRESENTATIONS_SUPPORT_POLYGON_H

#include "representation.h"
#include "representations/sensor_array.h"

struct SupportPolygon
{

    struct Representation mBase;

    /**
     * Array contains the indices of foot support polygon vertices
     */
    uint8_t mIndices[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X*REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y];

    /**
     * Number of support polygon indices
     */
    uint8_t mNumOfIndices;

} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct SupportPolygon : public ::SupportPolygon {} __attribute__((packed));
}; //of namespace
#endif

#endif
