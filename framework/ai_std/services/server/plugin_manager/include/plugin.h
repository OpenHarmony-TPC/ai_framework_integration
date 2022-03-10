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

#ifndef PLUGIN_H
#define PLUGIN_H

#include <string>

#include "ai_interpreter.h"

namespace OHOS {
namespace AI_STD {
class Plugin {
public:
    /**
     * Initialize plugin
     *
     * @param [in] aid Algorithm id
     * @param [in] version Algorithm version
     */
    Plugin(const std::string &aid, long long version, int frwk);

    /**
     * Destructor of plugin
     */
    virtual ~Plugin();

    /**
     * Get algorithm of plugin
     *
     * @return Algorithm handler
     */
    AIInterpreter *GetPluginAlgorithm();

    /**
     * Set algorithm of plugin
     *
     * @param [in] pluginAlgorithm Algorithm handler
     */
    void SetPluginAlgorithm(AIInterpreter *pluginAlgorithm);

    /**
     * Load algorithm
     *
     * @return Returns RETCODE_SUCCESS(0) if the operation is successful, returns a non-zero value otherwise.
     */
    int LoadPluginAlgorithm(const AlgorithmInfo &algoInfo);

    /**
     * Unload algorithm
     */
    int UnloadPluginAlgorithm();

    /**
     * Get algorithm version
     *
     * @return Algorithm version
     */
    long long GetVersion() const;

    /**
     * Get algorithm id
     *
     * @return Algorithm id
     */
    std::string GetAid() const;

    /**
     * Get framewoke type
     *
     * @return framework type
     */
    int GetFrwk() const;
private:
    AIInterpreter *pluginAlgorithm_ {nullptr};
    std::string aid_ {""};
    long long version_ {0};
    int frwk_ {0};
    //void *handle_ {nullptr};
};
} // namespace AI_STD
} // namespace OHOS

#endif // PLUGIN_H
