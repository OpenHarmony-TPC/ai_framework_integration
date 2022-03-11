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

#ifndef INFER_FRAMEWORK_H
#define INFER_FRAMEWORK_H

#include <vector>
#include "ai_datatype.h"
#include "ai_retcode.h"

class InferFramework {
public:
    InferFramework(){};
    virtual ~InferFramework(){};

    // Infer Framework methods
    virtual AiRetCode Load() = 0;
    virtual AiRetCode SynInfer(const std::vector<IOTensor> &inputs, std::vector<IOTensor> &outputs) = 0;
    virtual AiRetCode Unload() = 0;
};

#endif // INFER_FRAMEWORK_H
