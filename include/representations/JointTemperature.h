#ifndef REPRESENTATIONS_LEG_TEMPERATURE_H
#define REPRESENTATIONS_LEG_TEMPERATURE_H

#include "Representation.h"

/**
 * Temperature (in m°C)
 */
struct LegTemperature
{
    float tempHip1;
    float tempHip2;
    float tempHip3;
    float tempKnee;
    float tempAnkle;
    float tempToe;
} __attribute__((packed));

struct RepresentationsJointTemperature
{
    struct Representation mBase;

    struct LegTemperature leg[4];
    float tempSpine;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct JointTemperature : public RepresentationsJointTemperature {} __attribute__((packed));
};
#endif

#endif
