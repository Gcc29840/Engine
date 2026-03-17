
#include <iostream>
#include "Application.h"

int main() {
    Application* application = new Application();

    int returnCode = application->Initialize("Graphics App");

    if (returnCode == 0) {
        application->Run();
        application->Terminate();
    }

    return returnCode;
}

