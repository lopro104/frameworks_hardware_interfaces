/*
 * Copyright (C) 2023 The Android Open Source Project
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
package com.android.vts.istats;

import static com.google.common.truth.Truth.assertThat;

import android.cts.statsdatom.lib.AtomTestUtils;
import android.cts.statsdatom.lib.ConfigUtils;
import android.cts.statsdatom.lib.DeviceUtils;
import android.cts.statsdatom.lib.ReportUtils;
import com.android.compatibility.common.util.NonApiTest;
import com.android.os.AtomsProto;
import com.android.os.AtomsProto.TestVendorAtomReported;
import com.android.os.StatsLog.EventMetricData;
import com.android.tradefed.build.IBuildInfo;
import com.android.tradefed.testtype.DeviceTestCase;
import com.android.tradefed.testtype.IBuildReceiver;
import java.util.List;

/* VTS test to verify IStats reportVendorAtom APIs. */
@NonApiTest(exemptionReasons = {}, justification = "METRIC")
public class VendorAtomTests extends DeviceTestCase implements IBuildReceiver {
    private IBuildInfo mVtsBuild;

    public static final String ITATS_TEST_APK = "VtsVendorAtomJavaTest.apk";
    public static final String ISTATS_TEST_PKG = "android.test.stats";

    @Override
    protected void setUp() throws Exception {
        super.setUp();
        assertThat(mVtsBuild).isNotNull();
        ConfigUtils.removeConfig(getDevice());
        ReportUtils.clearReports(getDevice());
        DeviceUtils.installTestApp(getDevice(), ITATS_TEST_APK, ISTATS_TEST_PKG, mVtsBuild);
        Thread.sleep(AtomTestUtils.WAIT_TIME_LONG);
    }

    @Override
    protected void tearDown() throws Exception {
        ConfigUtils.removeConfig(getDevice());
        ReportUtils.clearReports(getDevice());
        DeviceUtils.uninstallTestApp(getDevice(), ISTATS_TEST_PKG);
        super.tearDown();
    }

    @Override
    public void setBuild(IBuildInfo buildInfo) {
        mVtsBuild = buildInfo;
    }

    public void testReportVendorAtom() throws Exception {
        if (!isIStatsSupportedOnDevice()) {
            return;
        }

        List<EventMetricData> data = runVendorAtomDeviceTests("testReportVendorAtom");
        assertThat(data).hasSize(1);
        TestVendorAtomReported atom = data.get(0).getAtom().getTestVendorAtomReported();
        assertThat(atom.getIntValue()).isEqualTo(7);
    }

    private boolean isIStatsSupportedOnDevice() throws Exception {
        return DeviceUtils.checkDeviceFor(getDevice(), "checkIStatsSupported");
    }

    private List<EventMetricData> runVendorAtomDeviceTests(String testMethodName) throws Exception {
        ConfigUtils.uploadConfigForPushedAtom(getDevice(), ISTATS_TEST_PKG, 104999);
        DeviceUtils.runDeviceTestsOnStatsdApp(
            getDevice(), ".VtsVendorAtomJavaTest", testMethodName);

        Thread.sleep(AtomTestUtils.WAIT_TIME_LONG);

        // Sorted list of events in order in which they occurred.
        return ReportUtils.getEventMetricDataList(getDevice());
    }
}
