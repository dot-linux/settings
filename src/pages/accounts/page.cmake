find_package(DotClients REQUIRED COMPONENTS accounts)
find_library(SETTINGS_CRYPT_LIBRARY crypt REQUIRED)
target_link_libraries(settings-core PUBLIC Dot::AccountsClient ${SETTINGS_CRYPT_LIBRARY})
