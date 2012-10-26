#include "representations/names.h"
#include <assert.h>
#include <string.h>

struct RepresentationsNamesEntry {
    uint8_t id;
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
    {14, "SensorArray_matrixData"},
    {15, "SensorArray_calibration"},
    {16, "Scope_channelData"},
    {17, "Angles"},
    {18, "JointAngles"},
    {19, "DebugMessage"},
    {20, "DistanceSI1120"},
    {21, "ForceTorque"},
    {22, "SupportPolygon"},

    {23, "ThermometerDS18B20"},
    {24, "Temperature"},
    {25, "DmsRaw"},
    {26, "RepresentationsTimestamp"},
    {27, "RegisterValueQuery"},
    {28, "RegisterValueWrite"},
    {29, "RegisterValueResponse"},
    {30, "RegisterDescriptionQuery"},
    {31, "RegisterDescriptionResponse"},
    {32, "DMSDACValues"},
    {33, "AngularOffsetRequest"},
    {34, "MemoryRead"},
    {35, "MemoryData"},
    {36, "MemoryWrite"},
    {37, "DMSBoardConfig"},
    {38, "DMSBoardConfigQuery"},
    {39, "RepresentationsLegAngles"},
    {40, "RepresentationsLegPosition"},
    {41, "RepresentationsPing"},
    {42, "RepresentationsWalkingSpeed"},
    //{43, "RepresentationsPose"},
    {44, "RelayBoardCommands"},
    {45, "RelayBoardTelemetry"},
    {46, "IMUDataMessage"},
    {47, "RepresentationsWalkingState"},
    {48, "RepresentationsMarsSpine"},
    {49, "RepresentationsSequenceCommand"},
    {50, "RepresentationsGlobalSupportPolygon"},
    {51, "RepresentationsRobotStatus"},
    {52, "RepresentationsLegTemperature"},
    {53, "RepresentationsLegCurrent"},
    {54, "RepresentationsLegSpeed"},
    {55, "RepresentationsLegPWM"},
    {56, "ForceTorqueOverall"},

    {64, "IspCommand"},
    {65, "IspData"},

    // actuator messages
    {81, "SpinePose"},
    {82, "SpineState"},
    // continue actuator messages
    {102, "BLDCJointTelemetryMessage"},
    {103, "AnkleJointTelemetryMessage"},
    {104, "SpineJointTelemetryMessage"},
    {105, "FpgaDebugMessage"},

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
    // end-of-list
    {0,0}
};

/**
 * IDs of single components as well as the broadcast ID
 * (receiver and sender IDs).
 */
static const struct RepresentationsNamesEntry devices[] =
{
    {0, "###ERROR###"},
    {255, "BROADCAST"},

    // add your class name here (and increment id):
    // first segment (1-127): iStruct
    // --------------------------------------------

    // GUIs and Central Electronics (1-9)
    {1, "ControlGUI"},
    {2, "MARS"},
    {3, "Suzaku"},

    // left front leg/arm (10-19)
    {10, "FLHipJoint1"},
    {11, "FLHipJoint2"},
    {12, "FLHipJoint3"},
    {13, "FLKneeJoint"},
    {14, "FLAnkleJoint"},
    {15, "FLToeJoint"},
    {16, "FLFootSensorBoard1"},
    {17, "FLFootSensorBoard2"},

    // right front leg/arm (20-29)
    {20, "FRHipJoint1"},
    {21, "FRHipJoint2"},
    {22, "FRHipJoint3"},
    {23, "FRKneeJoint"},
    {24, "FRAnkleJoint"},
    {25, "FRToeJoint"},
    {26, "FRFootSensorBoard1"},
    {27, "FRFootSensorBoard2"},

    // left rear leg (30-39)
    {30, "RLHipJoint1"},
    {31, "RLHipJoint2"},
    {32, "RLHipJoint3"},
    {33, "RLKneeJoint"},
    {34, "RLAnkleJoint"},
    {35, "RLToeJoint"},
    {36, "RLFootSensorBoard1"},
    {37, "RLFootSensorBoard2"},

    // right rear leg (40-49)
    {40, "RRHipJoint1"},
    {41, "RRHipJoint2"},
    {42, "RRHipJoint3"},
    {43, "RRKneeJoint"},
    {44, "RRAnkleJoint"},
    {45, "RRToeJoint"},
    {46, "RRFootSensorBoard1"},
    {47, "RRFootSensorBoard2"},

    // spine (50-59)
    {50, "SpineJoint"},
    {51, "SpineSensorBoard"},

    // (60-89) reserved for head,tail,...

    // debug stuff (90-127)
    {90, "SensorCrumb"},
    {91, "anadaq7x7"},
    {92, "DMSBoard_11"},
    {93, "mdaq"},
    {94, "DMSBoard_12"},
    {95, "mdaq2"},

    {96, "HipJoint1"},
    {97, "HipJoint2"},
    {98, "HipJoint3"},
    {99, "KneeJoint"},
    {100, "DevelMotor"},
    {101, "ServoSpine"},
 
    // second segment (128-254): SeeGrip
    // --------------------------------------------
    {129, "CAM_TCM8230MD"},
    {130, "SheetMetalHand"},
    {131, "BaseBoard"},
    {132, "microDMSBoard"},
    {133, "CamControl_PSOC"},
    {134, "CamControl_FPGA"},
    {135, "SensorFusion"},

    //end-of-list
    {0,0},
};


static inline const char* representationsNamesGetName(uint8_t id,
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


static uint8_t representationsNamesGetId(const char* name, const struct RepresentationsNamesEntry* i)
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


const char* representationsNamesGetDeviceName(uint8_t id)
{
    return representationsNamesGetName(id, devices);
}

const char* representationsNamesGetRepresentationName(uint8_t id)
{
    return representationsNamesGetName(id, representations);
}

uint8_t representationsNamesGetDeviceId(const char* name)
{
    return representationsNamesGetId(name, devices);
}

uint8_t representationsNamesGetRepresentationId(const char* name)
{
    return representationsNamesGetId(name, representations);
}
