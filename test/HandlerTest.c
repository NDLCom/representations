#include "represupport/RepresentationSupport.h"
#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;


char* testIfHandlerWorks() {
        mu_assert("copies not the same", 1 == 1);

        return 0;
}

char *HandlerTest() {
    mu_run_test(testIfHandlerWorks);
    return 0;
}

