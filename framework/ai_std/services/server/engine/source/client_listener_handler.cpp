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

#include "engine/include/client_listener_handler.h"
#include "protocol/retcode_inner/infer_retcode_inner.h"
#include "protocol/struct_definition/infer_info_define.h"
#include "utils/infer_guard.h"
#include "utils/infer_macros.h"
#include "utils/log/infer_log.h"

namespace OHOS {
namespace AI_STD {
namespace {
const char * const ASYNC_PROCESS_WORKER = "AsyncProcessWorker";
const int EVENT_WAIT_TIME_MS = 1000;
} // anonymous namespace


AsyncProcessWorker::AsyncProcessWorker(ClientListenerHandler *handler, int clientId, ServiceAdapter *adapter)
{
}

const char *AsyncProcessWorker::GetName() const
{
    return ASYNC_PROCESS_WORKER;
}

bool AsyncProcessWorker::OneAction()
{
    return true;
}

bool AsyncProcessWorker::Initialize()
{
    return true;
}

void AsyncProcessWorker::Uninitialize()
{
}

ClientListenerHandler::ClientListenerHandler()
{
    event_ = IEvent::MakeShared();
}

ClientListenerHandler::~ClientListenerHandler()
{
    std::lock_guard<std::mutex> guard(mutex_);
    for (auto &response : responses_) {
        IResponse::Destroy(response);
    }
}

IResponse *ClientListenerHandler::FetchCallbackRecord()
{
    IResponse *response = nullptr;
    {
        std::lock_guard<std::mutex> guard(mutex_);
        if (!responses_.empty()) {
            response = responses_.front();
            responses_.pop_front();
            if (responses_.empty()) { // if it's empty now, block thread.
                event_->Reset();
            }
            return response;
        }
    }

    // Active the thread every 1s. complete blocking will prevent from joining thread.
    if ((event_->Wait(EVENT_WAIT_TIME_MS)) && (!responses_.empty())) {
        std::lock_guard<std::mutex> guard(mutex_);
        response = responses_.front();
        responses_.pop_front();
        if (responses_.empty()) { // if it's empty now, block thread.
            event_->Reset();
        }
    }
    return response;
}

void ClientListenerHandler::AddCallbackRecord(IResponse *response)
{
    std::lock_guard<std::mutex> guard(mutex_);
    bool empty = responses_.empty();
    responses_.push_back(response);
    CHK_RET_NONE(!empty);

    // If it was empty and new response is coming, stop blocking.
    event_->Signal();
}

int ClientListenerHandler::StartAsyncProcessThread(int clientId, ServiceAdapter *adapter)
{
    ThreadPool *threadPool = ThreadPool::GetInstance();
    CHK_RET(threadPool == nullptr, RETCODE_OUT_OF_MEMORY);

    CHK_RET(asyncProcessThread_ != nullptr, RETCODE_ASYNC_CB_STARTED);
    CHK_RET(asyncProcessWorker_ != nullptr, RETCODE_ASYNC_CB_STARTED);

    asyncProcessThread_ = threadPool->Pop();
    CHK_RET(asyncProcessThread_ == nullptr, RETCODE_OUT_OF_MEMORY);

    AI_NEW_INSTANCE(asyncProcessWorker_, AsyncProcessWorker(this, clientId, adapter));
    if (asyncProcessWorker_ == nullptr) {
        threadPool->Push(asyncProcessThread_);
        asyncProcessThread_ = nullptr;
        return RETCODE_OUT_OF_MEMORY;
    }

    bool startSuccess = asyncProcessThread_->StartThread(asyncProcessWorker_);
    if (!startSuccess) {
        threadPool->Push(asyncProcessThread_);
        asyncProcessThread_ = nullptr;
        AI_DELETE_INSTANCE(asyncProcessWorker_);
        return RETCODE_START_THREAD_FAILED;
    }

    HILOGI("[ClientListenerHandler]Async process thread run to succeed.");
    return RETCODE_SUCCESS;
}

void ClientListenerHandler::StopAsyncProcessThread()
{
    if (asyncProcessThread_ != nullptr) {
        asyncProcessThread_->StopThread();
        ThreadPool *threadPool = ThreadPool::GetInstance();
        CHK_RET_NONE(threadPool == nullptr);
        threadPool->Push(asyncProcessThread_);
        asyncProcessThread_ = nullptr;
    }
    AI_DELETE_INSTANCE(asyncProcessWorker_);
}
} // namespace AI_STD
} // namespace OHOS
