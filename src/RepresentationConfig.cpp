#include "represupport/RepresentationConfig.hpp"
#include "represupport/RepresentationTimestamp.h"

using namespace represupport;

Config::Config(struct NDLComNode &node,
               const RepresentationsRegisterId firstDynamicRegisterId,
               RepresentationTimestamp (*timeStamper)())
    : ndlcom::NodeHandlerBase(node, config.handler, "represupport::Config") {
    representationConfigInit(&config, firstDynamicRegisterId, timeStamper);
}

#ifdef __linux
Config::Config(struct NDLComNode &node,
               const RepresentationsRegisterId firstDynamicRegisterId)
    : ndlcom::NodeHandlerBase(node, config.handler, "represupport::Config") {
    representationConfigInitDefault(&config, firstDynamicRegisterId);
}
#endif

Config::~Config() {
    /* destroy owned packetHandlers: */
    while (!packetHandler.empty()) {
        destroyRepresentationPacketHandler<represupport::PacketHandler>(
            packetHandler.front());
    }
    /* destory owned registers. explictly empy the vector before this
     * object is removed to prevent any use-after-free like stuff. also, in
     * case some action is needed later, we won't forget as easily that
     * this vector exists. */
    while (!allRegisters.empty()) {
        /* mind-model: the shared_ptr moves our of scope and deletes the
         * managed object... */
        allRegisters.pop_back();
    }
}

void Config::setOwnDeviceIdWriteCallback(
    RepresentationsRegisterWriteCallback callback) {
    config.regInfo_ndlcomOwnDeviceId.writeCallback = callback;
}

void Config::printStatus(const std::string prefix) const {
    HandlerCommon::printStatus(prefix);
    std::string newPrefix = "  " + prefix;
    out << newPrefix << "represupportPacketHandler:\n";
    for (auto it : packetHandler) {
        it->printStatus(newPrefix);
    }
}

void Config::registerHandler() {
    /* will also register the internal NDLComNodeHandler */
    representationConfigRegister(&config, &caller);
}

void Config::deregisterHandler() {
    /* will also deregister the internal NDLComNodeHandler */
    representationConfigDeregister(&config);
}

void Config::send(const RepresentationId id, const NDLComId receiverId,
                  void *payload, const size_t dataLen) {
    representationSend(&config, id, receiverId, payload, dataLen);
}

RepresentationTimestamp Config::getCurrentMissionTime() const {
    return representationGetCurrentMissionTime(&config);
}

// this function looks very suspiciously stupid... dangerous...
RepresentationsRegisterId
Config::addRegister(struct RegisterInformation *info) {
    return registerStorageAdd(&config.storage, info);
}
