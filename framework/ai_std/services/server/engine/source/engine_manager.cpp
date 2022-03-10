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

#include "engine/include/engine_manager.h"
#include <cstring>
#include "platform/lock/include/rw_lock.h"
#include "ai_interpreter.h"
#include "plugin_manager/include/plugin_info.h"
#include "plugin_manager/include/plugin_manager.h"
#include "engine/include/engine.h"
#include "utils/constants/constants.h"
#include "utils/log/infer_log.h"

namespace OHOS {
namespace AI_STD {
//namespace {
    //const int PLUGIN_NUM_FOR_UNLOAD = 1;
//}
EngineManager::EngineManager() = default;

EngineManager::~EngineManager()
{
    Uninitialize();
}

int EngineManager::Initialize()
{
    return RETCODE_SUCCESS;
}

void EngineManager::Uninitialize()
{
    HILOGI("[EngineManager]Begin to release engine manager.");
    engines_.clear();
    clientEngines_.clear();

    PluginManager *pluginManager = PluginManager::GetInstance();
    if (pluginManager != nullptr) {
        pluginManager->Destroy();
    }
}

int EngineManager::StartEngine(long long transactionId, const AlgorithmInfo &algoInfo, const DataInfo &inputInfo,
    DataInfo &outputInfo)
{
    EngineKey engineKey(algoInfo.algorithmName, algoInfo.algorithmVersion, algoInfo.frameworkType);
    std::shared_ptr<Engine> engine = FindEngine(engineKey);
    if (engine == nullptr) {
        int retCode = CreateEngineWithCheck(algoInfo, engineKey, engine);
        if (retCode != RETCODE_SUCCESS) {
            HILOGE("[EngineManager][transactionId:%lld]Create engine failed, retCode=[%d].",
                transactionId, retCode);
            return retCode;
        }
    }

    engine->AddEngineReference();
    RecordClient(transactionId, engine);
    return RETCODE_SUCCESS;
}

int EngineManager::StopEngine(long long transactionId, const DataInfo &inputInfo)
{
    std::shared_ptr<Engine> engine = FindEngine(transactionId);
    if (engine == nullptr) {
        HILOGE("[EngineManager]No corresponding engine was found.");
        return RETCODE_SA_SERVICE_EXCEPTION;
    }

    std::shared_ptr<Plugin> plugin = engine->GetPlugin();
    if (plugin == nullptr) {
        HILOGE("[EngineManager]The plugin is null.");
        return RETCODE_SA_SERVICE_EXCEPTION;
    }
    
    engine->DelEngineReference();
    if (engine->GetEngineReference() == 0) {
        HILOGI("[EngineManager]The current engine is not in use.");
        PluginManager *pluginManager = PluginManager::GetInstance();
        if (pluginManager == nullptr) {
            HILOGE("[EngineManager]The pluginManager is null.");
            return RETCODE_NULL_PARAM;
        }

        const std::string aid = plugin->GetAid();
        long long version = plugin->GetVersion();
        int frwk = plugin->GetFrwk();

        pluginManager->UnloadPlugin(aid, version, frwk);
        EngineKey engineKey(aid, version, frwk);
        DelEngine(engineKey);
    }
    UnRecordClient(transactionId);
    return RETCODE_SUCCESS;
}

int EngineManager::SetOption(long long transactionId, int optionType, const DataInfo &inputInfo)
{
    return RETCODE_SUCCESS;
}

int EngineManager::GetOption(long long transactionId, int optionType, const DataInfo &inputInfo,
    DataInfo &outputInfo)
{
    return RETCODE_SUCCESS;
}

std::shared_ptr<Engine> EngineManager::FindEngine(long long transactionId)
{
    ReadGuard<RwLock> guard(rwLock_);
    auto iter = clientEngines_.find(transactionId);
    if (iter == clientEngines_.end()) {
        HILOGE("[EngineManager]No corresponding engine was found.");
        return nullptr;
    }
    return iter->second;
}

void EngineManager::RecordClient(long long transactionId, const std::shared_ptr<Engine> &engine)
{
    WriteGuard<RwLock> guard(rwLock_);
    clientEngines_[transactionId] = engine;
}

void EngineManager::UnRecordClient(long long transactionId)
{
    WriteGuard<RwLock> guard(rwLock_);
    clientEngines_.erase(transactionId);
}

int EngineManager::CreateEngine(const AlgorithmInfo &algoInfo, const EngineKey &engineKey, std::shared_ptr<Engine> &engine)
{
    PluginManager *pluginManager = PluginManager::GetInstance();
    if (pluginManager == nullptr) {
        HILOGE("[EngineManager]The pluginManager is null.");
        return RETCODE_NULL_PARAM;
    }

    std::shared_ptr<Plugin> plugin = nullptr;
    int retCode = pluginManager->GetPlugin(algoInfo, plugin);
    if (retCode != RETCODE_SUCCESS) {
        HILOGE("[EngineManager]The plugin(frwk=%d, aid=%s, version=%lld) is not existed.",
            engineKey.frwk, engineKey.aid.c_str(), engineKey.version);
        return retCode;
    }

    ThreadPool *threadPool = ThreadPool::GetInstance();
    CHK_RET(threadPool == nullptr, RETCODE_OUT_OF_MEMORY);
    std::shared_ptr<Thread> thread = threadPool->Pop();
    if (thread == nullptr) {
        HILOGE("[EngineManager]Failed to get thread.");
        return RETCODE_OUT_OF_MEMORY;
    }

    QueuePool<Task> *queuePool = QueuePool<Task>::GetInstance(MAX_SYNC_MSG_NUM);
    CHK_RET(queuePool == nullptr, RETCODE_OUT_OF_MEMORY);
    std::shared_ptr<Queue<Task>> queue = queuePool->Pop();
    if (queue == nullptr) {
        HILOGE("[EngineManager]Failed to get queue.");
        threadPool->Push(thread);
        return RETCODE_OUT_OF_MEMORY;
    }

    Engine *newEngine = nullptr;
    AI_NEW_INSTANCE(newEngine, Engine(plugin, thread, queue));
    if (newEngine == nullptr) {
        HILOGE("[EngineManager]Failed to create engine.");
        queuePool->Push(queue);
        threadPool->Push(thread);
        return RETCODE_ENGINE_NOT_EXIST;
    }

    engine.reset(newEngine);
    retCode = engine->Initialize();
    if (retCode != RETCODE_SUCCESS) {
        HILOGE("[EngineManager]Initialize engine failed.");
        queuePool->Push(queue);
        threadPool->Push(thread);
        return retCode;
    }
    return RETCODE_SUCCESS;
}

int EngineManager::CreateEngineWithCheck(const AlgorithmInfo &algoInfo, const EngineKey &engineKey, std::shared_ptr<Engine> &engine)
{
    HILOGI("[EngineManager]Begin to create corresponding engine.");
    WriteGuard<RwLock> guard(rwLock_);
    Engines::iterator iter = engines_.find(engineKey);
    if (iter != engines_.end()) {
        HILOGI("[EngineManager]Success to find engine.");
        engine = iter->second;
        return RETCODE_SUCCESS;
    }

    int retCode = CreateEngine(algoInfo, engineKey, engine);
    if (retCode != RETCODE_SUCCESS) {
        HILOGE("[EngineManager]Failed to create engine.");
        return retCode;
    }

    engines_[engineKey] = engine;
    return RETCODE_SUCCESS;
}

std::shared_ptr<Engine> EngineManager::FindEngine(const EngineKey &engineKey)
{
    ReadGuard<RwLock> guard(rwLock_);
    Engines::iterator iter = engines_.find(engineKey);
    if (iter == engines_.end()) {
        HILOGI("[EngineManager]No corresponding engine was found.");
        return nullptr;
    }
    return iter->second;
}

void EngineManager::DelEngine(const EngineKey &engineKey)
{
    WriteGuard<RwLock> guard(rwLock_);
    engines_.erase(engineKey);
}
} // namespace AI_STD
} // namespace OHOS
