#pragma once
#include <string>
#include "http_response.hpp"
#include "httpsend_export.hpp"

namespace httpsend {

class HTTPSEND_API HttpClient {
public:
    HttpClient();
    ~HttpClient();

    // Uploads a file via multipart POST.
    HttpResponse uploadFile(const std::string& url, const std::string& filepath) const;

private:
    static size_t write_callback(char* ptr, size_t size, size_t nmemb, void* userdata);
};

} // namespace httpsend
