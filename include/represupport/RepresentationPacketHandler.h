#ifndef REPRESENTATIONHANDLER_H
#define REPRESENTATIONHANDLER_H

#include "representations/Representation.h"

#include "ndlcom/Types.h"
#include "ndlcom/NodeHandler.h"
#include "ndlcom/list.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/* forward decl */
struct RepresentationConfig;

/**
 * The per-id-callback for representation handlers.
 *
 * Similar to the NDLComInternalHandlerFkt callback, copied in fact. At least
 * in the moment.
 */
typedef void (*RepresentationMapperFunction)(void *context,
                                             const struct NDLComHeader *header,
                                             const void *payload,
                                             const void *origin);

/**
 * @brief datastructure to describe one handler
 *
 * NDLCom will filter out messages by looking at the receiverId.
 * Represupport in turn will filter out messages per messageId.
 *
 * Each "handler" object consists of a callback-function and the
 * context-pointer. The context pointer can be given by the user during
 * registration of the handler.
 */
struct RepresentationPacketHandler {
    /** our own context, passed into the callback when called */
    void *context;
    /** the actual function which is called */
    RepresentationMapperFunction callback;
    /**
     * Individual handlers are stored in a linked list which is traversed
     * during handling of each message.
     */
    struct list_head list;
    /** which id is handled */
    RepresentationId packetId;
};

/**
 * @brief initialize
 *
 * @param handler
 * @param packetId
 * @param callback
 * @param context pointer passed into the callback function when invoked
 */
void representationPacketHandlerInit(
    struct RepresentationPacketHandler *handler, RepresentationId packetId,
    RepresentationMapperFunction callback, void *context);

/**
 * insert the given handler into the given config struct
 */
void representationPacketHandlerRegister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *handler);

/**
 * clear/remove the given handler from our list of handlers
 */
void representationPacketHandlerDeregister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *handler);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONHANDLER_H*/
