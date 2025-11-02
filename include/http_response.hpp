#pragma once
#include <string>
#include "httpsend_export.hpp"

namespace httpsend {

struct HTTPSEND_API HttpResponse {
    bool success = false;
    long status_code = 0;
    std::string url;
    std::string raw_body;
    std::string error;
};

} // namespace httpsend
