#include "represupport/RepresentationPacketHandler.hpp"

#include "represupport/RepresentationSupport.h"

using namespace represupport;

void PacketHandler::registerHandler() {
    representationPacketHandlerRegister(&caller, &internal);
}

void PacketHandler::deregisterHandler() {
    representationPacketHandlerDeregister(&caller, &internal);
}

void PacketHandler::send(const RepresentationId id, const NDLComId receiverId,
                         void *payload, const size_t dataLen) {
    // we actually would have to check if this handler is part of _a_ config...
    // skipping this test for now, as I cannot image a case where this
    // happens... "representationCheckPacketHandler()" might be suitable!
    // 
    // same as for the BridgeHandler and NodeHandler...
    representationSend(&caller, id, receiverId, payload, dataLen);
}
