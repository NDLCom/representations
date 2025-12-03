/**
 * @file tools/registerWrite.cpp
 *
 * @brief Executable using ndlcomBridge to write a value to a specific register of a device
 *
 * @author Moritz Schilling, moritz.schilling@dfki.de
 */

/* NDLCom specific headers */
#include "ndlcom/Bridge.hpp"
#include "ndlcom/Node.hpp"
#include "ndlcom/NodeHandler.hpp"
#include "representations/id.h"
#include "represupport/RepresentationTimestamp.h"
#include "represupport/RegisterTypes.h"

/* some standard headers */
#include <chrono>
#include <csignal>
#include <functional>
#include <list>
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>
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

void help(){
  std::cerr << "registerWrite is a low-level tool to write a defined register.\n" << std::endl;
  std::cerr << "Sending a SIGINT (ctrl-c) will close the program.\n" << std::endl;
  std::cerr << "Options overview:\n" << std::endl;
  std::cerr << "Minimum required options: -u <Interface to create> -o <ownDeviceID> -d <deviceID to write to> -r <registerIDs to write to> -v <values to write>\n" << std::endl;
  std::cerr << "\t--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n" << std::endl;
  std::cerr << "\t--ownID\t\t-o\tSets the node ID of the created interface to the desired value.\n" << std::endl;
  std::cerr << "\t--deviceID\t-d\tSets the ID of the device, whose registers should be polled.\n" << std::endl;
  std::cerr << "\t--registerIDs\t-r\tSets the IDs of the registers that should be polled, separated by ',' (no spaces).\n" << std::endl;
  std::cerr << "\t--values\t-r\tType and values to write, separated by ',' (no spaces). Example: --values u8:0,i32:1234,f32:1.0\n" << std::endl;
  std::cerr << "" << std::endl;
  std::cerr << "Examples:\t./registerQuery -u serial:///dev/ttyUSB0:921600 -m udp://localhost:37000:37001 -o 1 -d 149 -r 217 -v u8:1" << std::endl;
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

std::vector<std::string> split(std::string s, std::string delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::string token;
    std::vector<std::string> res;

    while ((pos_end = s.find(delimiter, pos_start)) != std::string::npos) {
        token = s.substr (pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back (token);
    }

    res.push_back (s.substr (pos_start));
    return res;
}

const std::map<std::string, representations::RegisterType> registerTypeMap = {
    {"u8",  representations::RegisterType::REPRESENTATIONS_REGISTER_UINT8},
    {"i8",  representations::RegisterType::REPRESENTATIONS_REGISTER_INT8},
    {"u16", representations::RegisterType::REPRESENTATIONS_REGISTER_UINT16},
    {"i16", representations::RegisterType::REPRESENTATIONS_REGISTER_INT16},
    {"f32", representations::RegisterType::REPRESENTATIONS_REGISTER_SINGLEFLOAT},
    {"u32", representations::RegisterType::REPRESENTATIONS_REGISTER_UINT32},
    {"i32", representations::RegisterType::REPRESENTATIONS_REGISTER_INT32},
    {"f64", representations::RegisterType::REPRESENTATIONS_REGISTER_DOUBLEFLOAT},
    {"u64", representations::RegisterType::REPRESENTATIONS_REGISTER_UINT64},
    {"i64", representations::RegisterType::REPRESENTATIONS_REGISTER_INT64}
};

/* main */
int main(int argc, char *argv[])
{

    std::string interfaceUri   ="";     /* URI to create interface */
    NDLComId ownDeviceID;                /* this nodes device ID */
    NDLComId deviceID;                   /* device ID */
    std::vector<representations::RegisterId>  registerIDs;  /* write values to registers with these IDs */
    std::vector<representations::RegisterValue> values;     /* values to write */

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
           {"registerIDs", required_argument,0 ,'r'},
           {"values", required_argument,0 ,'v'},
           {"help", no_argument, 0, 'h'},
           {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:o:d:r:v:h", long_options, &option_index);
	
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
            case 'r': {
                /* Set the desired register IDs */
                representations::RegisterId tmp;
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

                break;
            }
            case 'v': {
                /* Set the desired register values */
                std::string toParse(optarg);
                std::vector<std::string> typeValueStrings(split(toParse, ",")); 

                for (const auto& typeValueString : typeValueStrings) {
                    representations::RegisterValue tmp;
                    std::vector<std::string> typeAndValue(split(typeValueString, ":"));
                    if (typeAndValue.size() != 2)
                    {
                        std::cerr << TIMESTAMP << "ERROR: Unable to split " << typeValueString << ". : missing?" << std::endl;
                        exit(EXIT_FAILURE);
                    }
                    tmp.type = registerTypeMap.at(typeAndValue.at(0));
                    switch (tmp.type) {
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_UINT8:
                            {
                                tmp.as.uint8 = static_cast<uint8_t>(std::stoul(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_INT8:
                            {
                                tmp.as.int8 = static_cast<int8_t>(std::stol(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_UINT16:
                            {
                                tmp.as.uint16 = static_cast<uint16_t>(std::stoul(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_INT16:
                            {
                                tmp.as.int16 = static_cast<int16_t>(std::stol(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_UINT32:
                            {
                                tmp.as.uint32 = static_cast<uint32_t>(std::stoul(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_INT32:
                            {
                                tmp.as.int32 = static_cast<int32_t>(std::stol(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_UINT64:
                            {
                                tmp.as.uint64 = static_cast<uint64_t>(std::stoull(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_INT64:
                            {
                                tmp.as.int64 = static_cast<int64_t>(std::stoll(typeAndValue.at(1)));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_SINGLEFLOAT:
                            {
                                tmp.as.singleFloat = std::stof(typeAndValue.at(1));
                                break;
                            }
                        case representations::RegisterType::REPRESENTATIONS_REGISTER_DOUBLEFLOAT:
                            {
                                tmp.as.doubleFloat = std::stod(typeAndValue.at(1));
                                break;
                            }
                        default:
                            {
                                std::cerr << TIMESTAMP << "ERROR: Unknown type " << typeAndValue.at(0) << std::endl;
                                exit(EXIT_FAILURE);
                            }
                    }
                    values.push_back(tmp);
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

    /* initialize counters */
    uint8_t msgCounter = 0;

    /* Initialie register value write message */
    representations::RegisterValueWrite rvw;
    rvw.mBase.mId = representations::Id::RegisterValueWrite;

    /* start main loop */
    for (unsigned i = 0; i < registerIDs.size(); i++) {
        /* generate header add timestamp to register read message */
        struct NDLComHeader hdr = {deviceID, ownDeviceID, msgCounter, sizeof(rvw)};
        rvw.mBase.timestamp = representationDefaultLinuxTimestampGet();
        rvw.mRegisterId = registerIDs.at(i);
        rvw.mValue = values.at(i);

        /* send message */
        msgCounter++;
        bridge.sendMessageRaw(&hdr, &rvw);

        /* Send some data, wait, then handle the callbacks.  */
        bridge.process();
    }

    exit(0);
}
