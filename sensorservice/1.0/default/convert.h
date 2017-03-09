#ifndef ANDROID_FRAMEWORKS_SENSORSERVICE_V1_0_CONVERT_H
#define ANDROID_FRAMEWORKS_SENSORSERVICE_V1_0_CONVERT_H

#include <android/frameworks/sensorservice/1.0/types.h>
#include <android/hardware/sensors/1.0/types.h>
#include <hidl/HidlSupport.h>
#include <sensor/Sensor.h>
namespace android {
namespace frameworks {
namespace sensorservice {
namespace V1_0 {
namespace implementation {

::android::hardware::sensors::V1_0::SensorInfo convert(const ::android::Sensor &src);
Result convert(status_t status);

}  // namespace implementation
}  // namespace V1_0
}  // namespace sensorservice
}  // namespace frameworks
}  // namespace android

#endif  // ANDROID_FRAMEWORKS_SENSORSERVICE_V1_0_CONVERT_H
