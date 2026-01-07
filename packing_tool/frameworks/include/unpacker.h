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

#ifndef DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_UNPACKER_H
#define DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_UNPACKER_H

#include <map>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

namespace OHOS {
namespace AppPackingTool {

enum UnpackErrCode {
    UNPACK_ERR_OK = 0,
    UNPACK_ERR_INVALID_VALUE,
    UNPACK_ERR_FILE_NOT_FOUND,
    UNPACK_ERR_UNZIP_FAILED,
};

class Unpacker {
public:
    Unpacker(const std::map<std::string, std::string> &parameterMap, std::string &resultReceiver);
    virtual ~Unpacker();

    int32_t Unpack();

    virtual int32_t InitAllowedParam() = 0;
    virtual int32_t PreProcess() = 0;
    virtual int32_t Process() = 0;
    virtual int32_t PostProcess() = 0;

protected:
    const std::map<std::string, std::string> &parameterMap_;
    std::string &resultReceiver_;
    std::vector<std::string> allowedParameters_;
    
    bool CheckForceFlag();
    bool IsPathValid(const std::string &path, const bool &isFile, const std::string suffix = "");
    bool IsPathParamValid(const std::string &parameterMapKey, const bool &isFile, const std::string &suffix);
    bool CreateOutputDirectory(const std::string &outPath);
    bool RemoveOutputDirectory(const std::string &outPath);
};

}  // namespace AppPackingTool
}  // namespace OHOS
#endif  // DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_UNPACKER_H
