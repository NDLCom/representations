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

    {13, "SensorArray_Cmd"},
    {14, "SensorArray_matrixData"},
    {15, "SensorArray_vectorData"},
    {16, "SensorArray_channelData"},
    {17, "SensorArray_calibration"},
    {18, "JointAngles"},
    {19, "DebugMessage"},
    {20, "DistanceSI1120"},
    {21, "ForceTorque"},
    {22, "DMSBoard_Command"},
    {23, "ThermometerDS18B20"},
    {24, "Temperature"},
    {25, "DmsRaw"},
    {26, "SensorArray_thresholdedMatrixData"},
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
    {39, "RepresentationsTestlegAngles"},
    {40, "RepresentationsLegPosition"},
    {41, "RepresentationsPing"},
    {42, "RepresentationsWalkingSpeed"},

    // actuator messages
    {80, "ServoSpine_Position"},
    // continue actuator messages
    {101, "TelemetryValues"},
    {128, "SheetMetalHandSvnRev"},
    {129, "SheetMetalHandAbsPos2"},
    {130, "SheetMetalHandAbsPos3"},
    {131, "SheetMetalHandAbsPos4"},
    {132, "SheetMetalHandAbsPos5"},
    {133, "SheetMetalHandAbsPos6"},
    {134, "SheetMetalHandAbsPos7"},
    {102, "BLDCJointTelemetryMessage"},
    {103, "CurrentValues"},

    // SeeGrip uses this id to denote frame packages... (means 0x81)
    {129, "CAM_TCM8230MD"},
    

    // end-of-list
    {0,0}
};

/**
 * IDs of single components as well as the broadcast ID
 * (receiver and sender IDs).
 */
static const struct RepresentationsNamesEntry devices[] =
{
    {0x00, "###ERROR###"},
    {0xff, "BROADCAST"},

    // add your class name here (and increment id):
    // first segment (1-127): iStruct
    // --------------------------------------------
    {0x01, "PC"},
    {0x02, "Suzaku"},
    {0x08, "SensorCrumb"},
    {0x09, "7x7anadaq"},
    {0x0a, "DMSBoard_11"},
    {0x0b, "mdaq2"},
    {0x0c, "DMSBoard_12"},
    {0x10, "HipPitchJoint"},
    {0x11, "HipYawJoint"},
    {0x12, "HipRollJoint"},
    {0x13, "KneeJoint"},
    {0x14, "AnkleActuator1"},
    {0x15, "AnkleActuator2"},
    {0x20, "ServoSpine"},
    {0x21, "DevelMotor1"},
    {0x22, "DevelMotor2"},
    {0x23, "DevelMotor3"},
    {0x24, "DevelMotor4"},
    {0x25, "DevelMotor5"},
    {0x26, "DevelMotor6"},
    {0x31, "SpineMotor1"},
    {0x32, "SpineMotor2"},
    {0x33, "SpineMotor3"},
    {0x34, "SpineMotor4"},
    {0x35, "SpineMotor5"},
    {0x36, "SpineMotor6"},

    // second segment (128-254): SeeGrip
    // --------------------------------------------
    {0x81, "CAM_TCM8230MD"},

    //end-of-list
    {0x00,0},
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
