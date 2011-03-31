#ifndef _BLDCJOINTTELEMETRYVALUES_H_
#define _BLDCJOINTTELEMETRYVALUES_H_

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct BLDCJoint_TelemetryValues
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        /**
         * Rotation around x-Axis. -32767 to 32767: -Pi to Pi
         */
        int16_t value0;
        int16_t value1;
        int16_t value2;
        int16_t value3;
        int16_t value4;
        int16_t value5;
        int16_t value6;
        int16_t value7;
        int16_t value8;
        int16_t value9;
        int16_t value10;
        int16_t value11;
        int16_t value12;
        int16_t value13;
        int16_t value14;
        int16_t value15;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif //_BLDCJOINTTELEMETRYVALUES_H_
