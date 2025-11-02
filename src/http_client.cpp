#include "http_client.hpp"
#include <curl/curl.h>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace httpsend;

HttpClient::HttpClient() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

HttpClient::~HttpClient() {
    curl_global_cleanup();
}

size_t HttpClient::write_callback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    std::string* out = reinterpret_cast<std::string*>(userdata);
    size_t total = size * nmemb;
    out->append(ptr, total);
    return total;
}

HttpResponse HttpClient::uploadFile(const std::string& url, const std::string& filepath) const {
    HttpResponse res;

    std::ifstream ifs(filepath, std::ios::binary);
    if (!ifs.good()) {
        res.error = "File not found or cannot be opened: " + filepath;
        return res;
    }

    CURL* curl = curl_easy_init();
    if (!curl) {
        res.error = "Failed to initialize CURL";
        return res;
    }

    std::string response_body;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);

    curl_mime* mime = curl_mime_init(curl);
    curl_mimepart* part = curl_mime_addpart(mime);
    curl_mime_name(part, "file");
    curl_mime_filedata(part, filepath.c_str());
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

    CURLcode code = curl_easy_perform(curl);

    if (code != CURLE_OK) {
        res.error = curl_easy_strerror(code);
    } else {
        res.success = true;
        res.raw_body = response_body;

        // Get status code
        long http_code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        res.status_code = http_code;
    }

    curl_mime_free(mime);
    curl_easy_cleanup(curl);

    return res;
}
