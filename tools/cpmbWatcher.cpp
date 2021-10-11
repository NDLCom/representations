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
#include <boost/thread/thread.hpp>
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
/* TODO rename to generic valueWatcher */
namespace cuttlefish
{
    /* define message handler class */
    class MessageHandler final : public ndlcom::NodeHandler {

        public:
            /* constructor: construct NDLComNode and set timeout */
            MessageHandler(struct NDLComNode &node, const uint8_t & registerID, const uint64_t & timeout)
              :timerRunning_(false),
               shutdown_(false),
               registerID_(registerID),
               timeout_(timeout),
               NodeHandler(node, "MessageHandler")
            {
                /* bind member threads */
                timingThread_ = boost::thread(std::bind(&MessageHandler::startCountdown, this));
            }

            /* destructor */
            //TODO check joinable?
            ~MessageHandler(){ timingThread_.join(); }

            /* This function will be called when the NDLComNode received a message
             * directed at its own deviceID. */
            void handle(const struct NDLComHeader *header, const void *payload,
                        const struct NDLComExternalInterface *origin)
            {
                /* Casting of the payload-pointer for easier access. */
                const representations::RegisterValueResponse * response = 
                    reinterpret_cast < const representations::RegisterValueResponse * >(payload);

                /* Check if the received message contains data */
                if( header->mDataLen > 0 &&
                    response->mBase.mId == representations::Id::RegisterValueResponse &&
                    response->mRegisterId == registerID_
                  )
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
                        /* write log entry */
                        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: starting countdown." << std::endl;

                        /* once state has changed start timer */
                        std::unique_lock<std::mutex> countLock(countMutex_);

                        /* wait for timeout_ seconds and check if timer should still be running */
                        if(cvWaitForStop_.wait_for(countLock, std::chrono::seconds(timeout_), [this](){return not timerRunning_.load();}))
                        {
                            std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: stopping countdown." << std::endl;
                        } else {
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

            //TODO insert static method to trigger cvWaitForStop.notify from signal handler

            inline bool checkForShutdown(){ return shutdown_;}

        private:
            std::atomic<bool> timerRunning_;
            std::atomic<bool> shutdown_;
            std::condition_variable cvWaitForStop_;
            std::mutex countMutex_;
            boost::thread timingThread_;
            uint64_t timeout_;
            uint8_t registerID_;
    };

};

void help(){
  std::cout << "cpmbWatcher is a low-level tool to periodically check a defined register and start a timeout counter if the register matches a specific value. It creates an NDLCom-interface to frequently request the registers values and a mirror interface to forward the traffic.\n" << std::endl;
  std::cout << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cout << "Options overview:\n" << std::endl;
  std::cout << "Minimum required options: -u <Interface to create> -m <Interface to mirror traffic> -o <ownDeviceID> -d <deviceID to poll>\n" << std::endl;
  std::cout << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cout << "\t--mirror\t-m\tMirror interface to forward traffic.\n" << std::endl;
  std::cout << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cout << "\t--deviceID\t-d\tSets the ID of the device, whose registers should be polled.\n" << std::endl;
  std::cout << "\t--registerID\t-r\tSets the ID of the register that should be polled. Default: 217.\n" << std::endl;
  std::cout << "\t--timeout\t-t\tSpecifies timeout in seconds. Default: 20s.\n" << std::endl;
  std::cout << "\t--frequency\t-f\tSpecifies frequency at which register is polled. Default: 1 Hz.\n" << std::endl;
  std::cout << "" << std::endl;
  std::cout << "Examples:\t-u serial:///dev/ttyUSB0:921600 -m udp://localhost:37000:37001 -o 1 -d 149" << std::endl;
  std::cout << "\n\n\n" << std::endl;
}

/* main */
int main(int argc, char *argv[])
{

    std::string interfaceUri="";  /* URI to create interface */
    std::string mirrorUri="";     /* URI to create mirror interface */
    uint8_t ownDeviceID;          /* ControlGUI */
    uint8_t deviceID;             /* CPMB */
    uint8_t registerID = 217;     /* poll value of the register with that ID */
    uint64_t timeout = 20;        /* 20 s ping timeout */
    uint16_t frequency = 1;       /* poll register with this frequency (Hz) */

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
           {"timeout", required_argument, 0, 't'},
           {"frequency", required_argument, 0, 'f'},
           {"help", no_argument, 0, 'h'},
           {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:m:o:d:r:t:f:h", long_options, &option_index);
	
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
                /* Set the desired CPMB ID*/
                uint16_t tmp;
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    deviceID = (uint8_t)tmp;
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] INFO: Setting device ID to: " << std::to_string(deviceID) << std::endl;
                    setDeviceID = true;
                } else {
                    std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Unable to convert " << optarg << " to valid CPMB deviceID (uint8_t)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'r': {
                /* Set the desired register ID*/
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
    if (not (setUri && setMirror && setOwnDeviceID && setDeviceID) )
    {
        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: Not all required arguments were provided. Check -h for usage!" << std::endl;
        exit(EXIT_FAILURE);
    }

    /* create ndlcom bridge */
    ndlcom::Bridge bridge;

    /* add interface to receive CPMB Telemetry */
    auto retMain = bridge.createInterface(interfaceUri);
    if (retMain.expired()) {
        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: invalid interface uri: '" << optarg << "'\n";
        exit(EXIT_FAILURE);
    }
    
    /* add mirror interface to forward CPMB Telemetry */
    auto retMirror = bridge.createInterface(mirrorUri, NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEBUG_MIRROR);
    if (retMirror.expired()) {
        std::cout << "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] ERROR: invalid mirror uri: '" << optarg << "'\n";
        exit(EXIT_FAILURE);
    }

    /* Create an ndlcom::Node, which will register itself as a "BridgeHandler" at
     * the bridge to provide handling for node-specific messages: Will filter
     * messages by the given deviceID (and broadcasts). */
    std::weak_ptr<class ndlcom::Node> watcherNode =
        bridge.createNode<class ndlcom::Node>(ownDeviceID);

    /* The actual message handler will register itself on the given NDLComNode */
    std::weak_ptr<class cuttlefish::MessageHandler> handler =
        watcherNode.lock()->createNodeHandler<class cuttlefish::MessageHandler>(registerID, timeout);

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
