/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "app_unpacker.h"

#include "constants.h"
#include "log.h"
#include "utils.h"
#include "zip_utils.h"
#include "zip_constants.h"

namespace OHOS {
namespace AppPackingTool {

AppUnpacker::AppUnpacker(const std::map<std::string, std::string> &parameterMap, std::string &resultReceiver)
    : Unpacker(parameterMap, resultReceiver)
{}

int32_t AppUnpacker::InitAllowedParam()
{
    allowedParameters_ = {
        Constants::PARAM_MODE,
        Constants::PARAM_APP_PATH,
        Constants::PARAM_OUT_PATH,
        Constants::PARAM_FORCE,
        Constants::PARAM_UNPACKAPK,
        Constants::PARAM_DEVICE_TYPES
    };
    return UNPACK_ERR_OK;
}

int32_t AppUnpacker::PreProcess()
{
    if (!CheckForceFlag()) {
        return UNPACK_ERR_INVALID_VALUE;
    }

    auto it = parameterMap_.find(Constants::PARAM_APP_PATH);
    if (it == parameterMap_.end() || it->second.empty()) {
        LOGE("AppUnpacker::PreProcess app-path is empty");
        return UNPACK_ERR_INVALID_VALUE;
    }
    appPath_ = it->second;
    if (!IsPathValid(appPath_, true, Constants::APP_SUFFIX)) {
        LOGE("AppUnpacker::PreProcess app-path is invalid");
        return UNPACK_ERR_INVALID_VALUE;
    }

    it = parameterMap_.find(Constants::PARAM_OUT_PATH);
    if (it == parameterMap_.end() || it->second.empty()) {
        LOGE("AppUnpacker::PreProcess out-path is empty");
        return UNPACK_ERR_INVALID_VALUE;
    }
    outPath_ = it->second;

    // Get device type if specified
    it = parameterMap_.find(Constants::PARAM_DEVICE_TYPES);
    if (it != parameterMap_.end()) {
        deviceType_ = it->second;
    }

    // Check if force flag is set and output directory exists
    it = parameterMap_.find(Constants::PARAM_FORCE);
    if (it != parameterMap_.end() && it->second == "true") {
        RemoveOutputDirectory(outPath_);
    }

    if (!CreateOutputDirectory(outPath_)) {
        LOGE("AppUnpacker::PreProcess create output directory failed");
        return UNPACK_ERR_INVALID_VALUE;
    }

    return UNPACK_ERR_OK;
}

int32_t AppUnpacker::Process()
{
    if (!UnpackApp()) {
        LOGE("AppUnpacker::Process unpack app failed");
        return UNPACK_ERR_UNZIP_FAILED;
    }
    return UNPACK_ERR_OK;
}

int32_t AppUnpacker::PostProcess()
{
    return UNPACK_ERR_OK;
}

bool AppUnpacker::UnpackApp()
{
    return UnpackAllFiles(appPath_, outPath_);
}

bool AppUnpacker::UnpackAllFiles(const std::string &appPath, const std::string &outPath)
{
    UnzipWrapper unzipWrapper(appPath);
    if (unzipWrapper.Open() != ZIP_ERR_SUCCESS) {
        LOGE("AppUnpacker::UnpackAllFiles open app file failed");
        return false;
    }

    // Unpack all files from APP
    if (unzipWrapper.UnzipFile(outPath) != ZIP_ERR_SUCCESS) {
        LOGE("AppUnpacker::UnpackAllFiles unzip app file failed");
        return false;
    }

    // TODO: Implement device type filtering
    // TODO: Implement APK unpacking if --unpackapk is set

    return true;
}

bool AppUnpacker::FilterByDeviceType(const std::string &deviceType)
{
    // TODO: Implement device type filtering logic
    // This requires parsing pack.info and filtering HAPs by device type
    return true;
}

}  // namespace AppPackingTool
}  // namespace OHOS
