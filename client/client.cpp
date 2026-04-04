// Author: Mohamed Hussain
// IVI application - sends diagnostic requests to HPC server

#include <vsomeip/vsomeip.hpp>
#include <iostream>
#include <memory>
#include "../include/config.hpp"

std::shared_ptr<vsomeip::application> app;

// Callback: processes diagnostic response from server
void on_response(const std::shared_ptr<vsomeip::message> &_response) {
    auto payload = _response->get_payload();
    std::string response(reinterpret_cast<const char*>(payload->get_data()), payload->get_length());
    std::cout << "[CLIENT] Received: " << response << std::endl;
}

int main() {
    // Create and initialize SOME/IP client application
    app = vsomeip::runtime::get()->create_application("client");
    app->init();
    
    // Register response handler and request service
    app->register_message_handler(SERVICE_ID, INSTANCE_ID, METHOD_ID, on_response);
    app->request_service(SERVICE_ID, INSTANCE_ID);

    // Build diagnostic request message
    auto request = vsomeip::runtime::get()->create_request();
    request->set_service(SERVICE_ID);
    request->set_instance(INSTANCE_ID);
    request->set_method(METHOD_ID);

    // Set ECU name in request payload
    std::string ecu = "lighting_ecu";
    auto payload = vsomeip::runtime::get()->create_payload();
    std::vector<vsomeip::byte_t> data(ecu.begin(), ecu.end());
    payload->set_data(data);
    request->set_payload(payload);

    std::cout << "[CLIENT] Sending request..." << std::endl;
    app->send(request);
    app->start(); // Start event loop
    return 0;
}