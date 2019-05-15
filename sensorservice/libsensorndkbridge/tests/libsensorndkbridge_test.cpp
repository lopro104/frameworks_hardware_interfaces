/*
 * Copyright (C) 2019 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "SensorNDKBridgeTest"

#include <android/sensor.h>

#include <utils/Errors.h>
#include <utils/Log.h>

#include <gtest/gtest.h>

/* Get the available sensors and verify certain properties */
TEST(SensorNDKBridgeTest, List)
{
    ASensorManager *manager;
    ASensorList sensorList;
    int sensorCount = 0;

    manager = ASensorManager_getInstanceForPackage("SensorNDKBridgeTest");
    ASSERT_TRUE(manager != NULL);

    sensorCount =  ASensorManager_getSensorList(manager, &sensorList);

    ALOGD("Found %d sensors.", sensorCount);
    ASSERT_GT(sensorCount, 0);

    for (int i = 0; i < sensorCount; i++)
    {
        int sensorType = ASensor_getType(sensorList[i]);
        int sensorMinDelay = ASensor_getMinDelay(sensorList[i]);
        const char* sensorVendor = ASensor_getVendor(sensorList[i]);
        const char* sensorName = ASensor_getName(sensorList[i]);
        int sensorHandle = ASensor_getHandle(sensorList[i]);

        ALOGD("Found Sensor Name: %s Vendor: %s Type: %d Min Delay: %d us handle: %p, id: %d",
              sensorName,
              sensorVendor,
              sensorType,
              sensorMinDelay,
              sensorList[i],
              sensorHandle);

        ASSERT_NE(0, sensorHandle);
        ASSERT_TRUE(NULL != sensorVendor);
        ASSERT_TRUE(NULL != sensorName);
    }
}

/* Verify that there are two accelerometers and one is wake while
   the other is non-wake, with different handles. */
TEST(SensorNDKBridgeTest, TwoAccelSensors)
{
    ASensorManager *manager;
    ASensorList sensorList;
    ASensorRef accels[2];
    int sensorCount = 0;
    int accelCount = 0;

    manager = ASensorManager_getInstanceForPackage("SensorNDKBridgeTest");
    ASSERT_TRUE(manager != NULL);

    sensorCount =  ASensorManager_getSensorList(manager, &sensorList);

    for (int i = 0; i < sensorCount; i++)
    {
        if (ASensor_getType(sensorList[i]) == ASENSOR_TYPE_ACCELEROMETER)
        {
            if (accelCount < 2)
            {
                accels[accelCount] = sensorList[i];
            }
            accelCount++;
        }
    }

    if (accelCount > 1)
    {
        ALOGD("Sensor 1 handle: %d wake: %d   Sensor 2 handle: %d wake: %d",
              ASensor_getHandle(accels[0]),
              ASensor_isWakeUpSensor(accels[0]),
              ASensor_getHandle(accels[1]),
              ASensor_isWakeUpSensor(accels[1]));

        ASSERT_NE(ASensor_getHandle(accels[0]),
                  ASensor_getHandle(accels[1]));

        ASSERT_NE(ASensor_isWakeUpSensor(accels[0]),
                  ASensor_isWakeUpSensor(accels[1]));
    }
}
