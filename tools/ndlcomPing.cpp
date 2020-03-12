/**
 * @file tools/ndlcomPing.cpp
 *
 */

/* NDLCom specific headers */
#include "ndlcom/Bridge.hpp"
#include "ndlcom/Node.hpp"
#include "ndlcom/NodeHandler.hpp"
#include "representations/Ping.h"
#include "representations/id.h"
#include "represupport/RepresentationTimestamp.h"

/* provides the base-class for the ExampleHandler */
#include "ndlcom/InternalHandler.hpp"
/* and the base-class for another interface */
#include "ndlcom/ExternalInterfaceBase.hpp"

/* some standard headers */
#include <unistd.h>
#include <bits/stdc++.h>
#include <csignal>
#include <list>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

/* Provided parsing of command line arguments */
#include "getopt.h"

bool stopMainLoop = false;
void signal_handler(int signal) { stopMainLoop = true; }

/* The actual NDLComBridge, responsible to carry data between any registered
 * "ndlcom::ExternalInterface", "ndlcom::BridgeHandler" and possibly
 * "ndlcom::NodeHandler" */
class ndlcom::Bridge bridge;


/* Set default device ID 
 * of NDLCom node */
uint8_t ownDeviceId = 3; /* Motion controller ID*/

/* Set default ping interval value */
int pingIntervall_ms = 1000; // 1000 ms ping interval time

uint64_t PING_TIMEOUT = 500000; // 500 ms ping timeout (variable in micro seconds)

int PING_COUNTER = 1;
bool infiniteOutput = true;

/* Flags for user input option handling */
bool interfaceSet = false;
bool continiousOutput = false;
bool csvOutput = false;

/* Terminal output delimiter */
std::string delimiter = "\t";

std::vector<uint8_t> receiverList;

namespace ndlcomPing {
/**
 * Listening to the deviceId of the corresponding NDLComNode and printing
 * message-information if a certain first-byte is seen in a message.
 *
 * using the "final" keyword is not strictly needed, but good practice to
 * prevent bugs from unwanted inheritance
 */
    class PingDevice {
        private:
            uint8_t msgCounter = 0;
            uint16_t packetCounter = 0;
  
        public:
            std::list<uint64_t> rtt_history;
    
        struct statistics {
            uint64_t rtt;
            uint64_t rtt_min;
            uint64_t rtt_max;
            uint64_t rtt_avg;
            /* The values rtt_min rtt_max rtt_avg
             * are currently not in use 
             * and just provided for furture features */
            uint64_t lostPacketCounter;
            uint64_t sendPacketCounter;
        };
 
        struct deviceEntry {
            uint8_t deviceID;
            uint64_t startTime;
            uint64_t endTime;
            uint64_t receiverTime;
            statistics pingStatistics;
        };
    
        struct request {
            uint8_t deviceID;
            uint16_t packetID;
            uint64_t sendTime;
        };
    
        /* List to store outgoing ping requests */
        std::list<request> pingRequestList;
    
        /* List to store received ping replies */
        std::list<deviceEntry> pingReplyList;
 
        void sendPingMessage(uint8_t deviceID){
      
            /* Generate 16 bit random packet id */
            //uint16_t packetID = rand()%65536;
            uint16_t packetID = packetCounter;
      
            /* This will be our ping-message: */
            representations::Ping pingPayload;
      
            /* fill payload with data */
            pingPayload.mBase.mId = representations::Id::RepresentationsPing;   /* tag message as ping message */
            pingPayload.mType = REPRESENTATIONS_PING_REQUEST;                   /* tag message type as ping request */
            pingPayload.mPaketId = packetID;                                    /* Set packet ID of payload*/
      
            /* Generate local time stamp */
            uint64_t timeStamp = representationDefaultLinuxTimestampGet();
            pingPayload.mCurrentTimeCounter = timeStamp; 
      
            /* Prepare NDLCom header */
            struct NDLComHeader hdr = {deviceID, ownDeviceId, msgCounter, sizeof(pingPayload)};
      
            /* Send ping request */
            bridge.sendMessageRaw(&hdr, &pingPayload);
      
            /* Increment message counter */
            msgCounter++;
            /* Increment packet counter */
            packetCounter++;
      
            /* store send ping request in ping request list */
            request pingRequest = {deviceID, packetID, timeStamp};
            pingRequestList.push_back(pingRequest);
            
            bool foundEntry = false;
            if(pingReplyList.size() > 0){
                /*iterate over ping reply list*/
                for(auto itt = pingReplyList.begin(); itt != pingReplyList.end(); itt++){
                    /* Check if the ping reply list already 
                     * contains an entry with the same device ID */
                    if (itt->deviceID == deviceID){
                        foundEntry = true;
                        /* There is already an entry for this device ID */
                        /* Skip */
                        break;
                    }
                }
            }
      
            if (!foundEntry){
                /* Create empty reply entry*/
                deviceEntry emptyReply = {deviceID, timeStamp, 0, 0, PING_TIMEOUT, 0};
                /* store default entry in reply list as place holder */
                pingReplyList.push_back(emptyReply);
            }
        }
    
        void updateDeviceList(const struct NDLComHeader *header, representations::Ping *pingPayload, uint64_t *receiveTime) {
      
            /*Iterate over ping request list*/
            for(auto it = pingRequestList.begin(); it != pingRequestList.end(); it++){
                /* Check if the corresponding ping request 
                 * of the received ping reply was stored 
                 * in the ping request list
                 * 
                 * if not this request was not originated by
                 * this ping node or the request already exceeded
                 * the timeout and was removed from the request list */
                if (it->packetID == pingPayload->mPaketId && it->deviceID == header->mSenderId){
          
                    /* Remove request entry from list 
                     * as the reply was received */
                    pingRequestList.erase(it);
	  
                    /*Compose device list entry*/
                    ndlcomPing::PingDevice::deviceEntry entry;
	  
                    /* Fill device list entry with data */
                    entry.deviceID = it->deviceID;                              /* requested device ID */
                    entry.startTime = it->sendTime;                             /* time when the ping node has send out the ping request */
                    entry.endTime = *receiveTime;                               /* time when the ping node has received the ping reply */
                    entry.receiverTime = pingPayload->mBase.timestamp;          /* This is the local receive time of the requested device */
                    entry.pingStatistics.rtt = *receiveTime - it->sendTime;     /* calculate round trip time */
                    entry.pingStatistics.lostPacketCounter = 0;                 /* Set lost packet counter default value */
	  
	  
                    /* Check if ping reply list contains entries */
                    if(pingReplyList.size() > 0){
                        bool foundEntry = false;
                        /* iterate over ping reply list */
                        for(auto itt = pingReplyList.begin(); itt != pingReplyList.end(); itt++){
                            /* Check if the ping reply list already 
                             * contains an entry with the same device ID */
                            if (itt->deviceID == it->deviceID){
                                foundEntry = true;
                                /* There is already an entry for this deviceID */
		
                                /* Back up lost packet counter
                                 * from old list entry */
                                entry.pingStatistics.lostPacketCounter = itt->pingStatistics.lostPacketCounter;
                                /* Remove outdated list entry */
                                pingReplyList.erase(itt);
                                /* Push updated list entry to the back */
                                pingReplyList.push_back(entry);
		
                                /* Done -> leave the loop */
                                break;
                            }
                        }
                        if (!foundEntry){
                            /*If there was not entry for this deviceID*/
                            /* Push new list entry to the back */
                            pingReplyList.push_back(entry);
                        }
                    }else{
                        /* list is empty
                         * push new list entry to the back */
                        pingReplyList.push_back(entry);
                    }
                    break;
                }
            }
        }
  
    
        void iterateLostPacketCounter(uint8_t deviceID){
            /* Check if ping reply list contains entries */
            if (pingReplyList.size() > 0){
	
                /* Iterate over ping reply list */
                for(auto it = pingReplyList.begin(); it != pingReplyList.end(); it++){
                    if(it->deviceID == deviceID){
                        ndlcomPing::PingDevice::deviceEntry entry;
	    
                        /* Restore last received valus from list entry */
                        entry.deviceID = it->deviceID;
                        entry.startTime = it->startTime;
                        entry.endTime = it->endTime;
                        entry.receiverTime = it->receiverTime;  
                        /* Overwrite last rrt value with timeout value
                        * to indicate packet lost */
                        entry.pingStatistics.rtt = PING_TIMEOUT;
	    
                        /* Increment lost packet counter */
                        entry.pingStatistics.lostPacketCounter = it->pingStatistics.lostPacketCounter + 1;
	    
                        /*Remove outdated list entry*/
                        pingReplyList.erase(it);
                        /* Push updated list entry to the back */
                        pingReplyList.push_back(entry);
                        /* Done -> leave the loop */
                        break;
                    }
                }
            }else{
                std::cout << "Something went wrong cannot update a list entry of an empty list!" << std::endl;
            }
        }
    
        void updateRequestList(){
            /* Generate local time stamp
             * for timeout checking */
            uint64_t now = representationDefaultLinuxTimestampGet();
            /* Check if the request list contains entries */
            if (pingRequestList.size() > 0){
                /* Iterate over request list */
                for(auto it = pingRequestList.begin(); it != pingRequestList.end(); it++){
                    /* Check if timeout was exceeded */
                    if (now - it->sendTime >= PING_TIMEOUT){
                        iterateLostPacketCounter(it->deviceID);
                        /* Erase request entry from list
                         * when timeout was exceeded */
                        pingRequestList.erase(it--);
                    }
                }      
            }
        }
    
        void printRequestList(){
            /* check if ping request list contains entries */
            if (pingRequestList.size() > 0){
                /* print table overview */   
                std::cout << "Device ID" << "\t"
                    << "Packet ID"  "\t"
                    << "Send Time" << std::endl;
		  
                /* iterate over ping request list and print list entries */
                for(auto it = pingRequestList.begin(); it != pingRequestList.end(); it++){
                    std::cout << (int)it->deviceID << "\t\t" 
                        << (int)it->packetID << "\t" 
                        << (int)it->sendTime << std::endl;
                }
            }else{
                std::cout << "Request list is empty!" << std::endl;
            }
        }
    
        void printDeviceList() {
            /* check if ping reply list is empty */
            if (pingReplyList.size() > 0){
                /* print table overview  */
                if (!(continiousOutput || csvOutput)) {
                    std::cout << "ID" << delimiter 
                        << "Start time [us]" << delimiter 
                        << "End time [us]" << delimiter 
                        << "Recv time [us]" << delimiter 
                        << "RTT [us]" << delimiter 
                        << "Lost packets" 
                        << std::endl;
                }
		  
                /* iterate over device table and print list entries */
                for(auto it = pingReplyList.begin(); it != pingReplyList.end(); ++it){
                    std::cout << (int)it->deviceID << delimiter 
                        << (int)it->startTime << delimiter 
                        << (int)it->endTime << delimiter 
                        << it->receiverTime << delimiter 
                        << (int)it->pingStatistics.rtt << delimiter 
                        << (int)it->pingStatistics.lostPacketCounter 
                        << std::endl;
                }
            }else{
                std::cout << "Device list is empty!" << std::endl;
            }
        }
    };

    /* Instantiate PingDevice class */
    ndlcomPing::PingDevice pingdevice = ndlcomPing::PingDevice();

    class PingHandler final : public ndlcom::NodeHandler {
        private:

        public:
            PingHandler(struct NDLComNode &node):NodeHandler(node, "PingHandler"){}

            /* This function will be called when the NDLComNode received a message
             * directed at its own deviceId. */
            void handle(const struct NDLComHeader *header, const void *payload,
                    const struct NDLComExternalInterface *origin) {

                /* First of all store the local time when the Pinghandler was called */
                uint64_t now = representationDefaultLinuxTimestampGet();

                /* Check if the received message contains data */
                if(header->mDataLen > 0){
	
                    /* Casting of the payload-pointer for easier access. */
                    representations::Ping *pingPayload = (representations::Ping *)payload;

                    /* check if the received message is a ping message */
                    if(pingPayload->mBase.mId == representations::Id::RepresentationsPing){
                        /* check if the received ping message is a ping reply */
                        if(pingPayload->mType == REPRESENTATIONS_PING_REPLY){
                            /* Update the device list with the data of the received ping reply */
                            pingdevice.updateDeviceList(header, pingPayload, &now);
                        }
                    }
                }
            }
    };

};

void help(){
  std::cout << "NDLComPing is a low-level tool to send and receive ping messages. It creates an NDLCom-interface to send out ping messages and listens to incoming replies directed to its own node ID.\n" << std::endl;
  std::cout << "When starting the command line tool it will send continously ping requests with a given interval time to the provided device IDs.\n" << std::endl;
  std::cout << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cout << "Options overview:\n" << std::endl;
  std::cout << "Minimum required options: -r <RECEIVER ID> -u <Interface to create>\n" << std::endl;
  std::cout << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cout << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cout << "\t--intervall\t-i\tSend interval time in milli seconds between two ping requests.\n" << std::endl;
  std::cout << "\t--receiver\t-r\tSpecifies Receiver ID for ping requests.\n" << std::endl;
  std::cout << "\t\t\t\tMultiple receiver ID can be provided, separated by a comma (,)." << std::endl;   
  std::cout << "\t\t\t\tIf multiple receiver IDs are provided the command line tool will send out a ping message to each of devies in the receiver list almost simultaniously." << std::endl;
  std::cout << "\t\t\t\t(There is a delay of about 30 micro seconds between two request.)\n" << std::endl;
  std::cout << "\t--timeout\t-t\tSpecifies ping timeout in milli seconds.\n" << std::endl;
  std::cout << "\t--number\t-n\tSpecifies number of ping messages to be send. If option is not used the tool will continiously send messages.\n" << std::endl;
  std::cout << "\t--stream\t-s\tEnables stream mode of device list on terminal output.\n" << std::endl;
  std::cout << "\t\t\t\tWhen stream mode is enabled the table overview will be printed only once followed by continious data output.\n" << std::endl;
  std::cout << "\t--csvformat\t-c\tEnables csv formated terminal output.\n" << std::endl;
  std::cout << "\t\t\t\tWhen csv formated output is enabled the table overview will be printed only once followed by continious csv formated output.\n" << "\n" << std::endl;
  std::cout << "" << std::endl;
  std::cout << "Examples:\t-u udp://localhost:34000:34001 -r 1,2,3,4,5,6" << std::endl;
  std::cout << "\n\n\n" << std::endl;
  std::cout << "Output list format:\n" << std::endl;
  std::cout << "\t\t\tID\tStart time [us]\tEnd time [us]\tRecv time [us]\tRTT [us]\tLost packets\n\n" << std::endl;
  std::cout << "\t\t\t- ID:\t\t\t Node ID of the respective receiver.\n" << std::endl;
  std::cout << "\t\t\t- Start time [us]:\t Local time when the ping request was send out. (Calculated in micro seconds.)\n" << std::endl;
  std::cout << "\t\t\t- End time [us]:\t Local time when the ping reply was received. (Calculated in micro seconds.)\n" << std::endl;
  std::cout << "\t\t\t- Recv time [us]:\t Local time of the receiver node when it received the ping request. (Calculated in micro seconds.)" << std::endl;
  std::cout << "\t\t\t\t\t\t Currently not used for any calculations in NDLComPing.\n" << std::endl;
  std::cout << "\t\t\t- RTT [us]:\t\t Round Trip Time (RTT) is the difference between local receive and send time. (Calculated in micro seconds.)\n" << std::endl;
  std::cout << "\t\t\t- Lost packets:\t\t Lost packet counter is counted for each receiver separately and is increased when the set timeout is exceeded.\n" << std::endl;
  
}
/* the actual main */
int main(int argc, char *argv[]) {

     /* Option handling */
     
     int c;
     while (1) {
         int option_index = 0;
         static struct option long_options[] = {
            {"uri", required_argument, 0, 'u'},
            {"ownID", required_argument, 0, 'o'},
            {"intervall", required_argument, 0, 'i'},
            {"receiver", required_argument,0 ,'r'},
            {"timeout", required_argument, 0, 't'},
            {"number", required_argument, 0, 'n'},
            {"stream", no_argument, 0, 's'},
            {"csvformat", no_argument, 0, 'c'},
            {"help", no_argument, 0, 'h'},
            {0, 0, 0, 0}};
         c = getopt_long(argc, argv, "u:o:i:r:t:n:csh", long_options, &option_index);
	 
	 if (c == -1) {break;}
	 
     
        switch (c) {
            case 'u': {
                /* Create user defined interface */
                interfaceSet = true;
                auto ret = bridge.createInterface(optarg);
                if (ret.expired()) {
                    std::cerr << "invalid uri: '" << optarg << "'\n";
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'o': {
                std::istringstream ss(optarg);
                /* Set device ID of ping node */
            ss >> ownDeviceId;
            break;
            }
            case 'i': {
                std::istringstream ss(optarg);
                /* Set desired send interval of ping messages 
                 * in milli seconds*/
                ss >> pingIntervall_ms;

                /* Check if input value is in allowed range */
                if (pingIntervall_ms <= 0 && pingIntervall_ms <= INT_MAX){
                    std::cout << "Input value is out of range! Ping interval time smaller or equal zero not allowed." << std::endl;
                    exit(EXIT_FAILURE);
                }
                break;
            }
            case 'r': {
                std::istringstream ss(optarg);
                /* Set the desired receiver IDs */
                int8_t receiverID;
                std::string token;
                while(std::getline(ss, token, ',')){
                    receiverID = std::stoi(token);
                    receiverList.push_back(receiverID);
                }
                break;
            }
            case 't': {
                std::istringstream ss(optarg);
                /* Set desired ping timeout */
                int64_t pingTimeout_ms;
                ss >> pingTimeout_ms;
                 /* Check if input value is in allowed range */
                 if ((pingTimeout_ms > 0) && (pingTimeout_ms <= (UINT64_MAX / 1000))){
                    /* Convert input timeout value from milli seconds
                     * to micro seconds */
                    std::cout << "Ping timeout: "<< pingTimeout_ms << std::endl;
                    PING_TIMEOUT =static_cast<uint64_t>(pingTimeout_ms) * 1000;
                 }
                 else
                 {
                     std::cout << "Input value is out of range! Ping timeout value smaller or equal zero not allowed." << std::endl;
                     exit(EXIT_FAILURE);
                 }
                break; 
            }
            case 'n':{
                std::istringstream ss(optarg);
                /* Set desired ping counter */
                ss >> PING_COUNTER;

                /* Check if input value is in allowed range */
                if (PING_COUNTER <= 0 && PING_COUNTER <= INT_MAX){
                    std::cout << "Input value is out of range! Ping counter smaller or equal zero not allowed." << std::endl;
                    exit(EXIT_FAILURE);
                }
                infiniteOutput = false; 
            }
            case 's': {
                /* Enable continious output */
                continiousOutput = true;
                break;
            }
            case 'c': {
                /* Enable csv formated output */
                delimiter = ",";
                csvOutput = true;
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

    /* Create an ndlcom::Node, which will register itself as a "BridgeHandler" at
     * the bridge to provide handling for node-specific messages: Will filter
     * messages by the given deviceId (and broadcasts). */
    std::weak_ptr<class ndlcom::Node> pingNode =
        bridge.createNode<class ndlcom::Node>(ownDeviceId);

    /* The actual ping handler will register itself on the given NDLComNode */
    std::weak_ptr<class ndlcomPing::PingHandler> handler =
        pingNode.lock()->createNodeHandler<class ndlcomPing::PingHandler>();

    /* Check if default interface was already set 
     * and at least one receiver ID is provided */
    
    if (!interfaceSet){
        std::cout << "No interface provided!\n" << std::endl;
        if (!(receiverList.size() > 0)){
            std::cout << "No receiver IDs given!\n" << std::endl;
        }        
        help();
        exit(EXIT_FAILURE);
    }
    
    /* print table overview once when continious or csv output is set */
    if (continiousOutput  || csvOutput) {
        std::cout << "ID" << delimiter 
            << "Start time [us]" << delimiter 
            << "End time [us]" << delimiter
            << "Recv time [us]" << delimiter 
            << "RTT [us]" << delimiter
            << "Lost packets" 
            << std::endl;
	}

     /* Runs forever, quit with ctrl-c */
    std::signal(SIGINT, signal_handler);
   
    /* Determine inital time stamp */
    uint64_t nextProcessing = representationDefaultLinuxTimestampGet();
    
    /* Seed pseudo random generator */
    std::srand(std::time(0));
    
    while (!stopMainLoop) {
      
        /* Check every microsecond for an update of the bridge */
        usleep(1);
        /* Check for new data. This will trigger the callback in the
         * PingHandler on a received message.  */
        bridge.process();
        ndlcomPing::pingdevice.updateRequestList();
	
        uint64_t now = representationDefaultLinuxTimestampGet();
        if (now >= nextProcessing){
            if (PING_COUNTER > 0){
                /* Decrement ping counter 
                 * if inifiniteOut flag is not set */
                if (!infiniteOutput) {PING_COUNTER--;}
                    if (receiverList.size() > 0){   
                        /* Shuffle receiver list for uniform load distribution*/
                        std::random_shuffle(receiverList.begin(), receiverList.end());
                        for(auto it = receiverList.begin(); it != receiverList.end(); it++){
                            ndlcomPing::pingdevice.sendPingMessage(*it);
                        }
                    }else{
                        std::cout << "No receiver IDs given!" << std::endl;
                        help();
                        exit(EXIT_FAILURE);
                    }
                }else{
                    /* If ping counter is zero stop sending pings 
                     * and terminate ping tool */
                    stopMainLoop = true;
                } 
                ndlcomPing::pingdevice.printDeviceList();
                /* calculate the next execution time in micro seconds */
                nextProcessing = nextProcessing + pingIntervall_ms*1000;
            }
            
        }
    return 0;
}
