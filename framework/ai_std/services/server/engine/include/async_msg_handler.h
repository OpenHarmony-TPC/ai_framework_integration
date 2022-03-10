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

#ifndef ASYNC_MSG_HANDLER_H
#define ASYNC_MSG_HANDLER_H

#include "platform/queuepool/queue.h"
#include "ai_interpreter.h"
#include "plugin_manager/include/i_algorithm_callback.h"
#include "protocol/data_channel/include/i_request.h"
#include "protocol/data_channel/include/i_response.h"
#include "engine/include/future.h"
#include "engine/include/i_handler.h"
#include "engine/include/task.h"

namespace OHOS {
namespace AI_STD {
class AsyncMsgHandler : public IHandler, public IPluginCallback {
public:
    AsyncMsgHandler(Queue<Task> &queue, AIInterpreter *pluginAlgorithm);
    ~AsyncMsgHandler() override = default;

    /**
     * Asynchronous task processing.
     *
     * @param [in] task Asynchronous task.
     * @return Returns 0 if the operation is successful, returns a non-zero value otherwise.
     */
    int Process(const Task &task) override;

    /**
     * Called when asynchronous task processing is completed.
     *
     * @param [in] event The event type of the asynchronous task processing result.
     * @param [in] response Response of asynchronous task processing.
     * @return Returns 0 if the operation is successful, returns a non-zero value otherwise.
     */
    int OnEvent(PluginEvent event, IResponse *response) override;

    /**
     * Set plugin algorithm for {@code AsyncMsgHandler}.
     *
     * @param [in] pluginAlgorithm Function symbol corresponding to plugin algorithm.
     */
    void SetPluginAlgorithm(AIInterpreter *pluginAlgorithm) override;

    /**
     * Encapsulates the request as a task and puts it in the task queue.
     *
     * @param [in] request Request information.
     * @return Returns 0 if the operation is successful, returns a non-zero value otherwise.
     */
    int SendRequest(IRequest *request);

private:
    Queue<Task> &queue_;
    AIInterpreter *pluginAlgorithm_;
};
} // namespace AI_STD
} // namespace OHOS

#endif // ASYNC_MSG_HANDLER_H
