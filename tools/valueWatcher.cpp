/**
 * @file tools/valueWatcher.cpp
 *
 * @brief Executable using ndlcomBridge to frequently watch a registers value and terminate if that value is unchanged for a given duration.
 *
 * @description This executable can be used to poll a register value from a given ID with a defined frequeny.
 *              If the register value is equal to a specified value a countdown is started to timeout after a given duration.
 *              If the value does not change for this amount of time the executable exits with an error code 13.
 *              The running countdown is interupted on two conditions. First, if the register value is changing to any other
 *              than the specified value or if the last received message is older than X seconds, which is interpreted as
 *              a connection loss, interupts the countdown and waits for the next message.
 *          
 *              Intention of this executable is to run as a startup service to watch power connector register
 *              of the CPMB and savely shutdown systems before power is turned off.
 *
 * @author Leon Danter, leon.danter@dfki.de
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
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>
#include <thread>
#include <unistd.h>

/* Provided parsing of command line arguments */
#include "getopt.h"

/* global function to serialize timepoint */
/* https://stackoverflow.com/questions/34857119/how-to-convert-stdchronotime-point-to-string */
using time_point = std::chrono::system_clock::time_point;
std::string serializeTimePoint( const time_point& time, const std::string& format)
{
    std::time_t tt = std::chrono::system_clock::to_time_t(time);
    std::tm tm = *std::localtime(&tt); //Locale time-zone, usually UTC by default.
    std::stringstream ss;
    ss << std::put_time( &tm, format.c_str() );
    return ss.str();
}

/* global signal handler */
std::atomic<bool> stopMainLoop (false);
void signal_handler(int signal)
{
    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Caught interupt signal <Ctrl>+C." << std::endl;
    stopMainLoop = true;
}

/* message handler definition */
namespace ndlcomValueWatcher
{
    /* define message handler class */
    class MessageHandler final : public ndlcom::NodeHandler {

        public:
            /* constructor: construct NDLComNode, init members and binds threads */
            MessageHandler(struct NDLComNode &node, const uint8_t & registerID, const uint8_t & triggerValue, const uint64_t & timeout, const uint64_t & connectionTimeout)
              :connectionTimeout_(connectionTimeout),
               lastMessage_(representationDefaultLinuxTimestampGet()),
               registerID_(registerID),
               timeout_(timeout),
               timerRunning_(false),
               triggerValue_(triggerValue),
               shutdown_(false),
               NodeHandler(node, "MessageHandler")
            {
                /* bind member threads */
                timingThread_ = std::thread(std::bind(&MessageHandler::startCountdown, this));
                connectionThread_ = std::thread(std::bind(&MessageHandler::ensureConnection, this));
            }

            /* destructor */
            ~MessageHandler()
            {
                timingThread_.join();
                connectionThread_.join();
            }

            /* This function will be called when the NDLComNode received a message
             * directed at its own deviceID. */
            void handle(const struct NDLComHeader *header, const void *payload,
                        const struct NDLComExternalInterface *origin)
            {
                /* Casting of the payload-pointer for easier access. */
                const representations::RegisterValueResponse * response = 
                    reinterpret_cast < const representations::RegisterValueResponse * >(payload);

                /* Check if the received message contains data and is a response of the queried register */
                if( header->mDataLen > 0 &&
                    response->mBase.mId == representations::Id::RegisterValueResponse &&
                    response->mRegisterId == registerID_
                  )
                {
                    /* ensure connection by monitoring incoming messages */
                    lastMessage_ = representationDefaultLinuxTimestampGet();

                    /* reading actual register value */
                    if (response->mValue.as.uint8 == triggerValue_ && not timerRunning_.load())
                    {
                        timerRunning_ = true;
                    } else if (response->mValue.as.uint8 != triggerValue_ && timerRunning_.load()) {
                        timerRunning_ = false;
                        cvWaitForStop_.notify_one();
                    }
                }
            }

            /* start timeout countdown */
            void startCountdown()
            {
                while (! stopMainLoop)
                {
                    /* if timer is set to running, start countdown */
                    if ( timerRunning_.load())
                    {
                        /* write log entry */
                        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: starting countdown." << std::endl;

                        /* once state has changed start timer */
                        std::unique_lock<std::mutex> countLock(countMutex_);

                        /* wait for timeout_ seconds and check if timer should still be running */
                        if(cvWaitForStop_.wait_for(countLock, std::chrono::seconds(timeout_), [this](){return not timerRunning_.load();}))
                        {
                            /* stopping timer due to condition variable notification */
                            std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: stopping countdown." << std::endl;
                        } else {
                            /* timer timed out. setting shutdown to true and thus making the main loop to terminate */
                            std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: timer timed out." << std::endl;
                            stopMainLoop = true;
                            shutdown_ = true;
                            return;
                        }
                    } else {
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                    }
                }
            }

            /* ensure connection to interface. Monitor incoming data */
            void ensureConnection()
            {
                while (! stopMainLoop)
                {
                    /* if lastMessage_ is older than connectionTimeout_ seconds and timer is running. Assume lost connection to device and abort shutdown */
                    if ( ( representationDefaultLinuxTimestampGet() - lastMessage_.load() ) > std::chrono::microseconds(std::chrono::seconds(connectionTimeout_)).count() &&
                         timerRunning_.load() )
                    {
                        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] WARN: Last message is older than " << connectionTimeout_ << " seconds." << std::endl
                                  << "                            Lost connection to Device? Stopping countdown!" << std::endl;
                        timerRunning_ = false;
                        cvWaitForStop_.notify_one();
                    } else {
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                    }
                }
            }

            /* check if shutdown should be initiated */
            inline bool checkForShutdown(){ return shutdown_;}

        private:

            std::thread timingThread_;
            std::thread connectionThread_;

            uint64_t connectionTimeout_; /* duration that is iterpreted as connection loss (in seconds) */
            uint64_t timeout_;           /* countdown before shutdown */
            uint8_t registerID_;         /* register to be polled from */
            uint8_t triggerValue_;       /* register value that triggers countdown start */

            std::atomic<uint64_t> lastMessage_;
            std::atomic<bool> timerRunning_;
            std::atomic<bool> shutdown_;
            std::condition_variable cvWaitForStop_;
            std::mutex countMutex_;
    };

};

void help(){
  std::cout << "valueWatcher is a low-level tool to periodically check a defined register and start a timeout counter, if the register matches a specific value. It creates an NDLCom-interface to frequently request the registers values.\n" << std::endl;
  std::cout << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cout << "Options overview:\n" << std::endl;
  std::cout << "Minimum required options: -u <Interface to create> -m <Interface to mirror traffic> -o <ownDeviceID> -d <deviceID to poll>\n" << std::endl;
  std::cout << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cout << "\t--mirror\t-m\tMirror interface to forward traffic.\n" << std::endl;
  std::cout << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cout << "\t--deviceID\t-d\tSets the ID of the device, whose registers should be polled.\n" << std::endl;
  std::cout << "\t--registerID\t-r\tSets the ID of the register that should be polled. Default: 217.\n" << std::endl;
  std::cout << "\t--value\t-v\tValue of the register that is triggering timeout countdown. Default: 0.\n" << std::endl;
  std::cout << "\t--timeout\t-t\tSpecifies timeout in seconds. Default: 20s.\n" << std::endl;
  std::cout << "\t--frequency\t-f\tSpecifies frequency at which register is polled. Default: 1.0 Hz.\n" << std::endl;
  std::cout << "\t--connectionTimeout\t-c\tSpecifies the duration which is iterpreted as connection loss. Default: 3s.\n" << std::endl;
  std::cout << "" << std::endl;
  std::cout << "Examples:\t./valueWatcher -u serial:///dev/ttyUSB0:921600 -m udp://localhost:37000:37001 -o 1 -d 149" << std::endl;
  std::cout << "\n\n\n" << std::endl;
}

std::weak_ptr<class ndlcom::ExternalInterfaceBase> createBridgeInterface(ndlcom::Bridge& bridge, std::string uri, uint8_t flags = NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEFAULT) {
    uint8_t retries = 3;
    for (uint8_t i = 1; i <= retries; i++) {
        try {
            auto retMain = bridge.createInterface(uri, flags);
            if (retMain.expired()) {
                std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: invalid interface uri: '" << uri << "'\n";
            }
            else {
                return retMain;
            }
        }
        catch (const std::runtime_error& e) {
            std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: failed to create ndlcom bridge: '" << e.what() << "'\n";
        }

        if (i >= retries) {
            exit(EXIT_FAILURE);
        }
    }
}

/* main */
int main(int argc, char *argv[])
{

    std::string interfaceUri   ="";     /* URI to create interface */
    std::string mirrorUri      ="";     /* URI to create mirror interface. (optional) */
    uint8_t ownDeviceID;                /* this nodes device ID */
    uint8_t deviceID;                   /* device ID */
    uint8_t registerID         = 217;   /* poll value of the register with that ID */
    uint8_t triggerValue       = 0;     /* if register holds this value, trigger countdown */
    uint64_t timeout           = 20;    /* 20 s ping timeout */
    float frequency            = 1.0f;  /* poll register with this frequency (Hz) */
    uint16_t connectionTimeout = 3;     /* if last received message is older than connectionTimeout. Stop countdown and wait for reconnection. */

    bool setUri         = false;
    bool setMirror      = false;
    bool setOwnDeviceID = false;
    bool setDeviceID    = false;

    /* Option handling */
    int c;
    while (1)
    {
        int option_index = 0;
        static struct option long_options[] = {
           {"uri", required_argument, 0, 'u'},
           {"mirrorUri", required_argument, 0, 'm'},
           {"ownDeviceID", required_argument, 0, 'o'},
           {"deviceID", required_argument, 0, 'd'},
           {"registerID", required_argument,0 ,'r'},
           {"value", required_argument,0 ,'v'},
           {"timeout", required_argument, 0, 't'},
           {"frequency", required_argument, 0, 'f'},
           {"connectionTimeout", required_argument, 0, 'c'},
           {"help", no_argument, 0, 'h'},
           {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:m:o:d:r:v:t:f:c:h", long_options, &option_index);
	
	    if (c == -1) {break;}
	 
        switch (c) {
            case 'u': {
                /* Update desired interface uri */
                interfaceUri=optarg;
                std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting uri to: " << interfaceUri << std::endl;
                setUri = true;
                break;
            }
            case 'm': {
                /* Update desired mirror interface uri */
                mirrorUri=optarg;
                std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting mirror uri to: " << mirrorUri << std::endl;
                setMirror = true;
                break;
            }
            case 'o': {
                /* Set own deviceID */
                uint16_t tmp;
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    ownDeviceID = (uint8_t)tmp;
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting own device ID to: " << std::to_string(ownDeviceID) << std::endl;
                    setOwnDeviceID = true;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid ownDeviceID (uint8_t)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'd': {
                /* Set the desired device ID */
                uint16_t tmp;
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    deviceID = (uint8_t)tmp;
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting device ID to: " << std::to_string(deviceID) << std::endl;
                    setDeviceID = true;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid deviceID (uint8_t)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'r': {
                /* Set the desired register ID */
                uint16_t tmp;
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    registerID = (uint8_t)tmp;
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting register ID to: " << std::to_string(registerID) << std::endl;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid registerID (uint8_t)" << std::endl;
                }
                break;
            }
            case 'v': {
                /* Set the desired trigger value */
                uint16_t tmp;
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    triggerValue = (uint8_t)tmp;
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting trigger value to: " << std::to_string(registerID) << std::endl;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid trigger value (uint8_t)" << std::endl;
                }
                break;
            }
            case 't': {
                std::istringstream ss(optarg);
                /* Set desired timeout */
                if(ss >> timeout)
                {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting timeout to: " << optarg << std::endl;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid timeout (uint64_t)" << std::endl;
                }
                break; 
            }
            case 'f':{
                std::istringstream ss(optarg);
                /* Set desired frequency */
                if(ss >> frequency)
                {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting frequency to: " << optarg << std::endl;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid frequency (uint16_t)" << std::endl;
                }
            }
            case 'c': {
                std::istringstream ss(optarg);
                /* Set value in seconds that is considered connection timeout */
                if(ss >> connectionTimeout)
                {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting connection timeout to: " << optarg << std::endl;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid connection timeout (uint64_t)" << std::endl;
                }
                break; 
            }
            case 'h':
            case '?':
            default: {
                help();
                exit(EXIT_FAILURE);
                break;
            }
        }
    }
    /* Handle exception of unsupported option arguments */ 
    if (optind != argc) {
        help();
        exit(EXIT_FAILURE);
    }

    /* check if required options are all passed */
    if (not (setUri && setOwnDeviceID && setDeviceID) )
    {
        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Not all required arguments were provided. Check -h for usage!" << std::endl;
        exit(EXIT_FAILURE);
    }

    /* create ndlcom bridge */
    ndlcom::Bridge bridge;

    /* add interface to connect to device */
    createBridgeInterface(bridge, interfaceUri);

    /* add mirror interface to forward data */
    if (setMirror) {
        createBridgeInterface(bridge, mirrorUri, NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEBUG_MIRROR);
    }

    /* Create an ndlcom::Node, which will register itself as a "BridgeHandler" at
     * the bridge to provide handling for node-specific messages: Will filter
     * messages by the given deviceID (and broadcasts). */
    std::weak_ptr<class ndlcom::Node> watcherNode =
        bridge.createNode<class ndlcom::Node>(ownDeviceID);

    /* The actual message handler will register itself on the given NDLComNode */
    std::weak_ptr<class ndlcomValueWatcher::MessageHandler> handler =
        watcherNode.lock()->createNodeHandler<class ndlcomValueWatcher::MessageHandler>(registerID, triggerValue, timeout, connectionTimeout);

    /* Runs forever, quit with ctrl-c */
    std::signal(SIGINT, signal_handler);
   
    /* initialize message counter */
    uint8_t msgCounter = 0;

    /* initialize register read message */
    representations::RegisterValueQuery rvq;
    rvq.mBase.mId = representations::Id::RegisterValueQuery;
    rvq.mRegisterId = registerID;

    /* start main loop */
    while (!stopMainLoop)
    {
        /* generate header add timestamp to register read message */
        struct NDLComHeader hdr = {deviceID, ownDeviceID, msgCounter, sizeof(rvq)};
        rvq.mBase.timestamp = representationDefaultLinuxTimestampGet();

        /* send message */
        bridge.sendMessageRaw(&hdr, &rvq);

        /* sleep to match update frequency */
        usleep(1000000.0/frequency);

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
