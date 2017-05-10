#include "representations/id.h"

#include "represupport/PingHandler.h"
#include "represupport/RegisterHandler.h"
#include "represupport/RepresentationSupport.h"
#include "represupport/RepresentationStopResumeReset.h"
#include "represupport/RepresentationTimestamp.h"
#include "represupport/RoutingTableHandler.h"

#include <string.h>

/**
 * @brief Unchangable deviceId register, which every ndlcom-instance has
 *
 * Always uses registerId "0" with a minimal description
 *
 */
CREATE_REGISTER_DESC(REGISTERNAME_TO_DESCNAME(ndlcomOwnDeviceId),
                     "Current node id")
CREATE_REGISTER_PROPS(REGISTERNAME_TO_PROPSNAME(ndlcomOwnDeviceId), 0, uint8_t,
                      REGISTERNAME_TO_DESCNAME(ndlcomOwnDeviceId))

/* forward decl */
void representationMapperHandleMessage(void *context,
                                       const struct NDLComHeader *header,
                                       const void *payload, const void *origin);

/**
 * @brief Called when "registerValueWrite" received for deviceId register
 */
void ndlcomDeviceIdWriteCallback(struct RegisterInformation *info,
                                const RepresentationsRegisterValue *toBeWrittenFrom) {
    /**
     * "context" is only set when registered at the NDLComNode by calling
     * representationConfigRegister()
     */
    if (!info->context) {
        return;
    }
    struct NDLComNode *node = (struct NDLComNode *)info->context;
    ndlcomNodeSetOwnSenderId(node, toBeWrittenFrom->as.uint8);
}

/**
 * @brief Called when "registerValueQuery" received for deviceId register
 * 
 * This register does not use the "adress" pointer, instead it store the
 * current NDLComNode into the "context" pointer.
 */
void ndlcomDeviceIdReadCallback(const struct RegisterInformation *info,
                                RepresentationsRegisterValue *toBeReadInto) {
    if (!info->context) {
        return;
    }
    const struct NDLComNode *node = (const struct NDLComNode *)info->context;
    toBeReadInto->as.uint8 = ndlcomNodeGetOwnDeviceId(node);
}

void representationConfigInit(struct RepresentationConfig *config,
                              RepresentationsRegisterId firstDynamicRegisterId,
                              RepresentationTimestampGet getter) {
    /* tabula rasa */
    memset(config, 0, sizeof(struct RepresentationConfig));
    config->getTimestamp = getter;

    INIT_LIST_HEAD(&config->representationHandlerList);

    /*
     * Zero the "current mission time" on "now"...
     *
     * The timestamp will be monotonically increasing from now on.
     */
    config->missionStart = config->getTimestamp();

    registerStorageInit(&config->storage, firstDynamicRegisterId);
    /**
     * The address is not used in the moment as we call the accessor-function
     * which uses the context pointer instead.
     */
    config->regInfo_ndlcomOwnDeviceId.address = NULL;
    /** not having the default read/write callbacks! */
    config->regInfo_ndlcomOwnDeviceId.readCallback = &ndlcomDeviceIdReadCallback;
    config->regInfo_ndlcomOwnDeviceId.writeCallback = &ndlcomDeviceIdWriteCallback;
    /** pointer to the read-only properties */
    config->regInfo_ndlcomOwnDeviceId.props = &regProps_ndlcomOwnDeviceId;
    /* and finally: make this register great again */
    registerStorageAdd(&config->storage, &config->regInfo_ndlcomOwnDeviceId);

    /**
     * where to send strings to
     */
    config->debugMessageDestinationId = 1;

    /**
     * by using the "config" pointer itself as "context", the default-handlers
     * can later refer to stored NDLComNode for example.
     *
     * stopping and resume:
     */
    representationPacketHandlerInit(&config->resumeHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RESUME,
                                    representationResumeDevice, config);
    representationPacketHandlerRegister(config, &config->resumeHandler);
    representationPacketHandlerInit(&config->stopHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_STOP,
                                    representationStopDevice, config);
    representationPacketHandlerRegister(config, &config->stopHandler);
    representationPacketHandlerInit(&config->resetHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RESET,
                                    representationResetDevice, config);
    representationPacketHandlerRegister(config, &config->resetHandler);

    /**
     * ping and register handlers:
     */
    representationPacketHandlerInit(&config->pingHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RepresentationsPing,
                                    pingHandler, config);
    representationPacketHandlerRegister(config, &config->pingHandler);

    representationPacketHandlerInit(&config->registerValueQueryHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RegisterValueQuery,
                                    registerValueQueryHandler, config);
    representationPacketHandlerRegister(config, &config->registerValueQueryHandler);
    representationPacketHandlerInit(&config->registerValueWriteHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RegisterValueWrite,
                                    registerValueWriteHandler, config);
    representationPacketHandlerRegister(config, &config->registerValueWriteHandler);
    representationPacketHandlerInit(&config->registerDescriptionQueryHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RegisterDescriptionQuery,
                                    registerDescriptionQueryHandler, config);
    representationPacketHandlerRegister(config, &config->registerDescriptionQueryHandler);

    /* routing table. NOTE: only the "request" sub-type is handled automatically */
    representationPacketHandlerInit(&config->routingTableHandler,
                                    REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
                                    routingTableRequestHandler, config);
    representationPacketHandlerRegister(config, &config->routingTableHandler);

    /**
     * This initializes the common handler called for every packet directed at
     * "us". It will use the "config" struct as context pointer. This handler
     * will decide what to do for the different packetIds.
     *
     * Note that the callback is not yet registered at the NDLComNode! See
     * representationConfigRegister()
     */
    ndlcomNodeHandlerInit(&config->handler, representationMapperHandleMessage,
                          NDLCOM_NODE_HANDLER_FLAGS_DEFAULT, config);
}

#ifdef __linux
/**
 * linux-implemenatation to use the default timestamper
 */
void representationConfigInitDefault(
    struct RepresentationConfig *config,
    RepresentationsRegisterId firstDynamicRegisterId) {
    representationConfigInit(config, firstDynamicRegisterId,
                             representationDefaultLinuxTimestampGet);
}
#endif /* __linux */

void representationConfigRegister(struct RepresentationConfig *config,
                                  struct NDLComNode *node) {
    ndlcomNodeRegisterNodeHandler(node, &config->handler);
    /*
     * only after being accociated with a special bridge we can know how to
     * access the "deviceId" for the ndlcom-register
     */
    config->regInfo_ndlcomOwnDeviceId.context = config->handler.node;
}

void representationConfigDeregister(struct RepresentationConfig *config) {
    ndlcomNodeDeregisterNodeHandler(config->handler.node, &config->handler);
    config->regInfo_ndlcomOwnDeviceId.context = 0;
}

void representationMapperHandleMessage(void *context,
                                       const struct NDLComHeader *header,
                                       const void *payload,
                                       const void *origin) {
    /* check for empty packets. NOTE: should this move into the "Node"? */
    if (header->mDataLen == 0) {
        return;
    }
    /* prepare pointers by casting the context stuff */
    const struct RepresentationConfig *config =
        (const struct RepresentationConfig *)context;
    const struct Representation *repre = (const struct Representation *)payload;

    /**
     * this is a little bit tricksy: even if handling is currently paused, we
     * still have to handle the RESET and RESUME packets to be able to unpause
     * the pause! */
    if ((config->stopped) &&
        (repre->mId != REPRESENTATIONS_REPRESENTATION_ID_RESET) &&
        (repre->mId != REPRESENTATIONS_REPRESENTATION_ID_RESUME)) {
        return;
    }

    /* iterate all known handlers, and call these which match the packetId */
    struct RepresentationPacketHandler *handler, *temp;
    list_for_each_entry_safe(handler, temp,
            &config->representationHandlerList, list) {
        if (handler->packetId == repre->mId) {
            handler->callback(handler->context, header, payload, origin);
        }
    }
}

void representationPacketHandlerInit(
    struct RepresentationPacketHandler *handler, RepresentationId packetId,
    RepresentationMapperFunction callback, void *context) {
    INIT_LIST_HEAD(&handler->list);
    handler->packetId = packetId;
    handler->context = context;
    handler->callback = callback;
}

/* register new packetId handler */
void representationPacketHandlerRegister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *handler) {
    list_add(&handler->list, &config->representationHandlerList);
}

/* similar to a constructor in c++ */
void representationPreparePacket(const struct RepresentationConfig *config,
                                 const RepresentationId packetId, void *payload,
                                 const size_t dataLen) {
    /* just checking for the absolute minimum of size needed for a payload. and
     * we pray for the rest. */
    if (dataLen < sizeof(struct Representation)) {
        return;
    }
    struct Representation *repre = (struct Representation *)(payload);
    /* and fill out the stuff belonging to the representations-header */
    repre->mId = packetId;
    /* try to obtain a timestamp */
    repre->timestamp = representationGetCurrentMissionTime(config);
}

void representationSend(const struct RepresentationConfig *config,
                        const RepresentationId packetId,
                        const NDLComId receiverId, void *payload,
                        const size_t dataLen) {
    /* check if we are actually registered at the NDLComNode: */
    if (!config->handler.node) {
        return;
    }
    /**
     * this is really harsh... will prevent ANY pakets from being sent after a
     * "stop" was received.
     */
    if (config->stopped &&
        (packetId != REPRESENTATIONS_REPRESENTATION_ID_RESUME) &&
        (packetId != REPRESENTATIONS_REPRESENTATION_ID_RESET)) {
        return;
    }
    /* prepare: */
    representationPreparePacket(config, packetId, payload, dataLen);
    /* send: */
    ndlcomNodeSend(config->handler.node, receiverId, payload, dataLen);
}
