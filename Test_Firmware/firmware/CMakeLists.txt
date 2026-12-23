cmake_minimum_required(VERSION 3.20)
project(tl73_test_fw C ASM)
set(CMAKE_C_STANDARD 11)

file(GLOB HAL_SOURCES Drivers/HAL/Src/*.c)
set(ST_SOURCES ${HAL_SOURCES} Drivers/CMSIS/Device/system_stm32g4xx.c)
set(OWN_SOURCES app/app.c app/rm3100.c board/board_stm32.c board/main.c)

add_executable(tl73_test_fw ${OWN_SOURCES} ${ST_SOURCES} Drivers/CMSIS/Device/startup_stm32g474xx.s)
set_target_properties(tl73_test_fw PROPERTIES SUFFIX .elf)
target_include_directories(tl73_test_fw PRIVATE app board Drivers/HAL/Inc Drivers/CMSIS/Device Drivers/CMSIS/Core/Include)
target_compile_definitions(tl73_test_fw PRIVATE STM32G474xx USE_HAL_DRIVER)

set(CPU -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
target_compile_options(tl73_test_fw PRIVATE ${CPU} $<$<COMPILE_LANGUAGE:C>:-O2 -g -ffunction-sections -fdata-sections>)
set_source_files_properties(${OWN_SOURCES} PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Wdouble-promotion")
target_link_options(tl73_test_fw PRIVATE ${CPU} --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections
  -Wl,-Map=tl73_test_fw.map -T${CMAKE_SOURCE_DIR}/board/STM32G474RETx_FLASH.ld)
target_link_libraries(tl73_test_fw PRIVATE m)

add_custom_command(TARGET tl73_test_fw POST_BUILD
  COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:tl73_test_fw> TL73_V2_test_fw.bin
  COMMAND ${CMAKE_SIZE} $<TARGET_FILE:tl73_test_fw>)
