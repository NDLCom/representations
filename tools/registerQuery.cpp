/**
 * @file tools/registerQuery.cpp
 *
 * @brief Executable using ndlcomBridge to frequently watch a registers value and terminate if that value is unchanged for a given duration.
 *
 * @description This executable can be used to poll a register value from a given ID. Values will be published 
 *              on stdout whenever they change from the previous value. This can be used in scripts to for 
 *              example watch a battery's SOC and shut down the system when it goes below a threshold.
 *
 * @author Nikolas Dahn, nikolas.dahn@dfki.de, Leon Danter, leon.danter@dfki.de
 */

//#define VERBOSE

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

#define TIMESTAMP "[" << serializeTimePoint(std::chrono::system_clock::now(), "%Y-%m-%d %H:%M:%S") << "] "


/* global signal handler */
std::atomic<bool> stopMainLoop (false);
void signal_handler(int signal)
{
    std::cerr << TIMESTAMP << "INFO: Caught interupt signal <Ctrl>+C." << std::endl;
    stopMainLoop = true;
}

/* message handler definition */
namespace ndlcomRegisterQuery
{
    /* define message handler class */
    class MessageHandler final : public ndlcom::NodeHandler {

        public:
            /* constructor: construct NDLComNode, init members and binds threads */
            MessageHandler(struct NDLComNode &node, const RepresentationsRegisterId & registerID, const uint64_t & connectionTimeout)
              :connectionTimeout_(connectionTimeout),
               lastMessageTimestamp_(representationDefaultLinuxTimestampGet()),
               registerID_(registerID),
               NodeHandler(node, "MessageHandler")
            {
                /* bind member threads */
                connectionThread_ = std::thread(std::bind(&MessageHandler::ensureConnection, this));
            }

            /* destructor */
            ~MessageHandler()
            {
                connectionThread_.join();
            }

            /* This function will be called when the NDLComNode received a message
             * directed at its own deviceID. */
            void handle(const struct NDLComHeader *header, const void *payload,
                        const struct NDLComExternalInterface *origin)
            {
                if (stopMainLoop) {
                    return;
                }
                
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
                    lastMessageTimestamp_ = representationDefaultLinuxTimestampGet();

                    /* read the value */
                    switch (response->mValue.type) {
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_UINT8: {
                            value_ = std::to_string(response->mValue.as.uint8);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_INT8: {
                            value_ = std::to_string(response->mValue.as.int8);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_UINT16: {
                            value_ = std::to_string(response->mValue.as.uint16);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_INT16: {
                            value_ = std::to_string(response->mValue.as.int16);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_SINGLEFLOAT: {
                            value_ = std::to_string(response->mValue.as.singleFloat);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_UINT32: {
                            value_ = std::to_string(response->mValue.as.uint32);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_INT32: {
                            value_ = std::to_string(response->mValue.as.int32);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_DOUBLEFLOAT: {
                            value_ = std::to_string(response->mValue.as.doubleFloat);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_UINT64: {
                            value_ = std::to_string(response->mValue.as.uint64);
                            break;
                        }
                        case RepresentationsRegisterType::REPRESENTATIONS_REGISTER_INT64: {
                            value_ = std::to_string(response->mValue.as.int64);
                            break;
                        }
                        default: {
                            std::cerr << TIMESTAMP << "ERROR: response with type " << (int) response->mValue.type << " will be skipped" << std::endl;
                            return;
                        }
                    }
                }
            }

            std::string pop_value()
            {
                std::string v = value_;
                value_ = "";
                return v;
            }

            /* ensure connection to interface. Monitor incoming data */
            void ensureConnection()
            {
                while (! stopMainLoop)
                {
                    /* if lastMessageTimestamp_ is older than connectionTimeout_ seconds and timer is running. Assume lost connection to device and abort shutdown */
                    if ( ( representationDefaultLinuxTimestampGet() - lastMessageTimestamp_.load() ) > std::chrono::microseconds(std::chrono::seconds(connectionTimeout_)).count() )
                    {
                        std::cerr << TIMESTAMP << "WARN: Last message is older than " << connectionTimeout_ << " seconds, retrying..." << std::endl;
                        
                        if (retries_++ >= maxRetries_) {
                            std::cerr << TIMESTAMP << "ERROR: No connection to device, exiting" << std::endl;
                            stopMainLoop = true;
                        }
                    } else {
                        retries_ = 0;
                    }

                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            }

            /* check if shutdown should be initiated */
            inline bool checkForShutdown(){ return retries_ >= maxRetries_;}

        private:

            std::thread connectionThread_;

            uint64_t connectionTimeout_;                  /* duration that is iterpreted as connection loss (in seconds) */
            RepresentationsRegisterId registerID_;                          /* register to be polled from */
            std::string value_;                           /* last value read from the register */
            std::atomic<uint64_t> lastMessageTimestamp_;  /* timestamp of the last received message */

            uint8_t maxRetries_ = 5;
            uint8_t retries_ = 0;
    };

};

void help(){
  std::cerr << "registerQuery is a low-level tool to periodically read a defined register and write it to stdout. It creates an NDLCom-interface to frequently request the register's values.\n" << std::endl;
  std::cerr << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cerr << "Options overview:\n" << std::endl;
  std::cerr << "Minimum required options: -u <Interface to create> -m <Interface to mirror traffic> -o <ownDeviceID> -d <deviceID to poll> -r <registerID to read> \n" << std::endl;
  std::cerr << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cerr << "\t--mirror\t-m\tMirror interface to forward traffic.\n" << std::endl;
  std::cerr << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cerr << "\t--deviceID\t-d\tSets the ID of the device, whose registers should be polled.\n" << std::endl;
  std::cerr << "\t--registerIDs\t-r\tSets the IDs of the registers that should be polled, separated by ',' (no spaces).\n" << std::endl;
  std::cerr << "\t--frequency\t-f\tSpecifies frequency at which register is polled. Default: 1 Hz.\n" << std::endl;
  std::cerr << "\t--maxReads\t-x\tHow many values to read before exiting. Default: 0 (infinity).\n" << std::endl;
  std::cerr << "\t--connectionTimeout\t-c\tSpecifies the duration which is iterpreted as connection loss. Default: 3s.\n" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "Examples:\t./registerQuery -u serial:///dev/ttyUSB0:921600 -m udp://localhost:37000:37001 -o 1 -d 149 -r 217" << std::endl;
  std::cerr << "\n\n\n" << std::endl;
}

std::weak_ptr<class ndlcom::ExternalInterfaceBase> createBridgeInterface(ndlcom::Bridge& bridge, std::string uri, uint8_t flags = NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEFAULT) {
    uint8_t retries = 3;
    for (uint8_t i = 1; i <= retries; i++) {
        try {
            auto retMain = bridge.createInterface(uri, flags);
            if (retMain.expired()) {
                std::cerr << TIMESTAMP << "ERROR: invalid interface uri: '" << uri << "'\n";
            }
            else {
                return retMain;
            }
        }
        catch (const std::runtime_error& e) {
            std::cerr << TIMESTAMP << "ERROR: failed to create ndlcom bridge: '" << e.what() << "'\n";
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
    NDLComId ownDeviceID;                /* this nodes device ID */
    NDLComId deviceID;                   /* device ID */
    std::vector<RepresentationsRegisterId>  registerIDs;  /* poll values of the registers with these IDs */
    float frequency            = 1.0f;  /* poll register with this frequency (Hz) */
    uint16_t maxReads          = 0;     /* exit after reading this many values (0 = infinite) */
    uint16_t connectionTimeout = 3;     /* after how many seconds we assume we lost the connection */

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
           {"registerIDs", required_argument,0 ,'r'},
           {"frequency", required_argument, 0, 'f'},
           {"maxReads", required_argument, 0, 'x'},
           {"connectionTimeout", required_argument, 0, 'c'},
           {"help", no_argument, 0, 'h'},
           {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:m:o:d:r:f:x:c:h", long_options, &option_index);
	
	    if (c == -1) {break;}
	 
        switch (c) {
            case 'u': {
                /* Update desired interface uri */
                interfaceUri=optarg;
                #ifdef VERBOSE
                    std::cerr << TIMESTAMP << "INFO: Setting uri to: " << interfaceUri << std::endl;
                #endif
                setUri = true;
                break;
            }
            case 'm': {
                /* Update desired mirror interface uri */
                mirrorUri=optarg;
                #ifdef VERBOSE
                    std::cerr << TIMESTAMP << "INFO: Setting mirror uri to: " << mirrorUri << std::endl;
                #endif
                setMirror = true;
                break;
            }
            case 'o': {
                /* Set own deviceID */
	        unsigned tmp; // read as unsigned to get the right cast to an integer
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
		  ownDeviceID = (NDLComId)tmp;
		    printf("%d\n",tmp);
                    #ifdef VERBOSE
                        std::cerr << TIMESTAMP << "INFO: Setting own device ID to: " << std::to_string(ownDeviceID) << std::endl;
                    #endif
                    setOwnDeviceID = true;
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid ownDeviceID (NDLComId)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'd': {
                /* Set the desired device ID */
                unsigned tmp; // read as unsigned to get the right cast to an integer
                std::istringstream ss(optarg);
                ss >> tmp;
                if (! ss.fail())
                {
                    deviceID = (NDLComId)tmp;
                    #ifdef VERBOSE
                        std::cerr << TIMESTAMP << "INFO: Setting device ID to: " << std::to_string(deviceID) << std::endl;
                    #endif
                    setDeviceID = true;
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid deviceID (NDLComId)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'r': {
                /* Set the desired register IDs */
                RepresentationsRegisterId tmp;
                char delim;
                std::istringstream ss(optarg);

                while (ss >> tmp) {
                    if (! ss.fail())
                    {
                        registerIDs.push_back(tmp);
                        ss >> delim;
                    } else {
                        std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid registerIDs (RepresentationsRegisterId)" << std::endl;
                        exit(EXIT_FAILURE);
                    }
                }

                #ifdef VERBOSE
		//std::cerr << TIMESTAMP << "INFO: Setting register IDs to: " << std::to_string(registerIDs) << std::endl;
                #endif

                break;
            }
            case 'f':{
                std::istringstream ss(optarg);
                /* Set desired frequency */
                if(ss >> frequency)
                {
                    #ifdef VERBOSE
                        std::cerr << TIMESTAMP << "INFO: Setting frequency to: " << optarg << std::endl;
                    #endif
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid frequency (float)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'x':{
                std::istringstream ss(optarg);
                /* How many values to read */
                if(ss >> maxReads)
                {
                    #ifdef VERBOSE
                        std::cerr << TIMESTAMP << "INFO: Setting maxReads to: " << optarg << std::endl;
                    #endif
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid maxReads (uint16_t)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'c': {
                std::istringstream ss(optarg);
                /* Set value in seconds that is considered connection timeout */
                if(ss >> connectionTimeout)
                {
                    #ifdef VERBOSE
                        std::cerr << TIMESTAMP << "INFO: Setting connection timeout to: " << optarg << std::endl;
                    #endif
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid connection timeout (uint64_t)" << std::endl;
                    exit(EXIT_FAILURE);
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


    /* Runs forever, quit with ctrl-c */
    std::signal(SIGINT, signal_handler);


    /* check if required options are all passed */
    if (not (setUri && setOwnDeviceID && setDeviceID) )
    {
        std::cerr << TIMESTAMP << "ERROR: Not all required arguments were provided. Check -h for usage!" << std::endl;
        exit(EXIT_FAILURE);
    }

    if (frequency > 0 && connectionTimeout <= 1/frequency) {
        connectionTimeout = (1./frequency + 0.5) + 1;
        std::cerr << TIMESTAMP << "WARN: Setting connectionTimeout to " << connectionTimeout << "s to cover frequency" << std::endl;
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
    std::vector<std::weak_ptr<class ndlcomRegisterQuery::MessageHandler>> handlers;
    for (RepresentationsRegisterId rid : registerIDs) {
        handlers.push_back(
            watcherNode.lock()->createNodeHandler<class ndlcomRegisterQuery::MessageHandler>(rid, connectionTimeout)
        );
    }
    

    /* initialize counters */
    uint8_t msgCounter = 0;
    int iterationCounter = 0;

    /* initialize register read message */
    representations::RegisterValueQuery rvq;
    rvq.mBase.mId = representations::Id::RegisterValueQuery;

    /* start main loop */
    while (!stopMainLoop) {
        for (RepresentationsRegisterId rid : registerIDs) {
            rvq.mRegisterId = rid;

            /* generate header add timestamp to register read message */
            struct NDLComHeader hdr = {deviceID, ownDeviceID, msgCounter, sizeof(rvq)};
            rvq.mBase.timestamp = representationDefaultLinuxTimestampGet();

            /* send message */
            msgCounter++;
            bridge.sendMessageRaw(&hdr, &rvq);
        }

        /* Send some data, wait, then handle the callbacks.  */
        bridge.process();

        if (frequency > 0) {
            usleep(1000000.0/frequency);
        }
        else {
            usleep(1000000.0);
        }

        bridge.process();

        /* Assemble the values and write them to stdout */
        bool handlerShutdown = false;
        int values_received = 0;
        for (auto it = handlers.begin(); it != handlers.end(); it++) {
            auto handler = it->lock();

            /* Write out the values */
            if (it != handlers.begin()) {
                std::cout << ",";
            }

            std::string value = handler->pop_value();
            if (value.length() > 0) {
                std::cout << value;
                values_received++;
            }

            /* Check if system should be shut down */
            if (handler->checkForShutdown()) {
                handlerShutdown = true;
            }
        }

        /* Handle exit conditions */
        if (values_received > 0) {
            std::cout << std::endl;

            // TODO count only (and output only) if a value was received for every register -> new flag?
            iterationCounter++;
            if (maxReads > 0 && iterationCounter >= maxReads) {
                exit(0);
            }
            values_received = 0;
        }
        
        if (handlerShutdown) {
            std::cerr << TIMESTAMP << "ERROR: at least one handler signaled to terminate" << std::endl;
            exit(13);
        }

    }

    exit(0);
}
