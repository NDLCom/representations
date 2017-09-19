#ifndef REPRESENTATION_TYPEDPAYLOAD_HPP
#define REPRESENTATION_TYPEDPAYLOAD_HPP

#include "ndlcom/Payload.hpp"

#include "representations/id.hpp"

#include <stdexcept>

namespace represupport {

/**
 * These are only slighly useful, but add a lot of background checks:
 *
 * Payload-class for "Incoming" and "Outgoing" introduce type-checking for
 * known representation types, as well as size-check for the statically sized
 * messages
 *
 * This class is a templated class, so it cannot be used in containers...
 */
template <typename T>
struct TypedIncomingPayload : public ndlcom::IncomingPayload {
    /**
     * provides the representation type of the payload
     */
    typedef T RepreT;
    /**
     * in the "incoming" case we just reuse the ctor of the base-class and add
     * some additional sanity checks for the size and packetId.
     */
    template <typename... Args>
    TypedIncomingPayload(Args &&... args)
        : ndlcom::IncomingPayload(std::forward<Args>(args)...) {
        /* small sanity check */
        if (header.mDataLen < sizeof(struct Representation)) {
            throw std::runtime_error(
                "cannot create TypedIncomingPayload with "
                "payload smaller than minimal Representation size (" +
                std::to_string(header.mDataLen) + "bytes)");
        }
        /**
         * bigger sanity check: granted, throwing like this is is rather
         * harsh... this will complain if the size of the incoming packet is
         * either not exactly correct (for fixed-sized packets) or too small
         * (for dynamically sized ones). Note that the sender controls the
         * packet size! so be sure to catch exceptions!
         */
        if (represupport::RepreTypeHasDynamicSize<RepreT>::value) {
            if (header.mDataLen < sizeof(RepreT)) {
                throw std::runtime_error(
                    "too small payload size for dynamically sized packets, "
                    "expected at least " +
                    std::to_string(sizeof(RepreT)) + " got " +
                    std::to_string(header.mDataLen));
            }
        } else {
            if (header.mDataLen != sizeof(RepreT)) {
                throw std::runtime_error("wrong payload size, expected " +
                                         std::to_string(sizeof(RepreT)) +
                                         " got " +
                                         std::to_string(header.mDataLen));
            }
        }
        /**
         * also check the mBase.mId... good idea? less flexible, but more safe
         *
         * the double-cast looks suspicious...
         *
         * NOTE: by referring to "mBase" on type instead of just casting to a
         * "struct Representations" this also silently enforces the naming of
         * the first member struct.
         */
        const RepresentationId pId = getRepresentation()->mId;
        if (pId != represupport::RepreTypeToId<RepreT>::value) {
            throw std::runtime_error(
                "invalid mBase.mId in data of TypedIncomingPayload with, "
                "expected '" +
                std::to_string(represupport::RepreTypeToId<RepreT>::value) +
                "' but got '" + std::to_string(pId) + "'");
        }
    };

    /**
     * just casting the data into a fixed structure is not very helpfull for
     * dynamically sized messages.
     *
     * so this accessor is compilable in case it makes actually sense, because
     * for "dynamically sized" packets, their representation struct may (in
     * fact does) not represent the full packet -- it can have appended extra
     * bytes after the struct (which makes them dynamically sized). so
     * conversion into a typed pointer is stupid.
     *
     * no size-checks needed, already done by the ctor.
     *
     * - only provide casted "const pointer"?
     * - why "get()"? better: "repre()", "cast()", "access()", "typed()"?
     */
    const RepreT *get() const {
        static_assert(
            !represupport::RepreTypeHasDynamicSize<RepreT>::value,
            "cannot call the casting 'get()' on dynamically sized packets");
        return static_cast<const RepreT *>(
            static_cast<const void *>(data()));
    }
    /**
     * while this does make sense, but may not be helpful...?  no size-checks
     * needed, already done by the ctor.
     */
    const Representation *getRepresentation() const {
        return static_cast<const Representation *>(
            static_cast<const void *>(data()));
    }
};

/**
 * @brief convenience container for known "representation" types
 *
 * adds a new constuctor for statically sized packet, where only a reference to
 * T is given, the rest comes from the known properties via template magic.
 *
 * I cannot think of additional checks to be added at this stage?
 *
 * the "normal" ctor (with void-pointer and size_t) is only enabled for
 * dynamically sized packets.
 */
template <typename T> struct TypedOutgoingPayload : ndlcom::OutgoingPayload {
    /**
     * provides the representation type of the payload
     */
    typedef T RepreT;
    /**
     * convenience for known-size types...
     *
     * one solution to get "std::enable_if" working, see:
     *  https://stackoverflow.com/a/38540922/7374642
     *
     * additionally check with static_assert
     */
    template <typename X = RepreT,
              typename SFINAE = typename std::enable_if<
                  !represupport::RepreTypeHasDynamicSize<X>::value>::type>
    TypedOutgoingPayload(const NDLComId _receiverId, RepreT val)
        : ndlcom::OutgoingPayload(_receiverId, &val, sizeof(val)) {
        static_assert(!represupport::RepreTypeHasDynamicSize<RepreT>::value,
                      "cannot use this ctor of TypedOutgoingPayload for "
                      "dynamically sized packets");
    };
    /**
     * no static_assert or any checks, as using existing ctors even for
     * statically sized object might be desired? as far as I can see, there is
     * only one sensible ctor to the parent-class, which will expect receiverId,
     * payload_pointer and payload_length.
     *
     * the actual "type" to obtain the representationId will be typedef'ed
     * anyhow, and trying to retrieve an representationId in calling functions
     * will fail for absolutely invalid types, like "int".
     *
     * wtf: still needs the "enable_if" construct to prevent this ctor to
     * accidentally be involved in overload resolution...?
     */
    template <typename... Args, typename X = RepreT,
              typename SFINAE = typename std::enable_if<
                  represupport::RepreTypeHasDynamicSize<X>::value>::type>
    TypedOutgoingPayload(Args &&... args)
        : ndlcom::OutgoingPayload(std::forward<Args>(args)...){};
};

} // namespace represupport

#endif /*REPRESENTATION_TYPEDPAYLOAD_HPP*/
