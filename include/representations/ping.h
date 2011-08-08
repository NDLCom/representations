/**
 * @file include/representations/ping.h
 *
 * @author Martin Zenzes
 * @date July 2011
 */
#ifndef REPRESENTATIONS_PING_H
#define REPRESENTATIONS_PING_H

#include "representation.h"

#define REPRESENTATIONS_PING_REQUEST 0x01
#define REPRESENTATIONS_PING_REPLY 0x02
#define REPRESENTATIONS_PING_SETTIME 0x04

struct RepresentationsPing
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * @brief this decides how this packet should be interpreted
     *
     * - on receiving a REPRESENTATIONS_PING_REQUEST, the node should response by a 
     *   REPRESENTATIONS_PING_REPLY, with his local clockvalue copied into mCurrentTimeCounter. the
     *   response should be as immediately as possible... also, he should copy the value of mPaketId
     *   into the generated response
     *
     * - on receiving a REPRESENTATIONS_PING_REPLY, the node may do what he wants
     *
     * - on receiving a REPRESENTATIONS_PING_SETTIME, the client should change his local clock
     *   value, according to mCurrentTimeCounter. it should also reponse as usual, with his local
     *   clock-value (in fact the one he just set). and copy the value of mPaketId into the
     *   response
     */
    uint8_t mDirection;
    /**
     * @brief the real valuable "payload" of the Ping packet
     *
     * - in a REPLY, this value contains the then valid local timeCounter
     * - in a REQUEST, this value may be ignored
     * - in a SETTIME, this value should be copied into the local timecounter
     */
    uint64_t mCurrentTimeCounter;
    /**
     * @brief this should be "unique" for one request/reply combination
     *
     * so when generating a PingReply, the client should copy the mPaketId from the received request
     *
     * when sending a ping request to a client, the host may create some unique number by
     * itself. since it's not used by the client, this value could also be ignored in theory.
     *
     * this is only used to distinguish between different pings in case of multiple responses. just
     * to be sure.
     */
    uint16_t mPaketId;
} __attribute__((packed));

#ifdef __cplusplus
#include <ostream>
#include <iomanip>

namespace Representations
{
    class Ping : public ::RepresentationsPing {} __attribute__((packed));

    /* this one is more suited for debug-printing, than for machine-parsable logfiles. we do some
     * effort here to have a pretty format, which can be understood fastly.
     *
     * usage: std::cout << msg << std::endl* */
    std::ostream &operator<<(std::ostream &stream, const Ping &obj)
    {
        switch (obj.mDirection)
        {
            case REPRESENTATIONS_PING_REQUEST:
                stream << "REQUEST ";
                break;
            case REPRESENTATIONS_PING_REPLY:
                stream << "REPLY ";
                break;
            case REPRESENTATIONS_PING_SETTIME:
                stream << "SETTIME ";
                break;
            default:
                stream << "unkown type ";
        }

        unsigned long long time_us = obj.mCurrentTimeCounter;
        unsigned long long time_d = 0;
        unsigned long long time_h = 0;
        unsigned long long time_m = 0;
        unsigned long long time_s = 0;
        unsigned long long time_ms = 0;

        unsigned long long us_per_d = 86400000000ULL;
        unsigned long long us_per_h = 3600000000ULL;

        if (time_us / us_per_d)
        {
            time_d =  time_us / us_per_d;
            time_us -= time_d*us_per_d;
        }
        if (time_us / us_per_h)
        {
            time_h =  time_us / us_per_h;
            time_us -= time_h*us_per_h;
        }
        if (time_us / (1000000*60))
        {
            time_m =  time_us / (1000000*60);
            time_us -= time_m*(1000000*60);
        }
        if (time_us / (1000000))
        {
            time_s =  time_us / (1000000);
            time_us -= time_s*(1000000);
        }
        if (time_us / (1000))
        {
            time_ms =  time_us / (1000);
            time_us -= time_ms*(1000);
        }

        stream << "PaketId=" << std::setw (5) << (int)obj.mPaketId << " CurrentTimeCounter="
                             << std::setw (15) << obj.mCurrentTimeCounter << " ["
                             << std::setw (2) << time_d << "d "
                             << std::setw (2) << time_h << "-"
                             << std::setw (2) << time_m << "-"
                             << std::setw (2) << time_s << ":"
                             << std::setw (3) << time_ms
                             << std::setw (3) << time_us << "]";

        return stream;
    };

    
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_PING_H*/

