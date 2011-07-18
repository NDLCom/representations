#include "representations/names.h"
#include <stdio.h>
#include <unistd.h> /* for stderr */

void outputFunctionRepresentationsGetSize(const char* prefix, const char*(queryFkt)(uint8_t))
{
    /* generate function */
    uint8_t id;
    for (id = 1; id < 255; ++id)
    {
        const char* name;
        if (name = queryFkt(id))
        {
            printf("#define %s%s 0x%02x\n",
                   prefix, name, id);
        }
    }
}

int main(int argc, char* argv[])
{
    printf("#ifndef REPRESENTATIONS_ID_H\n"
           "#define REPRESENTATIONS_ID_H\n"
           "\n"
           "/* GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST! */\n"           
           "/* Add your device- or representation-name to names.c instead. */\n"
           "\n"
           );
    outputFunctionRepresentationsGetSize("REPRESENTATIONS_DEVICE_ID_", representationsNamesGetDeviceName);
    outputFunctionRepresentationsGetSize("REPRESENTATIONS_REPRESENTATION_ID_", representationsNamesGetRepresentationName);
    printf("\n"
           "#endif\n");
    return 0;
}
