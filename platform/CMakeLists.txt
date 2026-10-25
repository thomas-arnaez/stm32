if(NOT TARGET firmware::options OR NOT DEFINED PLATFORM_BOARD_DIR)
    message(FATAL_ERROR
        "Include cmake/firmware_options.cmake and cmake/platform.cmake "
        "in the image's top-level scope before adding platform/"
    )
endif()

add_subdirectory("arch/${ARCH}")
add_subdirectory("soc/${SOC}")
add_subdirectory("boards/${BOARD}")
