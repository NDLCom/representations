/**
 * @file tools/readDebugMessages.cpp
 *
 * @brief Executable using ndlcomBridge to frequently watch a registers value and terminate if that value is unchanged for a given duration.
 *
 * @description This executable can be used to poll a register value from a given ID. Values will be published 
 *              on stdout whenever they change from the previous value. This can be used in scripts to for 
 *              example watch a battery's SOC and shut down the system when it goes below a threshold.
 *
 * @author Nikolas Dahn, nikolas.dahn@dfki.de, Leon Danter, leon.danter@dfki.de
 */

/* NDLCom specific headers */
#include "ndlcom/Bridge.hpp"
#include "ndlcom/Node.hpp"
#include "ndlcom/NodeHandler.hpp"
#include "representations/id.h"
#include "representations/DebugMessage.h"

/* some standard headers */
#include <atomic>
#include <chrono>
#include <csignal>
#include <list>
#include <iomanip>
#include <thread>
#include <cstring>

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
namespace ndlcomDebugMessage
{
    /* define message handler class */
    class MessageHandler final : public ndlcom::NodeHandler {

        public:
            /* constructor: construct NDLComNode, init members and binds threads */
      MessageHandler(struct NDLComNode &node)
	: NodeHandler(node, "MessageHandler")
            {
                /* bind member threads */
	      connectionThread_ = std::thread(); //std::bind(&MessageHandler::ensureConnection, this));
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
                const representations::DebugMessage * messageRepr = 
                    reinterpret_cast < const representations::DebugMessage * >(payload);

                /* Check if the received message contains data and is a DebugMessage */
                if( header->mDataLen > sizeof(representations::DebugMessage) &&
                    messageRepr->mBase.mId == representations::Id::DebugMessage
                  )
                {
		  // allocate memory and copy the message
		  const char *prefix[] = {"Debug", "Info", "Warning", "Error", "Critical"};		  
		  unsigned int level = messageRepr->mLevel;
		  if (level > representations::DebugMessage::CRITICAL)
		    level = representations::DebugMessage::CRITICAL;

		  char message[header->mDataLen - sizeof(representations::DebugMessage)+1];
		  memcpy(message,payload+sizeof(representations::DebugMessage),header->mDataLen - sizeof(representations::DebugMessage));
		  message[header->mDataLen - sizeof(representations::DebugMessage)]='\0';

		  std::cout << TIMESTAMP << "(" << prefix[level] << ") " << message << std::endl;
                }
            }

        private:

            std::thread connectionThread_;
    };

};

void help(){
  std::cerr << "DebugMessageReader is a low-level tool to read and print DebugMessages from a specific device.\n" << std::endl;
  std::cerr << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cerr << "Options overview:\n" << std::endl;
  std::cerr << "Minimum required options: -u <Interface to create> -o <ownDeviceID> -d <deviceID to poll> -r <registerID to read> \n" << std::endl;
  std::cerr << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cerr << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cerr << "\t--deviceID\t-d\tSets the ID of the device, whose registers should be polled.\n" << std::endl;
  std::cerr << "\t--frequency\t-f\tSpecifies frequency at which register is polled. Default: 1 Hz.\n" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "Examples:\t./DebugMessageReader -u serial:///dev/ttyUSB0:921600 -o 1 -d 149" << std::endl;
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
    NDLComId ownDeviceID;                /* this nodes device ID */
    NDLComId deviceID;                   /* device ID */
    float frequency            = 1.0f;  /* poll register with this frequency (Hz) */

    bool setUri         = false;
    bool setOwnDeviceID = false;
    bool setDeviceID    = false;

    /* Option handling */
    int c;
    while (1)
    {
        int option_index = 0;
        static struct option long_options[] = {
           {"uri", required_argument, 0, 'u'},
           {"ownDeviceID", required_argument, 0, 'o'},
           {"deviceID", required_argument, 0, 'd'},
           {"frequency", required_argument, 0, 'f'},
           {"help", no_argument, 0, 'h'},
           {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:o:d:r:f:x:c:h", long_options, &option_index);
	
	    if (c == -1) {break;}
	 
        switch (c) {
            case 'u': {
                /* Update desired interface uri */
                interfaceUri=optarg;
		std::cout << "Connect to: " << interfaceUri << std::endl;
                setUri = true;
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
		    std::cout << "Own device ID: " << std::to_string(ownDeviceID) << std::endl;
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
		    std::cout << "Remote device ID: " << std::to_string(deviceID) << std::endl;
                    setDeviceID = true;
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid deviceID (NDLComId)" << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'f':{
                std::istringstream ss(optarg);
                /* Set desired frequency */
                if(ss >> frequency)
                {
		    std::cout << "Setting frequency to: " << optarg << std::endl;
                } else {
                    std::cerr << TIMESTAMP << "ERROR: Unable to convert " << optarg << " to valid frequency (float)" << std::endl;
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

    /* create ndlcom bridge */
    ndlcom::Bridge bridge;

    /* add interface to connect to device */
    createBridgeInterface(bridge, interfaceUri);

    /* Create an ndlcom::Node, which will register itself as a "BridgeHandler" at
     * the bridge to provide handling for node-specific messages: Will filter
     * messages by the given deviceID (and broadcasts). */
    std::weak_ptr<class ndlcom::Node> watcherNode =
        bridge.createNode<class ndlcom::Node>(ownDeviceID);

    /* The actual message handler will register itself on the given NDLComNode */
    watcherNode.lock()->createNodeHandler<class ndlcomDebugMessage::MessageHandler>();
    

    /* start main loop */
    while (!stopMainLoop) {
        if (frequency > 0)
            usleep(1000000.0/frequency);
        else
            usleep(1000000.0);

        bridge.process();
    }

    exit(0);
}
