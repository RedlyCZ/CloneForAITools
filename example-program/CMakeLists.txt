cmake_minimum_required (VERSION 3.21)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("example-program")

add_executable (example-program "src/main.cpp")

target_link_libraries (example-program PRIVATE argument-parser)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET example-program PROPERTY CXX_STANDARD 20)
endif()

set(OUTPUT_BIN_DIR "${CMAKE_BINARY_DIR}/bin")

set_target_properties(example-program PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_BIN_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_BIN_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_BIN_DIR}"
)