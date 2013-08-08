#ifndef REPRESENTATIONS_ANGLES_H
#define REPRESENTATIONS_ANGLES_H

#include "Representation.h"

struct FootAngles
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * Angles: -32768 to 32767: -Pi to nearly Pi
     */
    int16_t toeLeft;
    int16_t toeRight;
    int16_t heel;
    int16_t arc;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct FootAngles : public ::FootAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
