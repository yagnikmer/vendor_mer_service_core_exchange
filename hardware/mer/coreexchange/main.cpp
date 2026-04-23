#include <binder/IServiceManager.h>
#include <binder/ProcessState.h>
#include <binder/IPCThreadState.h>

#include "MathTestService.h"

using namespace android;

int main() {
    ALOGI("MathTestService starting...");

    sp<ProcessState> proc(ProcessState::self());
    ProcessState::self()->startThreadPool();

    sp<MathTestService> service = new MathTestService();

    status_t status = defaultServiceManager()->addService(
        String16("math_test"),
        service
    );

    if (status != OK) {
        ALOGE("Failed to register MathTestService");
        return -1;
    }

    ALOGI("MathTestService registered successfully");

    IPCThreadState::self()->joinThreadPool();
    return 0;
}