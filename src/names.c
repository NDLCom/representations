#include "representations/names.h"
#include <assert.h>
#include <string.h>

struct RepresentationsNamesEntry {
    uint8_t id;
    const char* name;
};

static const struct RepresentationsNamesEntry representations[] =
{
    {0, "###ERROR###"},

    //add your class name here (and increment id):
    {1, "AccelerometerData"},
    {2, "AccelerometerConfig"},
    {3, "SensorArray_Cmd"},
    {4, "SensorArray_matrixData"},
    {5, "SensorArray_vectorData"},
    {6, "SensorArray_channelData"},
    {7, "SensorArray_calibration"},
    {8, "JointAngles"},
    {9, "DebugMessage"},
    {10, "DistanceSI1120"},
    {11, "ForceTorque"},
    {12, "DMSBoard_Command"},
    {13, "ThermometerDS18B20"},
    {14, "Temperature"},
    {15, "DmsRaw"},
    {16, "SensorArray_thresholdedMatrixData"},
    {64, "ResetPosition"},
    {80, "ServoSpine_Position"},
    {100, "SCJoint_CommandValues"},
    {101, "SCJoint_TelemetryValues"},
    {102, "TelemetryValues_2x"},

    //end-of-list
    {0,0}
};


static const struct RepresentationsNamesEntry devices[] =
{
    {0x00, "###ERROR###"},
    {0xff, "BROADCAST"},

    //add your class name here (and increment id):
    {0x01, "PC"},
    {0x02, "SensorCrumb"},
    {0x03, "7x7anadaq"},
    {0x04, "DMSBoard"},
    {0x10, "HipAbdAddActuator"},
    {0x11, "HipRotActuator"},
    {0x12, "HipFlexExtActuator"},
    {0x13, "KneeActuator"},
    {0x14, "AnkleActuator1"},
    {0x15, "AnkleActuator2"},
    {0x20, "ServoSpine"},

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
