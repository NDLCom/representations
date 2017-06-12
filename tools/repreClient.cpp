#include <errno.h>
#include <getopt.h>
#include <string.h> /* for strerror() */
#include <unistd.h>

#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <thread>
#include <vector>

#include "ndlcom/Bridge.hpp"
#include "ndlcom/Node.hpp"

#include "representations/id.h"
#include "represupport/RepresentationConfig.hpp"
// for c-level register api...:
// TODO: add a proper wrapper in the Config-class...
#include "represupport/RegisterSupport.h"
#include "represupport/RegisterSupport.hpp"

class ndlcom::Bridge bridge;

bool stopMainLoop = false;

double mainLoopFrequency_hz = 100.0;

void signal_handler(int signal) { stopMainLoop = true; }

/**
 * A small and fast ad-hoc implementation of a "PacketHandler" coupled to a
 * given RepresentationId (for Acceleration in this case).
 *
 * Implement and fill the ctor and fill the "handle" function. Then create it
 * by calling the factory fnuction "createRepresentationHandler" of the
 * RepresentationConfig object.
 *
 * Multiple handlers can be added for the same packetId.
 */
class AccelerationHandler : public represupport::PacketHandler {
  public:
    AccelerationHandler(struct RepresentationConfig &config)
        : represupport::PacketHandler(
              config, REPRESENTATIONS_REPRESENTATION_ID_Acceleration,
              "AccelerationHandler"){};

    /**
     * this function here is what you'll need to fill sensibly ;-)
     */
    void handle(const struct NDLComHeader *header, const void *payload,
                const void *origin) override {
        // called for every "Acceleration" packet passing through...
        std::cout << "callbackFkt got a packet!\n";
    };
};

class MyCustomRegister : public represupport::RegisterDynamic<float> {
  public:
    /** pass some values to the parent ctor */
    MyCustomRegister(struct RegisterStorage *storage)
        : RegisterDynamic<float>(storage, "moar description testing"){};
    /** overload the "writeCallback" with custom code */
    void writeCallback(struct RegisterInformation *info,
                       const RepresentationsRegisterValue *toBeWrittenFrom) {
        // arbritrary decision... use "getValue()" and "setValue()" provided by
        // the base-class...
        if (getValue() == 13.f) {
            RegisterBase::writeCallback(info, toBeWrittenFrom);
        }
        return;
    };
};

/**
 * create a dynamic int8 register (called testRegister) with initial value of
 * 42 and a explicit description. the string will be stored in PROGMEM, so
 * don't hesitate to document what the register shall do.
 */
CREATE_DYNAMIC_REGISTER_WITH_VAR(int8_t, test, 42, "1234567890")

/**
 * this will create a static register of type "double" with the initial value
 * of "-1", where the last argumument in this macro gives the intended
 * registerId as named in RobotConfig.
 */
// CREATE_STATIC_REGISTER_WITH_VAR(double, anotherTest, -1, robotconfig::THE_REGISTER_NAME);

/**
 * a more complex dynamic register will a custom read- and no write-callback
 */
void testReadCallback(const struct RegisterInformation *info,
                      RepresentationsRegisterValue *toBeReadInto) {
    toBeReadInto->as.uint32 = rand();
}
CREATE_DYNAMIC_REGISTER_WITH_CB(uint32_t, test1, 14, testReadCallback, NULL,
                                "returns result of 'rand()', is write-only")

void help(const char *_name) {
    std::string name(_name);
    size_t pos = name.find_last_of("/");
    std::string folder(name.substr(0, pos));
    std::string actualName(name.substr(pos + 1));

    /* clang-format off */
    fprintf(stderr,
"\n%s\n\n"
"Low-level tool to create multiple NDLCom-interfaces, connect them by routing messages as needed and listen to multiple nodeIds. Can print miss-events by observing the packet-counter of pasing messages\n"
"\n"
"Besides creating ordinary interfaces which will be used in the dynamic routing table, additional 'mirror interfaces' can requested as well. These will output a copy of _all_ passing messages and allows injecting arbritrary messages without updating the routing table. To print the content of the current routingTable press 'r' during normal operation.\n"
"\n"
"options:\n"
"--uri\t\t-u\tInterface to create. Possible: 'fpga', 'serial', 'pty', 'pipe', 'udp'\n"
"--mirrorUri\t-m\tMirror interface to create, otherwise the same as in '--uri'\n"
"--ownDeviceId\t-i\tCreates and adds a node to the bridge listening to this deviceId\n"
"--frequency\t-f\tPolling of the main-loop in Hz\n"
"--print-all\t-A\tPrint every packet\n"
"--print-own\t-O\tPrint packets directed at the last given 'ownDeviceId'\n"
"--print-miss\t-M\tPrint miss events of packets passing thorugh the bridge\n"
"--realtime\t-R\ttry to obtain realtime scheduling. needs root.\n"
"\n"
"examples:\n"
"\n"
"routing of messages from serial to udp on localhost, usable by CommonGui:\n"
"\n"
"\t%s -u udp://localhost:34000:34001 -u serial:///dev/ttyUSB0:921600\n"
"\n"
"route between kernel-module with udp-connection, print missing packages:\n"
"\n"
"\t%s -u fpga:///dev/NDLCom -u udp://localhost:34000:34001 -M\n"
"\n"
"create pseudoterminal and open this in CommonGui:\n"
"\n"
"\t%s -u pty:///tmp/symlink\n"
"\n"
"route from one hex-encoded pipe to another, print all passing packages:\n"
"\n"
"\t%s -u pipe://pipeA -u pipe://pipeB -A\n"
"\n"
"then create random packages and write them into the first pipe:\n"
"\n"
"\twhile (true); do\n"
"\t    sleep 0.5 ; %s/ndlcomPacketProducer -H > pipeA_rx\n"
"\tdone\n"
"\n"
"then read and print the packets from the second pipe:\n"
"\n"
"\tstdbuf -i0 %s/ndlcomPacketConsumer < pipeB_tx\n"
"\n"
"NOTE: Be careful about stdio-buffering...\n",

actualName.c_str(), name.c_str(), name.c_str(), name.c_str(), name.c_str(), folder.c_str(), folder.c_str());
}
/* clang-format on */

void handleInput() {
    fd_set s_rd;
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&s_rd);
    FD_SET(fileno(stdin), &s_rd);
    int r = select(fileno(stdin) + 1, &s_rd, NULL, NULL, &tv);
    if (r != 0) {
        std::string entered;
        std::getline(std::cin, entered);
        if (entered == "r") {
            bridge.printRoutingTable();
        } else if (entered == "q") {
            stopMainLoop = true;
        } else if (entered == "s") {
            bridge.printStatus();
        }
    }
}

int main(int argc, char *argv[]) {

    std::weak_ptr<class ndlcom::Node> node;

    /* option handling is based on the manpage optarg(3). */
    int c;
    while (1) {
        int option_index = 0;
        static struct option long_options[] = {
            {"uri", required_argument, 0, 'u'},
            {"mirrorUri", required_argument, 0, 'm'},
            {"ownDeviceId", required_argument, 0, 'i'},
            {"frequency", required_argument, 0, 'f'},
            {"print-all", no_argument, 0, 'A'},
            {"print-own", required_argument, 0, 'O'},
            {"print-miss", no_argument, 0, 'M'},
            {"realtime", no_argument, 0, 'R'},
            {"help", no_argument, 0, 'h'},
            {0, 0, 0, 0}};
        c = getopt_long(argc, argv, "u:m:i:f:AO:MRh", long_options,
                        &option_index);
        if (c == -1) {
            break;
        }
        switch (c) {
        case 'u': {
            bridge.createInterface(optarg);
            break;
        }
        case 'm': {
            bridge.createInterface(optarg,
                                   NDLCOM_EXTERNAL_INTERFACE_FLAGS_DEFAULT);
            break;
        }
        case 'i': {
            std::istringstream ss(optarg);
            int tempId;
            ss >> tempId;
            node = bridge.enableOwnId(tempId, false);
            break;
        }
        case 'f': {
            std::istringstream ss(optarg);
            ss >> mainLoopFrequency_hz;
            break;
        }
        // these will be deleted implicitly on programm exit
        case 'A': {
            bridge.enablePrintAll();
            break;
        }
        case 'O': {
            std::istringstream ss(optarg);
            int tempId;
            ss >> tempId;
            node = bridge.enableOwnId(tempId, true);
            break;
        }
        case 'M': {
            bridge.enablePrintMiss();
            break;
        }
        case 'R': {
            struct sched_param p;
            p.sched_priority = 99;
            std::cerr << "enabling SCHED_FIFO with priority "
                      << p.sched_priority << "\n";
            int r = sched_setscheduler(0, SCHED_FIFO, &p);
            if (r == -1) {
                std::cerr << "sched_setscheduler() failed: '" << strerror(errno)
                          << "'\n";
                exit(EXIT_FAILURE);
            }
            break;
        }
        case 'h':
        case '?':
        default:
            help(argv[0]);
            exit(EXIT_FAILURE);
            break;
        }
    }

    if (!node.lock()) {
        std::cerr << "must have one own id\n";
        exit(EXIT_FAILURE);
    }

    std::weak_ptr<represupport::Config> p =
        node.lock()->createNodeHandler<represupport::Config>(1);

    std::weak_ptr<AccelerationHandler> h =
        p.lock()->createRepresentationPacketHandler<AccelerationHandler>();

    // a generic "float" register using an internal memory location to keep the
    // value. there is "getValue()" and "setValue()".
    std::weak_ptr<represupport::RegisterDynamic<float>> r =
        p.lock()->createRegister<represupport::RegisterDynamic<float>>(
            "this is a test", 9.f);
    // or create a specialized register-implementation with changed callbacks:
    p.lock()->createRegister<MyCustomRegister>();

    // TODO: design, implement and test a proper cpp-api wrapper around
    // "registers". for the time beeing: use the c-variant...
    registerStorageAdd(&p.lock()->config.storage, &REGISTERNAME_TO_INFONAME(test));
    registerStorageAdd(&p.lock()->config.storage, &REGISTERNAME_TO_INFONAME(test1));

    bridge.enablePrintMiss();

    if (optind != argc) {
        help(argv[0]);
        exit(EXIT_FAILURE);
    }

    std::signal(SIGINT, signal_handler);

    std::chrono::microseconds sleepTime(
        std::lround(1. / mainLoopFrequency_hz * 1000000L));
    std::cerr << "using update rate of " << mainLoopFrequency_hz
              << "Hz (update every " << sleepTime.count() << "us)\n\n";

    bridge.printStatus();

    std::chrono::time_point<std::chrono::high_resolution_clock> nextProcessing =
        std::chrono::system_clock::now();
    while (!stopMainLoop) {

        /* printf("new loop\n"); */
        bridge.process();

        // check for keyboard-input to create a cheap user-interface
        handleInput();

        // take care that we sleep enough, but not too long
        nextProcessing += sleepTime;
        std::this_thread::sleep_until(nextProcessing);
    }

    std::cerr << "quitting\n";

    exit(EXIT_SUCCESS);
}
