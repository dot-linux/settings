find_package(DotClients REQUIRED COMPONENTS networkmanager)
target_link_libraries(settings-core PUBLIC Dot::NetworkManagerClient)
