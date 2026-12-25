#
# Makefile for muic devices
#

ifeq ($(CONFIG_USE_MUIC_LEGO),y) # LEGO style
obj-y					+= common/muic-core.o
obj-$(CONFIG_MUIC_NOTIFIER)		+= common/muic_notifier.o
obj-$(CONFIG_MUIC_SM5714)		+= sm/sm5714/sm5714-muic.o sm/sm5714/sm5714-muic-afc.o
ifeq ($(CONFIG_MUIC_SUPPORT_PDIC), y)
obj-$(CONFIG_MUIC_SM5714)		+= sm/sm5714/sm5714-muic-pdic.o
endif
endif
