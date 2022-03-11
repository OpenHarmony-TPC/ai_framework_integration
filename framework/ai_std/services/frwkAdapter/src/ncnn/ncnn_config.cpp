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

#include "ncnn_config.h"
#include "utils/log/infer_log.h"

AiRetCode NcnnConfig::SetRawConfig(const AlgorithmInfo &algoConfig)
{
    std::vector<ModelPathInfo> modelPaths = algoConfig.modelPathInfos;
    if (2 == modelPaths.size() && modelPaths[0].type != ModelPathType::NET_COMBINED_TYPE)
    {
        for(int i=0; i<2; i++)
        {
            if(ModelPathType::NET_TOPO_FILE_TYPE == modelPaths[i].type)  
            {
                modelPath_ = modelPaths[i].path;
            } 
            else if(ModelPathType::WEIGHT_FILE_TYPE == modelPaths[i].type)  
            {
                weightPath_ = modelPaths[i].path;
            }
            else{
                HILOGE("NCNN modelfile only support UN-combined type");
                return AiRetCode::AI_RETCODE_FAILURE;
            }
        }
    }
    else
    {
        HILOGE("NCNN modelfile only support UN-combined type");
        return AiRetCode::AI_RETCODE_FAILURE;
    }
    
    if(modelPath_.empty() || weightPath_.empty())
    {
        HILOGE("NCNN needs UN-combined model. But modelPath or weightPath is empty!!");
        return AiRetCode::AI_RETCODE_FAILURE;
    }

    return AiRetCode::AI_RETCODE_SUCCESS;
}
