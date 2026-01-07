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

#include "unpacker.h"

#include "constants.h"
#include "log.h"
#include "utils.h"
#include <algorithm>
#include <cctype>

namespace OHOS {
namespace AppPackingTool {

Unpacker::Unpacker(const std::map<std::string, std::string> &parameterMap, std::string &resultReceiver)
    : parameterMap_(parameterMap), resultReceiver_(resultReceiver)
{}

Unpacker::~Unpacker()
{}

int32_t Unpacker::Unpack()
{
    int32_t ret = UNPACK_ERR_OK;
    ret = InitAllowedParam();
    if (ret != UNPACK_ERR_OK) {
        LOGE("InitAllowedParam err");
        return ret;
    }

    ret = PreProcess();
    if (ret != UNPACK_ERR_OK) {
        LOGE("PreProcess err");
        return ret;
    }
    
    ret = Process();
    if (ret != UNPACK_ERR_OK) {
        LOGE("Process err");
        return ret;
    }

    ret = PostProcess();
    if (ret != UNPACK_ERR_OK) {
        LOGE("PostProcess err");
        return ret;
    }

    return ret;
}

bool Unpacker::CheckForceFlag()
{
    auto it = parameterMap_.find(Constants::PARAM_FORCE);
    if (it != parameterMap_.end() && it->second != "false" && it->second != "true") {
        LOGE("Unpacker::CheckForceFlag forceRewrite is invalid.");
        return false;
    }
    return true;
}

bool Unpacker::IsPathValid(const std::string &path, const bool &isFile, const std::string suffix)
{
    if (path.empty()) {
        return false;
    }
    if (isFile) {
        if (!fs::exists(path) || !fs::is_regular_file(path)) {
            return false;
        }
        if (!suffix.empty()) {
            std::string lowerPath = path;
            std::transform(lowerPath.begin(), lowerPath.end(), lowerPath.begin(), ::tolower);
            std::string lowerSuffix = suffix;
            std::transform(lowerSuffix.begin(), lowerSuffix.end(), lowerSuffix.begin(), ::tolower);
            if (lowerPath.length() < lowerSuffix.length() ||
                lowerPath.substr(lowerPath.length() - lowerSuffix.length()) != lowerSuffix) {
                return false;
            }
        }
    } else {
        if (!fs::exists(path) || !fs::is_directory(path)) {
            return false;
        }
    }
    return true;
}

bool Unpacker::IsPathParamValid(const std::string &parameterMapKey, const bool &isFile, const std::string &suffix)
{
    auto it = parameterMap_.find(parameterMapKey);
    if (it == parameterMap_.end() || it->second.empty()) {
        return false;
    }
    return IsPathValid(it->second, isFile, suffix);
}

bool Unpacker::CreateOutputDirectory(const std::string &outPath)
{
    if (outPath.empty()) {
        return false;
    }
    try {
        if (!fs::exists(outPath)) {
            return fs::create_directories(outPath);
        }
        return true;
    } catch (const std::exception &e) {
        LOGE("CreateOutputDirectory failed: %s", e.what());
        return false;
    }
}

bool Unpacker::RemoveOutputDirectory(const std::string &outPath)
{
    if (outPath.empty()) {
        return false;
    }
    try {
        if (fs::exists(outPath)) {
            return fs::remove_all(outPath) > 0;
        }
        return true;
    } catch (const std::exception &e) {
        LOGE("RemoveOutputDirectory failed: %s", e.what());
        return false;
    }
}

}  // namespace AppPackingTool
}  // namespace OHOS
