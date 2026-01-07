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

#include "hap_unpacker.h"

#include <algorithm>
#include <fstream>
#include <sstream>

#include "constants.h"
#include "log.h"
#include "utils.h"
#include "zip_utils.h"
#include "zip_constants.h"
#include <algorithm>
#include <cctype>
#include <sstream>

namespace OHOS {
namespace AppPackingTool {

HapUnpacker::HapUnpacker(const std::map<std::string, std::string> &parameterMap, std::string &resultReceiver)
    : Unpacker(parameterMap, resultReceiver)
{}

int32_t HapUnpacker::InitAllowedParam()
{
    allowedParameters_ = {
        Constants::PARAM_MODE,
        Constants::PARAM_HAP_PATH,
        Constants::PARAM_OUT_PATH,
        Constants::PARAM_FORCE,
        Constants::PARAM_RPCID,
        Constants::PARAM_LIBS,
        Constants::PARAM_CPU_ABIS,
        Constants::PARAM_UNPACKAPK
    };
    return UNPACK_ERR_OK;
}

int32_t HapUnpacker::PreProcess()
{
    if (!CheckForceFlag()) {
        return UNPACK_ERR_INVALID_VALUE;
    }

    auto it = parameterMap_.find(Constants::PARAM_HAP_PATH);
    if (it == parameterMap_.end() || it->second.empty()) {
        LOGE("HapUnpacker::PreProcess hap-path is empty");
        return UNPACK_ERR_INVALID_VALUE;
    }
    hapPath_ = it->second;
    if (!IsPathValid(hapPath_, true, Constants::HAP_SUFFIX)) {
        LOGE("HapUnpacker::PreProcess hap-path is invalid");
        return UNPACK_ERR_INVALID_VALUE;
    }

    it = parameterMap_.find(Constants::PARAM_OUT_PATH);
    if (it == parameterMap_.end() || it->second.empty()) {
        LOGE("HapUnpacker::PreProcess out-path is empty");
        return UNPACK_ERR_INVALID_VALUE;
    }
    outPath_ = it->second;

    // Check if force flag is set and output directory exists
    it = parameterMap_.find(Constants::PARAM_FORCE);
    if (it != parameterMap_.end() && it->second == "true") {
        // Check if rpcid mode
        auto rpcidIt = parameterMap_.find(Constants::PARAM_RPCID);
        if (rpcidIt == parameterMap_.end() || rpcidIt->second != "true") {
            RemoveOutputDirectory(outPath_);
        }
    }

    if (!CreateOutputDirectory(outPath_)) {
        LOGE("HapUnpacker::PreProcess create output directory failed");
        return UNPACK_ERR_INVALID_VALUE;
    }

    return UNPACK_ERR_OK;
}

int32_t HapUnpacker::Process()
{
    if (!UnpackHap()) {
        LOGE("HapUnpacker::Process unpack hap failed");
        return UNPACK_ERR_UNZIP_FAILED;
    }
    return UNPACK_ERR_OK;
}

int32_t HapUnpacker::PostProcess()
{
    return UNPACK_ERR_OK;
}

bool HapUnpacker::UnpackHap()
{
    // Check if libs mode
    auto libsIt = parameterMap_.find(Constants::PARAM_LIBS);
    if (libsIt != parameterMap_.end() && libsIt->second == "true") {
        std::vector<std::string> cpuAbis;
        auto cpuAbisIt = parameterMap_.find(Constants::PARAM_CPU_ABIS);
        if (cpuAbisIt != parameterMap_.end() && !cpuAbisIt->second.empty()) {
            std::stringstream ss(cpuAbisIt->second);
            std::string abi;
            while (std::getline(ss, abi, ',')) {
                if (!abi.empty()) {
                    cpuAbis.push_back(abi);
                }
            }
        }
        return UnpackLibsMode(hapPath_, outPath_, cpuAbis);
    }

    // Check if rpcid mode
    auto rpcidIt = parameterMap_.find(Constants::PARAM_RPCID);
    if (rpcidIt != parameterMap_.end() && rpcidIt->second == "true") {
        return ExtractRpcid(hapPath_, outPath_);
    }

    // Check if unpack apk mode
    auto unpackApkIt = parameterMap_.find(Constants::PARAM_UNPACKAPK);
    if (unpackApkIt != parameterMap_.end() && unpackApkIt->second == "true") {
        if (!UnpackApk(hapPath_, outPath_)) {
            return false;
        }
        std::string hapName = fs::path(hapPath_).filename().string();
        return RepackHap(hapPath_, outPath_, hapName, true);
    }

    // Normal unpack mode
    return UnpackAllFiles(hapPath_, outPath_);
}

bool HapUnpacker::UnpackAllFiles(const std::string &hapPath, const std::string &outPath)
{
    UnzipWrapper unzipWrapper(hapPath);
    if (unzipWrapper.Open() != ZIP_ERR_SUCCESS) {
        LOGE("HapUnpacker::UnpackAllFiles open hap file failed");
        return false;
    }

    if (unzipWrapper.UnzipFile(outPath) != ZIP_ERR_SUCCESS) {
        LOGE("HapUnpacker::UnpackAllFiles unzip hap file failed");
        return false;
    }

    return true;
}

bool HapUnpacker::ExtractRpcid(const std::string &hapPath, const std::string &outPath)
{
    UnzipWrapper unzipWrapper(hapPath);
    if (unzipWrapper.Open() != ZIP_ERR_SUCCESS) {
        LOGE("HapUnpacker::ExtractRpcid open hap file failed");
        return false;
    }

    // Extract only rpcid.sc file
    std::string rpcidPath = outPath + Constants::LINUX_FILE_SEPARATOR + "rpcid.sc";
    if (!CreateOutputDirectory(fs::path(rpcidPath).parent_path().string())) {
        return false;
    }

    // Use ZipUtils to extract specific file
    if (!ZipUtils::ExtractFileFromZip(hapPath, Constants::RPCID_SC, rpcidPath)) {
        LOGE("HapUnpacker::ExtractRpcid extract rpcid.sc failed");
        return false;
    }

    return true;
}

bool HapUnpacker::UnpackLibsMode(const std::string &hapPath, const std::string &outPath,
                                 const std::vector<std::string> &cpuAbis)
{
    // TODO: Implement libs unpacking by architecture
    // This requires extracting libs directory and filtering by CPU ABI
    LOGE("HapUnpacker::UnpackLibsMode not implemented yet");
    return false;
}

bool HapUnpacker::UnpackApk(const std::string &hapPath, const std::string &outPath)
{
    // TODO: Implement APK unpacking
    // This requires extracting .apk files from HAP and unpacking them
    LOGE("HapUnpacker::UnpackApk not implemented yet");
    return false;
}

bool HapUnpacker::RepackHap(const std::string &hapPath, const std::string &outPath,
                           const std::string &hapName, bool unpackApk)
{
    // TODO: Implement HAP repacking after APK unpacking
    LOGE("HapUnpacker::RepackHap not implemented yet");
    return false;
}

}  // namespace AppPackingTool
}  // namespace OHOS
