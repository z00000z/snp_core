set(LOGGER_INC
    src/Logger.h
    src/LoggerImpl.h
)

set(LOGGER_SRC
    src/Logger.cpp
    src/LoggerImpl.cpp
)

find_package(spdlog CONFIG REQUIRED)

add_library(logger STATIC 
    ${LOGGER_INC} 
    ${LOGGER_SRC}
)

target_include_directories(logger
    PUBLIC 
        src
        
)

target_link_libraries(logger 
    PRIVATE
    spdlog::spdlog
)

if (MSVC)
    target_compile_options(logger PRIVATE /W3)
else()
    target_compile_options(logger PRIVATE -Wall -Wextra -Wpedantic)
endif()
