/*
* Copyright (c) 2022 Shenzhen Kaihong Digital Industry Development Co., Ltd. 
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

#ifndef PLUGIN_INFO_H
#define PLUGIN_INFO_H

#include <string>
#include <vector>
#include "utils/infer_macros.h"

namespace OHOS {
namespace AI_STD {

const std::string FRAMEWORK_ID_INVALID = "framework_invalid";
const std::string FRAMEWORK_ID_NCNN = "ncnn";
const std::string FRAMEWORK_ID_MNN = "mnn";
const std::string FRAMEWORK_ID_PADDLELITE = "paddlelite";

const std::vector<std::string> FRAMEWORK_TYPE_ID_LIST = {
    FRAMEWORK_ID_INVALID,
    FRAMEWORK_ID_NCNN,
    FRAMEWORK_ID_MNN,
    FRAMEWORK_ID_PADDLELITE,
};

/**
 * Get framework id by framework type
 *
 * @param [in] type framework type
 * @return Algorithm id
 */
const std::string GetFrameworkIdByType(int type);

} // namespace AI_STD
} // namespace OHOS
#endif // PLUGIN_INFO_H
