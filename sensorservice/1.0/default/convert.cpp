
#include "convert.h"

namespace android {
namespace frameworks {
namespace sensorservice {
namespace V1_0 {
namespace implementation {

using ::android::Sensor;
using ::android::hardware::hidl_string;
using ::android::hardware::sensors::V1_0::SensorInfo;

SensorInfo convert(const Sensor &src) {
    SensorInfo dst;
    const String8& name = src.getName();
    const String8& vendor = src.getVendor();
    dst.name = hidl_string{name.string(), name.size()};
    dst.vendor = hidl_string{vendor.string(), vendor.size()};
    dst.version = src.getVersion();
    dst.sensorHandle = src.getHandle();
    dst.type = static_cast<::android::hardware::sensors::V1_0::SensorType>(src.getType());
    dst.maxRange = src.getMaxValue(); // FIXME: maxValue
    dst.resolution = src.getResolution();
    dst.power = src.getPowerUsage();
    dst.minDelay = src.getMinDelay();
    dst.fifoReservedEventCount = src.getFifoReservedEventCount();
    dst.fifoMaxEventCount = src.getFifoMaxEventCount();
    dst.typeAsString = src.getStringType();
    dst.requiredPermission = src.getRequiredPermission();
    dst.maxDelay = src.getMaxDelay();
    dst.flags = src.getFlags();
    return dst;
}

Result convert(status_t status) {
    return static_cast<Result>(status); // FIXME
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace sensorservice
}  // namespace frameworks
}  // namespace android
