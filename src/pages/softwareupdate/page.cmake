find_package(DotClients REQUIRED COMPONENTS packagekit)
target_link_libraries(settings-core PUBLIC Dot::PackageKitClient)
