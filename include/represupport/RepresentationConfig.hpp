#ifndef REPRESENTATION_REPRESENTATIONCONFIG_HPP
#define REPRESENTATION_REPRESENTATIONCONFIG_HPP

#include "ndlcom/InternalHandler.hpp"

#include "represupport/RepresentationSupport.h"
#include "represupport/RepresentationPacketHandler.h"
#include "represupport/RepresentationPacketHandler.hpp"
#include "represupport/RegisterSupport.hpp"

#include <memory>
#include <vector>

namespace represupport {

/**
 * this cpp-wrapper does basically provide nothing on its own except some
 * housekeeping ;-)
 *
 * The "Config" is a specialized "NodeHandler", e.g.: it is registered at a
 * "NDLComNode" and called for each message directed at its receiverId. The
 * NDLComNode in turn has to be connected to the NDLComBridge in order to
 * connect to actual interfaces.
 *
 * NOTE: By directly inheriting "NodeHandlerBase" we state that we'll register
 * the c-level callback ourselves... dangerous terretory! Another reason is
 * because we have to implement the "registerHandler" outselves.
 */
class Config : public ndlcom::NodeHandlerBase {
  public:
    Config(struct NDLComNode &node,
           const RepresentationsRegisterId firstDynamicRegisterId,
           RepresentationTimestamp (*timeStamper)());

#ifdef __linux
    Config(struct NDLComNode &node,
           const RepresentationsRegisterId firstDynamicRegisterId);
#endif

    ~Config();

    /**
     * dont want to provide the default "send" method (which would internally
     * call "ndlcom::Node::send". please use the wrapped one below.
     */
    void send(const NDLComId receiverId, const void *payload,
              const size_t length) = delete;

    /**
     * send typed representation packets. will fill the packetId and timestamp
     * before transmission.
     *
     * will only transmit when registered to a NDLComNode.
     */
    void send(const RepresentationId id, const NDLComId receiverId,
              void *payload, const size_t dataLen);

    /**
     * generic factory function to create new "represupport::PacketHandlers"
     *
     * Note that multiple handlers for the same packetId can be registered.
     */
    template <class T, class... A>
    std::weak_ptr<T> createRepresentationPacketHandler(A... args) {
        static_assert(
            std::is_base_of<represupport::PacketHandler, T>(),
            "can only create classes derived from represupport::PacketHandler");
        std::shared_ptr<T> ret = std::make_shared<T>(config, args...);
        ret->registerHandler();
        packetHandler.push_back(ret);
        return ret;
    }

    /**
     * factory function to create and add register-derived classes at runtime.
     *
     * normally this is done like this:

        std::weak_ptr<class RegisterStatic<float>> p =
                config.createRegister<class RegisterStatic<float>>();

     */
    template <class T, class... A>
        std::weak_ptr<T> createRegister(A... args) {
        static_assert(
            std::is_base_of<represupport::RegisterBase, T>(),
            "can only create classes derived from represupport::RegisterBase");
        std::shared_ptr<T> ret = std::make_shared<T>(&config.storage, args...);
        // have to store the shared_ptr, so the object is kept alive forever
        allRegisters.push_back(ret);
        return ret;
    }

    /**
     * generic removal of the given PacketHandler
     */
    template <class T> void destroyRepresentationPacketHandler(std::weak_ptr<T> a) {
        std::shared_ptr<T> p = a.lock();
        p->deregisterHandler();
        packetHandler.erase(std::remove(packetHandler.begin(), packetHandler.end(), p),
                         packetHandler.end());
    }

    /**
     * wrapper function to add a new register to the contained storage:
     * @brief Print its own "label", then recurses into all owned handlers
     */
    void printStatus(const std::string prefix) const override;

    /**
     * @brief Wrapper function to add a new register to the contained storage:
     *
     * dangerous and "deprecated"... directly goes to c-level interface. could
     * work, but: locking? synchronization?
     *
     * Is this used anywhere?
     */
    RepresentationsRegisterId addRegister(struct RegisterInformation* info);

    /**
     * careful... multithreading... eieiei...
     */
    RepresentationTimestamp getCurrentMissionTime() const;

    /**
     * This will change the c-function pointer which is called for
     * RegisterValueWrites for the special "OwnDeviceId" register. By setting
     * this to NULL, no writes to this register are possible...
     */
    void setOwnDeviceIdWriteCallback(RepresentationsRegisterWriteCallback callback);

    /**
     * will register the NDLComNodeHandler contained in our
     * "RepresentationConfig" struct at the responsible NDLComNode. this
     * function is called by the factory-function from "ndlcom::Node" directly
     * after creation of this object.
     */
    void registerHandler() override final;

    /**
     * remove our handle from the associated ndlcom::Node object. this function
     * is called from the context of ndlcom::Node prior to removal.
     */
    void deregisterHandler() override final;

    /* the c-object which is wrapper by this class */
    struct RepresentationConfig config;

private:
    /* storing the std::weak_ptr of all owned PacketHandler and registers */
    std::vector<std::shared_ptr<represupport::PacketHandler>> packetHandler;
    std::vector<std::shared_ptr<represupport::RegisterBase>> allRegisters;
};

}

#endif /*REPRESENTATION_REPRESENTATIONCONFIG_HPP*/
