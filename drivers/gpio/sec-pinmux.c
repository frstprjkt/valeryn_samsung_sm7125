/* Copyright (c) 2010,2013-2014, The Linux Foundation. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/io.h>
#include <linux/sec-pinmux.h>
#ifdef CONFIG_SEC_PM_DEBUG
#include <linux/gpio.h>
#include <linux/debugfs.h>
#endif

static DEFINE_SPINLOCK(gpiomux_lock);

/******************************************************************************
 * Define value in accordance with the specification of each BB vendor.
 ******************************************************************************/
#if defined(CONFIG_ARCH_SEC_SM7150)
#define AP_MAX_GPIO_NUM   113
#define AP_GPIO_COUNT     114
#elif defined(CONFIG_ARCH_ATOLL)
#define AP_MAX_GPIO_NUM   118
#define AP_GPIO_COUNT     119
#else
#define AP_MAX_GPIO_NUM   122
#define AP_GPIO_COUNT     123
#endif

/* GP PIN TYPE REG MASKS */
#define GPIO_PULL_SHFT             0
#define GPIO_PULL_MASK             0x3
#define GPIO_DIR_SHFT              9
#define GPIO_DIR_MASK              1
#define GPIO_FUNC_SHFT             2
#define GPIO_FUNC_MASK             0xF

/* config translations */
#define GPIO_NO_PULL          0
#define GPIO_PULL_DOWN        1
#define GPIO_PULL_UP          3

/* GP pin type register offsets */
#ifdef CONFIG_ARM64
#define GPIO_CFG_REG(base, pin)		\
	(void __iomem *)(base + 0x0 + 0x1000 * (ulong)(pin))
#define GPIO_INOUT_REG(base, pin)	\
	(void __iomem *)(base + 0x4 + 0x1000 * (ulong)(pin))
#else
#define GPIO_CFG_REG(base, pin)		\
	(void __iomem *)(base + 0x0 + 0x1000 * (pin))
#define GPIO_INOUT_REG(base, pin)	\
	(void __iomem *)(base + 0x4 + 0x1000 * (pin))
#endif

#define GET_RESULT_GPIO(a, b, c)	\
	((a<<4 & 0xF0) | (b<<1 & 0xE) | (c & 0x1))

#define GET_GPIO_IO(value)	\
	(unsigned char)((0xF0 & (value)) >> 4)
#define GET_GPIO_PUPD(value)	\
	(unsigned char)((0xE & (value)) >> 1)
#define GET_GPIO_LH(value)	\
	(unsigned char)(0x1 & (value))

static unsigned int gpio_table[AP_GPIO_COUNT];

struct gpio_range {
	int start;
	int end;
};

struct gpio_range skip_gpios_array[] = {
#if defined(CONFIG_ARCH_SEC_SM7150)
	{-1, -1}
#else
	{-1, -1}
#endif
};

/* Exception by chipset */
static void create_gpio_table(void)
{
	int array_cnt = ARRAY_SIZE(skip_gpios_array);
	int array_idx, gpio;
	unsigned int index = 0;
	int skip;

	pr_debug("%s: start\n", __func__);
	for(gpio=0; gpio<=AP_MAX_GPIO_NUM; gpio++) {
		skip = 0;
		for(array_idx=0; array_idx<array_cnt; array_idx++) {
			if (gpio >= skip_gpios_array[array_idx].start
				&& gpio <= skip_gpios_array[array_idx].end) {
				skip = 1;
				break;
			}
		}
		if (!skip) {
			gpio_table[index] = gpio;
			index++;
		}
	}
	pr_debug("%s: done\n", __func__);
}


#ifdef CONFIG_SEC_PM_DEBUG
static const char * const gpiomux_drv_str[] = {
	"DRV_2mA",
	"DRV_4mA",
	"DRV_6mA",
	"DRV_8mA",
	"DRV_10mA",
	"DRV_12mA",
	"DRV_14mA",
	"DRV_16mA",
};

static const char * const gpiomux_func_str[] = {
	"GPIO",
	"Func_1",
	"Func_2",
	"Func_3",
	"Func_4",
	"Func_5",
	"Func_6",
	"Func_7",
	"Func_8",
	"Func_9",
	"Func_a",
	"Func_b",
	"Func_c",
	"Func_d",
	"Func_e",
	"Func_f",
};

static const char * const gpiomux_pull_str[] = {
	"PULL_NONE",
	"PULL_DOWN",
	"PULL_KEEPER",
	"PULL_UP",
};

static const char * const gpiomux_dir_str[] = {
	"IN",
	"OUT_HIGH",
	"OUT_LOW",
};

static const char * const gpiomux_val_str[] = {
	"VAL_LOW",
	"VAL_HIGH",
};

static void gpiomux_debug_print(struct seq_file *m)
{
	unsigned long flags;
	struct gpiomux_setting set;
	struct gpio_chip *gp = gpio_to_chip(0);
	unsigned val = 0;
	unsigned gpio, vgpio;

	spin_lock_irqsave(&gpiomux_lock, flags);

	for (vgpio = 0; vgpio < AP_GPIO_COUNT; ++vgpio) {
#ifdef ENABLE_SENSORS_FPRINT_SECURE
		if (vgpio >= CONFIG_SENSORS_FP_SPI_GPIO_START
				&& vgpio <= CONFIG_SENSORS_FP_SPI_GPIO_END)
			continue;
#endif
		gpio = gpio_table[vgpio];
		msm_gp_get_cfg(gp, gpio, &set);
		val = msm_gp_get_value(gp, gpio, set.dir);

		if (IS_ERR_OR_NULL(m)) {
			pr_info("GPIO[%u] \t%s \t%s \t%s \t%s \t%s\n",
				gpio,
				gpiomux_func_str[set.func],
				gpiomux_dir_str[set.dir],
				gpiomux_pull_str[set.pull],
				gpiomux_drv_str[set.drv],
				gpiomux_val_str[val]);
		} else {
			seq_printf(m, "GPIO[%u] \t%s \t%s \t%s \t%s \t%s\n",
				gpio,
				gpiomux_func_str[set.func],
				gpiomux_dir_str[set.dir],
				gpiomux_pull_str[set.pull],
				gpiomux_drv_str[set.drv],
				gpiomux_val_str[val]);
		}
	}

	spin_unlock_irqrestore(&gpiomux_lock, flags);
}

void msm_gpio_print_enabled(void)
{
	gpiomux_debug_print(NULL);
}

static int gpiomux_debug_showall(struct seq_file *m, void *unused)
{
	gpiomux_debug_print(m);
	return 0;
}

static int gpiomux_debug_open(struct inode *inode, struct file *file)
{
	return single_open(file, gpiomux_debug_showall, inode->i_private);
}

static const struct file_operations gpiomux_operations = {
	.open		= gpiomux_debug_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= seq_release,
};

static int __init msm_gpiomux_debug_init(void)
{
	(void) debugfs_create_file("gpiomux", S_IFREG | S_IRUGO,
				NULL, NULL, &gpiomux_operations);
	return 0;
}
late_initcall(msm_gpiomux_debug_init);
#endif

static int __init msm_gpiomux_init(void)
{
	return 0;
}
late_initcall(msm_gpiomux_init);
