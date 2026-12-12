
#include "http_client.hpp"

#include <curl/curl.h>

#include <iostream>

HttpClient::HttpClient()
{
    initialized_ =
        curl_global_init(CURL_GLOBAL_DEFAULT) == CURLE_OK;
}

HttpClient::~HttpClient()
{
    if (initialized_)
    {
        curl_global_cleanup();
    }
}

std::size_t HttpClient::discard_response(
    char* data,
    std::size_t size,
    std::size_t count,
    void* user_data
)
{
    // We don't need to display the response body.
    (void)data;
    (void)user_data;

    return size * count;
}

bool HttpClient::post_json(
    const std::string& url,
    const nlohmann::json& payload
)
{
    if (!initialized_)
    {
        std::cerr << "Failed to initialize libcurl.\n";
        return false;
    }

    CURL* curl = curl_easy_init();

    if (curl == nullptr)
    {
        std::cerr << "Failed to create HTTP request.\n";
        return false;
    }

    struct curl_slist* headers = nullptr;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    if (headers == nullptr)
    {
        std::cerr << "Failed to create HTTP headers.\n";
        curl_easy_cleanup(curl);
        return false;
    }

    const std::string json_payload = payload.dump();

    char error_buffer[CURL_ERROR_SIZE] = {};

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(
        curl,
        CURLOPT_POSTFIELDS,
        json_payload.c_str()
    );
    curl_easy_setopt(
        curl,
        CURLOPT_POSTFIELDSIZE_LARGE,
        static_cast<curl_off_t>(json_payload.size())
    );

    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error_buffer);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_response);

    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 5000L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 10000L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

    const CURLcode result = curl_easy_perform(curl);

    long response_code = 0;

    if (result == CURLE_OK)
    {
        curl_easy_getinfo(
            curl,
            CURLINFO_RESPONSE_CODE,
            &response_code
        );
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (result != CURLE_OK)
    {
        std::cerr << "HTTP request failed: "
                  << (error_buffer[0] != '\0'
                          ? error_buffer
                          : curl_easy_strerror(result))
                  << '\n';

        return false;
    }

    if (response_code < 200 || response_code >= 300)
    {
        std::cerr << "Backend returned HTTP status "
                  << response_code << ".\n";

        return false;
    }

    std::cout << "Metrics successfully sent. HTTP "
              << response_code << '\n';

    return true;
}
