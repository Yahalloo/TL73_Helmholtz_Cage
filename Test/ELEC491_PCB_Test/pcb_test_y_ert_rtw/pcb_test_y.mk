###########################################################################
## Makefile generated for component 'pcb_test_y'. 
## 
## Makefile     : pcb_test_y.mk
## Generated on : Tue Dec 22 21:35:34 2026
## Final product: $(RELATIVE_PATH_TO_ANCHOR)/pcb_test_y.elf
## Product type : executable
## 
###########################################################################

###########################################################################
## MACROS
###########################################################################

# Macro Descriptions:
# PRODUCT_NAME            Name of the system to build
# MAKEFILE                Name of this makefile
# COMPILER_COMMAND_FILE   Compiler command listing model reference header paths
# CMD_FILE                Command file

PRODUCT_NAME              = pcb_test_y
MAKEFILE                  = pcb_test_y.mk
MATLAB_ROOT               = C:/PROGRA~1/MATLAB/R2026b
MATLAB_BIN                = C:/PROGRA~1/MATLAB/R2026b/bin
MATLAB_ARCH_BIN           = $(MATLAB_BIN)/win64
START_DIR                 = C:/Users/Samuel/Documents/MATLAB/ELEC491_PCB_Test
SOLVER                    = 
SOLVER_OBJ                = 
CLASSIC_INTERFACE         = 0
TGT_FCN_LIB               = ISO_C
MODEL_HAS_DYNAMICALLY_LOADED_SFCNS = 0
RELATIVE_PATH_TO_ANCHOR   = ..
MW_FLOATING_POINT_ABI_ARGS = -mfloat-abi=hard
COMPILER_COMMAND_FILE     = pcb_test_y_comp.rsp
CMD_FILE                  = pcb_test_y.rsp
C_STANDARD_OPTS           = 
CPP_STANDARD_OPTS         = 

###########################################################################
## TOOLCHAIN SPECIFICATIONS
###########################################################################

# Toolchain Name:          GNU Tools for STM32
# Supported Version(s):    
# ToolchainInfo Version:   2026b
# Specification Revision:  1.0
# 

#-----------
# MACROS
#-----------

PRODUCT_QUOTABLE          = $(subst \ , ,$(PRODUCT))
PRODUCT_BASENAME          = $(basename $(PRODUCT))
PRODUCT_BASENAME_QUOTABLE = $(subst \ , ,$(PRODUCT_BASENAME))
FDATASECTIONS_FLG         = -ffunction-sections -fdata-sections
PRODUCT_BIN               = "$(PRODUCT_BASENAME_QUOTABLE).bin"
PRODUCT_HEX               = "$(PRODUCT_BASENAME_QUOTABLE).hex"
SHELL                     = %SystemRoot%/system32/cmd.exe

TOOLCHAIN_SRCS = 
TOOLCHAIN_INCS = 
TOOLCHAIN_LIBS = -lm

FORMAT_FOR_ECHO_CMD              = $(strip $(subst >,^>,\
	$(subst <,^<,\
	$(subst |,^|,\
	$(subst &,^&,\
	$(subst ",^",\
	$(subst ^,^^,\
	$1)))))))
FORMAT_FOR_ECHO                  = $(FORMAT_FOR_ECHO_CMD)
HASH                             = \#
SEMICOLON                        = ;
UNESCAPE_SEMICOLONS              = $(subst \;,;,$1)
ADD_QUOTES                       = $(foreach aPath,$1,"$(aPath)")

#------------------------
# BUILD TOOL COMMANDS
#------------------------

# Assembler: GNU Tools for STM32 - Assembler
AS_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
AS = "$(AS_PATH)/arm-none-eabi-gcc"

# C Compiler: GNU Tools for STM32 - C Compiler
CC_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
CC = "$(CC_PATH)/arm-none-eabi-gcc"

# C++ Compiler: GNU Tools for STM32 - C++ Compiler
CPP_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
CPP = "$(CPP_PATH)/arm-none-eabi-g++"

# Linker: GNU Tools for STM32 - Linker
LD_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
LD = "$(LD_PATH)/arm-none-eabi-g++"

# C++ Linker: GNU Tools for STM32 - C++ Linker
CPP_LD_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
CPP_LD = "$(CPP_LD_PATH)/arm-none-eabi-g++"

# Archiver: GNU Tools for STM32 - Archiver
AR_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
AR = "$(AR_PATH)/arm-none-eabi-ar"

# Hex Converter: STM32 Hex file Converter
EXE_TO_HEX_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
EXE_TO_HEX = "$(EXE_TO_HEX_PATH)/arm-none-eabi-objcopy"

# Binary Converter: STM32 Binary Converter
EXE_TO_BIN_PATH = C:/ProgramData/MATLAB/R2026b/stm32b/3P.instrset/gnuarm-stm32.instrset/win/bin
EXE_TO_BIN = "$(EXE_TO_BIN_PATH)/arm-none-eabi-objcopy"

# Builder: GNU GMake for GNU Tools for STM32 on Windows
MAKE = gmake


#-------------------------
# Directives/Utilities
#-------------------------

RM                  = @del /F
ECHO                = @echo
MOVE                = @move

#--------------------------------------
# "Faster Runs" Build Configuration
#--------------------------------------

ASFLAGS              = -Wall -x assembler-with-cpp $(ASFLAGS_ADDITIONAL) $(DEFINES) $(INCLUDES) @$(COMPILER_COMMAND_FILE) -c
CFLAGS               = -c -ffunction-sections -fdata-sections -Wall -O2
CPPFLAGS             = -c -std=gnu++14 -fno-rtti -fno-exceptions -ffunction-sections -fdata-sections -Wall -O2
LDFLAGS              = -Wl,--gc-sections -Wl,-Map="$(PRODUCT_NAME).map" -Wl,--print-memory-usage
SHAREDLIB_LDFLAGS    = -Wl,--gc-sections -Wl,-Map="$(PRODUCT_NAME).map" -Wl,--print-memory-usage -shared -Wl,--no-undefined
CPP_LDFLAGS          = -Wl,--gc-sections -Wl,-Map="$(PRODUCT_NAME).map" -Wl,--print-memory-usage
SHAREDLIB_CPP_LDFLAGS  = -Wl,--gc-sections -Wl,-Map="$(PRODUCT_NAME).map" -Wl,--print-memory-usage -shared -Wl,--no-undefined
ARFLAGS              = ruvs
MAKE_FLAGS           = SHELL="%SystemRoot%/system32/cmd.exe" -f $(MAKEFILE)
EXE_TO_HEXFLAGS      = -O ihex $(PRODUCT) $(PRODUCT_HEX)
EXE_TO_BINFLAGS      = -O binary $(PRODUCT) $(PRODUCT_BIN)



###########################################################################
## OUTPUT INFO
###########################################################################

PRODUCT = $(RELATIVE_PATH_TO_ANCHOR)/pcb_test_y.elf
PRODUCT_TYPE = "executable"
BUILD_TYPE = "Top-Level Standalone Executable"

###########################################################################
## INCLUDE PATHS
###########################################################################

INCLUDES_BUILDINFO = 

INCLUDES = $(INCLUDES_BUILDINFO)

###########################################################################
## DEFINES
###########################################################################

DEFINES_ = -D__MW_TARGET_USE_HARDWARE_RESOURCES_H__ -DMW_DMA=1 -DMW_TIMEBASESOURCE=TIM2 -D__FPU_USED=1U
DEFINES_BUILD_ARGS = -DCLASSIC_INTERFACE=0 -DALLOCATIONFCN=0 -DTERMFCN=1 -DONESTEPFCN=1 -DMAT_FILE=0 -DMULTI_INSTANCE_CODE=0 -DINTEGER_CODE=0 -DMT=1
DEFINES_CUBEMXDEFINES = -DSTM32G474xx -DUSE_FULL_LL_DRIVER -DUSE_HAL_DRIVER
DEFINES_CUSTOM = 
DEFINES_OPTS = -DTID01EQ=0
DEFINES_SKIPFORSIL = -D__FPU_PRESENT=1U -DXCP_CUSTOM_PLATFORM -DXCP_MEM_DAQ_RESERVED_POOL_BLOCKS_NUMBER=10 -DSTACK_SIZE=64 -DRT
DEFINES_STANDARD = -DMODEL=pcb_test_y -DNUMST=2 -DNCSTATES=0 -DHAVESTDIO -DMODEL_HAS_DYNAMICALLY_LOADED_SFCNS=0
DEFINES_STM32DEVICEDRIVERBLOCKS = -DIO_AUTOGEN_ANALOG_TO_DIGITAL_CONVERTER=0 -DMW_ADC2_ENABLED=1 -DMW_ADC2_VAR=mw_adc2 -DMW_ADC3_ENABLED=1 -DMW_ADC3_VAR=mw_adc3 -DIO_AUTOGEN_CAN=0 -DMW_GPIO_BIT_SHIFT=0 -DIO_AUTOGEN_DIGITAL_PORT=1 -DDIGITAL_PORT_REGISTER_OFFSET=1024 -DIO_AUTOGEN_REGISTER_RW=0 -DMW_TIM1_ENABLED=1 -DMW_LPUART1_ENABLED=1 -DMW_LPUART1_RXNE_INTERRUPT_ENABLED=1 -DMW_LPUART1_TXE_INTERRUPT_ENABLED=1

DEFINES = $(DEFINES_) $(DEFINES_BUILD_ARGS) $(DEFINES_CUBEMXDEFINES) $(DEFINES_CUSTOM) $(DEFINES_OPTS) $(DEFINES_SKIPFORSIL) $(DEFINES_STANDARD) $(DEFINES_STM32DEVICEDRIVERBLOCKS)

###########################################################################
## SOURCE FILES
###########################################################################

SRCS = $(START_DIR)/pcb_test_y_ert_rtw/pcb_test_y.c $(START_DIR)/pcb_test_y_ert_rtw/rtGetInf.c $(START_DIR)/pcb_test_y_ert_rtw/rtGetNaN.c $(START_DIR)/pcb_test_y_ert_rtw/rt_nonfinite.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/overrideHALDelay.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/platform_timer.c $(MATLAB_ROOT)/toolbox/target/shared/armcortexmbase/scheduler/src/SysTickScheduler.c $(MATLAB_ROOT)/toolbox/target/shared/armcortexmbase/scheduler/src/m3m4m4f_multitasking.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_adc_ll.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/mw_stm32_i2c_v2_ll.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/mw_stm32_utils.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_timer_ll.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_usart.c $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_lpuart.c $(START_DIR)/CubeMX/Core/Src/main.c $(START_DIR)/CubeMX/Core/Src/stm32g4xx_hal_msp.c $(START_DIR)/CubeMX/Core/Src/stm32g4xx_hal_timebase_tim.c $(START_DIR)/CubeMX/Core/Src/stm32g4xx_it.c $(START_DIR)/CubeMX/Core/Src/system_stm32g4xx.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_cortex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma_ex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_exti.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ramfunc.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_gpio.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr_ex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc_ex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim_ex.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_adc.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_dma.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_exti.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_gpio.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_i2c.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_lpuart.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_pwr.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_rcc.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_spi.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_tim.c $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_utils.c $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Core/syscalls.c $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Core/sysmem.c $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Startup/startup_stm32g474retx.s

MAIN_SRC = $(START_DIR)/pcb_test_y_ert_rtw/ert_main.c

ALL_SRCS = $(SRCS) $(MAIN_SRC)

###########################################################################
## OBJECTS
###########################################################################

OBJS = pcb_test_y.c.o rtGetInf.c.o rtGetNaN.c.o rt_nonfinite.c.o overrideHALDelay.c.o platform_timer.c.o SysTickScheduler.c.o m3m4m4f_multitasking.c.o stm_adc_ll.c.o mw_stm32_i2c_v2_ll.c.o mw_stm32_utils.c.o stm_timer_ll.c.o stm_usart.c.o stm_lpuart.c.o main.c.o stm32g4xx_hal_msp.c.o stm32g4xx_hal_timebase_tim.c.o stm32g4xx_it.c.o system_stm32g4xx.c.o stm32g4xx_hal.c.o stm32g4xx_hal_cortex.c.o stm32g4xx_hal_dma.c.o stm32g4xx_hal_dma_ex.c.o stm32g4xx_hal_exti.c.o stm32g4xx_hal_flash.c.o stm32g4xx_hal_flash_ex.c.o stm32g4xx_hal_flash_ramfunc.c.o stm32g4xx_hal_gpio.c.o stm32g4xx_hal_pwr.c.o stm32g4xx_hal_pwr_ex.c.o stm32g4xx_hal_rcc.c.o stm32g4xx_hal_rcc_ex.c.o stm32g4xx_hal_tim.c.o stm32g4xx_hal_tim_ex.c.o stm32g4xx_ll_adc.c.o stm32g4xx_ll_dma.c.o stm32g4xx_ll_exti.c.o stm32g4xx_ll_gpio.c.o stm32g4xx_ll_i2c.c.o stm32g4xx_ll_lpuart.c.o stm32g4xx_ll_pwr.c.o stm32g4xx_ll_rcc.c.o stm32g4xx_ll_spi.c.o stm32g4xx_ll_tim.c.o stm32g4xx_ll_utils.c.o syscalls.c.o sysmem.c.o startup_stm32g474retx.s.o

MAIN_OBJ = ert_main.c.o

ALL_OBJS = $(OBJS) $(MAIN_OBJ)

###########################################################################
## PREBUILT OBJECT FILES
###########################################################################

PREBUILT_OBJS = 

###########################################################################
## LIBRARIES
###########################################################################

LIBS = $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/lib/GCC/libmw_pdmfilter_m4_spfp.lib

###########################################################################
## SYSTEM LIBRARIES
###########################################################################

SYSTEM_LIBS = 

###########################################################################
## ADDITIONAL TOOLCHAIN FLAGS
###########################################################################

#--------------
# Assembler
#--------------

ASFLAGS_ = -MMD -MP -MF"$(@:%.s.o=%.s.dep)" -MT"$@"

ASFLAGS += $(ASFLAGS_)

#---------------
# C Compiler
#---------------

CFLAGS_C_OPTS = -MMD -MP -MF"$(@:%.c.o=%.c.dep)" -MT"$@"
CFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork -ffp-contract=off -mfloat-abi=hard
CFLAGS_BASIC = $(DEFINES) $(INCLUDES) @$(COMPILER_COMMAND_FILE)

CFLAGS += $(CFLAGS_C_OPTS) $(CFLAGS_SKIPFORSIL) $(CFLAGS_BASIC)

#-----------------
# C++ Compiler
#-----------------

CPPFLAGS_CPP_OPTS = -MMD -MP -MF"$(@:%.cpp.o=%.cpp.dep)" -MT"$@"
CPPFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork -ffp-contract=off -mfloat-abi=hard
CPPFLAGS_BASIC = $(DEFINES) $(INCLUDES) @$(COMPILER_COMMAND_FILE)

CPPFLAGS += $(CPPFLAGS_CPP_OPTS) $(CPPFLAGS_SKIPFORSIL) $(CPPFLAGS_BASIC)

#-----------
# Linker
#-----------

LDFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork --entry Reset_Handler --specs=nosys.specs --specs=nano.specs -mfloat-abi=hard -T "C:\Users\Samuel\Documents\MATLAB\ELEC491_PCB_Test\CubeMX\STM32CubeIDE\STM32G474RETX_FLASH.ld"

LDFLAGS += $(LDFLAGS_SKIPFORSIL)

#--------------------------
# Shared Library Linker
#--------------------------

SHAREDLIB_LDFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork --entry Reset_Handler --specs=nosys.specs --specs=nano.specs -mfloat-abi=hard -T "C:\Users\Samuel\Documents\MATLAB\ELEC491_PCB_Test\CubeMX\STM32CubeIDE\STM32G474RETX_FLASH.ld"

SHAREDLIB_LDFLAGS += $(SHAREDLIB_LDFLAGS_SKIPFORSIL)

#---------------
# C++ Linker
#---------------

CPP_LDFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork --entry Reset_Handler --specs=nosys.specs --specs=nano.specs -mfloat-abi=hard -T "C:\Users\Samuel\Documents\MATLAB\ELEC491_PCB_Test\CubeMX\STM32CubeIDE\STM32G474RETX_FLASH.ld"

CPP_LDFLAGS += $(CPP_LDFLAGS_SKIPFORSIL)

#------------------------------
# C++ Shared Library Linker
#------------------------------

SHAREDLIB_CPP_LDFLAGS_SKIPFORSIL = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -mlittle-endian -mthumb-interwork --entry Reset_Handler --specs=nosys.specs --specs=nano.specs -mfloat-abi=hard -T "C:\Users\Samuel\Documents\MATLAB\ELEC491_PCB_Test\CubeMX\STM32CubeIDE\STM32G474RETX_FLASH.ld"

SHAREDLIB_CPP_LDFLAGS += $(SHAREDLIB_CPP_LDFLAGS_SKIPFORSIL)

###########################################################################
## INLINED COMMANDS
###########################################################################


-include codertarget_assembly_flags.mk


###########################################################################
## PHONY TARGETS
###########################################################################

.PHONY : all build buildobj clean info prebuild postbuild


all : build postbuild
	@echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


build : prebuild $(PRODUCT)


buildobj : prebuild $(OBJS) $(PREBUILT_OBJS) $(LIBS)
	@echo $(call FORMAT_FOR_ECHO,### Successfully generated all binary outputs.)


prebuild : 


postbuild : $(PRODUCT)
	@echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool STM32 Hex file Converter ...)
	$(EXE_TO_HEX) $(EXE_TO_HEXFLAGS)
	@echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)
	@echo $(call FORMAT_FOR_ECHO,### Invoking postbuild tool STM32 Binary Converter ...)
	$(EXE_TO_BIN) $(EXE_TO_BINFLAGS)
	@echo $(call FORMAT_FOR_ECHO,### Done invoking postbuild tool.)


###########################################################################
## FINAL TARGET
###########################################################################

#-------------------------------------------
# Create a standalone executable            
#-------------------------------------------

$(PRODUCT) : $(OBJS) $(PREBUILT_OBJS) $(LIBS) $(MAIN_OBJ)
	@echo $(call FORMAT_FOR_ECHO,### Creating standalone executable "$(PRODUCT)" ...)
	$(LD) $(LDFLAGS) -o$(PRODUCT) @$(CMD_FILE) $(LIBS) $(SYSTEM_LIBS) $(TOOLCHAIN_LIBS)
	@echo $(call FORMAT_FOR_ECHO,### Created: "$(PRODUCT)")


###########################################################################
## INTERMEDIATE TARGETS
###########################################################################

#---------------------
# SOURCE-TO-OBJECT
#---------------------

%.c.o : %.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : %.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : %.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : %.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : %.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : %.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : %.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : %.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : %.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(RELATIVE_PATH_TO_ANCHOR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(RELATIVE_PATH_TO_ANCHOR)/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(RELATIVE_PATH_TO_ANCHOR)/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(START_DIR)/pcb_test_y_ert_rtw/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/pcb_test_y_ert_rtw/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/pcb_test_y_ert_rtw/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/pcb_test_y_ert_rtw/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(START_DIR)/pcb_test_y_ert_rtw/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/pcb_test_y_ert_rtw/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/pcb_test_y_ert_rtw/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/pcb_test_y_ert_rtw/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(START_DIR)/pcb_test_y_ert_rtw/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/rtw/c/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/rtw/c/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/rtw/c/src/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/rtw/c/src/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/rtw/c/src/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/rtw/c/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/rtw/c/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/rtw/c/src/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/rtw/c/src/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/simulink/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/simulink/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/simulink/src/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/simulink/src/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/simulink/src/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/simulink/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/simulink/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/simulink/src/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/simulink/src/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.c.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.c
	$(CC) $(CFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.cpp
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.cc
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.C
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.cpp.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.cxx
	$(CPP) $(CPPFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.S
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.sx
	$(AS) $(ASFLAGS) -o "$@" "$<"


%.s.o : $(MATLAB_ROOT)/toolbox/simulink/blocks/src/%.asm
	$(AS) $(ASFLAGS) -o "$@" "$<"


ert_main.c.o : $(START_DIR)/pcb_test_y_ert_rtw/ert_main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


pcb_test_y.c.o : $(START_DIR)/pcb_test_y_ert_rtw/pcb_test_y.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetInf.c.o : $(START_DIR)/pcb_test_y_ert_rtw/rtGetInf.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rtGetNaN.c.o : $(START_DIR)/pcb_test_y_ert_rtw/rtGetNaN.c
	$(CC) $(CFLAGS) -o "$@" "$<"


rt_nonfinite.c.o : $(START_DIR)/pcb_test_y_ert_rtw/rt_nonfinite.c
	$(CC) $(CFLAGS) -o "$@" "$<"


overrideHALDelay.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/overrideHALDelay.c
	$(CC) $(CFLAGS) -o "$@" "$<"


platform_timer.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/platform_timer.c
	$(CC) $(CFLAGS) -o "$@" "$<"


SysTickScheduler.c.o : $(MATLAB_ROOT)/toolbox/target/shared/armcortexmbase/scheduler/src/SysTickScheduler.c
	$(CC) $(CFLAGS) -o "$@" "$<"


m3m4m4f_multitasking.c.o : $(MATLAB_ROOT)/toolbox/target/shared/armcortexmbase/scheduler/src/m3m4m4f_multitasking.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm_adc_ll.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_adc_ll.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mw_stm32_i2c_v2_ll.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/mw_stm32_i2c_v2_ll.c
	$(CC) $(CFLAGS) -o "$@" "$<"


mw_stm32_utils.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/mw_stm32_utils.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm_timer_ll.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_timer_ll.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm_usart.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_usart.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm_lpuart.c.o : $(MATLAB_ROOT)/toolbox/stm32b/stm32shared/src/stm_lpuart.c
	$(CC) $(CFLAGS) -o "$@" "$<"


main.c.o : $(START_DIR)/CubeMX/Core/Src/main.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_msp.c.o : $(START_DIR)/CubeMX/Core/Src/stm32g4xx_hal_msp.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_timebase_tim.c.o : $(START_DIR)/CubeMX/Core/Src/stm32g4xx_hal_timebase_tim.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_it.c.o : $(START_DIR)/CubeMX/Core/Src/stm32g4xx_it.c
	$(CC) $(CFLAGS) -o "$@" "$<"


system_stm32g4xx.c.o : $(START_DIR)/CubeMX/Core/Src/system_stm32g4xx.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_cortex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_cortex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_dma.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_dma_ex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_dma_ex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_exti.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_exti.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_flash.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_flash_ex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_flash_ramfunc.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_flash_ramfunc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_gpio.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_gpio.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_pwr.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_pwr_ex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_pwr_ex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_rcc.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_rcc_ex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_rcc_ex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_tim.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_hal_tim_ex.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_hal_tim_ex.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_adc.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_adc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_dma.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_dma.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_exti.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_exti.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_gpio.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_gpio.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_i2c.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_i2c.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_lpuart.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_lpuart.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_pwr.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_pwr.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_rcc.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_rcc.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_spi.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_spi.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_tim.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_tim.c
	$(CC) $(CFLAGS) -o "$@" "$<"


stm32g4xx_ll_utils.c.o : $(START_DIR)/CubeMX/Drivers/STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_utils.c
	$(CC) $(CFLAGS) -o "$@" "$<"


syscalls.c.o : $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Core/syscalls.c
	$(CC) $(CFLAGS) -o "$@" "$<"


sysmem.c.o : $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Core/sysmem.c
	$(CC) $(CFLAGS) -o "$@" "$<"


startup_stm32g474retx.s.o : $(START_DIR)/CubeMX/STM32CubeIDE/Application/User/Startup/startup_stm32g474retx.s
	$(AS) $(ASFLAGS) -o "$@" "$<"


###########################################################################
## DEPENDENCIES
###########################################################################

$(ALL_OBJS) : rtw_proj.tmw $(COMPILER_COMMAND_FILE) $(MAKEFILE)


###########################################################################
## MISCELLANEOUS TARGETS
###########################################################################

info : 
	@echo $(call FORMAT_FOR_ECHO,### PRODUCT = $(PRODUCT))
	@echo $(call FORMAT_FOR_ECHO,### PRODUCT_TYPE = $(PRODUCT_TYPE))
	@echo $(call FORMAT_FOR_ECHO,### BUILD_TYPE = $(BUILD_TYPE))
	@echo $(call FORMAT_FOR_ECHO,### INCLUDES = $(INCLUDES))
	@echo $(call FORMAT_FOR_ECHO,### DEFINES = $(DEFINES))
	@echo $(call FORMAT_FOR_ECHO,### ALL_SRCS = $(ALL_SRCS))
	@echo $(call FORMAT_FOR_ECHO,### ALL_OBJS = $(ALL_OBJS))
	@echo $(call FORMAT_FOR_ECHO,### LIBS = $(LIBS))
	@echo $(call FORMAT_FOR_ECHO,### MODELREF_LIBS = $(MODELREF_LIBS))
	@echo $(call FORMAT_FOR_ECHO,### SYSTEM_LIBS = $(SYSTEM_LIBS))
	@echo $(call FORMAT_FOR_ECHO,### TOOLCHAIN_LIBS = $(TOOLCHAIN_LIBS))


clean : 
	$(ECHO) "### Deleting all derived files ..."
	$(RM) $(subst /,\,$(PRODUCT))
	$(RM) $(subst /,\,$(ALL_OBJS))
	$(RM) *DependencyFile
	$(RM) *DependencyFile
	$(RM) *DependencyFile
	$(ECHO) "### Deleted all derived files."


