#include "representations/names.h"
#include <stdio.h>

void outputConstantsList(const char* title, const char* prefix, const char*(queryFkt)(uint8_t))
{
    uint8_t id;
    printf("    -- %s:\n", title);
    for (id = 1; id < 255; ++id)
    {
        const char* name;
        if (name = queryFkt(id))
        {
            printf("    constant %s%-30s : std_logic_vector(7 downto 0)"
                   " := x\"%02x\";\n", prefix, name, id);
        }
    }
}

int main(int argc, char* argv[])
{
    printf("-- GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST!\n"
           "library IEEE;\n"
           "use IEEE.STD_LOGIC_1164.ALL;\n\n"
           "package representations is\n");
    outputConstantsList("List of device identifiers",
                    "Device_Id_",
                    representationsNamesGetDeviceName);
    outputConstantsList("List of representation identifiers",
                    "Representation_Id_",
                    representationsNamesGetRepresentationName);
    printf("end representations;\n");
    return 0;
}
