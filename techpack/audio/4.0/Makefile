ifeq ($(CONFIG_ARCH_ATOLL), y)
ifeq ($(CONFIG_SEC_A52Q_PROJECT), y)
include $(srctree)/techpack/audio/4.0/config/sm7125_a52.conf
export $(shell sed 's/=.*//' $(srctree)/techpack/audio/4.0/config/sm7125_a52.conf)
else ifeq ($(CONFIG_SEC_A72Q_PROJECT), y)
include $(srctree)/techpack/audio/4.0/config/sm7125_a72.conf
export $(shell sed 's/=.*//' $(srctree)/techpack/audio/4.0/config/sm7125_a72.conf)
else
include $(srctree)/techpack/audio/4.0/config/atollauto.conf
export $(shell sed 's/=.*//' $(srctree)/techpack/audio/4.0/config/atollauto.conf)
endif

# Use USERINCLUDE when you must reference the UAPI directories only.
USERINCLUDE     += \
                -I$(srctree)/techpack/audio/4.0/include/uapi \

# Use LINUXINCLUDE when you must reference the include/ directory.
# Needed to be compatible with the O= option
LINUXINCLUDE    += \
                -I$(srctree)/techpack/audio/4.0/include/uapi \
                -I$(srctree)/techpack/audio/4.0/include

ifeq ($(CONFIG_SEC_A52Q_PROJECT), y)
LINUXINCLUDE    += \
                -include $(srctree)/techpack/audio/4.0/config/sm7125_a52.h
else ifeq ($(CONFIG_SEC_A72Q_PROJECT), y)
LINUXINCLUDE    += \
                -include $(srctree)/techpack/audio/4.0/config/sm7125_a72.h
else
LINUXINCLUDE    += \
                -include $(srctree)/techpack/audio/4.0/config/atollautoconf.h
endif
endif

obj-y += soc/
obj-y += dsp/
obj-y += ipc/
obj-y += asoc/
