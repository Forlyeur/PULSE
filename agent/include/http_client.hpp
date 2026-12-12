
#pragma once

#include <nlohmann/json.hpp>

#include <string>

class HttpClient
{
public:
    HttpClient();
    ~HttpClient();

    // Prevent copying because this class manages global curl state.
    HttpClient(const HttpClient&) = delete;
    HttpClient& operator=(const HttpClient&) = delete;

    bool post_json(
        const std::string& url,
        const nlohmann::json& payload
    );

private:
    bool initialized_ = false;

    static std::size_t discard_response(
        char* data,
        std::size_t size,
        std::size_t count,
        void* user_data
    );
};
