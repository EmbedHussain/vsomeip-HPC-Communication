#include <vsomeip/vsomeip.hpp>
#include <iostream>
#include <memory>
#include "../include/config.hpp"

std::shared_ptr<vsomeip::application> app;

void on_response(const std::shared_ptr<vsomeip::message> &_response) {
    auto payload = _response->get_payload();
    std::string response(reinterpret_cast<const char*>(payload->get_data()), payload->get_length());
    std::cout << "[CLIENT] Received: " << response << std::endl;
}

int main() {
    app = vsomeip::runtime::get()->create_application("client");
    app->init();
    app->register_message_handler(SERVICE_ID, INSTANCE_ID, METHOD_ID, on_response);
    app->request_service(SERVICE_ID, INSTANCE_ID);

    auto request = vsomeip::runtime::get()->create_request();
    request->set_service(SERVICE_ID);
    request->set_instance(INSTANCE_ID);
    request->set_method(METHOD_ID);

    std::string ecu = "lighting_ecu";
    auto payload = vsomeip::runtime::get()->create_payload();
    std::vector<vsomeip::byte_t> data(ecu.begin(), ecu.end());
    payload->set_data(data);
    request->set_payload(payload);

    std::cout << "[CLIENT] Sending request..." << std::endl;
    app->send(request);
    app->start();
    return 0;
}
