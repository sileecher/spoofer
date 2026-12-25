#pragma once
#include <windows.h>
#include <wbemidl.h>
#include <wrl/client.h>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

namespace inventory {
// Bir COM oturumu yalnızca onu açan iş parçacığı üzerinde kullanılır.
class ComSession {
public:
    ComSession();
    ~ComSession();
    ComSession(const ComSession&) = delete;
    ComSession& operator=(const ComSession&) = delete;
    HRESULT status() const { return status_; }
private:
    HRESULT status_;
    bool initialized_;
};

struct WmiResult {
    using Row = std::map<std::wstring, std::wstring>;
    HRESULT status = S_OK;
    std::vector<Row> rows;
    std::wstring first(const wchar_t* field) const;
};

class Wmi {
public:
    Wmi(const ComSession& session, const wchar_t* nameSpace);
    WmiResult select(const wchar_t* source,
                     std::initializer_list<const wchar_t*> columns) const;
private:
    Microsoft::WRL::ComPtr<IWbemServices> services_;
    HRESULT status_;
};
}
