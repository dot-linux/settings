find_package(DotClients REQUIRED COMPONENTS upower)
target_link_libraries(settings-core PUBLIC Dot::UPowerClient)
