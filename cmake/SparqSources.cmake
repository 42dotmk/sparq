# The one list of source files. The host, ESP-IDF and Zephyr builds all include this file,
# so a new file is added in exactly one place.
get_filename_component(SPARQ_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)

# Public headers installed with the library, relative to the repository root.
set(SPARQ_PUBLIC_HEADERS
    Common/ByteBuffer.hpp
    Common/ErrorCode.hpp
    Common/NonCopyable.hpp
    Common/Result.hpp
    Common/Types.hpp
    Common/Vector3.hpp
    HardwareAbstractionLayer/IAnalogInputPin.hpp
    HardwareAbstractionLayer/IDigitalInputPin.hpp
    HardwareAbstractionLayer/IDigitalOutputPin.hpp
    HardwareAbstractionLayer/IInertialSensor.hpp
    HardwareAbstractionLayer/IMotor.hpp
    HardwareAbstractionLayer/INonVolatileStorage.hpp
    HardwareAbstractionLayer/IPwmOutput.hpp
    HardwareAbstractionLayer/IRegisterDevice.hpp
    HardwareAbstractionLayer/ISerialPort.hpp
    HardwareAbstractionLayer/IWatchdog.hpp
)

# Headers used by platform backends and by the build-tree include namespace.
set(SPARQ_INTERNAL_HEADERS
)
set(SPARQ_ALL_HEADERS ${SPARQ_PUBLIC_HEADERS} ${SPARQ_INTERNAL_HEADERS})

# Sources include <sparq/...> without keeping a second sparq/ folder in the repository.
# The build tree gets a small forwarding include tree that maps sparq/... to these sources.
set(SPARQ_GENERATED_INCLUDE_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/include")
foreach(HEADER IN LISTS SPARQ_ALL_HEADERS)
    get_filename_component(HEADER_DIR "${HEADER}" DIRECTORY)
    file(MAKE_DIRECTORY "${SPARQ_GENERATED_INCLUDE_DIR}/sparq/${HEADER_DIR}")
    file(WRITE "${SPARQ_GENERATED_INCLUDE_DIR}/sparq/${HEADER}"
        "#pragma once\n#include \"${SPARQ_ROOT}/${HEADER}\"\n"
    )
endforeach()

# Compiled on every platform.
set(SPARQ_PORTABLE_SOURCES
    ${SPARQ_ROOT}/Common/ErrorCode.cpp
    ${SPARQ_ROOT}/HardwareAbstractionLayer/IDigitalOutputPin.cpp
    ${SPARQ_ROOT}/HardwareAbstractionLayer/IMotor.cpp
    ${SPARQ_ROOT}/HardwareAbstractionLayer/IPwmOutput.cpp
)
