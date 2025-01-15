#
# Makefile
#
export STAGING_DIR=/home/ubuntu/100ask/T113s4_Lvgl9-Class_TinaSDK-V1/out/t113_s4/100ask_lvgl9/openwrt/staging_dir/target
#CC 				?= gcc
CC 				:= /home/ubuntu/100ask/T113s4_Lvgl9-Class_TinaSDK-V1/prebuilt/rootfsbuilt/arm/toolchain-sunxi-glibc-gcc-830/toolchain/bin/arm-openwrt-linux-gnueabi-gcc
LVGL_DIR_NAME 	?= lvgl
LVGL_DIR 		?= .

WARNINGS		:= -Wall -Wshadow -Wundef -Wmissing-prototypes -Wno-discarded-qualifiers -Wextra -Wno-unused-function -Wno-error=strict-prototypes -Wpointer-arith \
					-fno-strict-aliasing -Wno-error=cpp -Wuninitialized -Wmaybe-uninitialized -Wno-unused-parameter -Wno-missing-field-initializers -Wtype-limits \
					-Wsizeof-pointer-memaccess -Wno-format-nonliteral -Wno-cast-qual -Wunreachable-code -Wno-switch-default -Wreturn-type -Wmultichar -Wformat-security \
					-Wno-ignored-qualifiers -Wno-error=pedantic -Wno-sign-compare -Wno-error=missing-prototypes -Wdouble-promotion -Wclobbered -Wdeprecated -Wempty-body \
					-Wshift-negative-value -Wstack-usage=2048 -Wno-unused-value -std=gnu99
CFLAGS 			?= -O3 -g0 -I$(LVGL_DIR)/ $(WARNINGS)
LDFLAGS 		?= -lm
BIN 			= main
BUILD_DIR 		= ./build
BUILD_OBJ_DIR 	= $(BUILD_DIR)/obj
BUILD_BIN_DIR 	= $(BUILD_DIR)/bin

prefix 			?= /usr
bindir 			?= $(prefix)/bin


#Collect the files to compile
MAINSRC          = ./main.c

include $(LVGL_DIR)/lvgl/lvgl.mk

CSRCS 			+=$(LVGL_DIR)/mouse_cursor_icon.c 

# FreeType custom configuration header file
CFLAGS += -DFT2_BUILD_LIBRARY
#CFLAGS += -DFT_CONFIG_MODULES_H="<lvgl/src/libs/freetype/ftmodule.h>"
#CFLAGS += -DFT_CONFIG_OPTIONS_H="<lvgl/src/libs/freetype/ftoption.h>"
#CFLAGS += -DFT_CONFIG_MODULES_H="<freetype/config/ftmodule.h>"
#CFLAGS += -DFT_CONFIG_OPTIONS_H="<freetype/config/ftoption.h>"

# FreeType include path
CFLAGS += -Ifreetype/include

# FreeType C source file
#FT_CSRCS += freetype/src/base/ftsystem.c
FT_CSRCS += freetype/src/autofit/autofit.c
FT_CSRCS += freetype/src/base/ftbase.c
FT_CSRCS += freetype/src/base/ftbbox.c
FT_CSRCS += freetype/src/base/ftbitmap.c
FT_CSRCS += freetype/src/base/ftdebug.c
FT_CSRCS += freetype/src/base/ftglyph.c
FT_CSRCS += freetype/src/base/ftinit.c
FT_CSRCS += freetype/src/base/ftmm.c
FT_CSRCS += freetype/src/bdf/bdf.c
FT_CSRCS += freetype/src/cache/ftcache.c
FT_CSRCS += freetype/src/cff/cff.c
FT_CSRCS += freetype/src/cid/type1cid.c
FT_CSRCS += freetype/src/gzip/ftgzip.c
FT_CSRCS += freetype/src/lzw/ftlzw.c
FT_CSRCS += freetype/src/sfnt/sfnt.c
FT_CSRCS += freetype/src/pcf/pcf.c
FT_CSRCS += freetype/src/pfr/pfr.c
FT_CSRCS += freetype/src/psaux/psaux.c
FT_CSRCS += freetype/src/pshinter/pshrec.c
FT_CSRCS += freetype/src/pshinter/pshalgo.c
FT_CSRCS += freetype/src/pshinter/pshglob.c
FT_CSRCS += freetype/src/pshinter/pshmod.c
FT_CSRCS += freetype/src/psnames/psmodule.c
FT_CSRCS += freetype/src/raster/raster.c
FT_CSRCS += freetype/src/sdf/sdf.c
#FT_CSRCS += freetype/src/sfnt/sfnt.c
FT_CSRCS += freetype/src/svg/svg.c
FT_CSRCS += freetype/src/type1/type1.c
FT_CSRCS += freetype/src/type42/type42.c
FT_CSRCS += freetype/src/winfonts/winfnt.c
FT_CSRCS += freetype/src/smooth/smooth.c
FT_CSRCS += freetype/src/truetype/truetype.c
CSRCS += $(FT_CSRCS)


OBJEXT 			?= .o

AOBJS 			= $(ASRCS:.S=$(OBJEXT))
COBJS 			= $(CSRCS:.c=$(OBJEXT))

MAINOBJ 		= $(MAINSRC:.c=$(OBJEXT))

SRCS 			= $(ASRCS) $(CSRCS) $(MAINSRC)
OBJS 			= $(AOBJS) $(COBJS) $(MAINOBJ)
TARGET 			= $(addprefix $(BUILD_OBJ_DIR)/, $(patsubst ./%, %, $(OBJS)))


## MAINOBJ -> OBJFILES

all: default

$(BUILD_OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC)  $(CFLAGS) -c $< -o $@
	@echo "CC $<"

$(BUILD_OBJ_DIR)/%.o: %.S
	@mkdir -p $(dir $@)
	@$(CC)  $(CFLAGS) -c $< -o $@
	@echo "CC $<"


default: $(TARGET)
	@mkdir -p $(dir $(BUILD_BIN_DIR)/)
	$(CC) -o $(BUILD_BIN_DIR)/$(BIN) $(TARGET) $(LDFLAGS)

clean: 
	rm -rf $(BUILD_DIR)

install:
	install -d $(DESTDIR)$(bindir)
	install $(BUILD_BIN_DIR)/$(BIN) $(DESTDIR)$(bindir)

uninstall:
	$(RM) -r $(addprefix $(DESTDIR)$(bindir)/,$(BIN))
