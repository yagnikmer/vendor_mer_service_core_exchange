#pragma once

#include <binder/BinderService.h>
#include <vendor/mer/coreexchange/BnMathTest.h>

namespace android {

class MathTestService : public BnMathTest {
public:
    MathTestService();
    virtual ~MathTestService();

    // AIDL method
    binder::Status getSum(int32_t val1, int32_t val2, int32_t* _aidl_return) override;
};

} // namespace android