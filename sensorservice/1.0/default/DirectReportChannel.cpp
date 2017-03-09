
#include "DirectReportChannel.h"
#include "convert.h"

namespace android {
namespace frameworks {
namespace sensorservice {
namespace V1_0 {
namespace implementation {

DirectReportChannel::DirectReportChannel(LegacyManager *legacyManager, int channelId)
        : mLegacyManager(legacyManager), mId(channelId) {}

DirectReportChannel::~DirectReportChannel() {
    mLegacyManager->destroyDirectChannel(mId);
}

// Methods from ::android::frameworks::sensorservice::V1_0::IDirectReportChannel follow.
Return<Result> DirectReportChannel::configure(int32_t sensorHandle, RateLevel rate) {
    return convert(mLegacyManager->configureDirectChannel(mId,
            static_cast<int>(sensorHandle), static_cast<int>(rate)));
}


}  // namespace implementation
}  // namespace V1_0
}  // namespace sensorservice
}  // namespace frameworks
}  // namespace android
