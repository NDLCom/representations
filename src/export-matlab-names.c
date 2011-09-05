#include "representations/names.h"
#include <stdio.h>

void outputConstantsList(const char* title, const char* prefix, const char*(queryFkt)(uint8_t))
{
    uint8_t id;
    // octave begins array with 1...
    uint8_t nr = 1;
    printf("%% %s:\n", title);
    for (id = 1; id < 255; ++id)
    {
        const char* name;
        if (name = queryFkt(id))
        {
            printf("%s(%i).id = %i;\n"
                   "%s(%i).name = '%s';\n", prefix, nr, id, prefix, nr, name);
            nr++;
        }
    }
    printf("\n");
}

int main(int argc, char* argv[])
{
    printf("%%%%\n"
           "%% GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST!\n"
           "%%\n"
           "%% iStruct device names\n"
           "%%%%\n\n");
    outputConstantsList("List of device identifiers",
                    "Device_Id",
                    representationsNamesGetDeviceName);
    outputConstantsList("List of representation identifiers",
                    "Representation_Id",
                    representationsNamesGetRepresentationName);
    printf("%% finished\n");
    return 0;
}
