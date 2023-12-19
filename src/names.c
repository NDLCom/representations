#include "representations/names.h"
#include "representations/Representation.h"
#include <string.h>

/**
 * internal database, not supposed to be visible from the outside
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
    int extendedPacketSize;
    /**
     * the header file which contains the declaration of this struct. only the
     * file-name, the prefix "representations/" will be prepended during code
     * generation.
     */
    const char* headerFile;
};

#define EXTENDED_PACKET_SIZE 1
#define FIXED_PACKET_SIZE 0

/**
 * The IDs of message types (first byte in the payload).
 *
 * this is a static array _inside_ a function. this prevents the "static
 * initialization order fiasco" to strike as it guarantees that the content of
 * the array will be initialized before the function is called. anyways, thats
 * how i understood it...
 */
const struct RepresentationsNamesEntry* getRepresentationsDatabase() {
static const struct RepresentationsNamesEntry representationsDatabase[] =
{
    {0, "###ERROR###", FIXED_PACKET_SIZE, NULL},

    // add your class name here (and increment id):
    // --------------------------------------------

    // first IDs are reserved for special commands
    {1, "RESET", FIXED_PACKET_SIZE, "Commands.h"},  // reset the device
    {2, "STOP", FIXED_PACKET_SIZE, "Commands.h"},   // stop the device (e.g. motion and sending of data) and
                   // ignore all commands until the RESUME command is received
    {3, "RESUME", FIXED_PACKET_SIZE, "Commands.h"}, // resume processing - new(!) commands will now be
                   // processed again (no old buffered commands !)

    {11, "Acceleration", FIXED_PACKET_SIZE, "Acceleration.h"},

    {13, "RepresentationsCurrentPhase", FIXED_PACKET_SIZE, "WalkingState.h"},
    {14, "SensorArrayMatrix", FIXED_PACKET_SIZE, "SensorArray.h"},
    {15, "SensorArrayCalibration", FIXED_PACKET_SIZE, "SensorArray.h"},
    {16, "ScopeData", FIXED_PACKET_SIZE, "ScopeData.h"},
    {17, "FootAngles", FIXED_PACKET_SIZE, "FootAngles.h"},

    {19, "DebugMessage", EXTENDED_PACKET_SIZE, "DebugMessage.h"},
    {20, "DistanceSI1120", FIXED_PACKET_SIZE, "DistanceSI1120.h"},
    {21, "ForceTorque", FIXED_PACKET_SIZE, "ForceTorque.h"},
    {22, "SupportPolygon", FIXED_PACKET_SIZE, "SupportPolygon.h"},
    {23, "ForceTorqueInt", FIXED_PACKET_SIZE, "ForceTorque.h"},
    {24, "Temperature", FIXED_PACKET_SIZE, "Temperature.h"},
    {25, "MaxTemperature", FIXED_PACKET_SIZE, "Temperature.h"},

    {27, "RegisterValueQuery", FIXED_PACKET_SIZE, "Register.h"},
    {28, "RegisterValueWrite", FIXED_PACKET_SIZE, "Register.h"},
    {29, "RegisterValueResponse", FIXED_PACKET_SIZE, "Register.h"},
    {30, "RegisterDescriptionQuery", FIXED_PACKET_SIZE, "Register.h"},
    {31, "RegisterDescriptionResponse", EXTENDED_PACKET_SIZE, "Register.h"},
    {32, "RegisterValueMaskedWrite", FIXED_PACKET_SIZE, "Register.h"},


    {33, "ClockInfo", FIXED_PACKET_SIZE, "ClockInfo.h"},
    {34, "RepresentationsRoutingTable", FIXED_PACKET_SIZE, "RoutingTable.h"},

    {36, "CPMBTelemetry", FIXED_PACKET_SIZE, "CPMBTelemetry.h"},
    {37, "RecuperaHandTelemetry", FIXED_PACKET_SIZE, "RecuperaHandTelemetry.h"},

    {38, "RepresentationsDebugPlotQuaternion", FIXED_PACKET_SIZE, "DebugPlotQuaternion.h"},
    {39, "RepresentationsDebugPlotVector", FIXED_PACKET_SIZE, "DebugPlotVector.h"},
    {40, "RepresentationsLegPosition", FIXED_PACKET_SIZE, "LegPosition.h"},
    {41, "RepresentationsPing", FIXED_PACKET_SIZE, "Ping.h"},
    {42, "RepresentationsWalkingSpeed", FIXED_PACKET_SIZE, "WalkingSpeed.h"},
    {43, "RepresentationsJoystickInput", FIXED_PACKET_SIZE, "JoystickInput.h"},
    {44, "RelayBoardCommands", FIXED_PACKET_SIZE, "RelayBoard.h"},
    {45, "RelayBoardTelemetry", FIXED_PACKET_SIZE, "RelayBoard.h"},
    {46, "IMUDataMessage", FIXED_PACKET_SIZE, "ImuData.h"},
    {47, "RepresentationsWalkingState", FIXED_PACKET_SIZE, "WalkingState.h"},
    {48, "RepresentationsMarsSpine", FIXED_PACKET_SIZE, "MarsSpine.h"},
    {49, "RepresentationsSequenceCommand", FIXED_PACKET_SIZE, "SequenceCommand.h" },
    {50, "RepresentationsGlobalSupportPolygon", FIXED_PACKET_SIZE, "GlobalSupportPolygon.h"},
    {51, "RepresentationsRobotStatus", FIXED_PACKET_SIZE, "RobotStatus.h"},
    {52, "RepresentationsJointTemperature", FIXED_PACKET_SIZE, "JointTemperature.h"},
    {53, "RepresentationsMotorCurrent", FIXED_PACKET_SIZE, "MotorCurrent.h"},
    {54, "RepresentationsMotorSpeed", FIXED_PACKET_SIZE, "MotorSpeed.h"},
    {55, "RepresentationsMotorPWM", FIXED_PACKET_SIZE, "MotorPWM.h"},
    {56, "ForceTorqueOverall", FIXED_PACKET_SIZE, "ForceTorque.h"},
    {57, "RepresentationsDebugPlot", FIXED_PACKET_SIZE, "DebugPlot.h"},
    {58, "JointPoseRequested", FIXED_PACKET_SIZE, "JointPose.h"},
    {59, "JointPoseMeasured", FIXED_PACKET_SIZE, "JointPose.h"},
    {60, "RobotPoseRequest", FIXED_PACKET_SIZE, "RobotPose.h"},
    {61, "RobotPoseMeasured", FIXED_PACKET_SIZE, "RobotPose.h"},
    {62, "MotorPositionsDesired", FIXED_PACKET_SIZE, "MotorPositions.h"},
    {63, "MotorPositionsMeasured", FIXED_PACKET_SIZE, "MotorPositions.h"},
    {64, "ForceSingle", FIXED_PACKET_SIZE, "ForceTorque.h"},
    {65, "TransfitGripperFingerData", EXTENDED_PACKET_SIZE, "TransfitGripperData.h"},

    {70, "IspCommand", FIXED_PACKET_SIZE, "Isp.h"},
    {71, "IspData", FIXED_PACKET_SIZE, "Isp.h"},

    {72, "JointRawReadRequest", FIXED_PACKET_SIZE, "JointRawReadRequest.h"},
    {73, "JointRawWrite", EXTENDED_PACKET_SIZE, "JointRawWrite.h"},
    {74, "JointRawReadResponseHeader", EXTENDED_PACKET_SIZE, "JointRawReadResponse.h"},

    // actuator messages
    {81, "SpinePose", FIXED_PACKET_SIZE, "Spine.h"},
    {82, "SpineState", FIXED_PACKET_SIZE, "Spine.h"},

    {83, "RecuperaForearmTelemetry", FIXED_PACKET_SIZE, "RecuperaForearmTelemetry.h"},
    {84, "RecuperaDynamixelTelemetryMessage", FIXED_PACKET_SIZE, "RecuperaDynamixelTelemetry.h"},
    {85, "TransFitHandTelemetry", FIXED_PACKET_SIZE, "TransFitHandTelemetry.h"},

    // continue actuator messages
    {102, "BLDCJointTelemetryMessage", FIXED_PACKET_SIZE, "BLDCJointTelemetry.h"},
    {103, "AnkleJointTelemetryMessage", FIXED_PACKET_SIZE, "AnkleJointTelemetry.h"},
    {104, "SpineJointTelemetryMessage", FIXED_PACKET_SIZE, "SpineJointTelemetry.h"},
    {105, "HeadJointTelemetryMessage", FIXED_PACKET_SIZE, "HeadJointTelemetry.h"},
    {106, "MantisGripperTelemetryMessage", FIXED_PACKET_SIZE, "MantisGripperTelemetry.h"},
    {107, "XJointTelemetryMessage", FIXED_PACKET_SIZE, "XJointTelemetry.h"},

    {109, "EMICommonHardwareTelemetry", FIXED_PACKET_SIZE, "EMI_Common_Hardware_Telemetry.h"},
    {110, "CmmbTelemetry", FIXED_PACKET_SIZE, "CmmbTelemetry.h"},     // changed id from 106 to 110 (TS)
    {111, "EMI_X_Telemetry", FIXED_PACKET_SIZE, "EMI_X_Telemetry.h"}, // changed id from 107 to 111 (TS)

    {112, "RepresentationsEFuseBoardData", FIXED_PACKET_SIZE, "EFuseBoardData.h"},
    {113, "RepresentationsLipoTelemetry", FIXED_PACKET_SIZE, "LipoTelemetry.h"},
    {114, "EMUS_BMS", FIXED_PACKET_SIZE, "EMUS_BMS.h"},
    {115, "ENEPAQ_TINY_BMS", FIXED_PACKET_SIZE, "ENEPAQ_TINY_BMS.h"},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD", FIXED_PACKET_SIZE, "cam_tcm8230md.h"},
    {130, "SheetMetalMessage", FIXED_PACKET_SIZE, "sheet_metal_message.h"},
    {131, "RepresentationsPUState", FIXED_PACKET_SIZE, "pustate.h"},
    {132, "RepresentationsGripperState", FIXED_PACKET_SIZE, "gripperstate.h"},
    /* {133, "RepresentationsValveControl", FIXED_PACKET_SIZE, "N/A"}, */
    {134, "RepresentationsSensorCoordinates", FIXED_PACKET_SIZE, "SensorCoordinates.h"},
    {135, "RepresentationsSensorConfigData", FIXED_PACKET_SIZE, "SensorConfigData.h"},
    {136, "RepresentationsRequestSensorCoordinates", FIXED_PACKET_SIZE, "RequestSensorCoordinates.h"},
    {137, "RepresentationsRequestSensorConfigData", FIXED_PACKET_SIZE, "RequestSensorConfigData.h"},
    {138, "RepresentationsFiberOpticSensor", FIXED_PACKET_SIZE, "FiberOpticSensor_Array.h"},
    {139, "RepresentationsGripperAngles", FIXED_PACKET_SIZE, "GripperAngles.h"},
    {140, "RepresentationsPiezoSensor", FIXED_PACKET_SIZE, "PiezoSensor_Array.h"},
    {141, "RepresentationsGripperConfiguration", FIXED_PACKET_SIZE, "GripperConfiguration.h"},
    {150, "RepresentationsCapioMotor", FIXED_PACKET_SIZE, "CapioMotor.h"},

    {160, "RepresentationsCameraCommand", FIXED_PACKET_SIZE, "CameraData.h"},
    {161, "RepresentationsCameraTelemetry", FIXED_PACKET_SIZE, "CameraData.h"},
    {162, "RepresentationsCameraData", FIXED_PACKET_SIZE, "CameraData.h"},
    {163, "RepresentationsCameraMarkerPose", FIXED_PACKET_SIZE, "CameraData.h"},

    {202, "ForwardDynamicsMessage", FIXED_PACKET_SIZE, "ForwardDynamicsMessage.h"},
    {203, "BackwardDynamicsMessage", FIXED_PACKET_SIZE, "BackwardDynamicsMessage.h"},

    // end-of-list
    {0,0,0,0}
};
return representationsDatabase;
}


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
            return i->extendedPacketSize;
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
            return i->headerFile;
        }
        ++i;
    }
    return NULL;
}


const char* representationsNamesGetRepresentationName(RepresentationId id)
{
    return representationsNamesGetName(id, getRepresentationsDatabase());
}

RepresentationId representationsNamesGetRepresentationId(const char* name)
{
    return representationsNamesGetId(name, getRepresentationsDatabase());
}

int representationsNamesIsDynamicSized(RepresentationId id)
{
    return representationsNamesRepresentationIsDynamicSized(id, getRepresentationsDatabase());
}

const char * representationsNamesGetHeader(RepresentationId id)
{
    return representationsNamesRepresentationGetHeader(id, getRepresentationsDatabase());
}

/* returns the actual pointer to the mId from the memory region where we think a representations packet is */
const RepresentationId* representationsAccessExtractId(const void* data, size_t len)
{
    if (sizeof(struct Representation) < len)
        return 0;

    const struct Representation* r = (const struct Representation*)data;

    return &r->mId;
}
