#include "Wmi.h"
#include <memory>

namespace inventory {
using Microsoft::WRL::ComPtr;
namespace {
using Bstr = std::unique_ptr<OLECHAR, decltype(&SysFreeString)>;
Bstr makeBstr(const wchar_t* value) {
    Bstr result(SysAllocString(value), SysFreeString);
    if (!result) throw std::bad_alloc();
    return result;
}

struct Value {
    VARIANT data{};
    ~Value() { VariantClear(&data); }
};

std::wstring readValue(IWbemClassObject* object, const wchar_t* name) {
    Value raw;
    if (FAILED(object->Get(name, 0, &raw.data, nullptr, nullptr))) return {};
    const VARIANT& value = raw.data;
    switch (value.vt) {
    case VT_BSTR: {
        if (!value.bstrVal) return {};
        std::wstring text(value.bstrVal, SysStringLen(value.bstrVal));
        const auto start = text.find_first_not_of(L" \t\r\n\0", 0, 5);
        if (start == std::wstring::npos) return {};
        const auto end = text.find_last_not_of(L" \t\r\n\0", std::wstring::npos, 5);
        return text.substr(start, end - start + 1);
    }
    case VT_BOOL: return value.boolVal == VARIANT_FALSE ? L"0" : L"1";
    // WMI, CIM_UINT32 değerlerini de VT_I4 biçiminde döndürebilir.
    case VT_I4: return std::to_wstring(static_cast<ULONG>(value.lVal));
    case VT_UI4: return std::to_wstring(value.ulVal);
    default: return {};
    }
}
}

ComSession::ComSession() : status_(CoInitializeEx(nullptr, COINIT_MULTITHREADED)),
                           initialized_(SUCCEEDED(status_)) {
    if (!initialized_) return;
    status_ = CoInitializeSecurity(nullptr, -1, nullptr, nullptr, RPC_C_AUTHN_LEVEL_DEFAULT,
        RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE, nullptr);
    // Yenileme sırasında süreç düzeyindeki COM güvenliği zaten ayarlı olabilir.
    if (status_ == RPC_E_TOO_LATE) status_ = S_OK;
}

ComSession::~ComSession() {
    if (initialized_) CoUninitialize();
}

std::wstring WmiResult::first(const wchar_t* field) const {
    if (rows.empty()) return {};
    const auto item = rows.front().find(field);
    return item == rows.front().end() ? std::wstring{} : item->second;
}

Wmi::Wmi(const ComSession& session, const wchar_t* nameSpace) : status_(session.status()) {
    if (FAILED(status_)) return;
    ComPtr<IWbemLocator> locator;
    status_ = CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                               IID_IWbemLocator, reinterpret_cast<void**>(locator.GetAddressOf()));
    if (FAILED(status_)) return;
    status_ = locator->ConnectServer(makeBstr(nameSpace).get(), nullptr, nullptr, nullptr,
        WBEM_FLAG_CONNECT_USE_MAX_WAIT, nullptr, nullptr, services_.GetAddressOf());
    if (FAILED(status_)) return;
    status_ = CoSetProxyBlanket(services_.Get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
        RPC_C_AUTHN_LEVEL_PKT_PRIVACY, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
}

WmiResult Wmi::select(const wchar_t* source,
                      std::initializer_list<const wchar_t*> columns) const {
    WmiResult result;
    result.status = status_;
    if (FAILED(status_)) return result;

    std::wstring query = L"SELECT ";
    for (auto it = columns.begin(); it != columns.end(); ++it) {
        if (it != columns.begin()) query += L", ";
        query += *it;
    }
    query += L" FROM ";
    query += source;
    ComPtr<IEnumWbemClassObject> cursor;
    result.status = services_->ExecQuery(makeBstr(L"WQL").get(), makeBstr(query.c_str()).get(),
        WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, cursor.GetAddressOf());
    if (FAILED(result.status)) return result;
    for (;;) {
        ComPtr<IWbemClassObject> object;
        ULONG count = 0;
        const HRESULT hr = cursor->Next(5000, 1, object.GetAddressOf(), &count);
        if (hr == WBEM_S_TIMEDOUT) {
            result.status = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            break;
        }
        if (FAILED(hr)) { result.status = hr; break; }
        if (!count) break;
        auto& row = result.rows.emplace_back();
        for (auto column : columns)
            row.emplace(column, readValue(object.Get(), column));
    }
    return result;
}
}
