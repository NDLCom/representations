# Testing framework

uses "minunit.h", a single-header unit testing framework for c. nothing
complication, just a wrapper around "assert()".

To add a new test create a file "test/MyNewTest.c" with the following content:

```c
#include "minunit.h"
int tests_run;

char* generalTest() {
    mu_assert("you shall not pass", 1 != 1);
    return 0;
}

// this function will be called from main.c:
char *MyNewTest() {
    mu_run_test(generalTest);
    return 0;
}

```

and then modify `CMakeLists.txt"` and `main.c` like the following:

```diff
diff --git a/test/CMakeLists.txt b/test/CMakeLists.txt
index 7ffce80..bf6de82 100644
--- a/test/CMakeLists.txt
+++ b/test/CMakeLists.txt
@@ -5,6 +5,7 @@ add_executable(RegisterSupportTest
     RegisterSupportTest.c
     HandlerTest.c
     RepresentationSupportTest.c
+    MyNewTest.c
     )
 
 target_link_libraries(RegisterSupportTest
diff --git a/test/main.c b/test/main.c
index 2c71d87..3670f74 100644
--- a/test/main.c
+++ b/test/main.c
@@ -4,6 +4,7 @@
 char *RegisterSupportTest();
 char *HandlerTest();
 char *RepresentationSupportTest();
+char *MyNewTest();
 
 int main(int argc, char *argv[])
 {
@@ -11,6 +12,7 @@ int main(int argc, char *argv[])
     mu_run_group(RegisterSupportTest);
     mu_run_group(RepresentationSupportTest);
     mu_run_group(HandlerTest);
+    mu_run_group(MyNewTest);
 
     return 0;
 }
```

now the test is included in the compiled test-binary. Run it like:

```bash
$ ./build/x86_64-linux-gnu/test/represupport-test
FAIL: '1 != 1'
in 'generalTypes' of /home/mzenzes/dev/lib/represupport/test/MyNewTest.c:5
reason: 'you shall not pass'
```
