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
    {43, "RepresentationsPose"},
    {44, "RelayBoardCommands"},
    {45, "RelayBoardTelemetry"},
    {46, "IMUDataMessage"},
    {47, "RepresentationsWalkingState"},
    {48, "RepresentationsMarsSpine"},
    {49, "RepresentationsMotionSequence"},

    {64, "IspCommand"},
    {65, "IspData"},

    // actuator messages
    {81, "Spine_Pose"},
    {82, "Spine_State"},
    // continue actuator messages
    {102, "BLDCJointTelemetryMessage"},
    {103, "AnkleJointTelemetryMessage"},
    {104, "SpineTelemetryMessage"},
    {105, "FpgaDebugMessage"},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD"},
    {130, "SheetMetalMessage"},
    {131, "RepresentationsPUState"},
    {132, "RepresentationsGripperState"},
    {133, "RepresentationsValveControl"},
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
    {10, "LFHipJoint1"},
    {11, "LFHipJoint2"},
    {12, "LFHipJoint3"},
    {13, "LFKneeJoint"},
    {14, "LFAnkleJoint"},
    {15, "LFToeJoint"},
    {16, "LFFootSensorBoard1"},
    {17, "LFFootSensorBoard2"},
    {18, "old_HipJoint3"}, // TODO: remove me
    {19, "old_KneeJoint"}, // TODO: remove me

    // right front leg/arm (20-29)
    {20, "RFHipJoint1"},
    {21, "RFHipJoint2"},
    {22, "RFHipJoint3"},
    {23, "RFKneeJoint"},
    {24, "RFAnkleJoint"},
    {25, "RFToeJoint"},
    {26, "RFFootSensorBoard1"},
    {27, "RFFootSensorBoard2"},

    // left rear leg (30-39)
    {30, "LRHipJoint1"},
    {31, "LRHipJoint2"},
    {32, "LRHipJoint3"},
    {33, "LRKneeJoint"},
    {34, "LRAnkleJoint"},
    {35, "LRToeJoint"},
    {36, "LRFootSensorBoard1"},
    {37, "LRFootSensorBoard2"},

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
    {100, "AnkleActuator1"},
    {101, "AnkleActuator2"},
    {102, "ServoSpine"},
    {103, "DevelMotor1"},
    {104, "DevelMotor2"},
    {105, "DevelMotor3"},
    {106, "DevelMotor4"},
    {107, "DevelMotor5"},
    {108, "DevelMotor6"},
    {109, "SpineMotor1"},
    {110, "SpineMotor2"},
    {111, "SpineMotor3"},
    {112, "SpineMotor4"},
    {113, "SpineMotor5"},
    {114, "SpineMotor6"},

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
