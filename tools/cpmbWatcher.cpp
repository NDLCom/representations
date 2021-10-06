/**
 * @file tools/cpmbWatcher.cpp
 *
 */

/* NDLCom specific headers */
#include "ndlcom/Bridge.hpp"
#include "ndlcom/Node.hpp"
#include "ndlcom/NodeHandler.hpp"
#include "representations/CPMBTelemetry.h"
#include "representations/id.h"
#include "represupport/RepresentationTimestamp.h"

/* some standard headers */
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <csignal>
#include <functional>
#include <mutex>
#include <list>
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>

std::atomic<bool> stopMainLoop (false);
void signal_handler(int signal) { stopMainLoop = true; }

const std::string interfaceUri="serial:///dev/ttyUSB0:921600"; /* URI to create interface */
//const std::string interfaceUri="udp://192.168.10.1:34001:34000"; /* URI to create interface */
const std::string mirrorUri="udp://localhost:37000:37001";       /* URI to create mirror interface */
const uint8_t ownDeviceId = 1;                                   /* ControlGUI */
const uint8_t deviceId = 149;                                    /* CPMB */
const uint64_t TIMEOUT = 20;                                     /* 20 s ping timeout */
const uint8_t registerId = 217;                                  /* poll value of the register with that ID */
const uint8_t updateFrequency = 1;                               /* poll register with this frequency (Hz) */


namespace cuttlefish
{
    /* define message handler class */
    class MessageHandler final : public ndlcom::NodeHandler {

        public:
            /* constructor: construct NDLComNode and set timeout */
            MessageHandler(struct NDLComNode &node)
              :timerRunning_(false),
               shutdown_(false),
               NodeHandler(node, "MessageHandler")
            {
                /* bind member threads */
                timingThread_ = std::thread(std::bind(&MessageHandler::startCountdown, this));
            }

            /* destructor */
                               //TODO check joinable?
            ~MessageHandler(){ timingThread_.join(); }

            /* This function will be called when the NDLComNode received a message
             * directed at its own deviceId. */
            void handle(const struct NDLComHeader *header, const void *payload,
                        const struct NDLComExternalInterface *origin)
            {
                /* Casting of the payload-pointer for easier access. */
                const representations::RegisterValueResponse * response = 
                    reinterpret_cast < const representations::RegisterValueResponse * >(payload);

                /* Check if the received message contains data */
                if(header->mDataLen > 0 && response->mBase.mId == representations::Id::RegisterValueResponse)
                {
                    /* reading actual register value */
                    if (response->mValue.as.uint8 == 0 && not timerRunning_.load())
                    {
                        timerRunning_ = true;
                    } else if (response->mValue.as.uint8 == 1 && timerRunning_.load()) {
                        timerRunning_ = false;
                        cvWaitForStop_.notify_one();
                    }
                }
            }

            void startCountdown()
            {
                while (! stopMainLoop)
                {
                    /* if timer is set to running, start countdown */
                    if ( timerRunning_.load())
                    {
                        std::cout << "LOG: starting countdown" << std::endl;//TODO add timestamp to log

                        /* once state has changed start timer */
                        std::unique_lock<std::mutex> countLock(countMutex_);

                        /* wait for TIMEOUT seconds and check if timer should still be running */
                        if(cvWaitForStop_.wait_for(countLock, std::chrono::seconds(TIMEOUT), [this](){return not timerRunning_.load();}))
                        {
                            std::cout << "LOG: Timer was stopped." << std::endl; //TODO add timestamp to log
                        } else {
                            std::cout << "LOG: Timer timed out. Will be shutting down now!" << std::endl;
                            stopMainLoop = true;
                            shutdown_ = true;
                            return;
                        }
                    } else {
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                    }
                }
            }

            inline bool checkForShutdown(){ return shutdown_;}

        private:
            std::atomic<bool> timerRunning_;
            std::atomic<bool> shutdown_;
            std::condition_variable cvWaitForStop_;
            std::mutex countMutex_;
            std::thread timingThread_;
    };

};

/* main */
int main(int argc, char *argv[])
{
    /* create ndlcom bridge */
    ndlcom::Bridge bridge;

    /* add interface to receive CPMB Telemetry */
    auto retMain = bridge.createInterface(interfaceUri);
    if (retMain.expired()) {
        std::cerr << "invalid uri: '" << optarg << "'\n";
        exit(EXIT_FAILURE);
    }
    
    /* add mirror interface to forward CPMB Telemetry */
    auto retMirror = bridge.createInterface(mirrorUri, NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEBUG_MIRROR);
    if (retMirror.expired()) {
        std::cerr << "invalid uri: '" << optarg << "'\n";
        exit(EXIT_FAILURE);
    }

    /* Create an ndlcom::Node, which will register itself as a "BridgeHandler" at
     * the bridge to provide handling for node-specific messages: Will filter
     * messages by the given deviceId (and broadcasts). */
    std::weak_ptr<class ndlcom::Node> watcherNode =
        bridge.createNode<class ndlcom::Node>(ownDeviceId);

    /* The actual message handler will register itself on the given NDLComNode */
    std::weak_ptr<class cuttlefish::MessageHandler> handler =
        watcherNode.lock()->createNodeHandler<class cuttlefish::MessageHandler>();

    /* Runs forever, quit with ctrl-c */
    std::signal(SIGINT, signal_handler);
   
    /* initialize message counter */
    uint8_t msgCounter = 0;

    /* initialize register read message */
    representations::RegisterValueQuery rvq;
    rvq.mBase.mId = representations::Id::RegisterValueQuery;
    rvq.mRegisterId = registerId;

    /* start main loop */
    while (!stopMainLoop)
    {
        /* generate header add timestamp to register read message */
        struct NDLComHeader hdr = {deviceId, ownDeviceId, msgCounter, sizeof(rvq)};
        rvq.mBase.timestamp = representationDefaultLinuxTimestampGet();

        /* send message */
        bridge.sendMessageRaw(&hdr, &rvq);

        /* sleep to match update frequency */
        usleep(1000000.0/updateFrequency);

        /* Check for new data. This will trigger the callback in the
         * MessageHandler on a received message.  */
        bridge.process();

        /* iterate message counter */
        msgCounter++;
    }

    /* check if system should be shut down */
    if(handler.lock()->checkForShutdown())
    {
        return 13;
    } else {
        return 0;
    }
}
