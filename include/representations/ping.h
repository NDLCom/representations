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
     * @brief this decides which type of ping-packet is here
     *
     * - on receiving a REPRESENTATIONS_PING_REQUEST, the node should response by a 
     *   REPRESENTATIONS_PING_REPLY, with his local clockvalue copied into mCurrentTimeCounter. the
     *   response should be as immediately as possible... also, he should copy the value of mPaketId
     *   into the generated response
     *
     * - on receiving a REPRESENTATIONS_PING_REPLY, the node may do what he wants. usually this
     *   means interpreting the reply.
     *
     * - on receiving a REPRESENTATIONS_PING_SETTIME, the client should change his local clock
     *   value, according to mCurrentTimeCounter. it should also reponse as usual, with his local
     *   clock-value (in fact the one he just set). and copy the value of mPaketId into the
     *   response
     */
    uint8_t mType;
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
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_PING_H*/

