#define LOG_TAG "SensorManagerHal"
#include <android-base/logging.h>

#include "DirectReportChannel.h"
#include "SensorManager.h"
#include "convert.h"

namespace android {
namespace frameworks {
namespace sensorservice {
namespace V1_0 {
namespace implementation {

using LegacySensor = ::android::Sensor;
using ::android::hardware::sensors::V1_0::SensorInfo;
using ::android::hardware::sensors::V1_0::SensorType;

SensorManager::SensorManager() {
    mLegacyManager = &LegacyManager::getInstanceForPackage(String16());
}

// Methods from ::android::frameworks::sensorservice::V1_0::ISensorManager follow.
Return<void> SensorManager::getSensorList(getSensorList_cb _hidl_cb) {
    LegacySensor const* const* list;
    ssize_t count = mLegacyManager->getSensorList(&list);
    if (count < 0 || !list) {
        LOG(ERROR) << "::android::SensorManager::getSensorList encounters " << count;
        _hidl_cb({}, convert(count));
        return Void();
    }
    hidl_vec<SensorInfo> ret;
    ret.resize(static_cast<size_t>(count));
    for (ssize_t i = 0; i < count; ++i) {
        ret[i] = convert(*list[i]);
    }
    _hidl_cb(ret, Result::OK);
    return Void();
}

Return<void> SensorManager::getDefaultSensor(SensorType type, getDefaultSensor_cb _hidl_cb) {
    LegacySensor const* sensor = mLegacyManager->getDefaultSensor(static_cast<int>(type));
    if (!sensor) {
        _hidl_cb({}, Result::NOT_EXIST);
        return Void();
    }
    _hidl_cb(convert(*sensor), Result::OK);
    return Void();
}

template<typename Callback>
void createDirectChannel(::android::SensorManager* legacyManager, size_t size, int type,
        const native_handle_t* handle, const Callback& _hidl_cb) {

    int channelId = legacyManager->createDirectChannel(
        size, type, handle);
    if (channelId < 0) {
        _hidl_cb(nullptr, convert(channelId));
        return;
    }
    if (channelId == 0) {
        _hidl_cb(nullptr, Result::UNKNOWN_ERROR);
        return;
    }

    _hidl_cb(sp<IDirectReportChannel>(new DirectReportChannel(legacyManager, channelId)),
            Result::OK);
}

Return<void> SensorManager::createSharedMemoryDirectChannel(
        const hidl_memory& mem, uint64_t size,
        createSharedMemoryDirectChannel_cb _hidl_cb) {
    if (size > mem.size()) {
        _hidl_cb(nullptr, Result::BAD_VALUE);
        return Void();
    }

    createDirectChannel(mLegacyManager, size, SENSOR_DIRECT_MEM_TYPE_ASHMEM,
            mem.handle(), _hidl_cb);

    return Void();
}

Return<void> SensorManager::createHardwareBufferDirectChannel(
        const hidl_handle& buffer, uint64_t size,
        createHardwareBufferDirectChannel_cb _hidl_cb) {

    createDirectChannel(mLegacyManager, size, SENSOR_DIRECT_MEM_TYPE_GRALLOC,
            buffer.getNativeHandle(), _hidl_cb);

    return Void();
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace sensorservice
}  // namespace frameworks
}  // namespace android
