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

#include "paddlelite_config.h"
#include "utils/log/infer_log.h"

AiRetCode PaddleliteConfig::SetRawConfig(const AlgorithmInfo &algoConfig)
{
    std::vector<ModelPathInfo> modelPaths = algoConfig.modelPathInfos;
    if (1 == modelPaths.size() && ModelPathType::NET_COMBINED_TYPE == modelPaths[0].type)
    {

        modelPath_ = modelPaths[0].path;
    }
    else
    {
        HILOGE("Paddlelite modelfile only support combined type");
        return AiRetCode::AI_RETCODE_FAILURE;
    }
    return AiRetCode::AI_RETCODE_SUCCESS;
}
