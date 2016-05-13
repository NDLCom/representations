#include "representations/names.h"
#include "representations/Representation.h"
#include <string.h>

/**
 * internal database
 */
struct RepresentationsNamesEntry {
    /**
     * the mBase->mId used by this representation
     */
    RepresentationId id;
    /**
     * the name of the struct/message type
     */
    const char* name;
    /**
     * set to true when this message can contain more data than returned by
     * the "sizeof(ItsStruct)". messages can never contain less data.
     */
    int dynamicSize;
};

#define DYNAMIC_SIZE 1
#define STATIC_SIZE 0

/**
 * The IDs of message types (first byte in the payload).
 */
static const struct RepresentationsNamesEntry representations[] =
{
    {0, "###ERROR###", STATIC_SIZE},

    // add your class name here (and increment id):
    // --------------------------------------------

    // first IDs are reserved for special commands
    {1, "RESET", STATIC_SIZE},  // reset the device
    {2, "STOP", STATIC_SIZE},   // stop the device (e.g. motion and sending of data) and
                   // ignore all commands until the RESUME command is received
    {3, "RESUME", STATIC_SIZE}, // resume processing - new(!) commands will now be
                   // processed again (no old buffered commands !)

    {11, "Acceleration", STATIC_SIZE},

    {13, "RepresentationsCurrentPhase", STATIC_SIZE},
    {14, "SensorArrayMatrix", STATIC_SIZE},
    {15, "SensorArrayCalibration", STATIC_SIZE},
    {16, "ScopeData", STATIC_SIZE},
    {17, "FootAngles", STATIC_SIZE},

    {19, "DebugMessage", DYNAMIC_SIZE},
    {20, "DistanceSI1120", STATIC_SIZE},
    {21, "ForceTorque", STATIC_SIZE},
    {22, "SupportPolygon", STATIC_SIZE},
    {23, "ForceTorqueInt", STATIC_SIZE},
    {24, "Temperature", STATIC_SIZE},
    {25, "MaxTemperature", STATIC_SIZE},

    {27, "RegisterValueQuery", STATIC_SIZE},
    {28, "RegisterValueWrite", STATIC_SIZE},
    {29, "RegisterValueResponse", STATIC_SIZE},
    {30, "RegisterDescriptionQuery", STATIC_SIZE},
    {31, "RegisterDescriptionResponse", DYNAMIC_SIZE},
    {32, "RegisterValueMaskedWrite", STATIC_SIZE},


    {33, "ClockInfo", STATIC_SIZE},

    {36, "CPMBTelemetry", STATIC_SIZE},
    {37, "ModulelektronikTelemetry", STATIC_SIZE},
    {38, "RepresentationsDebugPlotQuaternion", STATIC_SIZE},
    {39, "RepresentationsDebugPlotVector", STATIC_SIZE},
    {40, "RepresentationsLegPosition", STATIC_SIZE},
    {41, "RepresentationsPing", STATIC_SIZE},
    {42, "RepresentationsWalkingSpeed", STATIC_SIZE},
    {43, "RepresentationsJoystickInput", STATIC_SIZE},
    {44, "RelayBoardCommands", STATIC_SIZE},
    {45, "RelayBoardTelemetry", STATIC_SIZE},
    {46, "IMUDataMessage", STATIC_SIZE},
    {47, "RepresentationsWalkingState", STATIC_SIZE},
    {48, "RepresentationsMarsSpine", STATIC_SIZE},
    {49, "RepresentationsSequenceCommand", STATIC_SIZE},
    {50, "RepresentationsGlobalSupportPolygon", STATIC_SIZE},
    {51, "RepresentationsRobotStatus", STATIC_SIZE},
    {52, "RepresentationsJointTemperature", STATIC_SIZE},
    {53, "RepresentationsMotorCurrent", STATIC_SIZE},
    {54, "RepresentationsMotorSpeed", STATIC_SIZE},
    {55, "RepresentationsMotorPWM", STATIC_SIZE},
    {56, "ForceTorqueOverall", STATIC_SIZE},
    {57, "RepresentationsDebugPlot", STATIC_SIZE},
    {58, "JointPoseRequested", STATIC_SIZE},
    {59, "JointPoseMeasured", STATIC_SIZE},
    {60, "RobotPoseRequest", STATIC_SIZE},
    {61, "RobotPoseMeasured", STATIC_SIZE},
    {62, "MotorPositionsDesired", STATIC_SIZE},
    {63, "MotorPositionsMeasured", STATIC_SIZE},

    {70, "IspCommand", STATIC_SIZE},
    {71, "IspData", STATIC_SIZE},

    {72, "JointRawReadRequest", DYNAMIC_SIZE},
    {73, "JointRawWrite", STATIC_SIZE},
    {74, "JointRawReadResponseHeader", STATIC_SIZE},
    
    // actuator messages
    {81, "SpinePose", STATIC_SIZE},
    {82, "SpineState", STATIC_SIZE},

    // continue actuator messages
    {102, "BLDCJointTelemetryMessage", STATIC_SIZE},
    {103, "AnkleJointTelemetryMessage", STATIC_SIZE},
    {104, "SpineJointTelemetryMessage", STATIC_SIZE},
    {105, "HeadJointTelemetryMessage", STATIC_SIZE},

    {110, "RepresentationsSherpaSequenceCommand", STATIC_SIZE},
    {111, "RepresentationsSherpaRobotStatus", STATIC_SIZE},
    {112, "RepresentationsEFuseBoardData", STATIC_SIZE},
    {113, "RepresentationsLipoTelemetry", STATIC_SIZE},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD", STATIC_SIZE},
    {130, "SheetMetalMessage", STATIC_SIZE},
    {131, "RepresentationsPUState", STATIC_SIZE},
    {132, "RepresentationsGripperState", STATIC_SIZE},
    {133, "RepresentationsValveControl", STATIC_SIZE},
    {134, "RepresentationsSensorCoordinates", STATIC_SIZE},
    {135, "RepresentationsSensorConfigData", STATIC_SIZE},
    {136, "RepresentationsRequestSensorCoordinates", STATIC_SIZE},
    {137, "RepresentationsRequestSensorConfigData", STATIC_SIZE},
    {138, "RepresentationsFiberOpticSensor", STATIC_SIZE},
    {139, "RepresentationsGripperAngles", STATIC_SIZE},
    {140, "RepresentationsPiezoSensor", STATIC_SIZE},
    {141, "RepresentationsGripperConfiguration", STATIC_SIZE},
    
    {202, "ForwardDynamicsMessage", STATIC_SIZE},
    {203, "BackwardDynamicsMessage", STATIC_SIZE},
    
    // end-of-list
    {0,0,0}
};


static inline const char* representationsNamesGetName(RepresentationId id,
                                                      const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (i->id == id)
        {
            return i->name;
        }
        ++i;
    }
    return 0;
}


static RepresentationId representationsNamesGetId(const char* name, const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (strcmp(name, i->name) == 0)
        {
            return i->id;
        }
        ++i;
    }
    return 0;
}


static int representationsNamesRepresentationIsDynamicSized(RepresentationId id, const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (id == i->id)
        {
            return i->dynamicSize;
        }
        ++i;
    }
    return -1;
}


const char* representationsNamesGetRepresentationName(RepresentationId id)
{
    return representationsNamesGetName(id, representations);
}

RepresentationId representationsNamesGetRepresentationId(const char* name)
{
    return representationsNamesGetId(name, representations);
}

int representationsNamesIsDynamicSized(RepresentationId id)
{
    return representationsNamesRepresentationIsDynamicSized(id, representations);
}

/* returns the actual pointer to the mId from the memory region where we think a representations packet is */
const RepresentationId* representationsAccessExtractId(const void* data, size_t len)
{
    if (sizeof(struct Representation) < len)
        return 0;

    const struct Representation* r = (const struct Representation*)data;

    return &r->mId;
}
