/* Copyright (c) 2023 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 */
// #define LOG_NDEBUG 0
#include "QtiPowerAdvisorExtension.h"

#include <common/FlagManager.h>

namespace android::surfaceflingerextension {

QtiPowerAdvisorExtension::QtiPowerAdvisorExtension(adpf::impl::PowerAdvisor* powerAdvisor)
      : mQtiPowerAdvisor(powerAdvisor) {
    if (!mQtiPowerAdvisor) {
        ALOGW("Invalid pointer to PowerAdvisor passed");
    } else {
        ALOGV("Successfully created QtiPowerAdvisorExtn %p", mQtiPowerAdvisor);
    }
}

bool QtiPowerAdvisorExtension::qtiCanNotifyDisplayUpdateImminent() {
    if (!mQtiPowerAdvisor) {
        return false;
    }

    // There is no UpdateImminentTimer to rearm mSendUpdateImminent in this mode.
    if (FlagManager::getInstance().main_thread_idle_timer()) {
        const nsecs_t now = systemTime();
        const nsecs_t lastUpdate = mQtiPowerAdvisor->mLastScreenUpdatedTime.exchange(now);
        return std::chrono::nanoseconds(now - lastUpdate) >= mQtiPowerAdvisor->mPowerIdleTimeoutNs;
    }

    bool canNotify = mQtiPowerAdvisor->mSendUpdateImminent.load();
    if (mQtiPowerAdvisor->mScreenUpdateTimer) {
        mQtiPowerAdvisor->mScreenUpdateTimer->reset();
    }
    return canNotify;
}

} // namespace android::surfaceflingerextension
