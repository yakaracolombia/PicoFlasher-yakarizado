# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 13_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Set minimum required version of CMake
cmake_minimum_required(VERSION 3.12)

# Evita que la prueba interna de CMake intente enlazar un ejecutable de prueba: en un toolchain
# bare-metal como este no hay libc del sistema operativo (_exit/_read/_write/_sbrk) todavía, y el
# propio workaround del SDK de Pico para eso (set_flags.cmake, basado en la propiedad interna
# IN_TRY_COMPILE) no funciona con CMake 4.x. Con STATIC_LIBRARY esa prueba no necesita enlazar.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Include build functions from Pico SDK
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# Set name of project (as PROJECT_NAME) and C/C   standards
project(PicoFlasher C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Creates a pico-sdk subdirectory in our project for the libraries
pico_sdk_init()

pico_define_boot_stage2(boot2 ${PICO_DEFAULT_BOOT_STAGE2_FILE})
target_compile_definitions(boot2 PRIVATE PICO_FLASH_SPI_CLKDIV=4)

# Dos firmwares del mismo código: el rápido (SPI a 25 MHz) y el seguro para cables largos (12,5 MHz).
function(yk_picoflasher target clkdiv)
	add_executable(${target}
		main.c
		usb_descriptors.c
		spiex.c
		xbox.c
		pio_spi.c
		nuvoton_spi.c
		isd1200.c
		xell.c
	)
	target_compile_definitions(${target} PRIVATE SPI_CLKDIV=${clkdiv})

	# Create map/bin/hex/uf2 files
	pico_add_extra_outputs(${target})

	target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_LIST_DIR})

	foreach(pio spi post uart_rx xbox_spi)
		pico_generate_pio_header(${target} ${CMAKE_CURRENT_LIST_DIR}/${pio}.pio
			OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/pio/${target})
	endforeach()

	# Link to pico_stdlib (gpio, time, etc. functions)
	target_link_libraries(${target}
		pico_stdlib
		pico_standard_link
		tinyusb_device_unmarked
		tinyusb_board
		hardware_pio
		hardware_spi
		hardware_dma
		pico_multicore
	)

	# Enable usb output, disable uart output
	pico_enable_stdio_usb(${target} 0)
	pico_enable_stdio_uart(${target} 0)

	pico_set_boot_stage2(${target} boot2)
endfunction()

yk_picoflasher(${PROJECT_NAME} 1)
yk_picoflasher(${PROJECT_NAME}-seguro 2)
