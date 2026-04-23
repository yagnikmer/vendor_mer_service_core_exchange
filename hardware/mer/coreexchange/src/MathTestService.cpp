#include "MathTestService.h"

#include <utils/Log.h>

namespace android {

MathTestService::MathTestService() {
    ALOGI("MathTestService created");
}

MathTestService::~MathTestService() {
    ALOGI("MathTestService destroyed");
}

binder::Status MathTestService::getSum(int32_t val1, int32_t val2, int32_t* _aidl_return) {
    int32_t result = val1 + val2;

    ALOGI("getSum called: %d + %d = %d", val1, val2, result);

    *_aidl_return = result;
    return binder::Status::ok();
}

} // namespace android