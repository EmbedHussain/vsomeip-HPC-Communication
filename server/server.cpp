#include <vsomeip/vsomeip.hpp>
#include <iostream>
#include <memory>
#include "../include/config.hpp"

std::shared_ptr<vsomeip::application> app;

void on_request(const std::shared_ptr<vsomeip::message> &_request) {
    std::cout << "[SERVER] Request received" << std::endl;
    auto payload = _request->get_payload();
    std::string ecu(reinterpret_cast<const char*>(payload->get_data()), payload->get_length());
    std::cout << "[SERVER] Requested ECU: " << ecu << std::endl;

    std::string response_str = "DTC:123456";
    auto response = vsomeip::runtime::get()->create_response(_request);
    auto resp_payload = vsomeip::runtime::get()->create_payload();
    std::vector<vsomeip::byte_t> data(response_str.begin(), response_str.end());
    resp_payload->set_data(data);
    response->set_payload(resp_payload);
    app->send(response);
}

int main() {
    app = vsomeip::runtime::get()->create_application("server");
    app->init();
    app->register_message_handler(SERVICE_ID, INSTANCE_ID, METHOD_ID, on_request);
    app->offer_service(SERVICE_ID, INSTANCE_ID);
    std::cout << "[SERVER] Started" << std::endl;
    app->start();
    return 0;
}
