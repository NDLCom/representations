#include "representations/id.h"
#include "represupport/RepresentationPacketHandler.h"
#include "represupport/RepresentationSupport.h"

void representationPacketHandlerInit(
    struct RepresentationPacketHandler *handler, const RepresentationId packetId,
    RepresentationMapperFunction callback, void *context) {
    INIT_LIST_HEAD(&handler->list);
    handler->packetId = packetId;
    handler->context = context;
    handler->callback = callback;
}

uint8_t representationCheckPacketHandler(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *packetHandler) {
    /* iterate all handlers, check if the one in the argument is present */
    struct RepresentationPacketHandler *it;
    list_for_each_entry(it, &config->representationHandlerList, list) {
        if (it == packetHandler) {
            return 1;
        }
    }
    return 0;
}

/* register new packetId handler */
void representationPacketHandlerRegister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *packetHandler) {
    /* be sure that the given handler is not registered yet */
    if (representationCheckPacketHandler(config, packetHandler)) {
        return;
    }
    list_add(&packetHandler->list, &config->representationHandlerList);
}

/* clear existing handler */
void representationPacketHandlerDeregister(
    struct RepresentationConfig *config,
    struct RepresentationPacketHandler *packetHandler) {
    /* check that the given pointer is really contained in our list */
    if (!representationCheckPacketHandler(config, packetHandler)) {
        return;
    }
    list_del_init(&packetHandler->list);
}
