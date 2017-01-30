#include "minunit.h"

// too lazy... forward declarations...
char *RegisterSupportTest();
char *HandlerTest();
char *RepresentationSupportTest();
char *DebugMessageTest();
char *RoutingTableHandlerTest();
char *TreeDetectionTest();
char *MemusageTest();

int main(int argc, char *argv[])
{

    mu_run_group(RegisterSupportTest);
    mu_run_group(RepresentationSupportTest);
    mu_run_group(HandlerTest);
    mu_run_group(DebugMessageTest);
    mu_run_group(RoutingTableHandlerTest);
    mu_run_group(TreeDetectionTest);
    mu_run_group(MemusageTest);

    return 0;
}
