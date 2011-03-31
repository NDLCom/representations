#ifndef _ANKLEJOINTTELEMETRYVALUES_H_
#define _ANKLEJOINTTELEMETRYVALUES_H_

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct AnkleJoint_TelemetryValues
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
        int16_t value16;
        int16_t value17;
        int16_t value18;
        int16_t value19;
        int16_t value20;
        int16_t value21;
        int16_t value22;
        int16_t value23;
        int16_t value24;
        int16_t value25;
        int16_t value26;
        int16_t value27;
        int16_t value28;
        int16_t value29;
        int16_t value30;
        int16_t value31;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif //_ANKLEJOINTTELEMETRYVALUES_H_
