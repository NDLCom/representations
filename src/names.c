#include "representations/names.h"
#include "representations/Representation.h"
#include <string.h>

struct RepresentationsNamesEntry {
    RepresentationId id;
    const char* name;
};

/**
 * The IDs of message types (first byte in the payload).
 */
static const struct RepresentationsNamesEntry representations[] =
{
    {0, "###ERROR###"},

    // add your class name here (and increment id):
    // --------------------------------------------

    // first IDs are reserved for special commands
    {1, "RESET"},  // reset the device
    {2, "STOP"},   // stop the device (e.g. motion and sending of data) and
                   // ignore all commands until the RESUME command is received
    {3, "RESUME"}, // resume processing - new(!) commands will now be
                   // processed again (no old buffered commands !)

    {11, "Acceleration"},

    {13, "RepresentationsCurrentPhase"},
    {14, "SensorArrayMatrix"},
    {15, "SensorArrayCalibration"},
    {16, "ScopeData"},
    {17, "FootAngles"},

    {19, "DebugMessage"},
    {20, "DistanceSI1120"},
    {21, "ForceTorque"},
    {22, "SupportPolygon"},
    {23, "ForceTorqueInt"},
    {24, "Temperature"},
    {25, "MaxTemperature"},

    {27, "RegisterValueQuery"},
    {28, "RegisterValueWrite"},
    {29, "RegisterValueResponse"},
    {30, "RegisterDescriptionQuery"},
    {31, "RegisterDescriptionResponse"},
    {32, "RegisterValueMaskedWrite"},


    {33, "ClockInfo"},

    {36, "CPMBTelemetry"},
    {37, "ModulelektronikTelemetry"},
    {38, "RepresentationsDebugPlotQuaternion"},
    {39, "RepresentationsDebugPlotVector"},
    {40, "RepresentationsLegPosition"},
    {41, "RepresentationsPing"},
    {42, "RepresentationsWalkingSpeed"},
    {43, "RepresentationsJoystickInput"},
    {44, "RelayBoardCommands"},
    {45, "RelayBoardTelemetry"},
    {46, "IMUDataMessage"},
    {47, "RepresentationsWalkingState"},
    {48, "RepresentationsMarsSpine"},
    {49, "RepresentationsSequenceCommand"},
    {50, "RepresentationsGlobalSupportPolygon"},
    {51, "RepresentationsRobotStatus"},
    {52, "RepresentationsJointTemperature"},
    {53, "RepresentationsMotorCurrent"},
    {54, "RepresentationsMotorSpeed"},
    {55, "RepresentationsMotorPWM"},
    {56, "ForceTorqueOverall"},
    {57, "RepresentationsDebugPlot"},
    {58, "JointPoseRequested"},
    {59, "JointPoseMeasured"},
    {60, "RobotPoseRequest"},
    {61, "RobotPoseMeasured"},
    {62, "MotorPositionsDesired"},
    {63, "MotorPositionsMeasured"},

    {70, "IspCommand"},
    {71, "IspData"},

    {72, "JointRawReadRequest"},
    {73, "JointRawWrite"},
    {74, "JointRawReadResponseHeader"},
    
    // actuator messages
    {81, "SpinePose"},
    {82, "SpineState"},
    //{91, "HeadMotionCommand"},
    // continue actuator messages
    {102, "BLDCJointTelemetryMessage"},
    {103, "AnkleJointTelemetryMessage"},
    {104, "SpineJointTelemetryMessage"},
    {105, "HeadJointTelemetryMessage"},
    {106, "MantisGripperTelemetryMessage"},

    {110, "RepresentationsSherpaSequenceCommand"},
    {111, "RepresentationsSherpaRobotStatus"},
    {112, "RepresentationsEFuseBoardData"},
    {113, "RepresentationsLipoTelemetry"},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD"},
    {130, "SheetMetalMessage"},
    {131, "RepresentationsPUState"},
    {132, "RepresentationsGripperState"},
    {133, "RepresentationsValveControl"},
    {134, "RepresentationsSensorCoordinates"},
    {135, "RepresentationsSensorConfigData"},
    {136, "RepresentationsRequestSensorCoordinates"},
    {137, "RepresentationsRequestSensorConfigData"},
    {138, "RepresentationsFiberOpticSensor"},
    {139, "RepresentationsGripperAngles"},
    {140, "RepresentationsPiezoSensor"},
    {141, "RepresentationsGripperConfiguration"},
    {150, "RepresentationsCapioMotor"},
    
    {202, "ForwardDynamicsMessage"},
    {203, "BackwardDynamicsMessage"},
    
    // end-of-list
    {0,0}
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


const char* representationsNamesGetRepresentationName(RepresentationId id)
{
    return representationsNamesGetName(id, representations);
}

RepresentationId representationsNamesGetRepresentationId(const char* name)
{
    return representationsNamesGetId(name, representations);
}

/* returns the actual pointer to the mId from the memory region where we think a representations packet is */
const RepresentationId* representationsAccessExtractId(const void* data, size_t len)
{
    if (sizeof(struct Representation) < len)
        return 0;

    const struct Representation* r = (const struct Representation*)data;

    return &r->mId;
}
