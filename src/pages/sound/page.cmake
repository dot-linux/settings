find_package(DotClients REQUIRED COMPONENTS audio)
target_link_libraries(settings-core PUBLIC Dot::AudioClient)
