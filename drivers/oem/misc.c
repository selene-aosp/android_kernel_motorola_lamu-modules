#include <linux/ctype.h>
#include <linux/kernel.h>
#include <linux/string.h>

extern char *saved_command_line;

int get_bklic(void)
{
	const char *key = ":bklic=";
	const char *p;

	p = strstr(saved_command_line, key);
	if (!p)
		return -ENODEV;

	p += strlen(key);
	if (!isdigit(*p))
		return -ENODEV;

	return simple_strtol(p, NULL, 10);
}