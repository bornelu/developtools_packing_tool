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

#ifndef DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_HAP_UNPACKER_H
#define DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_HAP_UNPACKER_H

#include "unpacker.h"
#include "unzip_wrapper.h"

namespace OHOS {
namespace AppPackingTool {

class HapUnpacker : public Unpacker {
public:
    HapUnpacker(const std::map<std::string, std::string> &parameterMap, std::string &resultReceiver);
    ~HapUnpacker() override {}

protected:
    int32_t InitAllowedParam() override;
    int32_t PreProcess() override;
    int32_t Process() override;
    int32_t PostProcess() override;

private:
    bool UnpackHap();
    bool UnpackLibsMode(const std::string &hapPath, const std::string &outPath, 
                       const std::vector<std::string> &cpuAbis);
    bool ExtractRpcid(const std::string &hapPath, const std::string &outPath);
    bool UnpackApk(const std::string &hapPath, const std::string &outPath);
    bool RepackHap(const std::string &hapPath, const std::string &outPath, 
                   const std::string &hapName, bool unpackApk);
    bool UnpackAllFiles(const std::string &hapPath, const std::string &outPath);
    std::string hapPath_;
    std::string outPath_;
    UnzipWrapper unzipWrapper_;
};

}  // namespace AppPackingTool
}  // namespace OHOS
#endif  // DEVELOPTOOLS_PACKING_TOOL_APT_FRAMEWORKS_INCLUDE_HAP_UNPACKER_H
