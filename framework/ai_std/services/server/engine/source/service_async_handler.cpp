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

#include "engine/include/service_adapter.h"
#include "engine/include/future_listener.h"
#include "protocol/retcode_inner/infer_retcode_inner.h"
#include "engine/include/i_async_task_manager.h"
#include "utils/infer_guard.h"
#include "utils/log/infer_log.h"

namespace OHOS {
namespace AI_STD {
std::mutex ServiceAsyncHandler::mutex_;
ServiceAsyncHandler *ServiceAsyncHandler::instance_ = nullptr;

ServiceAsyncHandler *ServiceAsyncHandler::GetInstance()
{
    CHK_RET(instance_ != nullptr, instance_);

    std::lock_guard<std::mutex> lock(mutex_);
    CHK_RET(instance_ != nullptr, instance_);

    AI_NEW_INSTANCE(instance_, ServiceAsyncHandler);
    return instance_;
}

ServiceAsyncHandler::ServiceAsyncHandler() = default;

ServiceAsyncHandler::~ServiceAsyncHandler()
{
    for (auto &iter : clients_) {
        AI_DELETE_INSTANCE(iter.second);
    }
    clients_.clear();
}

void ServiceAsyncHandler::StopClientListenerHandler(int clientId)
{
    ReadGuard<RwLock> guard(rwLock_);
    auto iter = clients_.find(clientId);
    CHK_RET_NONE(iter == clients_.end());

    iter->second->StopAsyncProcessThread();
}

void ServiceAsyncHandler::RemoveClientListenerHandler(int clientId)
{
    WriteGuard<RwLock> guard(rwLock_);
    ClientListenerHandlerMap::iterator iter = clients_.find(clientId);
    CHK_RET_NONE(iter == clients_.end());

    AI_DELETE_INSTANCE(iter->second);
    clients_.erase(iter);
}

ClientListenerHandler *ServiceAsyncHandler::FindClientListenerHandler(int clientId)
{
    ReadGuard<RwLock> guard(rwLock_);
    ClientListenerHandlerMap::iterator iter = clients_.find(clientId);
    CHK_RET(iter == clients_.end(), nullptr);

    return iter->second;
}

ClientListenerHandler *ServiceAsyncHandler::AddClientListenerHandler(int clientId)
{
    ClientListenerHandler *handler = nullptr;
    AI_NEW_INSTANCE(handler, ClientListenerHandler);
    CHK_RET(handler == nullptr, nullptr);

    WriteGuard<RwLock> guard(rwLock_);
    clients_[clientId] = handler;
    return handler;
}

void ServiceAsyncHandler::RemoveTransaction(long long transactionId)
{
    WriteGuard<RwLock> guard(rwLock_);
    transactions_.erase(transactionId);
}

bool ServiceAsyncHandler::IsExistTransaction(long long transactionId)
{
    ReadGuard<RwLock> guard(rwLock_);
    auto iter = transactions_.find(transactionId);
    return (iter != transactions_.end());
}

void ServiceAsyncHandler::SaveTransaction(long long transactionId)
{
    WriteGuard<RwLock> guard(rwLock_);
    transactions_.insert(transactionId);
}

void ServiceAsyncHandler::PushAsyncResponse(int clientId, IResponse *response)
{
    ClientListenerHandler *client = FindClientListenerHandler(clientId);
    CHK_RET_NONE(client == nullptr);
    client->AddCallbackRecord(response);
}

int ServiceAsyncHandler::RegisterAsyncHandler(int clientId)
{
    if (FindClientListenerHandler(clientId) != nullptr) {
        HILOGI("[ServiceAsyncHandler]The client has already add handler, clientId: %d.", clientId);
        return RETCODE_SUCCESS;
    }

    AddClientListenerHandler(clientId);
    return RETCODE_SUCCESS;
}

int ServiceAsyncHandler::StartAsyncProcess(int clientId, ServiceAdapter *adapter)
{
    ReadGuard<RwLock> guard(rwLock_);
    ClientListenerHandlerMap::iterator iter = clients_.find(clientId);
    if (iter == clients_.end()) {
        HILOGE("[ServiceAsyncHandler]The client do not preRegister AsyncHandler, clientId: %d.", clientId);
        return RETCODE_SA_ASYNC_HANDLER_NOT_FOUND;
    }

    if (iter->second == nullptr) {
        HILOGE("[ServiceAsyncHandler]AsyncHandler is null, clientId: %d.", clientId);
        return RETCODE_SA_ASYNC_HANDLER_NOT_FOUND;
    }
    return iter->second->StartAsyncProcessThread(clientId, adapter);
}

void ServiceAsyncHandler::StopAsyncProcess(int clientId)
{
    StopClientListenerHandler(clientId);
    RemoveClientListenerHandler(clientId);
}

int ServiceAsyncHandler::StartAsyncTransaction(long long transactionId, int clientId)
{
    CHK_RET(IsExistTransaction(transactionId), RETCODE_SUCCESS);
    IFutureListener *listener = nullptr;
    AI_NEW_INSTANCE(listener, FutureListener(this, clientId));
    if (listener == nullptr) {
        HILOGE("[ServiceAsyncHandler]Allocate future listener failed.");
        return RETCODE_OUT_OF_MEMORY;
    }
    IAsyncTaskManager *taskManager = GetAsyncTaskManager();
    if (taskManager == nullptr) {
        HILOGE("[ServiceAsyncHandler]Failed to get async task manager.");
        AI_DELETE_INSTANCE(listener);
        return RETCODE_OUT_OF_MEMORY;
    }
    taskManager->RegisterListener(listener, transactionId);
    SaveTransaction(transactionId);
    return RETCODE_SUCCESS;
}

void ServiceAsyncHandler::StopAsyncTransaction(long long transactionId)
{
    CHK_RET_NONE(!IsExistTransaction(transactionId));

    IAsyncTaskManager *taskManager = GetAsyncTaskManager();
    if (taskManager == nullptr) {
        HILOGE("[ServiceAsyncHandler]Failed to get async task manager, transactionId:0x%llx.", transactionId);
        return;
    }
    taskManager->UnRegisterListener(transactionId);
    RemoveTransaction(transactionId);
}
} // namespace AI_STD
} // namespace OHOS
