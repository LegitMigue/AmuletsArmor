# Copies the game data (Exe/) next to the built executable, keeping the
# config.ini already there: the game saves the player's options and keys in
# it.  A missing one is copied like everything else.
#
#   cmake -DSOURCE_DIR=... -DRUNTIME_DIR=... -P CopyRuntimeAssets.cmake

set(config "${RUNTIME_DIR}/config.ini")
set(saved "${RUNTIME_DIR}/config.ini.keep")

function(copy_file from to)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E copy "${from}" "${to}"
        RESULT_VARIABLE result)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "Could not copy ${from} to ${to}")
    endif()
endfunction()

if(EXISTS "${config}")
    copy_file("${config}" "${saved}")
endif()

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${SOURCE_DIR}" "${RUNTIME_DIR}"
    RESULT_VARIABLE result)

# Put the player's file back even if the copy failed half way.
if(EXISTS "${saved}")
    copy_file("${saved}" "${config}")
    file(REMOVE "${saved}")
endif()

if(NOT result EQUAL 0)
    message(FATAL_ERROR "Could not copy ${SOURCE_DIR} to ${RUNTIME_DIR}")
endif()
