#include "multiboot.h"

int	_putchar(va_list *args) {
	int c = va_arg(*args, int);
	write_char(c, WHITE);
	return 1;
}

int	_putstr(va_list *args) {
	char *str = va_arg(*args, char *);
	return ft_putstr(str, WHITE);
}

int	_base10_itoa(va_list *args) {
	int32_t n = va_arg(*args, int32_t);
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789");
	ft_putstr(str, WHITE);
	return nlen;
}

int	_xbase16_itoa(va_list *args) {
	uint32_t n = va_arg(*args, uint32_t);
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789abcdef");
	ft_putstr("0x", WHITE);
	ft_putstr(str, WHITE);
	return nlen;
}

int	_Xbase16_itoa(va_list *args) {
	uint32_t n = va_arg(*args, uint32_t);
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789ABCDEF");
	ft_putstr("0x", WHITE);
	ft_putstr(str, WHITE);
	return nlen;
}

static dict fn_mapping[] = {
	{'c', _putchar},
	{'s', _putstr},
	{'i', _base10_itoa},
	{'d', _base10_itoa},
	{'p', _Xbase16_itoa},
	{'x', _xbase16_itoa},
	{'X', _Xbase16_itoa},
	{0, 0x0},
};


callfn	find(char c) {
	uint32_t i = 0;

	while(fn_mapping[i].key != 0) {
		if (fn_mapping[i].key == c) {
			return fn_mapping[i].fn;
		}
		i++;	
	}
	return 0x0;
}


int	printf(const char *str, ...) {
	va_list		args;
	uint32_t	retlen = 0;

	if (!str) {
		return (-1);
	}
	
	va_start(args, str);
	while(*str != '\0') {
		if (*str == '%') {
			if (*(str + 1) == '%') {
				handle_char('%', WHITE);
				retlen++;
			} else {
				callfn fn = find(*(str + 1));
				if (fn != 0x0) {
					retlen += fn(&args);
				}
			}
			str++;
		} else {
			handle_char(*str, WHITE);
			retlen++;	
		}
		str++;
	}
	va_end(args);
	return (retlen);
}
