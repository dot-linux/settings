find_package(DotClients REQUIRED COMPONENTS bluez)
target_link_libraries(settings-core PUBLIC Dot::BluezClient)
