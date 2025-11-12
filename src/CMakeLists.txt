add_subdirectory(library)

add_executable(main
    main.cpp)

target_link_libraries(main
    PRIVATE library
    PRIVATE glad::glad
    PRIVATE glfw
    PRIVATE glm::glm
    PRIVATE imgui::imgui
    PRIVATE nlohmann_json::nlohmann_json
    PRIVATE spdlog::spdlog
    PRIVATE spdlog::spdlog_header_only)