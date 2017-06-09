#include "represupport/RepresentationPacketHandler.hpp"

using namespace represupport;

void PacketHandler::registerHandler() {
    representationPacketHandlerRegister(&caller, &internal);
}

void PacketHandler::deregisterHandler() {
    representationPacketHandlerDeregister(&caller, &internal);
}
