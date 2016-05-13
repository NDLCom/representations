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
    /**
     *
     */
    const char* headerfile;
};

#define DYNAMIC_SIZE 1
#define STATIC_SIZE 0

/**
 * The IDs of message types (first byte in the payload).
 */
static const struct RepresentationsNamesEntry representations[] =
{
    {0, "###ERROR###", STATIC_SIZE, NULL},

    // add your class name here (and increment id):
    // --------------------------------------------

    // first IDs are reserved for special commands
    {1, "RESET", STATIC_SIZE, "Commands.h"},  // reset the device
    {2, "STOP", STATIC_SIZE, "Commands.h"},   // stop the device (e.g. motion and sending of data) and
                   // ignore all commands until the RESUME command is received
    {3, "RESUME", STATIC_SIZE, "Commands.h"}, // resume processing - new(!) commands will now be
                   // processed again (no old buffered commands !)

    {11, "Acceleration", STATIC_SIZE, "Acceleration.h"},

    {13, "RepresentationsCurrentPhase", STATIC_SIZE, "WalkingState.h"},
    {14, "SensorArrayMatrix", STATIC_SIZE, "SensorArray.h"},
    {15, "SensorArrayCalibration", STATIC_SIZE, "SensorArray.h"},
    {16, "ScopeData", STATIC_SIZE, "ScopeData.h"},
    {17, "FootAngles", STATIC_SIZE, "FootAngles.h"},

    {19, "DebugMessage", DYNAMIC_SIZE, "DebugMessage.h"},
    {20, "DistanceSI1120", STATIC_SIZE, "DistanceSI1120.h"},
    {21, "ForceTorque", STATIC_SIZE, "ForceTorque.h"},
    {22, "SupportPolygon", STATIC_SIZE, "SupportPolygon.h"},
    {23, "ForceTorqueInt", STATIC_SIZE, "ForceTorque.h"},
    {24, "Temperature", STATIC_SIZE, "Temperature.h"},
    {25, "MaxTemperature", STATIC_SIZE, "Temperature.h"},

    {27, "RegisterValueQuery", STATIC_SIZE, "Register.h"},
    {28, "RegisterValueWrite", STATIC_SIZE, "Register.h"},
    {29, "RegisterValueResponse", STATIC_SIZE, "Register.h"},
    {30, "RegisterDescriptionQuery", STATIC_SIZE, "Register.h"},
    {31, "RegisterDescriptionResponse", DYNAMIC_SIZE, "Register.h"},
    {32, "RegisterValueMaskedWrite", STATIC_SIZE, "Register.h"},


    {33, "ClockInfo", STATIC_SIZE, "ClockInfo.h"},

    {36, "CPMBTelemetry", STATIC_SIZE, "CPMBTelemetry.h"},
    {37, "ModulelektronikTelemetry", STATIC_SIZE, "ModulelektronikTelemetry.h"},
    {38, "RepresentationsDebugPlotQuaternion", STATIC_SIZE, "DebugPlotQuaternion.h"},
    {39, "RepresentationsDebugPlotVector", STATIC_SIZE, "DebugPlotVector.h"},
    {40, "RepresentationsLegPosition", STATIC_SIZE, "LegPosition.h"},
    {41, "RepresentationsPing", STATIC_SIZE, "Ping.h"},
    {42, "RepresentationsWalkingSpeed", STATIC_SIZE, "WalkingSpeed.h"},
    {43, "RepresentationsJoystickInput", STATIC_SIZE, "JoystickInput.h"},
    {44, "RelayBoardCommands", STATIC_SIZE, "RelayBoard.h"},
    {45, "RelayBoardTelemetry", STATIC_SIZE, "RelayBoard.h"},
    {46, "IMUDataMessage", STATIC_SIZE, "ImuData.h"},
    {47, "RepresentationsWalkingState", STATIC_SIZE, "WalkingState.h"},
    {48, "RepresentationsMarsSpine", STATIC_SIZE, "MarsSpine.h"},
    {49, "RepresentationsSequenceCommand", STATIC_SIZE, "SequenceCommand.h" },
    {50, "RepresentationsGlobalSupportPolygon", STATIC_SIZE, "GlobalSupportPolygon.h"},
    {51, "RepresentationsRobotStatus", STATIC_SIZE, "RobotStatus.h"},
    {52, "RepresentationsJointTemperature", STATIC_SIZE, "JointTemperature.h"},
    {53, "RepresentationsMotorCurrent", STATIC_SIZE, "MotorCurrent.h"},
    {54, "RepresentationsMotorSpeed", STATIC_SIZE, "MotorSpeed.h"},
    {55, "RepresentationsMotorPWM", STATIC_SIZE, "MotorPWM.h"},
    {56, "ForceTorqueOverall", STATIC_SIZE, "ForceTorque.h"},
    {57, "RepresentationsDebugPlot", STATIC_SIZE, "DebugPlot.h"},
    {58, "JointPoseRequested", STATIC_SIZE, "JointPose.h"},
    {59, "JointPoseMeasured", STATIC_SIZE, "JointPose.h"},
    {60, "RobotPoseRequest", STATIC_SIZE, "RobotPose.h"},
    {61, "RobotPoseMeasured", STATIC_SIZE, "RobotPose.h"},
    {62, "MotorPositionsDesired", STATIC_SIZE, "MotorPositions.h"},
    {63, "MotorPositionsMeasured", STATIC_SIZE, "MotorPositions.h"},

    {70, "IspCommand", STATIC_SIZE, "Isp.h"},
    {71, "IspData", STATIC_SIZE, "Isp.h"},

    {72, "JointRawReadRequest", DYNAMIC_SIZE, "JointRawReadRequest.h"},
    {73, "JointRawWrite", STATIC_SIZE, "JointRawWrite.h"},
    {74, "JointRawReadResponseHeader", STATIC_SIZE, "JointRawReadResponse.h"},
    
    // actuator messages
    {81, "SpinePose", STATIC_SIZE, "Spine.h"},
    {82, "SpineState", STATIC_SIZE, "Spine.h"},

    // continue actuator messages
    {102, "BLDCJointTelemetryMessage", STATIC_SIZE, "BLDCJointTelemetry.h"},
    {103, "AnkleJointTelemetryMessage", STATIC_SIZE, "AnkleJointTelemetry.h"},
    {104, "SpineJointTelemetryMessage", STATIC_SIZE, "SpineJointTelemetry.h"},
    {105, "HeadJointTelemetryMessage", STATIC_SIZE, "HeadJointTelemetry.h"},

    {112, "RepresentationsEFuseBoardData", STATIC_SIZE, "EFuseBoardData.h"},
    {113, "RepresentationsLipoTelemetry", STATIC_SIZE, "LipoTelemetry.h"},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD", STATIC_SIZE, "cam_tcm8230md.h"},
    {130, "SheetMetalMessage", STATIC_SIZE, "sheet_metal_message.h"},
    {131, "RepresentationsPUState", STATIC_SIZE, "pustate.h"},
    {132, "RepresentationsGripperState", STATIC_SIZE, "gripperstate.h"},
    /* {133, "RepresentationsValveControl", STATIC_SIZE, "N/A"}, */
    {134, "RepresentationsSensorCoordinates", STATIC_SIZE, "SensorCoordinates.h"},
    {135, "RepresentationsSensorConfigData", STATIC_SIZE, "SensorConfigData.h"},
    {136, "RepresentationsRequestSensorCoordinates", STATIC_SIZE, "RequestSensorCoordinates.h"},
    {137, "RepresentationsRequestSensorConfigData", STATIC_SIZE, "RequestSensorConfigData.h"},
    {138, "RepresentationsFiberOpticSensor", STATIC_SIZE, "FiberOpticSensor_Array.h"},
    {139, "RepresentationsGripperAngles", STATIC_SIZE, "GripperAngles.h"},
    {140, "RepresentationsPiezoSensor", STATIC_SIZE, "PiezoSensor_Array.h"},
    {141, "RepresentationsGripperConfiguration", STATIC_SIZE, "GripperConfiguration.h"},
    
    {202, "ForwardDynamicsMessage", STATIC_SIZE, "ForwardDynamicsMessage.h"},
    {203, "BackwardDynamicsMessage", STATIC_SIZE, "BackwardDynamicsMessage.h"},
    
    // end-of-list
    {0,0,0,0}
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

static const char* representationsNamesRepresentationGetHeader(RepresentationId id, const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (id == i->id)
        {
            return i->headerfile;
        }
        ++i;
    }
    return NULL;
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

const char * representationsNamesGetHeader(RepresentationId id)
{
    return representationsNamesRepresentationGetHeader(id, representations);
}

/* returns the actual pointer to the mId from the memory region where we think a representations packet is */
const RepresentationId* representationsAccessExtractId(const void* data, size_t len)
{
    if (sizeof(struct Representation) < len)
        return 0;

    const struct Representation* r = (const struct Representation*)data;

    return &r->mId;
}
