/* SPDX-License-Identifier: GPL-2.0 */
/*
 * of_gpio helpers removed upstream in 6.2-6.3 but still used by the
 * Samsung e3q drivers. They read the same DT cells as before.
 */
#ifndef __SAMSUNG_OF_GPIO_COMPAT_H
#define __SAMSUNG_OF_GPIO_COMPAT_H

#include <linux/of.h>
#include <linux/of_gpio.h>

#ifndef OF_GPIO_ACTIVE_LOW
enum of_gpio_flags {
	OF_GPIO_ACTIVE_LOW = 0x1,
	OF_GPIO_SINGLE_ENDED = 0x2,
	OF_GPIO_OPEN_DRAIN = 0x4,
	OF_GPIO_TRANSITORY = 0x8,
	OF_GPIO_PULL_UP = 0x10,
	OF_GPIO_PULL_DOWN = 0x20,
};
#endif

static inline int of_gpio_named_count(const struct device_node *np,
				      const char *propname)
{
	return of_count_phandle_with_args(np, propname, "#gpio-cells");
}

static inline int of_get_named_gpio_flags(const struct device_node *np,
					  const char *list_name, int index,
					  enum of_gpio_flags *flags)
{
	struct of_phandle_args args;

	if (flags) {
		*flags = 0;
		if (!of_parse_phandle_with_args(np, list_name, "#gpio-cells",
						index, &args)) {
			if (args.args_count >= 2)
				*flags = args.args[1] & 0x3f;
			of_node_put(args.np);
		}
	}

	return of_get_named_gpio(np, list_name, index);
}

static inline int of_get_gpio_flags(const struct device_node *np, int index,
				    enum of_gpio_flags *flags)
{
	return of_get_named_gpio_flags(np, "gpios", index, flags);
}

static inline int of_gpio_count(const struct device_node *np)
{
	return of_gpio_named_count(np, "gpios");
}

static inline int of_get_gpio(const struct device_node *np, int index)
{
	return of_get_named_gpio(np, "gpios", index);
}

#endif /* __SAMSUNG_OF_GPIO_COMPAT_H */
