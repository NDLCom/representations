#include "representations/id.h"

#include "repreSupport/RepresentationSupport.h"
#include "repreSupport/RepresentationTimestamp.h"
#include "repreSupport/PingHandler.h"
#include "repreSupport/RoutingTableHandler.h"
#include "repreSupport/RegisterHandler.h"

#include <string.h>

// default implementation to stop, reset and resume a device.
void stopDevice(void *context, const struct NDLComHeader *header,
                const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    config->stopped = 1;
}
void resumeDevice(void *context, const struct NDLComHeader *header,
                  const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    config->stopped = 0;
}
void resetDevice(void *context, const struct NDLComHeader *header,
                 const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    if (config->resetDevice) {
        config->resetDevice();
    }
}

#if WITH_REGISTER
void commSetDeviceIdAfterWriteCallback(const struct RegisterInformation* info) {
    ndlcomNodeSetOwnSenderId(info->node, *(NDLComId*)info->mAddress);
}
void commSetDeviceIdBeforeReadCallback(const struct RegisterInformation* info) {
    *(NDLComId*)info->mAddress = info->node->headerConfig.mOwnSenderId;
}
#endif

void representationConfigInit(struct RepresentationConfig *config,
                              RepresentationTimestampGet getter) {

    bzero(config, sizeof(struct RepresentationConfig));
    config->getTimestamp = getter;

    /* not sure what to do here... this will zero the "current mission time" on
     * "now"...
     *
     * the timestamp is then monotonically increasing.
     */
    config->missionStart = config->getTimestamp();

#if WITH_REGISTER
    // FIXME: proper first dynamic register id?
    registerStorageInit(&config->storage, 0);

    /** the first default-register */
    static uint8_t temp;
    config->reg_ndlcomId.mAddress = &temp;
    config->reg_ndlcomId.mDescription = NULL;
    config->reg_ndlcomId.mType = REPRESENTATIONS_REGISTER_UINT8;
    config->reg_ndlcomId.mpCallbackBeforeRead = &commSetDeviceIdBeforeReadCallback;
    config->reg_ndlcomId.mpCallbackAfterWrite = &commSetDeviceIdAfterWriteCallback;
    /** this register is kinda special... we rely on it having the id "0"! */
    config->reg_ndlcomId.registerId = 0;
    config->reg_ndlcomId.node = config->handler.node;
    registerStorageAdd(&config->storage, &config->reg_ndlcomId);
#endif

    /**
     * by using the "config" pointer itself as "context", the default-handlers
     * can later refer to stored NDLComNode for example.
     *
     * stopping and resume:
     */
    representationMapperRegister(config,
                                 REPRESENTATIONS_REPRESENTATION_ID_RESUME,
                                 &resumeDevice, config);
    representationMapperRegister(config, REPRESENTATIONS_REPRESENTATION_ID_STOP,
                                 &stopDevice, config);
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RESET, &resetDevice, config);
    /**
     * ping and register handlers:
     */
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RepresentationsPing,
        &pingHandler, config);
#if WITH_REGISTER
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RegisterValueWrite,
        &registerValueWriteHandler, config);
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RegisterValueQuery,
        &registerValueQueryHandler, config);
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RegisterDescriptionQuery,
        &registerDescriptionQueryHandler, config);
#endif
    /* routing table. NOTE: only the "request" handled automatically */
    representationMapperRegister(
        config, REPRESENTATIONS_REPRESENTATION_ID_RepresentationsRoutingTable,
        &routingTableRequestHandler, config);

    /* This is the common handler called for every packet to handle. It will
     * use the "config" struct as context pointer. We will register it at the
     * given node.
     *
     * This handler then decides what to do for the different representation
     * types.
     *
     * register after everything else is setup to prevent premature calling of
     * handlers
     */
    ndlcomNodeHandlerInit(&config->handler, representationMapperHandleMessage,
                          NDLCOM_NODE_HANDLER_FLAGS_DEFAULT, config);
}

#ifdef __linux
/* linux-implemenatation to use the default timestamper */
void representationConfigInitDefault(struct RepresentationConfig *config) {
    representationConfigInit(config, representationDefaultLinuxTimestampGet);
}
#endif /* __linux */

void representationConfigRegister(struct RepresentationConfig *config,
                                  struct NDLComNode *node) {
    ndlcomNodeRegisterNodeHandler(node, &config->handler);
}

void representationConfigDeregister(struct RepresentationConfig *config) {
    ndlcomNodeDeregisterNodeHandler(config->handler.node, &config->handler);
}

void representationMapperHandleMessage(void *context,
                                       const struct NDLComHeader *header,
                                       const void *payload,
                                       const void *origin) {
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

    /* and call a handler, if one was registered */
    if (config->table[repre->mId].callback) {
        config->table[repre->mId].callback(config->table[repre->mId].context,
                                           header, payload, origin);
    }
}

/* simple: store the function pointer to reset the device */
void representationSetResetFunction(struct RepresentationConfig *config,
                                    void (*resetFunction)(void)) {
    config->resetDevice = resetFunction;
}

/* register new per-id handler */
void representationMapperRegister(struct RepresentationConfig *config,
                                  const RepresentationId id,
                                  const RepresentationMapperFunction callback,
                                  void *context) {
    config->table[id].callback = callback;
    config->table[id].context = context;
}

/* similar to a constructor in c++ */
void representationPreparePacket(const struct RepresentationConfig *config,
                                 const RepresentationId id, void *payload,
                                 const size_t dataLen) {
    /* just checking for the absolute minimum of size needed for a payload. and
     * we pray for the rest. */
    if (dataLen < sizeof(struct Representation)) {
        return;
    }
    struct Representation *repre = (struct Representation *)(payload);
    /* and fill out the stuff belonging to the representations-header */
    repre->mId = id;
    /* try to obtain a timestamp */
    repre->timestamp = representationGetCurrentMissionTime(config);
}

void representationSend(const struct RepresentationConfig *config,
                        const RepresentationId id, const NDLComId receiverId,
                        void *payload, const size_t dataLen) {
    /* check if we are actually registered at the NDLComNode: */
    if (!config->handler.node) {
        return;
    }
    /* prepare: */
    representationPreparePacket(config, id, payload, dataLen);
    /* send: */
    ndlcomNodeSend(config->handler.node, receiverId, payload, dataLen);
}
