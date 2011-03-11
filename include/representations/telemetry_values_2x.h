#ifndef _TELEMETRYVALUES_2X_H_
#define _TELEMETRYVALUES_2X_H_

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct TelemetryValues_2x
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
        int16_t val1;
        int16_t val2;
        int16_t val3;
        int16_t val4;
        int16_t val5;
        int16_t val6;
        int16_t val7;
        int16_t val8;
        int16_t val9;
        int16_t val10;
        int16_t val11;
        int16_t val12;
        int16_t val13;
        int16_t val14;
        int16_t val15;
        int16_t val16;
        int16_t val17;
        int16_t val18;
        int16_t val19;
        int16_t val20;
        int16_t val21;
        int16_t val22;
        int16_t val23;
        int16_t val24;
        int16_t val25;
        int16_t val26;
        int16_t val27;
        int16_t val28;
        int16_t val29;
        int16_t val30;
        int16_t val31;
        int16_t val32;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif //_TELEMETRYVALUES_2X_H_
