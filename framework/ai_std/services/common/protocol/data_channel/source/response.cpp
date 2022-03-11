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

#include "protocol/data_channel/include/response.h"

#include "protocol/data_channel/include/i_response.h"
#include "protocol/data_channel/include/request.h"
#include "utils/inf_cast_impl.h"
#include "utils/log/infer_log.h"

namespace OHOS {
namespace AI_STD {
namespace {
    const std::string DEFAULT_ALGO_PLUGIN = "";
}
Response::Response(IRequest *request) : requestId_(0), innerSequenceId_(0), transactionId_(0),
    retCode_(RETCODE_SUCCESS), algoPluginType_(DEFAULT_ALGO_PLUGIN)
{
    result_.clear();
    if (request != nullptr) {
        requestId_ = request->GetRequestId();
        innerSequenceId_ = (reinterpret_cast<Request *>(request))->GetInnerSequenceId();
        transactionId_ = request->GetTransactionId();
        algoPluginType_ = request->GetAlgoPluginType();
        clientUid_ = request->GetClientUid();
    }
}

Response::~Response()
{
    result_.clear();
}

int Response::GetRequestId() const
{
    return requestId_;
}

long long Response::GetInnerSequenceId() const
{
    return innerSequenceId_;
}

void Response::SetInnerSequenceId(long long seqId)
{
    innerSequenceId_ = seqId;
}

long long Response::GetTransactionId() const
{
    return transactionId_;
}

void Response::SetTransactionId(long long transactionId)
{
    transactionId_ = transactionId;
}

const std::string &Response::GetAlgoPluginType() const
{
    return algoPluginType_;
}

void Response::SetAlgoPluginType(const std::string &type)
{
    algoPluginType_ = type;
}

int Response::GetRetCode() const
{
    return retCode_;
}

void Response::SetRetCode(int retCode)
{
    retCode_ = retCode;
}

uid_t Response::GetClientUid() const
{
    return clientUid_;
}

void Response::SetClientUid(const uid_t clientUid)
{
    clientUid_ = clientUid;
}

const std::string &Response::GetRetDesc() const
{
    return retDesc_;
}

void Response::SetRetDesc(const std::string &retDesc)
{
    retDesc_ = retDesc;
}

const DataInfo &Response::GetResult() const
{
    return result_;
}

void Response::SetResult(const DataInfo &result)
{
    result_ = result;
}

void Response::Detach()
{
    //result_.clear();
}

DEFINE_IMPL_CLASS_CAST(ResponseCast, IResponse, Response);

IResponse *IResponse::Create(IRequest *request)
{
    return ResponseCast::Create(request);
}

void IResponse::Destroy(IResponse *&response)
{
    ResponseCast::Destroy(response);
}

int IResponse::GetRequestId() const
{
    return ResponseCast::Ref(this).GetRequestId();
}

long long IResponse::GetTransactionId() const
{
    return ResponseCast::Ref(this).GetTransactionId();
}

void IResponse::SetTransactionId(long long transactionId)
{
    ResponseCast::Ref(this).SetTransactionId(transactionId);
}

int IResponse::GetRetCode() const
{
    return ResponseCast::Ref(this).GetRetCode();
}

void IResponse::SetRetCode(int retCode)
{
    ResponseCast::Ref(this).SetRetCode(retCode);
}

uid_t IResponse::GetClientUid() const
{
    return ResponseCast::Ref(this).GetClientUid();
}

void IResponse::SetClientUid(const uid_t clientUid)
{
    ResponseCast::Ref(this).SetClientUid(clientUid);
}

const std::string &IResponse::GetRetDesc() const
{
    return ResponseCast::Ref(this).GetRetDesc();
}

void IResponse::SetRetDesc(const std::string &retDesc)
{
    ResponseCast::Ref(this).SetRetDesc(retDesc);
}

const DataInfo &IResponse::GetResult() const
{
    return ResponseCast::Ref(this).GetResult();
}

void IResponse::SetResult(const DataInfo &result)
{
    ResponseCast::Ref(this).SetResult(result);
}

void IResponse::Detach()
{
    ResponseCast::Ref(this).Detach();
}
} // namespace AI_STD
} // namespace OHOS
