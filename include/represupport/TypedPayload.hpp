#ifndef REPRESENTATION_TYPEDPAYLOAD_HPP
#define REPRESENTATION_TYPEDPAYLOAD_HPP

#include "ndlcom/Payload.hpp"

#include "representations/id.hpp"

#include <stdexcept>

namespace represupport {

/**
 * these are only slighly useful:
 *
 * these introduce type-checking for known representation types, as well as
 * size-check for the statically sized messages
 *
 * this class is a templated class, so we cannot use it in containers...
 */
template <typename T>
struct TypedIncomingPayload : public ndlcom::IncomingPayload {
    typedef T RepreT;
    /**
     * in the "incoming" case we just reuse the ctor of the base-class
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
         * also check the mBase.mId... good idea? less flexible, but more safe
         *
         * the double-cast looks suspicious...
         *
         * NOTE: by referring to "mBase" on type instead of just casting to a
         * "struct Representations" this also silently enforces the naming of
         * the first member struct.
         */
        const RepresentationId pId =
            static_cast<const RepreT *>(
                static_cast<const void *>(payload.data()))
                ->mBase.mId;
        if (pId != represupport::RepreTypeToId<T>::value) {
            throw std::runtime_error(
                "invalid mBase.mId in data of TypedIncomingPayload with, "
                "expected '" +
                std::to_string(represupport::RepreTypeToId<T>::value) +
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
     * - only provide casted "const pointer"?
     * - why "get()"? better: "repre()", "cast()", "access()", "typed()"?
     */
    const RepreT *get() const {
        static_assert(!represupport::RepreTypeHasDynamicSize<RepreT>::value,
                      "cannot call the casting 'get()' on dynamically sized packets");
        return static_cast<const RepreT *>(payload.void_data());
    }
    /** while this makee sense, but may not be helpfull: */
    const Representation *getRepresentation() const {
        return static_cast<const Representation *>(payload.void_data());
    }
};

// better to have a single ctor, which accepts T. and use std::enable_if to
// only accept statically sized representation types? naahw, dunno...
template <typename T> struct TypedOutgoingPayload : ndlcom::OutgoingPayload {
    typedef T RepreT;

    // convenience for known-size types...
    //
    // one solution to get "std::enable_if" working, see:
    //  https://stackoverflow.com/a/38540922/7374642
    //
    template <typename X = RepreT,
              typename SFINAE = typename std::enable_if<
                  !represupport::RepreTypeHasDynamicSize<X>::value>::type>
    TypedOutgoingPayload(const NDLComId _receiverId, RepreT val)
        : ndlcom::OutgoingPayload(_receiverId, &val, sizeof(val)) {
        static_assert(
            !represupport::RepreTypeHasDynamicSize<RepreT>::value,
            "cannot create TypedOutgoingPayload for dynamically sized packets");
    };

    /**
     * no static_assert or any checks, as using existing ctors even for
     * statically sized object might be desired? as far as I can see, there is
     * only one sensible ctor to the parent-class, which will expect receiverId,
     * payload_pointer and payload_length.
     *
     * the actual "type" to obtain the representationId will be typedef'ed
     * anyhow, and trying to retrieve an representationId in calling functions
     * will fail for absolutely invalid types.
     *
     * still needs the "enable_if" construct to prevent this ctor to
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
