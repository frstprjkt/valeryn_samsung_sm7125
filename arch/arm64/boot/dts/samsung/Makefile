ifeq ($(CONFIG_BUILD_ARM64_DT_OVERLAY),y)

# A52Q EUR
SEC_A52Q_EUR_DTBO := \
		atoll-sec-a52q-eur-overlay-r00.dtbo \
		atoll-sec-a52q-eur-overlay-r01.dtbo \
		atoll-sec-a52q-eur-overlay-r02.dtbo \
		atoll-sec-a52q-eur-overlay-r04.dtbo \
		atoll-sec-a52q-eur-overlay-r05.dtbo \
		atoll-sec-a52q-eur-overlay-r06.dtbo

# A52Q LTN
SEC_A52Q_LTN_DTBO := \
		atoll-sec-a52q-ltn-overlay-r04.dtbo \
		atoll-sec-a52q-ltn-overlay-r05.dtbo \
		atoll-sec-a52q-ltn-overlay-r06.dtbo

# A72Q EUR
SEC_A72Q_EUR_DTBO := \
		atoll-sec-a72q-eur-overlay-r00.dtbo \
		atoll-sec-a72q-eur-overlay-r01.dtbo \
		atoll-sec-a72q-eur-overlay-r02.dtbo \
		atoll-sec-a72q-eur-overlay-r04.dtbo \
		atoll-sec-a72q-eur-overlay-r05.dtbo

# A72Q LTN
SEC_A72Q_LTN_DTBO := \
		atoll-sec-a72q-ltn-overlay-r00.dtbo \
		atoll-sec-a72q-ltn-overlay-r01.dtbo \
		atoll-sec-a72q-ltn-overlay-r02.dtbo \
		atoll-sec-a72q-ltn-overlay-r04.dtbo \
		atoll-sec-a72q-ltn-overlay-r05.dtbo

define __sec_dtbo_build
dtbo-$(2) += $(1)
$(1)-base := $(3)
endef

define sec_dtbo_build
$(foreach dtbo, $(1), $(eval $(call __sec_dtbo_build, $(dtbo),$(2),$(3))))
endef

# SM7125 BASE DTB
SEC_ATOLL_BASE_DTB := ../qcom/atoll-ab-idp.dtb

$(eval $(call sec_dtbo_build, \
		$(SEC_A52Q_EUR_DTBO),$(CONFIG_SEC_A52Q_EUR_OPEN),$(SEC_ATOLL_BASE_DTB)))

$(eval $(call sec_dtbo_build, \
		$(SEC_A52Q_LTN_DTBO),$(CONFIG_SEC_A52Q_LTN_OPEN),$(SEC_ATOLL_BASE_DTB)))
		
$(eval $(call sec_dtbo_build, \
		$(SEC_A72Q_EUR_DTBO),$(CONFIG_SEC_A72Q_EUR_OPEN),$(SEC_ATOLL_BASE_DTB)))

$(eval $(call sec_dtbo_build, \
		$(SEC_A72Q_LTN_DTBO),$(CONFIG_SEC_A72Q_LTN_OPEN),$(SEC_ATOLL_BASE_DTB)))	
endif

ifeq ($(CONFIG_ARM64),y)
always          := $(dtb-y)
subdir-y        := $(dts-dirs)
else
targets += dtbs
targets += $(addprefix ../, $(dtb-y))

$(obj)/../%.dtb: $(src)/%.dts FORCE
        $(call if_changed_dep,dtc)

dtbs: $(addprefix $(obj)/../,$(dtb-y))
endif

clean-files := *.dtb *.reverse.dts *.dtbo
