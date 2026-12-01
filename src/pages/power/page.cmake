find_package(DotClients REQUIRED COMPONENTS upower powerprofiles)
target_link_libraries(settings-core PUBLIC Dot::UPowerClient Dot::PowerProfilesClient)
