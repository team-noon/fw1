# CH32 Build Kit
# Version 0.1

### Config
TARGET_MCU=CH32V006

SOURCES=src/main.c src/led.c src/sensor.c src/comms.c
INCLUDES=src/include
LIBS=m

# build options
MAP=0 # produce map?

################################################
######### DO NOT EDIT FROM THIS POINT ##########
################################################

### params

URL=https://git.fuyu.hu/libwch/build-kit/releases/download

UNAME=$(shell uname)
PWD=$(shell pwd)

ifeq ($(strip $(CH32STDLIB)),)
CH32STDLIB=$(PWD)/build/stdlib
endif

CC=$(CH32STDLIB)/compiler/bin/riscv-none-embed-gcc
OBJCPY=$(CH32STDLIB)/compiler/bin/riscv-none-embed-objcopy

# set params

PARAMS += $(addprefix -l,$(LIBS))

INCLUDES += $(CH32STDLIB)/$(TARGET_MCU)/include src/config/${TARGET_MCU}
PARAMS += $(addprefix -I,$(INCLUDES))

PARAMS += $(SOURCES)

ifeq ($(MAP),1)
PARAMS += -Wl,-Map,build/$(TARGET_MCU).map
endif

### build

# build main project
build/$(TARGET_MCU): stdlib compiler $(OBJS) src/config/${TARGET_MCU}
	@echo "\033[94m-> Building stdlib\033[0m"
	$(MAKE) -C $(CH32STDLIB)/$(TARGET_MCU) CC=$(CC) PATH=$(shell pwd)
	@echo " "
	@echo "\033[94m-> Building Project\033[0m"
	@mkdir -p build
	$(CC) -march=rv32ec -mabi=ilp32e -msmall-data-limit=0 -msave-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -T "src/config/${TARGET_MCU}/Link.ld" -nostartfiles -Xlinker --gc-sections $(PARAMS) -o build/$(TARGET_MCU).elf src/config/${TARGET_MCU}/startup.S $(CH32STDLIB)/$(TARGET_MCU)/lib/*.o -O --specs=nano.specs --specs=nosys.specs -lm
# 

# generate flashable file
build/$(TARGET_MCU).hex: stdlib compiler build/$(TARGET_MCU)
	@echo "\033[94m-> Building HEX file\033[0m"
	$(OBJCPY) -O ihex "build/$(TARGET_MCU).elf" "build/$(TARGET_MCU).hex"

# flash mcu
flash: wlink build/$(TARGET_MCU).hex
	@echo "Flashing"
	$(CH32STDLIB)/wlink flash build/$(TARGET_MCU).hex

# copy clangd config
clangd: $(CH32STDLIB)/$(TARGET_MCU)
	$(MAKE) clangd -C $(CH32STDLIB)/$(TARGET_MCU) CC=$(CC) PATH=$(shell pwd)
	cp -f $(CH32STDLIB)/$(TARGET_MCU)/.clangd .

# cleanup generated files
clean:
	rm -f .clangd
	rm -rf build

### tooling

# aliases
setup: wlink stdlib compiler clangd src/config/${TARGET_MCU}
wlink: $(CH32STDLIB)/wlink
stdlib: $(CH32STDLIB)/$(TARGET_MCU)
compiler: $(CH32STDLIB)/compiler

# copy mcu config
src/config/${TARGET_MCU}:
	@mkdir -p src/config/$(TARGET_MCU)
	@mkdir -p src/include
	@touch src/main.c
	@echo "#include <debug.h>\n\nint main() {\n\treturn 0;\n}" >> src/main.c 
	@cp $(CH32STDLIB)/$(TARGET_MCU)/user/* src/config/$(TARGET_MCU)
	@cp $(CH32STDLIB)/$(TARGET_MCU)/user/* src/config/$(TARGET_MCU)

# download wlink
$(CH32STDLIB)/wlink: | check_path
	@echo "\033[94m-> Downloading wlink\033[0m"
	wget $(URL)/wlink/wlink-$(UNAME) -O $(CH32STDLIB)/wlink
	chmod +x $(CH32STDLIB)/wlink

# download stdlib
$(CH32STDLIB)/$(TARGET_MCU): | check_path
	@echo "\033[94m-> Downloading stdlib for $(TARGET_MCU)\033[0m"
	cd $(CH32STDLIB) && wget $(URL)/stdlib/$(TARGET_MCU).tar.gz
	@echo "\033[94mExtracting...\033[0m"
	tar xf $(CH32STDLIB)/$(TARGET_MCU).tar.gz -C $(CH32STDLIB)
	rm -r $(CH32STDLIB)/$(TARGET_MCU).tar.gz

# download compiler
$(CH32STDLIB)/compiler: | check_path
	@echo "\033[94m-> Downloading compiler\033[0m"
	cd $(CH32STDLIB) && wget $(URL)/compiler/riscv-none-embed-gcc-$(UNAME).tar.gz
	@echo "\033[94mExtracting...\033[0m"
	mkdir -p $(CH32STDLIB)/compiler
	tar xf $(CH32STDLIB)/riscv-none-embed-gcc-$(UNAME).tar.gz -C $(CH32STDLIB)/compiler --strip-components 1
	rm -r $(CH32STDLIB)/riscv-none-embed-gcc-$(UNAME).tar.gz

# check $(CH32STDLIB) path
check_path:
	@if [ -z $(CH32STDLIB) ]; then exit 1; fi
	@mkdir -p $(CH32STDLIB)

.PHONY: check_path clean clangd flash
